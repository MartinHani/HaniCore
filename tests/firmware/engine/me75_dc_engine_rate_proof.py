#!/usr/bin/env python3
r"""
me75_dc_engine_rate_proof.py - on the 018DC the fuel and the spark follow the
engine up to 6000 rpm, and no cylinder misses a cycle.

    py tests\firmware\engine\me75_dc_engine_rate_proof.py            the image
    py tests\firmware\engine\me75_dc_engine_rate_proof.py --control  06608EB9
                                         (the 2026-12-04 release) must FAIL

THE CAR, 2026-12-04: above 4000 rpm it "skipped and cut, again and again". The
interrupt levels left the main loop almost no CPU and the pulse and the advance
were calculated once a main-loop pass: 176 ms apart at 4500 rpm with the logger
polling, more than 600 ms at 6000. Runs the linked image through main() with
DBW, cam and the K-line logger at 124800, at the CPU speed MEASURED on the
bench ECU (STEPS_PER_TICK 6, about 4500 instructions per ms).

  F  eng_calculate runs at least every LIMIT ms on average, and never later
     than twice that;
  E  every coil and every injector delivers one event per firing, counted at
     the PINS (one short per channel = the window's edges).

NOT PHYSICALLY VERIFIED: the count at the real pins needs the logic analyser.
"""
import contextlib
import io
import os
import re
import subprocess
import sys
from pathlib import Path

os.environ.setdefault("HANICORE_BOARD", "vag_me75_dc")
sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402

CONTROL = Path(hcpaths.RAW_EVIDENCE) / "BENCH_20261204_DC_LOOPFIX" / "control_06608EB9"
# ms between two calculations, average. Stock: one per ignition interval
# (6.7 / 5 ms, FR %BGRSM synchro raster); measured 24-36 and 45-74 here,
# the 2026-12-04 release none in 500 ms
LIMIT = {4500: 45.0, 6000: 90.0}
MS = 500


def measure():
    import me711_heartbeat_gap_proof as HB
    HB.STEPS_PER_TICK = 6
    import me711_image as PI
    import me711_runtime_stress as R
    mp = PI.MAP.read_text(errors="replace")
    calc = int(re.search(r"([0-9A-F]{6})H\s+eng_calculate\s+LABEL", mp).group(1), 16)

    class Prof(dict):
        def __init__(self, cpu): self.c, self.t = cpu, []
        def get(self, k, d=0):
            if k[1] == calc: self.t.append(self.c.steps)
            return 0
        def __setitem__(self, k, v): pass

    s = R.Stress(R.build_27t_page(dbw=True), ts=True, baud_div=2)
    s.dbw_plant, s.pedal = True, 0.25
    s.boot()
    res, bad, prev = [], 0, 250
    quiet = contextlib.redirect_stdout(io.StringIO())

    def seg(us, fn, rpm):
        with quiet: R.segment(s, "s", us, fn, rpm, res)

    seg(400000, lambda t: 250, 250)
    for rpm, lim in LIMIT.items():
        seg(250000, R.ramp(prev, rpm, .25), rpm)
        seg(150000, lambda t: rpm, rpm)
        p = s.prof = Prof(s.cpu)
        t0 = s.t1_ext
        seg(MS * 1000, lambda t: rpm, rpm)
        s.prof = None
        prev = rpm
        # no run at all in the window counts as the whole window
        tt = [x / (HB.STEPS_PER_TICK * 750.0) for x in p.t]
        iv = [b - a for a, b in zip(tt, tt[1:])] or [float(MS)]
        avg, top = MS / float(max(1, len(p.t))), max(iv)
        ok = avg <= lim and top <= 2 * lim
        bad += not ok
        print("[%s] F %d rpm: fuel and spark every %.1f ms (limit %.0f), longest %.1f"
              % ("PASS" if ok else "FAIL", rpm, avg, lim, top))
        cyc = MS / 1000.0 * rpm / 120.0
        n, last = [0] * 4, None
        for t, o in s.edges:
            if t >= t0:
                if last is not None:
                    for b in range(4): n[b] += (last >> b) & ~(o[0] >> b) & 1
                last = o[0]
        e = res[-1]["edges"]
        ok = all(abs(x - 2 * cyc) <= 2 for x in n) and abs(e["inj_pulses"] - 4 * cyc) <= 2
        bad += not ok
        print("[%s] E %d rpm: sparks per coil %s of %.0f, injections %d of %.0f"
              % ("PASS" if ok else "FAIL", rpm, n, 2 * cyc, e["inj_pulses"], 4 * cyc))
    return bad


def main():
    if "--one" in sys.argv:
        return 1 if measure() else 0
    if "--control" in sys.argv:
        if not CONTROL.is_dir():
            print("SKIP: no frozen control image at %s" % CONTROL)
            return 0
        env = dict(os.environ, HANICORE_ME711_BINS=str(CONTROL))
        p = subprocess.run([sys.executable, __file__, "--one"], env=env, capture_output=True, text=True)
        print(p.stdout + p.stderr[-400:])
        ok = p.returncode == 1 and "F 4500" in p.stdout and "[FAIL] F" in p.stdout
        print("CONTROL: the old image fails: %s" % ok)
        return 0 if ok else 1
    bad = measure()
    print("ENGINE RATE PROOF %s - %d failed" % ("PASSES" if not bad else "FAILS", bad))
    return 1 if bad else 0


if __name__ == "__main__":
    raise SystemExit(main())
