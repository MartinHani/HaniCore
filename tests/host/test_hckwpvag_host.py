"""Compile and run the VAG KWP2000 answer encoder host test (hckwpvag.h)."""
from __future__ import annotations

import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402

import host_c_test as H


def main() -> int:
    H.run("hckwpvag", [H.HOST_TESTS / "test_hckwpvag.c"])
    return 0


if __name__ == "__main__":
    sys.exit(main())
