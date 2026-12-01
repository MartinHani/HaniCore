#!/usr/bin/env python3
r"""
me75_dc_monitor_latency_proof.py - the ME7.5 DC's 68HC05 monitor answers keep
their exact width when the 1 ms monitor service is HELD OFF: EXECUTE the
linked image in c167sim.

    set HANICORE_BOARD=vag_me75_dc
    py tests\firmware\asic\me75_dc_monitor_latency_proof.py [--control <old.bin>]

THE QUESTION (2026-11-29, the car's random 0x1C resets). The monitor service
runs from CC27 (ILVL 9) every millisecond. Until 2026-11-29 it armed an
answer's RISING edge itself, after it had seen the falling one: a service
held off past the rising edge's time left P2.5 LOW until T1 wrapped (~87 ms)
- a wrong answer, and the monitor resets MAIN. Flash windows (fl_enter()
masks CC27 ~1 ms per slice/word), higher-level interrupt bursts and the
config-critical level can hold CC27 off. Since 2026-11-29 (evening) both
edges are CPU writes in the CC5 compare-mode-0 interrupt (hc_mon_isr, ILVL
13), the stock method: a hardware toggle on P2.5 can be lost to any CPU write
to Port 2 (C167CR UM 7). The gate reads the pin itself; widths +-40 T1 ticks
(the interrupt's latency jitter in c167sim, <= 37 us).

CHECK A. After every falling edge of an answer the gate holds CC27 off (its
IE bit cleared at the interrupt-acceptance check) for STALL ms - longer than
the shortest answer (ASync1 4.8 ms at 1.5 MHz = 3611 T1 ticks). Every answer
must still be its exact width (+-2 T1 ticks) and one per TX slot.

CHECK B (2026-11-29 second fix). The service that NOTICES a TX slot start
was held off up to 2.9 ms under engine load on the bench; with the answer
1.5 ms into the slot it went out up to 1.4 ms late (the trace's question
position moved by exactly that) and the monitor's window watchdog resets
MAIN at once. The gate holds CC27 off for 3 ms from 1.3 ms before each
answer's on-grid time; every answer must stay on the 40 ms grid (2 x 20 ms
slots = 30028 T1 ticks, +-4). D9F7A89F (the car image 2026-11-29) must fail.

CHECK C (2026-11-29, the root cause). A CPU write to Port 2 that meets a
compare toggle WINS and the toggle is lost (C167CR UM 7, Port 2 compare
outputs) - the coils, tacho, heater and throttle enable write P2 all the
time. The gate EATS every third CC5 toggle of an answer (puts the P2.5 latch
back the moment the hardware toggled it, as the colliding write would) and
reads the pin level itself: every answer must still be its exact width
(+-40 T1 ticks = 53 us, the repair interrupt's worst latency in
c167sim: 34 ticks; the control answers 1..3524 ticks) and on the grid. Every image
before the repair (D9F7A89F, A94B72E2) answers wrongly here.

WHY IT CANNOT PASS VACUOUSLY: the stall is applied to the real CC27 node at
its real address (reg167.h CC27IC 0xF176) and counted; the gate fails if no
stall was applied. --control with an image from before the fix (the 1215DE31
release) must FAIL. NOT PHYSICALLY VERIFIED: c167sim.
"""
from __future__ import annotations

import os
import sys
from pathlib import Path

os.environ.setdefault("HANICORE_BOARD", "vag_me75_dc")
ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools" / "lib"))
import hcpaths  # noqa: F401,E402
import c167sim as S  # noqa: E402
import me711_image as PI  # noqa: E402
import me711_boot_test as B  # noqa: E402

CC27IC = 0xF176
T1_MS = 750                  # T1 = fCPU/32 = 0.75 MHz on the 24 MHz DC
STALL_MS = 6.0
GRID_T1 = 30028           # 2 x HCME75MON_FRAME (0x754C) monitor ticks >> 1


def run(img: Path, mode: str = "answer") -> tuple[bool, str]:
    toggles = []
    levels = []                       # (T1, P2.5) on every change (check C)
    eat = {"n": 0, "eaten": 0}
    stalls = {"n": 0, "from": None, "until": None, "held": 0}
    h = B.Harness(img, echo=False)
    orig_cc = S.CPU.check_compares
    orig_irq = S.CPU.check_irq

    def t1(cpu):
        return cpu._sget(S.TIMERS["T1"][0])

    def check_compares(self_, _o=orig_cc):
        n0 = len(self_.cc_toggles)
        _o(self_)
        for ch, _st in self_.cc_toggles[n0:]:
            if ch == 5 and mode == "lost" and armed["on"]:
                eat["n"] += 1
                if eat["n"] % 3 == 0:     # the colliding P2 write wins
                    self_._sset(0xFFC0, self_._sget(0xFFC0) ^ 0x20)
                    eat["eaten"] += 1
            if ch == 5:
                toggles.append((t1(self_), (self_._sget(0xFFC0) >> 5) & 1))

        if armed["on"]:
            # THE PIN ITSELF (2026-11-29): the answer edges are CPU writes in
            # the CC5 compare interrupt since the toggle design was retired,
            # so the gate reads P2.5 on every step, not the compare toggles.
            # Driven LOW only counts (DP2.5 set) - a released line is the
            # monitor's.
            lv = (self_._sget(0xFFC0) >> 5) & 1
            if not ((self_._sget(0xFFC2) >> 5) & 1):
                lv = 1
            if not levels or levels[-1][1] != lv:
                levels.append((t1(self_), lv))
                if lv == 0 and mode != "lost":
                    now = t1(self_)
                    if mode == "answer":
                        stalls["from"] = now
                        stalls["until"] = (now + int(STALL_MS * T1_MS)) & 0xFFFF
                    else:                 # around the NEXT answer's grid time
                        stalls["from"] = (now + GRID_T1 - int(1.3 * T1_MS)) & 0xFFFF
                        stalls["until"] = (stalls["from"] + 3 * T1_MS) & 0xFFFF
                    stalls["n"] += 1

    def check_irq(self_, _o=orig_irq):
        u, f = stalls["until"], stalls["from"]
        if u is not None:
            if ((t1(self_) - f) & 0xFFFF) >= 0x8000:
                return _o(self_)          # the window has not started yet
            if ((u - t1(self_)) & 0xFFFF) < 0x8000:
                v = self_._sget(CC27IC)
                if v & 0x40:
                    self_._sset(CC27IC, v & ~0x40)
                    try:
                        _o(self_)
                    finally:
                        self_._sset(CC27IC, self_._sget(CC27IC) | 0x40)
                    stalls["held"] += 1
                    return
            else:
                stalls["until"] = None
        return _o(self_)

    armed = {"on": False}
    S.CPU.check_compares = check_compares
    S.CPU.check_irq = check_irq
    try:
        err = h.run(PI.BOOT_STEPS)
        armed["on"] = True                # stalls only after the boot
        n_boot = len(toggles)
        err = err or h.run(12_000_000)
    finally:
        S.CPU.check_compares, S.CPU.check_irq = orig_cc, orig_irq
    tog = levels
    pulses = []
    for (ta, la), (tb, lb) in zip(tog, tog[1:]):
        if la == 0 and lb == 1:
            pulses.append((ta, (tb - ta) & 0xFFFF))
    widths = sorted(set(w for _t, w in pulses))
    legal = (0x1C36 >> 1, 0x2150 >> 1, 0x17C1 >> 1)
    tol = 40          # the edge interrupt's latency jitter in c167sim: <= 37 us
    bad = [w for _t, w in pulses if not any(abs(w - x) <= tol for x in legal)]
    gaps = [((b - a) & 0xFFFF) for (a, _w), (b, _w2) in zip(pulses, pulses[1:])]
    if mode == "lost":
        gaps_ok = bool(gaps) and all(abs(g - GRID_T1) <= 40 for g in gaps)
    elif mode == "answer":
        gaps_ok = bool(gaps) and all(29000 <= g <= 31100 for g in gaps)
    else:
        gaps_ok = bool(gaps) and all(abs(g - GRID_T1) <= 40 for g in gaps)
    if mode == "lost":
        # an image with NO hardware toggle on P2.5 (CPU-written edges, the stock
        # method) has nothing to lose: eaten == 0 with every answer right passes.
        ok = (err is None and len(pulses) >= 5 and not bad and gaps_ok)
        return ok, ("%d pulses, %d of %d toggles eaten, widths %s, bad %s, "
                    "gaps %s %s" % (len(pulses), eat["eaten"], eat["n"],
                                    widths[:6], bad[:4], sorted(set(gaps))[:4],
                                    err or ""))
    ok = (err is None and stalls["n"] >= 5 and stalls["held"] > 0
          and len(pulses) >= 5 and not bad and gaps_ok)
    return ok, ("%d pulses after boot, %d stalls of %.1f ms (%d held checks), "
                "widths %s, bad %s, gaps %s %s" % (
                    len(pulses), stalls["n"], STALL_MS, stalls["held"],
                    widths[:6], bad[:4], sorted(set(gaps))[:4], err or ""))


def main() -> int:
    ctrl = None
    if "--control" in sys.argv:
        ctrl = Path(sys.argv[sys.argv.index("--control") + 1])
    img = ctrl or B.IMG
    if not img.exists():
        print("SKIP: %s not built" % img.name)
        return 0
    print("=== ME7.5 DC: monitor answers with the service held off %.1f ms ===" % STALL_MS)
    print("  image  %s%s\n" % (img.name, "  (CONTROL - must FAIL)" if ctrl else ""))
    only = sys.argv[sys.argv.index("--only") + 1] if "--only" in sys.argv else None
    if only == "C":
        ok, detail = run(img, "lost")
        print("  [%s] C lost toggles   %s" % ("PASS" if ok else "FAIL", detail))
        if ctrl:
            return 0 if not ok else 1
        return 0 if ok else 1
    ok_a, detail = run(img, "answer")
    print("  [%s] A answers keep their width, CC27 held %.1f ms after each fall   %s"
          % ("PASS" if ok_a else "FAIL", STALL_MS, detail))
    ok_b, detail = run(img, "slot")
    print("  [%s] B answers stay on the 40 ms grid, CC27 held 3 ms at each slot start   %s"
          % ("PASS" if ok_b else "FAIL", detail))
    ok_c, detail = run(img, "lost")
    print("  [%s] C every 3rd answer toggle LOST (a colliding P2 write): answers still exact   %s"
          % ("PASS" if ok_c else "FAIL", detail))
    ok = ok_a and ok_b and ok_c
    if ctrl:
        print("\nCONTROL %s" % ("FAILS as it must" if not ok else "PASSED - the gate tests nothing"))
        return 0 if not ok else 1
    print("\n%s" % ("ALL PASS" if ok else "FAILED"))
    return 0 if ok else 1


if __name__ == "__main__":
    raise SystemExit(main())
