"""Compile and run the KW1281 block-protocol host test (hckline.c, HCKLINE_EXT)."""
from __future__ import annotations

import subprocess
import sys
from pathlib import Path
sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402

import host_c_test as H


def main() -> int:
    src = [H.HCP.find("hckline.c"), H.HOST_TESTS / "test_hckw1281.c"]
    cc = H.compiler()
    if cc is None:
        print("SKIP: no C host compiler found")
        return 0
    H.TMP.mkdir(parents=True, exist_ok=True)
    env = H.env_for(cc)
    exe = H.TMP / "hc_hckw1281_host.exe"
    H.build(cc, env, src, H.SHARED, exe, flags=list(H.STRICT) + ["-DHCKLINE_EXT"])
    subprocess.run([str(exe)], check=True, env=env)
    print("PASS: hckw1281 host tests")
    return 0


if __name__ == "__main__":
    sys.exit(main())
