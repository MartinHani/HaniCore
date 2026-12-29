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
  I  idle control and the protection cuts (hc_idle_service, hc_limp_service)
     run on the same raster: at idle every IDLE_MS on average (longest
     3 x that), at 4500 / 6000 within the F limit (2026-12-14, stability
     issue 03: the 12 Dec car logs show ~50 ms passes AT IDLE, and the idle
     loop ran once a pass). --control: DBA22855 (13 Dec) must fail I.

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
CONTROL_I = Path(hcpaths.RAW_EVIDENCE) / "WORK_20261214_DC_STAB" / "control_DBA22855"
IDLE_RPM, IDLE_MS = 900, 15.0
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
    def sym(n): return int(re.search(r"([0-9A-F]{6})H\s+%s\s+LABEL" % n, mp).group(1), 16)
    calc, idle, limp = sym("eng_calculate"), sym("hc_idle_service"), sym("hc_limp_service")

    class Prof(dict):
        def __init__(self, cpu): self.c, self.t, self.s, self.w0 = cpu, [], {idle: [], limp: []}, cpu.steps
        def get(self, k, d=0):
            if k[1] == calc: self.t.append(self.c.steps)
            elif k[1] in self.s: self.s[k[1]].append(self.c.steps)
            return 0
        def __setitem__(self, k, v): pass

    s = R.Stress(R.build_27t_page(dbw=True), ts=True, baud_div=2)
    s.dbw_plant, s.pedal = True, 0.25
    s.boot()
    res, bad, prev = [], 0, 250
    quiet = contextlib.redirect_stdout(io.StringIO())

    def seg(us, fn, rpm):
        with quiet: R.segment(s, "s", us, fn, rpm, res)

    def rate(steps, p):
        """mean interval from the run times themselves (2026-12-14: MS / count
        read 12 runs as 41.7 ms and 11 as 45.5 - one run either side of the
        4500 rpm limit); the longest gap includes the window's two ends, so
        runs that stop count; fewer than two runs = the whole window"""
        tt = [x / (HB.STEPS_PER_TICK * 750.0) for x in steps]
        if len(tt) < 2:
            return float(MS), float(MS)
        w0, w1 = (p.w0 / (HB.STEPS_PER_TICK * 750.0), p.w1 / (HB.STEPS_PER_TICK * 750.0))
        iv = [b - a for a, b in zip(tt, tt[1:])] + [tt[0] - w0, w1 - tt[-1]]
        return (tt[-1] - tt[0]) / (len(tt) - 1), max(iv)

    def svc_rate(p, rpm, lim, top_lim):
        bad = 0
        for a, name in ((idle, "idle"), (limp, "limp")):
            avg, top = rate(p.s[a], p)
            ok = avg <= lim and top <= top_lim
            bad += not ok
            print("[%s] I %d rpm: %s service every %.1f ms (limit %.0f), longest %.1f (limit %.0f)"
                  % ("PASS" if ok else "FAIL", rpm, name, avg, lim, top, top_lim))
        return bad

    seg(400000, lambda t: 250, 250)
    seg(250000, R.ramp(250, IDLE_RPM, .25), IDLE_RPM)
    seg(150000, lambda t: IDLE_RPM, IDLE_RPM)
    p = s.prof = Prof(s.cpu)
    seg(MS * 1000, lambda t: IDLE_RPM, IDLE_RPM)
    s.prof = None
    p.w1 = s.cpu.steps
    bad += svc_rate(p, IDLE_RPM, IDLE_MS, 3 * IDLE_MS)
    prev = IDLE_RPM
    for rpm, lim in LIMIT.items():
        seg(250000, R.ramp(prev, rpm, .25), rpm)
        seg(150000, lambda t: rpm, rpm)
        p = s.prof = Prof(s.cpu)
        t0 = s.t1_ext
        seg(MS * 1000, lambda t: rpm, rpm)
        s.prof = None
        p.w1 = s.cpu.steps
        prev = rpm
        avg, top = rate(p.t, p)
        ok = avg <= lim and top <= 2 * lim
        bad += not ok
        print("[%s] F %d rpm: fuel and spark every %.1f ms (limit %.0f), longest %.1f"
              % ("PASS" if ok else "FAIL", rpm, avg, lim, top))
        bad += svc_rate(p, rpm, lim, 2 * lim)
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
        bad = 0
        for d, mark in ((CONTROL, "[FAIL] F"), (CONTROL_I, "[FAIL] I %d rpm" % IDLE_RPM)):
            if not d.is_dir():
                print("SKIP: no frozen control image at %s" % d)
                continue
            env = dict(os.environ, HANICORE_ME711_BINS=str(d))
            p = subprocess.run([sys.executable, __file__, "--one"], env=env, capture_output=True, text=True)
            print(p.stdout + p.stderr[-400:])
            ok = p.returncode == 1 and mark in p.stdout
            print("CONTROL %s: the old image fails (%s): %s" % (d.name, mark, ok))
            bad += not ok
        return 1 if bad else 0
    bad = measure()
    print("ENGINE RATE PROOF %s - %d failed" % ("PASSES" if not bad else "FAILS", bad))
    return 1 if bad else 0


if __name__ == "__main__":
    raise SystemExit(main())
