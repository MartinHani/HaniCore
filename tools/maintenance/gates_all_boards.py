#!/usr/bin/env python3
r"""gates_all_boards.py - one gate set on every board AT THE SAME TIME.

    py tools\maintenance\gates_all_boards.py [set] [--boards porsche,27t,...] [-j N]

Boards cannot share one tree (mutation gates edit sources, one build folder),
so each board gets its own copy in ..\worktrees\gates_<board>\ (robocopy
mirror of this working tree, uncommitted edits included; reference\,
release\, evidence\ are junctions - read only). Each copy builds its plain
image, then runs `run_gates.py <set> -j N`. Logs: gates_<board>\gates.log.
Default set fast, N = cores / boards. The copies are kept for the next run
(a mirror only copies what changed).
"""
from __future__ import annotations

import os
import subprocess
import sys
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[1] / "lib"))
import hcpaths  # noqa: E402

BOARDS = ["porsche", "27t", "4f", "18t", "bfb"]
LINKED = ["reference", "release", "evidence"]
SKIP = [".git", ".venv", ".scratch", ".pytest_cache", "graphify-out", "build"] + LINKED


def mirror(dst: Path) -> None:
    rc = subprocess.run(["robocopy", str(hcpaths.ROOT), str(dst), "/MIR", "/NFL", "/NDL",
                         "/NJH", "/NJS", "/NP", "/R:1", "/W:1", "/XD",
                         *[str(hcpaths.ROOT / d) for d in SKIP],  # top level only
                         "__pycache__"], capture_output=True).returncode
    if rc >= 8:
        raise SystemExit("robocopy failed (%d) for %s" % (rc, dst))
    for d in LINKED:
        if (hcpaths.ROOT / d).exists() and not (dst / d).exists():
            subprocess.run(["cmd", "/c", "mklink", "/J", str(dst / d), str(hcpaths.ROOT / d)],
                           check=True, capture_output=True)


def main() -> int:
    args = sys.argv[1:]
    boards = BOARDS
    if "--boards" in args:
        i = args.index("--boards"); boards = args[i + 1].split(","); del args[i:i + 2]
    jobs = max(1, (os.cpu_count() or 4) // len(boards))
    if "-j" in args:
        i = args.index("-j"); jobs = int(args[i + 1]); del args[i:i + 2]
    gset = args[0] if args else "fast"
    base = hcpaths.ROOT.parent / "worktrees"
    procs = {}
    for b in boards:
        dst = base / ("gates_" + b)
        mirror(dst)
        env = dict(os.environ, HANICORE_BOARD=b,
                   HANICORE_RAW_EVIDENCE=str(hcpaths.RAW_EVIDENCE))
        log = open(dst / "gates.log", "w")
        # build/ is not mirrored: regenerate its generated/ before the build
        cmd = ('py tools\\config_source\\generate_config.py && '
               'py tools\\build\\build_hanicore_me711.py --board %s && '
               'py tests\\run_gates.py %s -j %d' % (b, gset, jobs))
        procs[b] = (subprocess.Popen(cmd, shell=True, cwd=dst, env=env,
                                     stdout=log, stderr=subprocess.STDOUT), dst)
        print("started", b, "->", dst)
    bad = 0
    for b, (p, dst) in procs.items():
        rc = p.wait()
        tail = (dst / "gates.log").read_text(errors="replace").strip().splitlines()[-1:]
        print("%-8s rc=%d  %s" % (b, rc, tail[0] if tail else ""))
        bad += rc != 0
    return 1 if bad else 0


if __name__ == "__main__":
    raise SystemExit(main())
