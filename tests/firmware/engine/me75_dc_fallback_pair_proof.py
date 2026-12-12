"""THE SEQUENTIAL FALLBACK PUBLISHES ONE EVENT PER PAIR.

018DC bench, 2026-12-06: without a cam a sequential tune runs its fallback
(wasted COP + two half injections). The planner published every cylinder's
event AND its twin 360 degrees later - the same electrical event as the
partner cylinder's own, joined only afterwards in the queue - so the fallback
cost twice the planner and executor work of the cam case and the 24 MHz CPU
starved from ~6000 rpm. walk_kind() (hcsched_dry.c) now sends a twin and its
coinciding partner as ONE publication with both outputs while the cycle is not
known; with the cycle known nothing changes (the twin is dropped as before).

c167sim, the linked image through main() (STEPS_PER_TICK 6), the 1.8T base page
with Sequential COP ignition and sequential injection, revLimitNoCam 0, 6000 rpm,
a 200 ms window:

  P1  with the cam: full cycle sync, one injector opening and one spark per
      cylinder per cycle on the pins, one publication per event;
  P2  without a cam: the fallback still drives the pins as before - two
      openings and two sparks per cylinder per cycle (wasted COP, two halves);
  P3  without a cam the planner publishes no more OPEN and DWELL events than
      with the cam (pairs), i.e. half the pin openings;
  P4  with --control <bins folder> (an image from before the pairing, e.g. the
      960C646E snapshot): P3 FAILS there - the gate can see the defect.

NOT PHYSICALLY VERIFIED on a car; the bench rig (no cam) runs the P2/P3 case.
"""
import contextlib
import io
import json
import os
import subprocess
import sys
from pathlib import Path

os.environ.setdefault("HANICORE_BOARD", "vag_me75_dc")
sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402

RPM = 6000
WIN_US = 200000


def run(cam):
    import me711_heartbeat_gap_proof as HB
    HB.STEPS_PER_TICK = 6
    import me711_runtime_stress as R
    page = R.build_27t_page(dbw=False, edits=(("CFG_REV_LIMIT", 9000, 2),
                                              ("CFG_U_REVLIM_NOCAM", 0, 1),
                                              ("CFG_U_IGN_STRATEGY", 2, 1),    # HC_IGN_SEQUENTIAL_COP
                                              ("CFG_U_INJ_STRATEGY", 2, 1)))   # HC_INJ_SEQUENTIAL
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

    seg(400000, lambda t: 250, 250)
    seg(400000, R.ramp(250, RPM, .3), RPM)
    seg(200000, lambda t: RPM, RPM)
    a = s.t1_ext
    seg(WIN_US, lambda t: RPM, RPM)
    d = res[-1]["fw_delta"]
    opens = 0
    per_bit = [0] * 8
    last = None
    for t, o in s.edges:
        inj = (o[1] << 8) | o[2]
        ign = o[0] & 0xFF
        if last is not None and t >= a:
            opens += bin(inj & ~last[0] & 0xFFFF).count("1")
            for b in range(8):
                if (last[1] >> b) & 1 and not (ign >> b) & 1:
                    per_bit[b] += 1
        last = (inj, ign)
    # the four coil pins: the four busiest bits of the port byte (another
    # output on the same byte toggles too)
    sparks = sum(sorted(per_bit)[-4:])
    return {"opens": opens, "sparks": sparks, "pub_op": d["DL_planned_op"],
            "pub_dw": d["DL_planned_dw"], "sync": s.r8("trg_state")}


def main():
    if "--one" in sys.argv:
        print(json.dumps(run(sys.argv[-1] == "cam")))
        return 0
    ctl = None
    if "--control" in sys.argv:
        ctl = sys.argv[sys.argv.index("--control") + 1]
    cam = run(True)
    nc = run(False)
    # one engine cycle at 6000 rpm = 20 ms: the window holds 10 cycles
    cyc = WIN_US / (120e6 / RPM)
    print("cam:    %s" % cam)
    print("no cam: %s" % nc)
    bad = 0
    n4 = 4 * cyc
    ok = cam["sync"] == 4 and abs(cam["opens"] - n4) <= 4 and abs(cam["sparks"] - n4) <= 4
    bad += not ok
    print("[%s] P1 with the cam: one opening and one spark per cylinder per cycle (%d / %d of %d)"
          % ("PASS" if ok else "FAIL", cam["opens"], cam["sparks"], n4))
    ok = nc["sync"] < 4 and abs(nc["opens"] - 2 * n4) <= 6 and abs(nc["sparks"] - 2 * n4) <= 6
    bad += not ok
    print("[%s] P2 without the cam the pins still run the fallback: %d openings, %d sparks (%d expected)"
          % ("PASS" if ok else "FAIL", nc["opens"], nc["sparks"], 2 * n4))
    ok = nc["pub_op"] <= cam["pub_op"] + 3 and nc["pub_dw"] <= cam["pub_dw"] + 3 and nc["opens"] >= 1.8 * nc["pub_op"]
    bad += not ok
    print("[%s] P3 without the cam one publication per pair: OPEN %d (cam %d), DWELL %d (cam %d)"
          % ("PASS" if ok else "FAIL", nc["pub_op"], cam["pub_op"], nc["pub_dw"], cam["pub_dw"]))
    if ctl:
        env = dict(os.environ, HANICORE_ME711_BINS=ctl)
        out = subprocess.run([sys.executable, "-I", __file__, "--one", "nocam"], env=env,
                             capture_output=True, text=True, timeout=3600)
        c = json.loads(out.stdout.strip().splitlines()[-1])
        ok = c["pub_op"] > cam["pub_op"] + 10 or c["pub_dw"] > cam["pub_dw"] + 10
        bad += not ok
        print("[%s] P4 negative control %s: unpaired, OPEN %d DWELL %d"
              % ("PASS" if ok else "FAIL", ctl, c["pub_op"], c["pub_dw"]))
    else:
        print("[INFO] P4 negative control not run (--control <bins folder of an older image>)")
    print("FALLBACK PAIR PROOF %s - %d failed" % ("PASSES" if not bad else "FAILS", bad))
    return 1 if bad else 0


if __name__ == "__main__":
    raise SystemExit(main())
