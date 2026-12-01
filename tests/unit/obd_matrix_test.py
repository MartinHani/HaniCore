#!/usr/bin/env python3
"""obd_matrix_test.py - the car-visit matrix (tools/vehicle/obd_cut_ab.py --matrix)
against simulated lines (2026-11-24).

The matrix tool runs unattended in the car, so every decision it takes is proven
here against lines that CUT on purpose:

  M1 a line that never cuts            -> every variant HELD, "everything held"
  M2 a cluster that wants valid KWP    -> raw frames cut, KWP frames hold -> idea 1
  M3 a cluster that dislikes a fast rate -> raw 10400 holds, 57600/124800 cut -> idea 2
  M4 a keepalive-sensitive line        -> raw cut, keepalive 0.2 s holds   -> idea 3
  M5 a dead line                       -> NO ENTRY everywhere, no exception, a verdict
  E1 explain() on synthetic tables     -> each sentence only when its data is there
  M6 a variant that raises             -> the run continues

The simulated lines are FakeEcu (me711_vehicle_test_test.py) with a cut rule; time is
sped up (sleeps scaled) so the whole file runs in about a minute.
"""
from __future__ import annotations

import sys
import tempfile
import time
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402

import me711_vehicle_test_test as T   # noqa: E402  (FakeEcu)
import obd_cut_ab as AB               # noqa: E402

FAILS = []


def check(name, ok, detail=""):
    print("  [%s] %s %s" % ("PASS" if ok else "FAIL", name, "" if ok else detail))
    if not ok:
        FAILS.append(name)


SCALE = 25.0          # simulated seconds per real second


def vnow():
    """the simulated clock (seconds): the tool's deadlines, sleeps and the line's
    rules all run on it, so a 60 s hold costs 2.4 s here"""
    return time.perf_counter() * SCALE


class FastTime:
    """obd_cut_ab's `time` on the simulated clock."""

    def __getattr__(self, n):
        return getattr(time, n)

    def perf_counter(self):
        return vnow()

    def sleep(self, s):
        time.sleep(s / SCALE)


class MxEcu(T.FakeEcu):
    """A line with a cut rule. rule: None | 'framing' (raw frames are cut after
    `after_s`, valid KWP frames never) | 'rate' (raw frames above 10400 are cut)
    | 'quiet' (raw frames are cut unless the host spoke within `quiet_s`) |
    'dead' (nothing answers). A 5-baud entry reopens the line."""

    def __init__(self, rule=None, after_s=1.0, quiet_s=0.5):
        super().__init__("ok", refuse_rates=(115200,))
        self.rule, self.after_s, self.quiet_s = rule, after_s, quiet_s
        self.closed = False
        self.t_raw = None
        self.t_last = None
        self.cuts = 0
        if rule == "dead":
            self.mode = "dead"

    def five_baud(self, addr):
        self.closed = False
        self.t_raw = None
        self.t_last = None
        super().five_baud(addr)

    def _raw(self):
        return not (self.kwp_stage and self.baud == 10400)

    def write(self, data: bytes):
        now = vnow()
        if self.rule in ("framing", "rate", "quiet") and not self.closed and self._raw() \
                and (self.entered or self.baud != 10400):
            applies = self.rule in ("framing", "quiet") or self.baud > 10400
            if applies:
                if self.t_raw is None:
                    self.t_raw = now
                if self.rule == "quiet":
                    if self.t_last is not None and now - self.t_last > self.quiet_s:
                        self.closed = True
                        self.cuts += 1
                elif now - self.t_raw > self.after_s:
                    self.closed = True
                    self.cuts += 1
                self.t_last = now
        if self.closed:
            self.rx += data                  # the host hears only its own echo
            return
        super().write(data)

    # in a KWP session the real ECU also answers TesterPresent and a measuring block
    def kwp(self, data):
        if data != b"\x70":
            svc = data[3:3 + (data[0] & 0x3F)]
            if svc[:1] in (b"\x3E", b"\x21"):
                d = b"\x7E" if svc[:1] == b"\x3E" else b"\x61\x01" + bytes(range(12))
                f = bytes([0x80 | len(d), 0xF1, 0x01]) + d
                self.rx += f + bytes([sum(f) & 0xFF])
                self.t_last = vnow()
                return
        super().kwp(data)


def run(ecu, hold_s=4.0, table=None):
    """One matrix run on a simulated line -> (results, verdict lines)."""
    out = tempfile.mkdtemp(prefix="obdmx_")
    AB.time = FastTime()
    AB.SerialPort = lambda name, baud: ecu
    try:
        ab = AB.AB("FAKE", 57600, out)
        v = []
        res = AB.run_matrix(ab, hold_s, v, table=table or AB.MATRIX, tries=2, pause_s=0.2)
        v.append("")
        v.extend(AB.explain(res, hold_s))
        return res, v
    finally:
        AB.time = time


def held(res, label, hold_s=4.0):
    h = res.get(label) or []
    return bool(h) and all(x is not None and x >= hold_s for x in h)


def cut(res, label, hold_s=4.0):
    h = res.get(label) or []
    return bool(h) and all(x is not None and x < hold_s for x in h)


def main() -> int:
    L_KWP = "5-baud, KWP frames at 10400 (VCDS style)"
    L_R10 = "5-baud, raw at 10400"
    L_R57 = "5-baud, raw 57600"
    L_R124 = "5-baud, raw 124800"
    L_K02 = "5-baud, 57600, keepalive 0.2 s"

    print("M1 a line that never cuts")
    res, v = run(MxEcu())
    check("every variant entered and HELD", all(held(res, k) for k in res), str(res))
    check("all 11 variants ran", len(res) == len(AB.MATRIX), str(len(res)))
    check("verdict: everything held", any("Everything held" in s for s in v), "\n".join(v))

    print("M2 a cluster that only carries valid KWP frames")
    res, v = run(MxEcu("framing"))
    check("KWP frames at 10400 HELD", held(res, L_KWP), str(res.get(L_KWP)))
    check("raw 10400 / 57600 / 124800 CUT",
          cut(res, L_R10) and cut(res, L_R57) and cut(res, L_R124), str(res))
    check("verdict names idea 1 (valid KWP framing)",
          any("valid KWP framing" in s for s in v), "\n".join(v))
    check("re-entry after a cut works (every 5-baud variant entered, both tries)",
          all(h is not None for k in res if k.startswith("5-baud") for h in res[k]), str(res))

    print("M3 a cluster that dislikes a fast rate")
    res, v = run(MxEcu("rate"))
    check("raw 10400 HELD", held(res, L_R10), str(res.get(L_R10)))
    check("raw 57600 and 124800 CUT", cut(res, L_R57) and cut(res, L_R124), str(res))
    check("verdict names idea 2 (rate switch)", any("rate switch" in s for s in v),
          "\n".join(v))

    print("M4 a line that is cut when the host is quiet")
    res, v = run(MxEcu("quiet", quiet_s=0.5))
    check("tool ran every variant without an exception", len(res) == len(AB.MATRIX), str(len(res)))
    check("keepalive every 0.2 s HELD, every 0.8 s CUT",
          held(res, L_K02) and cut(res, "5-baud, 57600, keepalive 0.8 s"), str(res))
    check("a 0.6 s and a 1.2 s gap CUT, continuous reads HELD",
          cut(res, "5-baud, 57600, 0.6 s gaps") and cut(res, "5-baud, 57600, 1.2 s gaps")
          and held(res, L_R57), str(res))
    check("verdict names the keepalive and the quiet line",
          any("too slow" in s for s in v) and any("must not go quiet" in s for s in v),
          "\n".join(v))

    print("M5 a dead line")
    res, v = run(MxEcu("dead"))
    check("NO ENTRY everywhere, no exception",
          all(h is None for k in res for h in res[k]), str(res))
    check("a dead line STOPS after 3 variants with a plain message",
          len(res) == 3 and any("STOPPED" in s and "ignition ON" in s for s in v), "\n".join(v))
    check("a verdict is still written", any("STOPPED" in s for s in v),
          "\n".join(v))

    print("M6 a variant that raises must not end the run")
    class Boom(MxEcu):
        n = 0

        def five_baud(self, addr):
            Boom.n += 1
            if Boom.n == 3:
                raise RuntimeError("simulated adapter error")
            super().five_baud(addr)
    res, v = run(Boom())
    check("the run continued to the end", len(res) == len(AB.MATRIX), str(len(res)))

    print("E1 explain() only says what the data supports")
    H = 60.0
    base = {k[0]: [H, H] for k in AB.MATRIX}
    e = AB.explain(base, H)
    check("all held -> 'Everything held' only", len(e) == 1 and "Everything held" in e[0], str(e))
    t = dict(base)
    t[L_R10] = [5.0, 6.0]
    e = AB.explain(t, H)
    check("kwp held + raw 10400 cut -> idea 1", any("valid KWP framing" in s for s in e), str(e))
    t = dict(base)
    t[L_R57] = [5.0, 5.0]
    e = AB.explain(t, H)
    check("raw 10400 held + 57600 cut -> idea 2", any("rate switch" in s for s in e), str(e))
    t = dict(base)
    t[L_R57] = [5.0, 5.0]
    t[L_K02] = [H, H]
    e = AB.explain(t, H)
    check("57600 cut + keepalive 0.2 held -> idea 3", any("keepalive" in s for s in e), str(e))
    t = dict(base)
    t[L_KWP] = [4.0, 4.0]
    e = AB.explain(t, H)
    check("KWP frames cut too -> 'not the framing or the rate'",
          any("not the framing" in s for s in e), str(e))
    e = AB.explain({k[0]: [None, None] for k in AB.MATRIX}, H)
    check("no entry anywhere -> the fallback line", any("bring the whole folder" in s for s in e), str(e))

    print()
    if FAILS:
        print("OBD MATRIX TEST FAILS: %s" % ", ".join(FAILS))
        return 1
    print("OBD MATRIX TEST PASSES - every decision proven against lines that cut on purpose")
    return 0


if __name__ == "__main__":
    sys.exit(main())
