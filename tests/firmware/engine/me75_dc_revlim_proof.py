"""THE REV LIMITER ACTS WITHIN MILLISECONDS, HOWEVER BUSY THE MAIN LOOP IS.

018DC bench, 2026-12-05: at 6000 rpm interrupts take ~82 % of the CPU and a
main-loop pass lasts 180-220 ms, at 7000 rpm ~96 % and up to 640 ms. The rev
limit was decided once a PASS (hc_drysched_overdwell_service), so the cut
came that late - a free-revving engine runs far past the limit meanwhile.
The decision now runs in the 1 ms tick body (hc_drysched_revlim_tick).

Runs the linked image through main() in c167sim at the bench ECU's speed
(STEPS_PER_TICK 6, as me75_dc_engine_rate_proof), the logger polling,
revLimit 6500, revlimMode 1 (fuel):

  L1  at 6000 rpm the injectors fire (the limit is not cut below it);
  L2  ramped to 7000 rpm in 20 ms: no injector OPENS later than 60 ms after
      the ramp (one rpm update + two cycles), and the coils keep firing;
  L3  back to 6000 rpm: injections return within 120 ms (a few cycles of
      planning; returning fuel late is harmless, never returning is not).

Control (--control): the 2026-12-04 source (control_06608EB9), whose limiter
ran once a pass, fails L2.
NOT PHYSICALLY VERIFIED: the pins need the logic analyser.
"""
import contextlib
import io
import os
import subprocess
import sys
from pathlib import Path

os.environ.setdefault("HANICORE_BOARD", "vag_me75_dc")
sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402

CONTROL = Path(hcpaths.RAW_EVIDENCE) / "BENCH_20261204_DC_LOOPFIX" / "control_06608EB9"
LIMIT_RPM = 6500
LATE_MS = 60.0
BACK_MS = 120.0


def measure():
    import me711_heartbeat_gap_proof as HB
    HB.STEPS_PER_TICK = 6
    import me711_runtime_stress as R

    page = R.build_27t_page(dbw=True, edits=(("CFG_REV_LIMIT", LIMIT_RPM, 2),
                                             ("CAL_REVLIM_MODE", 1, 1)))
    s = R.Stress(page, ts=True, baud_div=2)
    s.dbw_plant, s.pedal = True, 0.25
    s.boot()
    res = []
    quiet = contextlib.redirect_stdout(io.StringIO())
    ms = R.TICKS_PER_S / 1000.0

    def seg(us, fn, rpm):
        with quiet:
            R.segment(s, "s", us, fn, rpm, res)

    def opens(t_from, t_to):
        out, last = [], None
        for t, o in s.edges:
            inj = (o[1] << 8) | o[2]
            if last is not None and t_from <= t < t_to and (inj & ~last):
                out.append(t)
            last = inj
        return out

    def sparks(t_from, t_to):
        n, last = 0, None
        for t, o in s.edges:
            if last is not None and t_from <= t < t_to:
                n += bin(last & ~o[0] & 0xFF).count("1")
            last = o[0]
        return n

    seg(400000, lambda t: 250, 250)
    seg(300000, R.ramp(250, 6000, .3), 6000)
    a = s.t1_ext
    seg(200000, lambda t: 6000, 6000)
    b = s.t1_ext
    n0 = len(opens(a, b))
    bad = 0
    ok = n0 >= 30
    bad += not ok
    print("[%s] L1 6000 rpm (limit %d): %d injector openings in 200 ms"
          % ("PASS" if ok else "FAIL", LIMIT_RPM, n0))

    t_up = s.t1_ext
    seg(20000, R.ramp(6000, 7000, .02), 7000)
    seg(400000, lambda t: 7000, 7000)
    t_end = s.t1_ext
    o1 = opens(t_up, t_end)
    last = (o1[-1] - t_up) / ms if o1 else 0.0
    sp = sparks(t_up + 60 * ms, t_end)
    ok = last <= LATE_MS and sp >= 40
    bad += not ok
    print("[%s] L2 ramped to 7000 rpm: last injector opening %.1f ms after the ramp "
          "(limit %.0f), %d openings, %d sparks after 60 ms (fuel cut, spark kept)"
          % ("PASS" if ok else "FAIL", last, LATE_MS, len(o1), sp))

    t_dn = s.t1_ext
    seg(20000, R.ramp(7000, 6000, .02), 6000)
    seg(300000, lambda t: 6000, 6000)
    o2 = opens(t_dn, s.t1_ext)
    first = (o2[0] - t_dn) / ms if o2 else None
    ok = first is not None and first <= BACK_MS and len(o2) >= 30
    bad += not ok
    print("[%s] L3 back to 6000 rpm: first injector opening %s ms after the ramp, "
          "%d in 320 ms" % ("PASS" if ok else "FAIL",
                            None if first is None else round(first, 1), len(o2)))
    return bad


def main():
    if "--one" in sys.argv:
        return 1 if measure() else 0
    if "--control" in sys.argv:
        if not CONTROL.is_dir():
            print("SKIP: no frozen control image at %s" % CONTROL)
            return 0
        env = dict(os.environ, HANICORE_ME711_BINS=str(CONTROL))
        p = subprocess.run([sys.executable, __file__, "--one"], env=env,
                           capture_output=True, text=True)
        print(p.stdout + p.stderr[-400:])
        ok = p.returncode == 1 and "[FAIL] L2" in p.stdout
        print("CONTROL: the old image fails L2: %s" % ok)
        return 0 if ok else 1
    bad = measure()
    print("REV LIMIT PROOF %s - %d failed" % ("PASSES" if not bad else "FAILS", bad))
    return 1 if bad else 0


if __name__ == "__main__":
    raise SystemExit(main())
