#!/usr/bin/env python3
r"""
me711_transient_proof.py - transient fuel in the LINKED image (c167sim):
hctrans711.c's page reads and T1 time base around the host-tested core
(tests/host/test_hctrans_host.py).

    py tests\firmware\engine\me711_transient_proof.py

  A  transEnable 0: hc_trans_fuel() returns its input (no film, no after-start)
  B  transEnable 1, steady: the delivered time converges to the wanted one
     (no long-term bias)
  C  a step up in the steady model: the first delivered time EXCEEDS the new
     want (the wall takes its share), then converges back
  D  a cut: 0 delivered; the re-entry delivers more than the want (film rebuild)
  E  after-start: +asPct at the end of cranking, decaying over asDecayMs
  F  warm-up is INTERPOLATED between curve points (15 C on the AWT curve:
     half-way between 131 % and 122 %), not the nearest cell below
  I  the pedal released and the idle control on the throttle (hc_idle_released(),
     2026-12-12): the film ADDS nothing; C and D run with the pedal pressed
  J  the Bosch film (wallFilmModel 1, the 1.8T/2.7T default since 2026-12-12)
     works from the LOAD: a load step adds fuel, then converges. A..I use the
     X-tau model (0)
The time base is T1 (1.25 MHz); the rig advances it 10 ms per call.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools" / "lib"))
import hcpaths  # noqa: F401,E402  (puts every tools/ and tests/ module on sys.path)

import me711_config_state_test as T      # noqa: E402

CHECKS = FAILS = 0
T1 = 0xFE50 + 2          # T1 register (reg167.h: T1 at 0xFE52)


def check(name, ok, detail=""):
    global CHECKS, FAILS
    CHECKS += 1
    FAILS += 0 if ok else 1
    print("  [%s] %-60s %s" % ("PASS" if ok else "FAIL", name, detail))


def off(name):
    """a page offset, from hcconfig.h or the generated header"""
    try:
        return T.d(T._cfg, name)
    except (SystemExit, AttributeError, TypeError):
        return T.d(T._gen, name)


import me711_heartbeat_gap_proof as _HBP   # noqa: E402
TPMS = _HBP.TPMS


class Rig:
    def __init__(self):
        self.r = T.boot()
        self.t = 1000
        self.r.m.w16(T1, self.t)
        self.r("hc_trans_init")

    def page8(self, name, v):
        self.r("hc_cal_set_u8", off(name), v)

    def page16(self, name, v):
        self.r("hc_cal_set_u16", off(name), v)

    def curve(self, name, vals):
        base = off(name)
        for i, v in enumerate(vals):
            self.r("hc_cal_set_u8", base + i, v)

    def pedal(self, pressed):
        """hc_idl.state (hcidle.h hcidle_t: long, 6 words, have_last, state)"""
        a = (T.sym("hc_idl") & 0xFFFFFF) + 17
        was = self.r.m.r8(a)
        self.r.m.w8(a, 0 if pressed else 0x20)     # HCIDLE_S_CLOSED
        return was

    def fuel(self, base, rpm=2000, crank=0, cut=0, ms=10):
        # T1 ticks per ms of THIS board (1250, or 750 on the 2.7T)
        self.t = (self.t + TPMS // 10 * ms) & 0xFFFF
        self.r.m.w16(T1, self.t)
        self.r.m.w16(T.sym("hc_tick_ms") & 0xFFFF, (self.r.g16("hc_tick_ms") + ms) & 0xFFFF)
        self.r.m.w16(T.sym("trg_rpm") & 0xFFFF, rpm)
        return self.r("hc_trans_fuel", base, crank, cut)


def main() -> int:
    import me711_image as PI
    print("=== transient fuel in the linked image - %s ===" % PI.STEM)
    k = Rig()
    ax = [9700 + 100 * i for i in range(16)]
    for i, a in enumerate(ax):
        k.r("hc_cal_set_u16", off("CAL_CLT_ENR_AX") + 2 * i, a)
    k.curve("CAL_CLT_ENR_VAL", [170, 160, 150, 140, 131, 122, 116, 111, 107,
                                104, 102, 100, 100, 100, 100, 100])
    k.curve("CFG_U_WW_X_PCT", [40] * 16)
    k.curve("CFG_U_WW_TAU_20MS", [20] * 16)            # 0.4 s
    k.curve("CFG_U_AS_PCT", [0] * 16)
    k.page16("CFG_U_AS_DECAY_MS", 0)
    k.r.m.w16(T.sym("eng_clt_dc") & 0xFFFF, 10800)     # 80 C

    k.page8("CFG_U_TRANS_ENABLE", 0)
    outs = {k.fuel(5000) for _ in range(20)}
    check("A transEnable 0: the input passes through", outs == {5000},
          str(sorted(outs)))

    k.page8("CFG_U_TRANS_ENABLE", 1)
    k.page8("CFG_U_UK_MODEL", 0)
    for _ in range(600):
        o = k.fuel(5000)
    check("B steady: delivered converges to the want (+/-1 %)",
          abs(o - 5000) <= 50, "%d us" % o)
    boot_state = k.pedal(True)
    first = k.fuel(8000)
    for _ in range(400):
        o = k.fuel(8000)
    check("C step 5 -> 8 ms: first delivery above the want, then converges",
          first > 8000 and abs(o - 8000) <= 80, "first %d, settled %d" % (first, o))
    cut = [k.fuel(8000, cut=1) for _ in range(100)]
    reentry = k.fuel(8000)
    check("D cut: nothing delivered; the re-entry rebuilds the film",
          set(cut) == {0} and reentry > 8000, "re-entry %d" % reentry)

    k.pedal(False)
    for _ in range(600):
        k.fuel(5000)
    rel = k.fuel(8000)
    check("I pedal released: the film adds nothing to a 5 -> 8 ms step",
          rel == 8000, "%d us (idle state at boot 0x%02X)" % (rel, boot_state))
    k.pedal(True)

    rl = T.sym("eng_rl_x10") & 0xFFFF
    k.page8("CFG_U_UK_MODEL", 1)
    k.r.m.w16(rl, 400)
    for _ in range(300):
        k.fuel(5000)
    k.r.m.w16(rl, 900)
    up = [k.fuel(8000) for _ in range(300)]
    check("J Bosch film: a 40 -> 90 % load step adds fuel, then converges",
          up[0] > 8000 and abs(up[-1] - 8000) <= 80, "first %d, settled %d" % (up[0], up[-1]))
    k.r.m.w16(rl, 0)
    k.page8("CFG_U_UK_MODEL", 0)

    k.page8("CFG_U_TRANS_ENABLE", 1)
    k.curve("CFG_U_WW_X_PCT", [0] * 16)
    k.curve("CFG_U_AS_PCT", [50] * 16)
    k.page16("CFG_U_AS_DECAY_MS", 2000)
    k.fuel(4000, crank=1)
    a0 = k.fuel(4000, crank=0, ms=10)
    for _ in range(99):
        mid = k.fuel(4000, crank=0, ms=10)
    for _ in range(150):
        end = k.fuel(4000, crank=0, ms=10)
    check("E after-start: +50 % at the end of cranking, ~half at 1 s, "
          "none after 2 s", 5900 <= a0 <= 6000 and 4900 <= mid <= 5100
          and end == 4000, "%d / %d / %d" % (a0, mid, end))

    w = k.r.callb("hc_trans_warmup", 10150)            # 15 C
    check("F warm-up interpolated: 15 C = half-way 131..122 % (126..127)",
          w in (126, 127), "%d %%" % w)

    # 2026-12-05 (018DC car): a late pass keeps its time - 15 passes of 150 ms
    # dry the film as 150 of 15 ms do (the T1 clock lost every wrap)
    k.curve("CFG_U_AS_PCT", [0] * 16)
    k.curve("CFG_U_WW_X_PCT", [60] * 16)

    def dried(step):
        for _ in range(400):
            k.fuel(8000)
        for _ in range(600 // step):
            k.fuel(8000, cut=1, ms=step)
        return k.fuel(8000, ms=1)
    slow, fast = dried(150), dried(15)
    check("G 0.6 s of fuel cut dries the film alike in 150 ms and 15 ms passes",
          abs(slow - fast) <= 800, "%d / %d us" % (slow, fast))

    # ... and a sagging engine keeps its fuel: film steady at 486 rpm, 380 rpm
    for _ in range(600):
        k.fuel(12000, rpm=486)
    sag = [k.fuel(12000, rpm=380) for _ in range(30)]
    check("H 486 -> 380 rpm after the start: the film takes nothing away",
          min(sag) >= 12000, "least %d us of 12000" % min(sag))
    print("\n%d checks, %d failed" % (CHECKS, FAILS))
    return 1 if FAILS else 0


if __name__ == "__main__":
    sys.exit(main())
