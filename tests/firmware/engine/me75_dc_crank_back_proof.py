"""A FIRST FIRE THAT FLARES AND FALLS BACK IS CRANKED, NOT RUN AT IDLE TIMING.

018DC car, 4 and 6 Dec 2026 (cold starts, crankRpmMax 300): the first fire
flared to 451-486 rpm, above crankRpmMax + 100, so the engine left cranking;
it fell back to 170-380 rpm and the starter turned it for ~3 s in RUN mode
(21.5 deg, half the cranking fuel) - one start died. hcxfn711.c
hc_x_crank_back(): for crankBackWin after the exit, rpm below crankRpmMax
returns to cranking. After the window only a near-stall (160 rpm, Bosch NNSTA)
does, so an idle dip never gets cranking fuel (the 28.11 hunting).

c167sim, the linked image through main() (STEPS_PER_TICK 6), the 1.8T base page
with crankRpmMax 300, reading eng_cranking:

  C1  crankBackWin 2.0 s: crank 200 rpm, flare 480 rpm (running), dip 230 rpm
      -> CRANKING again within 400 ms of the dip (rpm is measured once per
      revolution: one turn at 230 rpm is 260 ms, then the 10 ms engine step);
  C2  the same page: 3 s at 1000 rpm, then a dip to 250 rpm -> stays RUNNING
      (the window has closed; 250 > 160);
  C3  NEGATIVE CONTROL inside the gate: crankBackWin 0 -> the C1 dip stays
      RUNNING (the old behaviour).

NOT PHYSICALLY VERIFIED: the next cold start of the car is the test.
"""
import contextlib
import io
import os
import sys
from pathlib import Path

os.environ.setdefault("HANICORE_BOARD", "vag_me75_dc")
sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402


def run(win):
    import me711_heartbeat_gap_proof as HB
    HB.STEPS_PER_TICK = 6
    import me711_runtime_stress as R
    page = R.build_27t_page(dbw=False, edits=(("CFG_CRANK_RPM_MAX", 300, 2),
                                              ("CFG_U_CRANK_BACK_WIN", win, 1)))
    s = R.Stress(page, ts=False, baud_div=2)
    s.boot()
    res = []

    def seg(us, rpm):
        with contextlib.redirect_stdout(io.StringIO()):
            R.segment(s, "s", us, lambda t: rpm, rpm, res)
        return s.r8("eng_cranking")

    out = {}
    out["crank"] = seg(600000, 200)
    out["flare"] = seg(300000, 480)
    out["dip"] = seg(100000, 230)
    out["dip_late"] = seg(300000, 230)
    seg(300000, 480)
    seg(3000000, 1000)
    out["run"] = s.r8("eng_cranking")
    out["idle_dip"] = seg(300000, 250)
    return out


def main():
    a = run(20)
    c = run(0)
    print("crankBackWin 2.0 s: %s" % a)
    print("crankBackWin 0    : %s" % c)
    bad = 0
    ok = a["crank"] == 1 and a["flare"] == 0 and a["dip_late"] == 1
    bad += not ok
    print("[%s] C1 flare -> running, dip to 230 rpm -> cranking again within 400 ms"
          % ("PASS" if ok else "FAIL"))
    ok = a["run"] == 0 and a["idle_dip"] == 0
    bad += not ok
    print("[%s] C2 after the window an idle dip to 250 rpm stays running"
          % ("PASS" if ok else "FAIL"))
    ok = c["flare"] == 0 and c["dip"] == 0 and c["dip_late"] == 0
    bad += not ok
    print("[%s] C3 negative control: crankBackWin 0 keeps the dip in run mode"
          % ("PASS" if ok else "FAIL"))
    print("CRANK BACK PROOF %s - %d failed" % ("PASSES" if not bad else "FAILS", bad))
    return 1 if bad else 0


if __name__ == "__main__":
    raise SystemExit(main())
