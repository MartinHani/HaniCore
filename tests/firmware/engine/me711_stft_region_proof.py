"""Linked closed-loop trim (STFT) contract, 2026-12-14 (018DC car logs 12 Dec).

1. ONE INTEGRATOR PER REGION (rusEFI ClosedLoopFuelCellImpl): a trim learned
   at idle is not applied in cruise, and it is still there back at idle.
   The car: the idle cell's +20..25 % made light cruise run at lambda
   0.92-0.95.
2. NEVER FROZEN OUT OF RANGE: a valid lambda above stftLambdaMax with a trim
   that removes fuel unwinds that trim toward 0; a trim that adds fuel (it
   points back into range) is held. The car: -22 % held for 30+ s at lambda
   1.25-1.30 after the idle learned a rich return from a fuel cut.

The measurement provider hc_io_lambda() is replaced in the simulator's flash
copy (as me711_lambda_activity_proof); everything else is the linked image.

    py tests\\firmware\\engine\\me711_stft_region_proof.py
    py tests\\firmware\\engine\\me711_stft_region_proof.py --control <bins dir>
        (an image from before the fix must FAIL)
"""
from pathlib import Path
import sys
sys.path.insert(0, str(Path(__file__).resolve().parents[3] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402  (puts every tools/ and tests/ module on sys.path)
import os
import subprocess

if "--control" in sys.argv:
    bins = sys.argv[sys.argv.index("--control") + 1]
    rc = subprocess.run([sys.executable, __file__],
                        env=dict(os.environ, HANICORE_ME711_BINS=bins)).returncode
    print("\nCONTROL (%s): %s" % (bins, "FAILS as it must" if rc else
                                  "PASSED - the gate cannot tell"))
    raise SystemExit(0 if rc else 1)

import me711_config_state_test as T  # noqa: E402
import me711_preset_apply_proof as AP  # noqa: E402
import c166_disasm as D  # noqa: E402


def main():
    r = T.boot()
    AP.press_apply(r, 3)
    AP.service(r)
    tgt = (T.ROOT / "firmware/targets/me711/hctarget.h").read_text()
    base = T.d(tgt, "TGT_EXTRAM_BASE")
    cfg = base + T.d(tgt, "TGT_RAM_CFG") + T.d(T._cfg, "HC_CFG_HDR_LEN")

    def field(name):
        off = T.d(T._gen if name.startswith("CFG_U_") else T._cfg, name)
        return (T.sym("hc_cfg") & 65535) + off if off < T.CORE else cfg + off

    def u8(name, v, i=0):
        r.m.w8(field(name) + i, v)

    def u16(name, v):
        r.m.w8(field(name), v >> 8)
        r.m.w8(field(name) + 1, v & 255)

    u8("CFG_U_STFT_ENABLE", 1)
    u8("CFG_U_STFT_DELAY", 0)
    u16("CFG_U_STFT_MIN_CLT", 10000)
    u8("CFG_U_LAM1_SRC", 1)
    u8("CFG_U_LAM2_SRC", 0)                  # bank 1 alone: one trim
    u8("CFG_U_STFT_AFTER_AE", 0)
    u8("CFG_U_STFT_AFTER_DFCO", 0)
    u8("CFG_U_STFT_DEADBAND", 5)
    u8("CFG_U_STFT_LAM_MIN", 82)
    u8("CFG_U_STFT_LAM_MAX", 116)
    u16("CFG_U_STFT_IDLE_RPM", 1000)
    u8("CFG_U_STFT_OVR_LOAD", 2)
    u8("CFG_U_STFT_PWR_LOAD", 80)
    for reg in range(4):
        u8("CFG_U_STFT_ADD", 25, reg)
        u8("CFG_U_STFT_REMOVE", 25, reg)
        u8("CFG_U_STFT_TAU", 10, reg)        # 1.0 s
    for name, v in [("trg_rpm", 900), ("eng_clt_dc", 10800), ("eng_sensor_err", 0),
                    ("eng_fuelcut", 0), ("eng_accel_us", 0), ("eng_warmup_pct", 100)]:
        r.m.w16(T.sym(name) & 65535, v)
    r.m.w8(T.sym("eng_cranking") & 65535, 0)
    r("hc_ec_init")
    r("hc_evlog_init", 0, 0)
    addr = T.sym("hc_io_lambda") - 0x800000

    def measurement(lam):
        # MOV R4,#lam; RETS -- only this test's flash bytearray is patched.
        r.m.flash[addr:addr + 6] = bytes((0xE6, 0xF4, lam & 255, lam >> 8, 0xDB, 0))

    och2 = base + T.d(tgt, "TGT_RAM_OCH2")

    def och(off):
        a = och2 + off - 1024
        return (r.m.r8(a) << 8) | r.m.r8(a + 1)

    def s16(v):
        return v - 65536 if v >= 32768 else v

    t1 = next(k for k, v in D.SFR.items() if v == "T1")
    st = {"tick": 0}

    def run(ms, rpm, load, dlam=None, lam=None):
        r.m.w16(T.sym("trg_rpm") & 65535, rpm)
        target = r("hc_ec_target_lambda", rpm, load) & 65535
        measurement(lam if lam is not None else target + dlam)
        for _ in range(0, ms, 30):
            st["tick"] = (st["tick"] + 37500) & 65535
            r.m.sfr[t1] = st["tick"]
            r.m.w16(T.sym("hc_tick_ms") & 65535, (r.g16("hc_tick_ms") + 30) & 65535)
            r("hc_ec_pre", rpm)
            r("hc_ec_target_lambda", rpm, load)
            r("hc_ec_post", rpm, load)
        r("hc_ec_publish", 0)
        return s16(och(1156)), och(1200), target

    # 1. idle learns lean, cruise starts from its own (empty) cell, idle keeps its own
    idle, s_idle, tg = run(3000, 900, 500, dlam=60)
    assert idle > 30 and s_idle == 8, ("idle did not learn", idle, hex(s_idle), tg)
    cruise, s_cr, _ = run(300, 2000, 300, dlam=0)
    assert (s_cr >> 8) == 3, ("not the cruise region", hex(s_cr))
    assert abs(cruise) <= 2, ("the idle trim leaked into cruise", idle, cruise)
    back, _, _ = run(300, 900, 500, dlam=0)
    assert abs(back - idle) <= 3, ("the idle cell was lost", idle, back)
    print("PASS: idle cell %+.1f %%, cruise starts at %+.1f %%, idle back at %+.1f %%"
          % (idle / 10, cruise / 10, back / 10))

    # 2. a trim that removes fuel unwinds while the lambda reads lean out of range
    rich, _, _ = run(4000, 900, 500, dlam=-60)
    assert rich < -30, ("idle did not learn rich", rich)
    out, s_out, _ = run(5000, 900, 500, lam=1250)
    assert (s_out & 255) == 4, ("not the out-of-range state", hex(s_out))
    assert abs(out) * 4 < abs(rich), ("the trim stayed frozen out of range", rich, out)
    print("PASS: lambda 1.25 out of range: a %+.1f %% trim unwound to %+.1f %% in 5 s"
          % (rich / 10, out / 10))

    # 3. a trim that adds fuel is held out of range (it points back into range)
    lean, _, _ = run(4000, 900, 500, dlam=60)
    assert lean > 30, ("idle did not learn lean", lean)
    held, _, _ = run(3000, 900, 500, lam=1250)
    assert abs(held - lean) <= 2, ("a trim pointing into range was moved", lean, held)
    print("PASS: lambda 1.25 out of range: a %+.1f %% trim (adds fuel) is held (%+.1f %%)"
          % (lean / 10, held / 10))
    return 0


if __name__ == "__main__":
    raise SystemExit(main())
