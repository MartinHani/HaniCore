#!/usr/bin/env python3
r"""me711_tcharge_kboost_proof.py - charge temperature blend and knock -> boost
on the LINKED IMAGE (2026-12-13).

    py tests\firmware\engine\me711_tcharge_kboost_proof.py

  1  hc_load_tchg_dc() (hcload711.c, rusEFI getTCharge RPM+TPS): both shares
     0 = the intake air exactly (a migrated page); 75 / 10 at four
     rpm x throttle points = the integer model below; a failed coolant
     sensor = the intake air
  2  ROUTED: hc_load_select() puts the blended value into HC_LOAD.temperature
     (0.1 K) - a field the page validates but no fuel path reads is the
     defect class this project keeps hitting
  3  hc_knock_mean_x10() (hcknock711.c): the knock struct's mode / geom_n /
     ret_q offsets are FOUND by probing the function itself (no hand-copied
     layout); mean of 4 cylinders exact; MONITOR mode = 0
  4  hc_x_boost_target() (hcxfn711.c): knockBoostKpa 0 = the target
     untouched; 10 kPa/deg x the mean = the cut exactly; never below 0
  5  ROUTED: hc_boost_service() publishes the cut target in hc_ldr_target_x10

Cannot pass vacuously: every reduced value is checked against a non-reduced
control (1 and 4 compare to the plain intake air / plain target first), and
3 refuses to run if the probe does not find exactly the expected bytes.
"""
from __future__ import annotations

import sys
from pathlib import Path

ROOT = Path(__file__).resolve().parents[3]
sys.path.insert(0, str(ROOT / "tools" / "lib"))
import hcpaths  # noqa: F401,E402

import me711_trigger_test as T                       # noqa: E402
import me711_xfn_proof as XF                         # noqa: E402
import me711_boost_proof as B                        # noqa: E402

FAIL = 0
ENG = XF.ENG
ERR_CLT = XF.cdef(ENG, "ENG_ERR_CLT")
LOAD = 0x380000 + XF.cdef(XF.TGT, "TGT_RAM_LOAD")
KN = 0x380000 + XF.cdef(XF.TGT, "TGT_RAM_KNOCK")
KN_LIMIT = XF.cdef(XF.TGT, "TGT_RAM_KNOCK_LIMIT")
T_OFF = 13 * 2          # hc_load_t.temperature: the 14th unsigned int


def check(name, ok, detail=""):
    global FAIL
    print(f"  [{'PASS' if ok else 'FAIL'}] {name:<66} {detail}")
    FAIL += not ok


def model_tchg(lo, hi, rpm, tps, iat, clt):
    """hcload711.c hc_load_tchg_dc, integer for integer (C truncates
    toward zero)"""
    if (lo | hi) == 0:
        return iat
    r = 0 if rpm <= 500 else 1000 if rpm >= 8000 else (rpm - 500) * 1000 // 7500
    t = min(tps, 1000)
    f = r * t // 1000
    sh = lo * 10 + (hi - lo) * f // 100 if hi >= lo else lo * 10 - (lo - hi) * f // 100
    return iat + (clt - iat) * sh // 1000 if clt >= iat else iat - (iat - clt) * sh // 1000


def tchg_part():
    x = XF.fresh()
    iat, clt = 10300, 10900                  # 30 C, 90 C
    XF.ram16(x, "eng_iat_dc", iat)
    XF.ram16(x, "eng_clt_dc", clt)
    XF.ram16(x, "eng_sensor_err", 0)

    def run(lo, hi, rpm, tps):
        XF.pg8(x, "CFG_U_TCHG_CLT_LO", lo)
        XF.pg8(x, "CFG_U_TCHG_CLT_HI", hi)
        XF.ram16(x, "trg_rpm", rpm)
        XF.ram16(x, "eng_tps_x10", tps)
        return x.call("hc_load_tchg_dc") & 0xFFFF

    v = run(0, 0, 3000, 500)
    check("tcharge: both shares 0 = the intake air", v == iat, f"{v}")
    for rpm, tps in ((500, 0), (8000, 1000), (4250, 500), (2000, 300)):
        v, m = run(75, 10, rpm, tps), model_tchg(75, 10, rpm, tps, iat, clt)
        check(f"tcharge: 75/10 at {rpm} rpm {tps / 10:.0f} % = {m}",
              v == m and v != iat, f"{v}")
    XF.ram16(x, "eng_sensor_err", ERR_CLT)
    v = run(75, 10, 500, 0)
    check("tcharge: failed coolant sensor = the intake air", v == iat, f"{v}")
    XF.ram16(x, "eng_sensor_err", 0)

    # 2: routed into the density temperature
    XF.pg8(x, "CFG_U_IAT_POLICY", 1)
    run(75, 10, 500, 0)
    x.call("hc_load_select", 0)
    tk = x.m.r16(LOAD + T_OFF)
    want = model_tchg(75, 10, 500, 0, iat, clt) - 10000 + 2732
    run(0, 0, 500, 0)
    x.call("hc_load_select", 0)
    tk0 = x.m.r16(LOAD + T_OFF)
    check("ROUTED: HC_LOAD.temperature = blend (0.1 K), plain IAT without",
          tk == want and tk0 == iat - 10000 + 2732, f"{tk} / {tk0}")


def probe_knock(x):
    """fill the knock block with 2s: mode 2 (ACTIVE), geom_n 2, ret_q[0..1]
    2 -> mean (4 x 5 >> 1) / 2 = 5. Zeroing mode or geom_n gives 0;
    zeroing one used ret_q gives (2 x 5 >> 1) / 2 = 2. Setting a byte to 1:
    geom_n -> 5 (one cylinder), mode -> 0 (MONITOR)."""
    def fill():
        for i in range(KN_LIMIT):
            x.m.w8(KN + i, 2)
    fill()
    base = x.call("hc_knock_mean_x10") & 0xFFFF
    if base != 5:
        return None
    zero, half = [], []
    for i in range(KN_LIMIT):
        x.m.w8(KN + i, 0)
        v = x.call("hc_knock_mean_x10") & 0xFFFF
        x.m.w8(KN + i, 2)
        if v == 0:
            zero.append(i)
        elif v == 2:
            half.append(i)
    if len(zero) != 2 or len(half) != 2 or half[1] != half[0] + 1:
        return None
    x.m.w8(KN + zero[0], 1)
    v = x.call("hc_knock_mean_x10") & 0xFFFF
    x.m.w8(KN + zero[0], 2)
    mode, geom = (zero[1], zero[0]) if v == 5 else (zero[0], zero[1])
    return mode, geom, half[0]


def knock_part():
    x = XF.fresh()
    p = probe_knock(x)
    check("knock: probe finds mode / geom_n / ret_q in the image", p is not None,
          str(p))
    if p is None:
        return
    mode, geom, rq = p
    for i in range(KN_LIMIT):
        x.m.w8(KN + i, 0)
    x.m.w8(KN + mode, 2)
    x.m.w8(KN + geom, 4)
    q = (8, 0, 4, 2)                         # 2.0, 0, 1.0, 0.5 deg
    for i, v in enumerate(q):
        x.m.w8(KN + rq + i, v)
    mean = (sum(q) * 5 >> 1) // 4            # 0.1 deg
    v = x.call("hc_knock_mean_x10") & 0xFFFF
    check(f"knock: mean of 4 cylinders = {mean} (0.1 deg)", v == mean, f"{v}")
    x.m.w8(KN + mode, 1)
    v = x.call("hc_knock_mean_x10") & 0xFFFF
    check("knock: MONITOR mode = 0 (the retard is not applied)", v == 0, f"{v}")
    x.m.w8(KN + mode, 2)

    XF.pg8(x, "CFG_U_KBOOST_KPA", 0)
    v = x.call("hc_x_boost_target", 1800) & 0xFFFF
    check("boost: knockBoostKpa 0 = the target untouched", v == 1800, f"{v}")
    XF.pg8(x, "CFG_U_KBOOST_KPA", 10)
    v = x.call("hc_x_boost_target", 1800) & 0xFFFF
    check(f"boost: 10 kPa/deg x {mean / 10} deg = {1800 - 10 * mean}",
          v == 1800 - 10 * mean, f"{v}")
    v = x.call("hc_x_boost_target", 50) & 0xFFFF
    check("boost: never below 0", v == 0, f"{v}")

    # 5: routed through the boost service (B.setup: target map 180 kPa)
    B.setup(x)
    B.step(x)
    t = x.m.r16(T.addr("hc_ldr_target_x10"))
    XF.pg8(x, "CFG_U_KBOOST_KPA", 0)
    B.step(x)
    t0 = x.m.r16(T.addr("hc_ldr_target_x10"))
    check("ROUTED: hc_ldr_target_x10 = map - cut, the map without",
          t == 1800 - 10 * mean and t0 == 1800, f"{t} / {t0}")


def main() -> int:
    print("=== charge temperature + knock -> boost on the linked image ===")
    tchg_part()
    knock_part()
    print("TCHARGE/KBOOST PROOF %s - %d failed" % ("PASS" if not FAIL else
                                                  "FAILED", FAIL))
    return 1 if FAIL else 0


if __name__ == "__main__":
    sys.exit(main())
