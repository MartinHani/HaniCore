"""A SEQUENTIAL ENGINE WITHOUT ITS CAM IS HELD BELOW revLimitNoCam.

018DC bench, 2026-12-06: without a cam a sequential tune runs its fallback
(wasted spark + two half injections, twice the events) and the 24 MHz CPU
starves from ~6000 rpm (watchdog resets). hc_drysched_revlim_tick() takes the
lower of revLimit and revLimitNoCam while the cycle is not known.

c167sim, the linked image through main() (STEPS_PER_TICK 6), the 1.8T base page
(sequential), revLimit 9000, revLimitNoCam 5000, revlimMode fuel, 6000 rpm,
counting INJECTOR OPENINGS ON THE PINS:

  N1  with the cam: full cycle sync, injections run (the no-cam limit is not
      in force);
  N2  without a cam: the injections are cut (6000 > 5000);
  N3  NEGATIVE CONTROL inside the gate: revLimitNoCam 0, without a cam -
      injections run.

NOT PHYSICALLY VERIFIED on a car (the bench rig has no cam: N2 is its case).
"""
import contextlib
import io
import os
import sys
from pathlib import Path

os.environ.setdefault("HANICORE_BOARD", "vag_me75_dc")
sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402


def run(nocam_limit, cam):
    import me711_heartbeat_gap_proof as HB
    HB.STEPS_PER_TICK = 6
    import me711_runtime_stress as R
    page = R.build_27t_page(dbw=False, edits=(("CFG_REV_LIMIT", 9000, 2),
                                              ("CAL_REVLIM_MODE", 1, 1),
                                              ("CFG_U_REVLIM_NOCAM", nocam_limit, 1)))
    s = R.Stress(page, ts=False, baud_div=2)
    if not cam:
        cap = s.cpu.capture
        s.cpu.capture = lambda ch, _c=cap: None if ch == 8 else _c(ch)
        ce = R.Stress.crank_edge

        def crank_edge(self, rpm_fn, t_base, _ce=ce):
            v = self.mem.sfr.get(R.P2, 0) & 0x0100
            _ce(self, rpm_fn, t_base)
            self.mem.sfr[R.P2] = (self.mem.sfr.get(R.P2, 0) & ~0x0100) | v
        s.crank_edge = crank_edge.__get__(s, R.Stress)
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
    seg(400000, R.ramp(250, 6000, .3), 6000)
    seg(200000, lambda t: 6000, 6000)
    a = s.t1_ext
    seg(200000, lambda t: 6000, 6000)
    return opens(a, s.t1_ext), s.r8("trg_state")


def main():
    n1, st1 = run(50, True)
    n2, st2 = run(50, False)
    n3, st3 = run(0, False)
    print("cam, limit 5000: %d openings, sync state %d" % (n1, st1))
    print("no cam, limit 5000: %d openings, sync state %d" % (n2, st2))
    print("no cam, limit off: %d openings, sync state %d" % (n3, st3))
    bad = 0
    ok = st1 == 4 and n1 >= 20
    bad += not ok
    print("[%s] N1 with the cam the no-cam limit is not in force" % ("PASS" if ok else "FAIL"))
    ok = st2 < 4 and n2 <= 2
    bad += not ok
    print("[%s] N2 without the cam the injections are cut at 6000 > 5000" % ("PASS" if ok else "FAIL"))
    ok = st3 < 4 and n3 >= 20
    bad += not ok
    print("[%s] N3 negative control: revLimitNoCam 0 keeps them" % ("PASS" if ok else "FAIL"))
    print("REVLIM NOCAM PROOF %s - %d failed" % ("PASSES" if not bad else "FAILS", bad))
    return 1 if bad else 0


if __name__ == "__main__":
    raise SystemExit(main())
