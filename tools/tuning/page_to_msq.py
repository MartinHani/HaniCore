#!/usr/bin/env python3
r"""page_to_msq.py - turn a saved ECU page into a tune file LibreTune opens.

    py tools\tuning\page_to_msq.py <page.bin> <the image's .ini> <out.msq>

`page.bin` is what the logger and the K-line updater save (`page_before.bin`,
`page.bin`): the raw calibration page, big-endian, exactly `pageSize` bytes.
Every [Constants] scalar / array / bits field is written the way the .ini
reads it - (raw + translate) * scale, `digits` decimals; bits as the option
text - with LibreTune's value-rule marker, so nothing is re-expressed on load.
A tester's page can then be opened (and compared) without their ECU.
"""
from __future__ import annotations

import re
import sys
from pathlib import Path
from xml.sax.saxutils import escape

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "lib"))
import hcpaths  # noqa: F401,E402  (the repository rule: every tool imports it first)

FMT = {"U08": (1, False), "S08": (1, True), "U16": (2, False), "S16": (2, True),
       "U32": (4, False), "S32": (4, True)}


def split_fields(rhs: str) -> list[str]:
    """comma split that keeps "quoted, text" and {expressions} whole"""
    out, cur, q, br = [], "", False, 0
    for ch in rhs:
        if ch == '"':
            q = not q
        elif not q and ch == "{":
            br += 1
        elif not q and ch == "}":
            br -= 1
        if ch == "," and not q and br == 0:
            out.append(cur.strip())
            cur = ""
        else:
            cur += ch
    out.append(cur.strip())
    return out


def num(s: str, default: float) -> float:
    try:
        return float(s)
    except ValueError:
        return default          # an {expression}: not used by this tool


def constants(ini: str):
    sec = ini[ini.index("[Constants]"):]
    sec = sec[:re.search(r"^\[(?!Constants)", sec[1:], re.M).start() + 1]
    for line in sec.splitlines():
        # a ; inside a quoted label is text ("Sequential COP - ...; wasted COP until then")
        line = re.sub(r'^((?:[^";]|"[^"]*")*);.*$', r"\1", line).strip()
        m = re.match(r"(\w+)\s*=\s*(scalar|array|bits)\s*,(.*)", line)
        if m:
            yield m.group(1), m.group(2), split_fields(m.group(3))


def raw_value(page: bytes, off: int, typ: str) -> int:
    n, signed = FMT[typ]
    return int.from_bytes(page[off:off + n], "big", signed=signed)


def fmt(v: float, digits: int, scale: float = 1.0) -> str:
    # enough decimals for the value to convert back to the SAME raw count: the .ini's display `digits`
    # alone lost it (wfAccFactor 0.0625/count at 0 digits wrote 11.81 as 12, dbwKd 5e-6 at 4 digits) and
    # LibreTune's difference report then flagged a tune that equals the ECU byte for byte (2026-12-10)
    import math
    need = max(0, math.ceil(-math.log10(abs(scale)))) if scale and abs(scale) < 1 else 0
    if abs(scale) < 1 and abs(round(scale * 10 ** need) - scale * 10 ** need) > 1e-9:
        need += 4                                   # a scale like 0.006803 is not a power of ten
    d = max(digits, need)
    return ("%.*f" % (d, v)) if d > 0 else str(int(round(v)))


def convert(page: bytes, ini: str) -> str:
    sig = re.search(r'^\s*signature\s*=\s*"([^"]+)"', ini, re.M).group(1)
    size = int(re.search(r"^\s*pageSize\s*=\s*(\d+)", ini, re.M).group(1))
    if len(page) != size:
        raise SystemExit("page is %d bytes, the .ini says pageSize %d" % (len(page), size))
    lines = []
    for name, kind, f in constants(ini):
        typ, off = f[0], int(f[1])
        n, _ = FMT[typ]
        if kind == "bits":
            lo, hi = map(int, re.match(r"\[(\d+):(\d+)\]", f[2]).groups())
            idx = (raw_value(page, off, typ) >> lo) & ((1 << (hi - lo + 1)) - 1)
            opts = [o.strip().strip('"') for o in f[3:]]
            txt = opts[idx] if idx < len(opts) else str(idx)
            lines.append('    <constant name="%s">"%s"</constant>' % (name, escape(txt)))
            continue
        if kind == "scalar":
            units, scale, trans, digits = f[2].strip('"'), num(f[3], 1), num(f[4], 0), int(num(f[7], 0))
            v = (raw_value(page, off, typ) + trans) * scale
            lines.append('    <constant digits="%d" name="%s" units="%s">%s</constant>'
                         % (digits, name, escape(units), fmt(v, digits, scale)))
            continue
        shape = [int(x) for x in re.findall(r"\d+", f[2])]
        rows, cols = (shape[1], shape[0]) if len(shape) == 2 else (shape[0], 1)
        units, scale, trans, digits = f[3].strip('"'), num(f[4], 1), num(f[5], 0), int(num(f[8], 0))
        vals = [fmt((raw_value(page, off + i * n, typ) + trans) * scale, digits, scale)
                for i in range(rows * cols)]
        body = "\n".join(" ".join(vals[r * cols:(r + 1) * cols]) for r in range(rows))
        lines.append('    <constant cols="%d" digits="%d" name="%s" rows="%d" units="%s">\n%s\n    </constant>'
                     % (cols, digits, name, rows, escape(units), body))
    return ('<?xml version="1.0" encoding="ISO-8859-1"?>\n'
            '<msq xmlns="http://www.msefi.com/:msq">\n'
            '  <versionInfo fileFormat="5.0" nPages="1" signature="%s"/>\n'
            '  <constantManifest valueRule="tunerstudio">\n  </constantManifest>\n'
            '  <page number="0">\n%s\n  </page>\n</msq>\n' % (sig, "\n".join(lines)))


def _self_test():
    ini = ('[TunerStudio]\n signature = "X 1"\n pageSize = 4\n[Constants]\n'
           ' a = scalar, U16, 0, "C", 0.1, -10000, 0, 1, 1\n'
           ' b = bits, U08, 2, [1:1], "Off", "On"\n'
           ' c = array, U08, 3, [1], "", 1, 0, 0, 255, 0\n[Menu]\n')
    x = convert(bytes([0x2A, 0xF8, 0x02, 7]), ini)   # 11000 -> 100.0 C
    assert ">100.0<" in x and '"On"' in x and "\n7\n" in x, x


if __name__ == "__main__":
    _self_test()
    if len(sys.argv) != 4:
        raise SystemExit(__doc__)
    page = Path(sys.argv[1]).read_bytes()
    ini = Path(sys.argv[2]).read_text(encoding="utf-8", errors="replace")
    Path(sys.argv[3]).write_text(convert(page, ini), encoding="latin-1", newline="\n")
    print("wrote", sys.argv[3])
