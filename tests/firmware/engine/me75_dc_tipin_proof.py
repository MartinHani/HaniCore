"""THE TIP-IN EXTRA INJECTION REACHES THE CYLINDERS THAT ALREADY HOLD THEIR FUEL.

2026-12-09: the extra injection is now Bosch's late shot (%ACIFI
"Nachspritzer", hcxfn711.c hc_x_lateshot): sized by how much the cylinder's
open time has grown since its injection, not by the throttle rate (fields
lateShotPct / lateShotMinUs; "tipinFuelPct" below = lateShotPct).

018DC car, 6 Dec 2026: a sharp pedal from idle made the engine hang (913 ->
789 rpm, lambda 1.07 -> 1.53) before it revved. Sequential injection ends
440 deg before the firing TDC with the intake valve shut, so the cylinders
that are past their injection when the plate opens take the new air with the
old fuel. hcxfn711.c hc_x_tipin() (the 5 ms throttle slot) asks for one extra
pulse; hcsched_dry.c async_tipin() publishes it at once into exactly those
cylinders, one per cylinder per engine cycle.

Runs the linked image through main() in c167sim at the bench ECU's speed
(STEPS_PER_TICK 6), the logger polling, the 1.8T base page with DBW on,
sequential at 900 rpm, the pedal stamped 3 % -> 100 % in one step, and counts
INJECTOR OPENINGS ON THE PINS:

  T1  tipinFuelPct 100: within 40 ms of the stamp there are 1..4 more openings
      than the same run with tipinFuelPct 0 (the extra pulses), never more than
      the cylinders;
  T2  in the 200 ms after that, at most two late shots per cylinder per
      engine cycle (Bosch %ACIFI: a Nachspritzer and a second) - while the
      load still grows the late shot may fire again, bounded;
  T4  once the load has settled (the 300 ms after), no more openings than
      the control: the late shot stops when the fuel stops growing;
  T3  NEGATIVE CONTROL inside the gate: tipinFuelPct 0 opens nothing extra in
      the 40 ms after the stamp compared with the 40 ms before it (+1 for the
      normal schedule's own spacing);
  T5  (2026-12-12, 018DC car 11 Dec) the pedal RELEASED, the engine falling
      900 -> 600 rpm so the idle catch opens the throttle: no late shot - the
      same openings with tipinFuelPct 100 as with 0 (the catch reopening was
      fuelled as a tip-in; every such dip came out rich).

NOT PHYSICALLY VERIFIED: the car's lambda after a stamp is the real test.
"""
import contextlib
import io
import os
import sys
from pathlib import Path

os.environ.setdefault("HANICORE_BOARD", "vag_me75_dc")
sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402

RPM = 900


def run(pct):
    import me711_heartbeat_gap_proof as HB
    HB.STEPS_PER_TICK = 6
    import me711_runtime_stress as R
    edits = [("CFG_U_AE_NSP_PCT", pct, 1), ("CFG_U_AE_NSP_MIN", 20, 1),
             ("CFG_U_AE_ASYNC_IVC", 65, 1)]
    edits += [("CFG_U_DBWS_OPEN", 0, 1, i) for i in range(4)]
    page = R.build_27t_page(dbw=True, edits=tuple(edits))
    s = R.Stress(page, ts=True, baud_div=2)
    s.dbw_plant, s.pedal = True, 0.03
    s.boot()
    res = []
    ms = R.TICKS_PER_S / 1000.0

    def seg(us, fn, rpm):
        with contextlib.redirect_stdout(io.StringIO()):
            R.segment(s, "s", us, fn, rpm, res)

    def opens(t_from, t_to):
        n, last = 0, None
        for t, o in s.edges:
            inj = (o[1] << 8) | o[2]
            if last is not None and t_from <= t < t_to:
                n += bin(inj & ~last & 0xFFFF).count("1")
            last = inj
        return n

    seg(400000, lambda t: 250, 250)
    seg(400000, R.ramp(250, RPM, .3), RPM)
    seg(1500000, lambda t: RPM, RPM)
    t0 = s.t1_ext
    seg(40000, lambda t: RPM, RPM)
    t1 = s.t1_ext
    s.pedal = 1.0
    seg(40000, lambda t: RPM, RPM)
    t2 = s.t1_ext
    seg(200000, lambda t: RPM, RPM)
    t3 = s.t1_ext
    seg(1200000, lambda t: RPM, RPM)
    t4 = s.t1_ext
    seg(300000, lambda t: RPM, RPM)
    t5 = s.t1_ext
    seq = res[-1]["state"]["seq"]
    return dict(before=opens(t0, t1), after=opens(t1, t2), tail=opens(t2, t3),
                settled=opens(t4, t5), seq=seq, ms=ms)


def run_released(pct):
    """pedal 0 throughout; a fall under the idle target opens the throttle"""
    import me711_heartbeat_gap_proof as HB
    HB.STEPS_PER_TICK = 6
    import me711_runtime_stress as R
    edits = [("CFG_U_AE_NSP_PCT", pct, 1), ("CFG_U_AE_NSP_MIN", 20, 1),
             ("CFG_U_AE_ASYNC_IVC", 65, 1)]
    edits += [("CFG_U_DBWS_OPEN", 0, 1, i) for i in range(4)]
    page = R.build_27t_page(dbw=True, edits=tuple(edits))
    s = R.Stress(page, ts=True, baud_div=2)
    s.dbw_plant, s.pedal = True, 0.0
    s.boot()
    res = []

    def seg(us, fn, rpm):
        with contextlib.redirect_stdout(io.StringIO()):
            R.segment(s, "s", us, fn, rpm, res)

    def opens(t_from, t_to):
        n, last = 0, None
        for t, o in s.edges:
            inj = (o[1] << 8) | o[2]
            if last is not None and t_from <= t < t_to:
                n += bin(inj & ~last & 0xFFFF).count("1")
            last = inj
        return n

    seg(400000, lambda t: 250, 250)
    seg(400000, R.ramp(250, RPM, .3), RPM)
    seg(1500000, lambda t: RPM, RPM)
    t0 = s.t1_ext
    seg(150000, R.ramp(RPM, 600, .15), 600)
    seg(250000, lambda t: 600, 600)
    t1 = s.t1_ext
    st = s.mem.r8((R.sym("hc_idl") & 0xFFFF) + 17)      # hcidle_t.state
    return dict(fall=opens(t0, t1), seq=res[-1]["state"]["seq"], idle=st)


def main():
    a = run(100)
    c = run(0)
    keys = ("before", "after", "tail", "settled", "seq")
    print("tipinFuelPct 100: %s" % {k: a[k] for k in keys})
    print("tipinFuelPct   0: %s" % {k: c[k] for k in keys})
    bad = 0
    if not (a["seq"] and c["seq"]):
        print("[FAIL] the engine is not truly sequential in the run - nothing tested")
        return 1
    extra = a["after"] - c["after"]
    ok = 1 <= extra <= 4
    bad += not ok
    print("[%s] T1 %d extra openings within 40 ms of the stamp (1..4)"
          % ("PASS" if ok else "FAIL", extra))
    # 200 ms at 900 rpm touches 2 engine cycles of 133 ms: 2 x 4 x 2
    cap = 2 * 4 * 2
    ok = a["tail"] - c["tail"] <= cap
    bad += not ok
    print("[%s] T2 the 200 ms after: %d openings vs %d without the feature "
          "(at most +%d: two late shots per cylinder per cycle)"
          % ("PASS" if ok else "FAIL", a["tail"], c["tail"], cap))
    ok = a["settled"] <= c["settled"] + 1
    bad += not ok
    print("[%s] T4 load settled: %d openings vs %d without the feature"
          % ("PASS" if ok else "FAIL", a["settled"], c["settled"]))
    ok = c["after"] <= c["before"] + 1
    bad += not ok
    print("[%s] T3 negative control: tipinFuelPct 0 opens %d after vs %d before"
          % ("PASS" if ok else "FAIL", c["after"], c["before"]))
    ra, rc = run_released(100), run_released(0)
    print("released, falling: tipinFuelPct 100 %s, 0 %s" % (ra, rc))
    if not (ra["idle"] & 0xB0 and rc["idle"] & 0xB0):
        print("[FAIL] T5 the idle loop never owned the throttle (state 0x%02X / "
              "0x%02X) - nothing tested" % (ra["idle"], rc["idle"]))
        bad += 1
    ok = ra["fall"] <= rc["fall"] + 1
    bad += not ok
    print("[%s] T5 pedal released, idle catch opening: %d openings vs %d "
          "without the feature (no late shot)"
          % ("PASS" if ok else "FAIL", ra["fall"], rc["fall"]))
    print("TIP-IN PROOF %s - %d failed" % ("PASSES" if not bad else "FAILS", bad))
    return 1 if bad else 0


if __name__ == "__main__":
    raise SystemExit(main())
