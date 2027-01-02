#!/usr/bin/env python3
r"""me711_hwcmp_fault_proof.py - hardware-compare coils survive lost toggles.

    py tests\firmware\trigger\me711_hwcmp_fault_proof.py [--control]

2026-12-14, the 018DC without a logic analyser. A compare toggle can be lost
on the silicon (a software write to P2 in the same cycle wins, design doc
ME711_HW_COMPARE_EXECUTOR.md section 5) and the simulator cannot say how often.
So this gate does not model the race: it DROPS real toggles (every DROP_EVERYth
coil toggle) on the stress rig at 4000 rpm and proves the firmware's safety net:

  F1 toggles were dropped and the firmware SAW them (hc_hw_lost rose);
  F2 no coil charged HC_RT_COIL_LONG_MS (10 ms) or longer - a lost OFF is
     corrected by the 2 ms supervisor, a lost ON at the spark's arm;
  F3 every firing still sparks (sparks per revolution);
  F4 the coil-pin monitor (hcrtmon711.c) agrees with the pins: its longest
     charge within 2.5 ms of the measured one, its long-coil mask set exactly
     when a pin charged 10 ms or longer.

--control: the same drops, F2's limit at 4 ms (a normal dwell is ~2.8): F2
must FAIL - a dropped spark toggle does lengthen a charge and F2 sees it - or
this gate tests nothing. (A firmware mutation cannot make the control: with
hc_hal_ign_hw_service removed, the dwell's own backstop still ends a lost
spark toggle within ~3 ms - measured 2026-12-14, longest 6.0 ms either way.)
Without hardware-compare coils (the car image): no drops, F2..F4 on the
software executor - the pin monitor the car carries; --control SKIPs.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402

import me711_runtime_stress as R  # noqa: E402
import me711_image as PI  # noqa: E402
import hc_board as HB  # noqa: E402

NC = 4 if HB.IS_DC else 6 if HB.IS_C4 else 8      # the 40 MHz boards: all eight (V8)
DROP_EVERY = 7
RPM = 4000
LONG_MS = 10.0
FAILS = 0


def check(name, ok, detail=""):
    global FAILS
    FAILS += 0 if ok else 1
    print("  [%s] %-62s %s" % ("PASS" if ok else "FAIL", name, detail))


def sym(name):
    m = re.search(r"([0-9A-F]{6})H\s+%s\s+LABEL" % name, PI.MAP.read_text(errors="replace"))
    return int(m.group(1), 16) if m else None


def var(s, name):
    m = re.search(r"([0-9A-F]{6})H\s+%s\s+VAR" % name, PI.MAP.read_text(errors="replace"))
    return int(m.group(1), 16) if m else None


def run(control: bool, hw: bool) -> int:
    global FAILS
    FAILS = 0
    s = R.Stress(R.build_27t_page() if HB.IS_C4 else R.build_v8_page(), ts=True, baud_div=1)
    s.dbw_plant, s.pedal = True, 0.25
    s.boot()
    global LONG_MS
    if control:
        LONG_MS = 4.0
    res = []
    R.segment(s, "crank 250", 300000, lambda t: 250, 250, res)
    R.segment(s, "ramp", 200000, R.ramp(250, RPM, 0.2), RPM, res)
    R.segment(s, "settle", 100000, lambda t: RPM, RPM, res)

    # every DROP_EVERYth ON toggle and every DROP_EVERYth OFF toggle (a coil
    # charging = latch low with the pin driven: its toggle is the spark)
    cpu, n, kind = s.cpu, [0, 0], [0, 0, 0, 0]   # seen on/off, dropped on/off
    orig = cpu.cc_toggle

    def drop(ch, _o=orig):
        if ch < NC:
            sfr = s.mem.sfr
            off = (sfr.get(0xFFC2, 0) >> ch) & 1 and not (sfr.get(0xFFC0, 0) >> ch) & 1
            kind[off] += 1
            n[0] += 1
            if kind[off] % DROP_EVERY == 0:
                kind[2 + off] += 1
                n[1] += 1
                return                  # the toggle that did not happen
        return _o(ch)
    if hw:
        cpu.cc_toggle = drop
    e0 = len(s.edges)
    R.segment(s, "drops %d" % RPM, 400000, lambda t: RPM, RPM, res)
    cpu.cc_toggle = orig
    fw = res[-1]["fw_delta"]

    # charges at the pins: ON from a set bit to its clear, in ms
    ms_per_tick = R.US_PER_TICK / 1000.0
    on, longest, long_n = [None] * NC, 0.0, 0
    for t, o in s.edges[e0:]:
        for b in range(NC):
            bit = (o[0] >> b) & 1
            if bit and on[b] is None:
                on[b] = t
            elif not bit and on[b] is not None:
                d = (t - on[b]) * ms_per_tick
                longest = max(longest, d)
                long_n += d >= LONG_MS
                on[b] = None
    lost = fw.get("hc_hw_lost", 0)
    if hw:
        check("F1 ON and spark toggles dropped, seen by the firmware",
          kind[2] >= 5 and kind[3] >= 5 and lost >= n[1] // 2,
          "%d of %d coil toggles dropped (ON %d of %d, spark %d of %d), hc_hw_lost +%d"
          % (n[1], n[0], kind[2], kind[0], kind[3], kind[1], lost))
    check("F2 no coil charged %.0f ms or longer" % LONG_MS, long_n == 0,
          "longest %.2f ms, %d charges >= %.0f ms" % (longest, long_n, LONG_MS))
    spr = res[-1]["edges"].get("sparks_per_rev")
    check("F3 every firing sparks (%d a revolution)" % NC,
          spr is not None and spr >= NC - 0.5, str(spr))
    a_max, a_mask = var(s, "hc_coil_pin_max"), var(s, "hc_coil_long_mask")
    if a_max is None or a_mask is None:
        check("F4 the coil-pin monitor is in the image", False, "hc_coil_pin_max / hc_coil_long_mask not in the map")
    else:
        mx, mask = s.mem.r8(a_max), s.mem.r8(a_mask)
        check("F4 the pin monitor agrees with the pins",
              abs(mx - longest) <= 2.5 and bool(mask) == bool(long_n),
              "monitor longest %d ms, long coils 0x%02X; pins %.2f ms, %d long" % (mx, mask, longest, long_n))
    return FAILS


def main() -> int:
    hw = sym("hc_hal_ign_hw_service_f") is not None
    control = "--control" in sys.argv
    if control and not hw:
        print("SKIP: no hardware-compare coils in %s - nothing to drop" % PI.image().name)
        return 0
    print("=== %s, %s (%s) %s===" % (
        "hardware-compare coils" if hw else "software coils",
        "lost toggles" if hw else "pin monitor",
        "ME7.5 DC" if HB.IS_DC else "2.7T" if HB.IS_C4 else "ME7.1.1 40 MHz, V8", "CONTROL " if control else ""))
    f = run(control, hw)
    if control:
        ok = f > 0
        print("CONTROL %s - with a 4 ms limit the gate %s"
              % ("PASS" if ok else "FAIL", "fails as it must" if ok else "still passes"))
        return 0 if ok else 1
    print("\nHWCMP FAULT PROOF %s" % ("PASSES" if not f else "FAILS (%d)" % f))
    return 1 if f else 0


if __name__ == "__main__":
    raise SystemExit(main())
