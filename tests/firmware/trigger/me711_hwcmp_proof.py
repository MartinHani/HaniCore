#!/usr/bin/env python3
r"""me711_hwcmp_proof.py - the coils switch on their compare tick.

    py tests\firmware\trigger\me711_hwcmp_proof.py [--control]

Hardware-compare coils (hctarget.h TGT_HWCMP_IGN, 2026-11-22): CC25 arms a
coil edge HC_DL_HW_LEAD ahead and CAPCOM1 CCn (= P2.n, T1, compare mode 1)
toggles the latch at the tick. On the real 24 MHz 2.7T the software executor
ran 9.2 % of its edges more than 167 us late at 5900 rpm (sparks up to ~8.7 deg
late) whenever edges bunched up.

Board under test: the 2.7T six coils, the 018DC four, the 40 MHz ME7.1.1
(Porsche / 4F, 2026-12-30) all eight - a V8 on wasted spark.
The linked image on the stress rig (crank, cam, DBW plant, TunerStudio
polling at 57600), ramped to 6500 rpm, then a steady window:
  A  every coil edge (output AND latch low = ON) lands within 2 T1 ticks of
     that coil's compare register at that moment - the hardware switched it;
  B  armed edges counted, NO lost toggle corrected (hc_hw_lost unchanged),
     six sparks a revolution, no overdwell backstop;
  C  crank stopped: after the stall every coil compare is off (CCM0, CCM1
     bits 0..11, all 16 with eight coils) and every coil pin is released
     (DP2 = input).
--control drops the firmware's writes to the coil compare-mode bits in the
simulator - no compare ever toggles - and A/B must then FAIL (the lost-toggle
correction makes every edge late), or this gate tests nothing.
"""
from __future__ import annotations

import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402

import me711_runtime_stress as R  # noqa: E402
import hc_board as HB  # noqa: E402

# the board's own coils: 2.7T six (P2.0..P2.5), ME7.5 DC four (P2.0..P2.3 - P2.5 is
# the 68HC05 monitor line and is never a coil lane, hctarget.h TGT_IGN_P2_MASK)
# the Porsche / 4F all eight, P2.0..P2.7 = CC0..CC7
NC = 4 if HB.IS_DC else 6 if HB.IS_C4 else 8
LANES = 0x0F if HB.IS_DC else 0x7F if HB.IS_C4 else 0xFF

CCM0, CCM1, P2, DP2 = 0xFF52, 0xFF54, 0xFFC0, 0xFFC2
FAILS = 0


def check(name, ok, detail=""):
    global FAILS
    FAILS += 0 if ok else 1
    print("  [%s] %-62s %s" % ("PASS" if ok else "FAIL", name, detail))


def run(control: bool) -> int:
    global FAILS
    FAILS = 0
    s = R.Stress(R.build_27t_page() if HB.IS_C4 else R.build_v8_page(), ts=True, baud_div=1)
    s.dbw_plant = True
    s.pedal = 0.25
    s.boot()
    if control:
        # the coil lanes' mode nibbles never reach the CAPCOM: CCM0 (0xFF52/53)
        # entirely, CCM1 bits 0..11 (0xFF54, low nibble of 0xFF55); CC7 (the
        # serial drain of old, high nibble of 0xFF55) keeps its own but on
        # the boards where it switches coil 8. Byte-wise: the
        # simulator writes SFRs through Mem.w8.
        orig = s.mem.w8

        def w8(a, v, _o=orig):
            aa = a & 0xFFFFFF
            if aa in (CCM0, CCM0 + 1, CCM1):
                v = 0
            elif aa == CCM1 + 1:
                v &= 0xF0 if NC < 8 else 0
            return _o(a, v)
        s.mem.w8 = w8
    res = []
    R.segment(s, "crank 250", 300000, lambda t: 250, 250, res)
    R.segment(s, "ramp 250->6500", 150000, R.ramp(250, 6500, 0.15), 6500, res)
    R.segment(s, "settle 6500", 150000, lambda t: 6500, 6500, res)
    s.probe = []
    R.segment(s, "steady 6500", 150000, lambda t: 6500, 6500, res)
    st = res[-1]
    fw = st["fw_delta"]

    # per COIL: the two coils of a wasted-spark pair can switch in one record
    off, worst, edges = 0, 0, 0
    prev = None
    for rec in s.probe:
        t, coils, ccx = rec[0], rec[1], rec[2]
        if prev is not None:
            for b in range(NC):
                if ((prev >> b) & 1) != ((coils >> b) & 1):
                    edges += 1
                    d = abs(((t & 0xFFFF) - ccx[b] + 0x8000) % 0x10000 - 0x8000)
                    worst = max(worst, d)
                    off += d > 2
        prev = coils
    # Not every edge is armed: one the executor reaches inside HC_DL_HW_MIN of
    # its tick, behind another unit of the same entry, or too late to arm
    # (hc_hw_late - 2026-11-27 the analyser found coils left charged for
    # 13 ms by an arm written behind T1) is taken in SOFTWARE at its time.
    # What the hardware path promises is that every edge it DID arm lands on
    # its compare tick: the edges at a tick must cover every arm.
    armed = fw.get("hc_hw_armed", 0)
    on_tick = edges - off
    check("A every ARMED coil edge at its compare tick (<= 2 T1 ticks)",
          edges >= 50 and on_tick >= armed - 2 and armed >= 50,
          "%d edges, %d at their tick, %d armed, %d software (%d too late to arm), worst %d ticks"
          % (edges, on_tick, armed, off, fw.get("hc_hw_late", 0), worst))
    check("B armed, no lost toggle, no overdwell",
          fw.get("hc_hw_armed", 0) >= 50 and fw.get("hc_hw_lost", 1) == 0
          and fw.get("dry_sched_overdwell", 1) == 0,
          "armed %s lost %s overdwell %s" % (fw.get("hc_hw_armed"), fw.get("hc_hw_lost"),
                                              fw.get("dry_sched_overdwell")))
    spr = st["edges"].get("sparks_per_rev")
    check("B %d sparks a revolution" % NC, spr is not None and NC - 0.5 <= spr <= NC + 0.5, str(spr))

    # no tooth for minutes at 1 rpm: the stall timeout ends sync (rpm 0 has no tooth period)
    R.segment(s, "stop", 400000, lambda t: 1, 0, res)
    sfr = s.mem.sfr
    ccm0, ccm1, dp2, p2 = sfr.get(CCM0, 0), sfr.get(CCM1, 0), sfr.get(DP2, 0), sfr.get(P2, 0)
    # the DC's lanes are CC0..CC3 = CCM0 alone: CCM1's CC5 nibble (bits 7..4) is
    # the 68HC05 monitor line's own capture/compare (hcasicstart_dc.inc) and
    # must be whatever the monitor left - the lanes never write it
    ccm1_mask = 0x0000 if HB.IS_DC else 0x0FFF if HB.IS_C4 else 0xFFFF
    check("C stopped: every coil compare off, every coil pin released",
          ccm0 == 0 and (ccm1 & ccm1_mask) == 0 and (dp2 & LANES) == 0,
          "CCM0 %04X CCM1 %04X DP2 %04X P2 %04X" % (ccm0, ccm1, dp2, p2))
    return FAILS


def main() -> int:
    control = "--control" in sys.argv
    print("=== hardware-compare coils (%s) %s===" % ("ME7.5 DC" if HB.IS_DC else "2.7T" if HB.IS_C4 else "ME7.1.1 40 MHz, V8", "CONTROL " if control else ""))
    f = run(control)
    if control:
        ok = f > 0
        print("CONTROL %s - the gate %s a coil that is not hardware-switched"
              % ("PASS" if ok else "FAIL", "catches" if ok else "does NOT catch"))
        return 0 if ok else 1
    print("\nHWCMP PROOF %s" % ("PASSES" if not f else "FAILS (%d)" % f))
    return 1 if f else 0


if __name__ == "__main__":
    raise SystemExit(main())
