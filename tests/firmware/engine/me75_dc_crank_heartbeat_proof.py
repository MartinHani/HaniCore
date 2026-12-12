"""THE EXECUTOR'S WAKE IS NEVER POSTPONED WHILE CRANKING.

018DC car, 2026-12-07 (image 2A336215): two cranks did not start. The
executor heartbeat (one count per CC25 entry) stood still for > 20 ms, the
supervisor latched EXEC_DEAD and inhibited the executor for the whole crank:
no fuel, no spark. Cause: arm_next() (hcdeadline711.c) rewrote
CC25 = T7 + min(time to head, 12.8 ms) on EVERY queue insert; at cranking
speed the head is far ahead and the planner inserts every few teeth, so each
insert moved the pending 12.8 ms checkpoint later and CC25 never fired.
Fix (BB1241D4): an insert may only bring the wake EARLIER.
evidence: the maintainer's records

c167sim, the linked image through main() (STEPS_PER_TICK 6), the 1.8T base
page with Sequential COP ignition and sequential injection, cam present,
1.5 s of cranking:

  C1  steady 160 rpm (the car's failure exactly on 2A336215),
  C2  196 rpm +/- 30 % at 6.5 Hz (compression swings):
      the heartbeat age stays <= 15 ms (the checkpoint is 12.8 ms; the trip
      is > 20 ms), rt_fault stays 0, and the pins carry injector openings
      and sparks;
  C3  with --control <bins folder of an image before the fix> (e.g. the
      2A336215 source, BENCH_20261206_DC_7200\\exp_e21): C1 or C2 FAILS
      there - the gate can see the defect.

NOT PHYSICALLY VERIFIED by this gate; the bench (24 starts, heartbeat max
15 ms) and the car (2026-12-08 start) are the physical side.
"""
import contextlib
import io
import json
import math
import os
import subprocess
import sys
from pathlib import Path

os.environ.setdefault("HANICORE_BOARD", "vag_me75_dc")
sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402

HC_RT = 0xE5A0          # hcrtmon711.h TGT_RTMON_ADDR on the C4/DC (XRAM)
BEAT_MAX_MS = 15
CASES = (("steady 160 rpm", lambda t: 160.0, 160),
         ("196 rpm +/- 30 %", lambda t: 196.0 * (1.0 + 0.30 * math.sin(2 * math.pi * 6.5 * t)), 196))


def run():
    import me711_heartbeat_gap_proof as HB
    HB.STEPS_PER_TICK = 6
    import me711_runtime_stress as R
    page = R.build_27t_page(dbw=False, edits=(("CFG_U_IGN_STRATEGY", 2, 1),    # HC_IGN_SEQUENTIAL_COP
                                              ("CFG_U_INJ_STRATEGY", 2, 1)))   # HC_INJ_SEQUENTIAL
    out = []
    for name, fn, rpm in CASES:
        s = R.Stress(page, ts=False, baud_div=2)
        s.boot()
        res = []
        with contextlib.redirect_stdout(io.StringIO()):
            R.segment(s, "crank", 1500000, fn, rpm, res)
        opens = sparks = 0
        for i in range(1, len(s.edges)):
            a, b = s.edges[i - 1][1], s.edges[i][1]
            opens += bin(((b[1] << 8) | b[2]) & ~((a[1] << 8) | a[2]) & 0xFFFF).count("1")
            sparks += bin(a[0] & ~b[0] & 0x0F).count("1")       # P2.0..P2.3 = the four coils
        out.append({"case": name, "beat": s.mem.r16(HC_RT + 14), "fault": s.mem.r16(HC_RT + 16),
                    "opens": opens, "sparks": sparks})
    return out


def ok(c):
    return c["beat"] <= BEAT_MAX_MS and c["fault"] == 0 and c["opens"] >= 4 and c["sparks"] >= 4


def main():
    if "--one" in sys.argv:
        print(json.dumps(run()))
        return 0
    bad = 0
    for i, c in enumerate(run(), 1):
        good = ok(c)
        bad += not good
        print("[%s] C%d %s: heartbeat age max %d ms (<= %d), rt_fault %d, %d openings, %d sparks"
              % ("PASS" if good else "FAIL", i, c["case"], c["beat"], BEAT_MAX_MS, c["fault"],
                 c["opens"], c["sparks"]))
    if "--control" in sys.argv:
        ctl = sys.argv[sys.argv.index("--control") + 1]
        env = dict(os.environ, HANICORE_ME711_BINS=ctl)
        r = subprocess.run([sys.executable, "-I", __file__, "--one"], env=env,
                           capture_output=True, text=True, timeout=7200)
        cs = json.loads(r.stdout.strip().splitlines()[-1])
        good = not all(ok(c) for c in cs)
        bad += not good
        print("[%s] C3 negative control %s: %s" % ("PASS" if good else "FAIL", ctl,
              "; ".join("%s beat %d fault %d" % (c["case"], c["beat"], c["fault"]) for c in cs)))
    else:
        print("[INFO] C3 negative control not run (--control <bins folder of an image before the fix>)")
    print("CRANK HEARTBEAT PROOF %s - %d failed" % ("PASSES" if not bad else "FAILS", bad))
    return 1 if bad else 0


if __name__ == "__main__":
    raise SystemExit(main())
