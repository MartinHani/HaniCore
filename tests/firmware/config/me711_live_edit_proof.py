#!/usr/bin/env python3
r"""me711_live_edit_proof.py - a page edit or a Burn never stops a running engine.

    py tests\firmware\config\me711_live_edit_proof.py [--control]

Bench 2.7T, 2026-11-22: with the engine turning, revLimit written above
revMax (a LIVE field, straight into the active page) made hc_cfg_faults()
report CFG_FAULT_REV and EVERY output stopped; a Burn in that state set
hc_cfg_validation and the executor refused every ON edge. A typo while
driving killed the engine. The page verdict the outputs obey is now LATCHED
AT STANDSTILL (hctarget.h TGT_RAM_CFGGATE): it can keep an engine from
starting, never stop one that runs.

The linked image on the stress rig (crank, TunerStudio-format host):
  A  engine at 3000 rpm, then 'W' revLimit 20000 and 'B' (Burn) arrive: the
     refusal is real (hc_cfg_validation != 0) and the sparks KEEP coming;
  B  the engine stops: the latched gate now holds the verdict and a new
     crank attempt gets NO spark (a refused page cannot start);
  C  revLimit restored at standstill: the next crank fires again.
--control writes the refused verdict into the gate while the engine turns
(what reading the live verdict did); A must then FAIL.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402

import me711_runtime_stress as R  # noqa: E402

ROOT = Path(__file__).resolve().parents[3]
FAILS = 0


def check(name, ok, detail=""):
    global FAILS
    FAILS += 0 if ok else 1
    print("  [%s] %-60s %s" % ("PASS" if ok else "FAIL", name, detail))


def define(path, name):
    return int(re.search(r"#define\s+%s\s+(0x[0-9A-Fa-f]+|\d+)" % name,
                         path.read_text(errors="replace")).group(1), 0)


def gate_addr():
    t = (ROOT / "firmware/targets/me711/hctarget.h").read_text(errors="replace")
    base = int(re.search(r"#define\s+TGT_EXTRAM_BASE\s+(0x[0-9A-Fa-f]+)", t).group(1), 16)
    spare = int(re.search(r"#define\s+TGT_RAM_SPARE_C\s+(0x[0-9A-Fa-f]+)", t).group(1), 16)
    off = int(re.search(r"#define\s+TGT_RAM_CFGGATE\s+\(TGT_RAM_SPARE_C \+ (0x[0-9A-Fa-f]+)",
                        t).group(1), 16)
    return base + spare + off


def sparks(res):
    return res[-1]["edges"].get("sparks_per_rev") or 0.0


def run(control: bool) -> int:
    global FAILS
    FAILS = 0
    rev = define(ROOT / "firmware/config/hcconfig.h", "CFG_REV_LIMIT")
    gate = gate_addr()
    s = R.Stress(R.build_engine_page(dbw=False), ts=True, baud_div=1)
    s.boot()
    res = []
    R.segment(s, "crank 250", 300000, lambda t: 250, 250, res)
    R.segment(s, "ramp", 150000, R.ramp(250, 3000, 0.15), 3000, res)
    R.segment(s, "steady 3000", 150000, lambda t: 3000, 3000, res)
    base = sparks(res)
    s.ts_queue = [b"W" + rev.to_bytes(2, "big") + (20000).to_bytes(2, "big"), b"B"]
    if control:
        s.mem.w16(gate, 0x8000)
    # a 1652-byte poll takes ~290 ms at 57600: the window holds the poll
    # in flight when the edit is queued, then the W and the B (2026-12-05)
    R.segment(s, "edit + burn at 3000", 700000, lambda t: 3000, 3000, res)
    val = s.r16("hc_cfg_validation")
    after = sparks(res)
    check("A refused live edit + Burn: the sparks keep coming",
          val != 0 and base > 0 and after >= 0.8 * base,
          "validation 0x%04X, sparks/rev %.2f -> %.2f" % (val, base, after))

    R.segment(s, "stop", 400000, lambda t: 1, 0, res)
    g = s.mem.r16(gate)
    # the rig's next tooth after 1 rpm is ~1 s away: crank long enough to resync
    R.segment(s, "crank again", 1500000, lambda t: 250, 250, res)
    R.segment(s, "ramp again", 150000, R.ramp(250, 3000, 0.15), 3000, res)
    st = res[-1]["state"]["trg_state"]
    check("B at standstill the gate holds the verdict: crank sync, no start",
          g != 0 and st >= 3 and sparks(res) == 0.0,
          "gate 0x%04X, trg_state %d, sparks/rev %.2f" % (g, st, sparks(res)))

    R.segment(s, "stop 2", 400000, lambda t: 1, 0, res)
    s.ts_queue = [b"W" + rev.to_bytes(2, "big") + (6000).to_bytes(2, "big")]
    R.segment(s, "fix at standstill", 100000, lambda t: 1, 0, res)
    R.segment(s, "crank 3", 1500000, lambda t: 250, 250, res)
    R.segment(s, "ramp 3", 150000, R.ramp(250, 3000, 0.15), 3000, res)
    R.segment(s, "steady 3", 150000, lambda t: 3000, 3000, res)
    check("C fixed at standstill: the engine fires again",
          res[-1]["state"]["trg_state"] >= 3 and sparks(res) >= 0.8 * base, "gate 0x%04X, sparks/rev %.2f" % (s.mem.r16(gate), sparks(res)))
    return FAILS


def main() -> int:
    control = "--control" in sys.argv
    print("=== a live edit never stops a running engine %s===" % ("CONTROL " if control else ""))
    f = run(control)
    if control:
        ok = f > 0
        print("CONTROL %s - the gate %s an engine stopped by a page verdict"
              % ("PASS" if ok else "FAIL", "catches" if ok else "does NOT catch"))
        return 0 if ok else 1
    print("\nLIVE EDIT PROOF %s" % ("PASSES" if not f else "FAILS (%d)" % f))
    return 1 if f else 0


if __name__ == "__main__":
    raise SystemExit(main())
