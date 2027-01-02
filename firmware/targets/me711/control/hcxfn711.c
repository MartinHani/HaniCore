/*
 * hcxfn711.c - functions added 2026-11-03 after studying another VAG 1.8T
 * standalone (the Ignitron study, .scratch/ignitron-study/STUDY.md, local).
 * That product is a REFERENCE for WHAT a mature VAG standalone does; no
 * text, map or value of it is in here. Every default is HaniCore's own
 * (tools/config_source/hanicore_ext_fields.py, hanicore_presets.py).
 *
 * COMPILED MOD167 MEDIUM (FCODE) WITH hcfarbridge.h FIRST. No module static
 * data (the far modules' XRAM is full): the state is TGT_RAM_XSTATE.
 * Arithmetic: 16-bit, or a 32-bit product / a 32/16 division whose
 * quotient is bounded first - never Keil's ?C_ long helpers.
 *
 * WHAT EACH PART DOES (settings in the page extension; 0 = off):
 *   1 throttle safety  plate off target > etbDevCutPct for etbDevCutTime
 *                      with the throttle in closed loop -> fuel AND spark
 *                      cut to the engine stop; a throttle-sensor pair
 *                      fault -> the same (etbPairAction 1); a start waits
 *                      for oil pressure (oilStartKpa / oilStartMax)
 *   2 idle             the idle spark correction also integrates
 *                      (ignition first), fades out on release; throttle
 *                      correctors step the air when the spark runs out of
 *                      room; one-shot kicks on an rpm drop; a learned
 *                      throttle offset (A/C off / on); anti-stall; an
 *                      overrun throttle cap by rpm; a minimum advance
 *   3 starting         cranking fuel held then reduced; extra fuel for the
 *                      first revolutions; warm-up lambda
 *   4 overrun          the fuel cut fades in and out with an extra on the
 *                      first fuel; a saturated sensor after a cut is not
 *                      trimmed on; closed-loop lean lockout and P part
 *   5 knock            retard by knock strength; a learned retard per
 *                      rpm x load when several cylinders knock together
 *   6 boost            integrator range by rpm; ceilings by IAT / coolant
 *   7 limp mode        lean / pressure / coolant / knock -> throttle cap,
 *                      boost off, reason kept, P1300
 *   8 throttle         gain by position, movement speed by position
 *   9 traction         an rpm rise faster than a car can accelerate ->
 *                      spark cut + retard (no wheel speeds on these ECUs)
 */
#include "hcfarbridge.h"
#include <reg167.h>
#include "hctarget.h"
#include "hccalfast.h"   /* page reads in place */
#include "hcconfig.h"
#include "hc_config_generated.h"
#include "hcfarinline.h"
#include "hctrigger.h"
#include "hcengine.h"
#include "hc_dbw.h"
#include "hcidle.h"
#include "hcidle711.h"
#include "hcengctl711.h"
#include "hcaux711.h"
#include "hcio711.h"
#include "hcknock711.h"
#include "hcdeadline711.h"
#include "hcxfn711.h"
#include "hccan711.h"
#include "hclimp711.h"           /* the injector duty limp */

typedef char hcx_fits[(sizeof(hcx_t) <= TGT_RAM_XSTATE_LIMIT) ? 1 : -1];
/* hc_x_init() clears it with a byte index */
typedef char hcx_lt256[(sizeof(hcx_t) < 256u) ? 1 : -1];

#define DIV32U(n, d)  ((unsigned int)((unsigned long)(n) / (unsigned int)(d)))
#define X HCX
#define STEP_MS 10u
#define OCHX(at, v) och_x((unsigned int)(at), (unsigned int)(v))

#define OCH1B ((unsigned char huge *)(TGT_EXTRAM_BASE + TGT_RAM_OCH))

static void och_x(unsigned int at, unsigned int v)
{
    OCH1B[at] = (unsigned char)(v >> 8);
    OCH1B[at + 1u] = (unsigned char)(v & 0xFFu);
}

static unsigned int u8v(unsigned int off) { return HCF_U8(off); }

/* a x b / c with the sign of a; the caller bounds the quotient to 16 bits */
static int smuldiv(int a, unsigned int b, unsigned int c)
{
    unsigned int m = (unsigned int)((a < 0) ? -a : a);
    int q = (int)DIV32U((unsigned long)m * b, c);
    return (a < 0) ? -q : q;
}

/* the magnitude of a long / c, signed; |l| / c must fit 15 bits */
static int ldivs(long l, unsigned int c)
{
    unsigned long m = (unsigned long)((l < 0L) ? -l : l);
    int q = (int)DIV32U(m, c);
    return (l < 0L) ? -q : q;
}

static unsigned int sat_add(unsigned int a, unsigned int b)
{
    return (a > (unsigned int)(0xFFFFu - b)) ? 0xFFFFu : (unsigned int)(a + b);
}

static unsigned int udiff(unsigned int a, unsigned int b)
{
    return (a > b) ? (unsigned int)(a - b) : (unsigned int)(b - a);
}

/* An n-point curve with a u8 axis (x axmul) and u8 values; the value is
   returned x16 (fraction kept). Clamped at both ends, never extrapolated. */
static unsigned int curve8(unsigned int ax, unsigned int val, unsigned char n,
                           unsigned int x, unsigned int axmul)
{
    unsigned char i;
    unsigned int a0, a1, v0, v1, f;

    a0 = (unsigned int)(u8v(ax) * axmul);
    if (x <= a0) return (unsigned int)(u8v(val) << 4);
    for (i = 1u; i < n; i++) {
        a1 = (unsigned int)(u8v(ax + i) * axmul);
        if (x < a1 && a1 > a0) {
            v0 = (unsigned int)(u8v(val + i - 1u) << 4);
            v1 = (unsigned int)(u8v(val + i) << 4);
            f = DIV32U((unsigned long)(unsigned int)(x - a0) * 256u,
                       (unsigned int)(a1 - a0));          /* 0..255 */
            if (v1 >= v0) return (unsigned int)(v0 + DIV32U((unsigned long)(unsigned int)(v1 - v0) * f, 256u));
            return (unsigned int)(v0 - DIV32U((unsigned long)(unsigned int)(v0 - v1) * f, 256u));
        }
        a0 = a1;
    }
    return (unsigned int)(u8v(val + n - 1u) << 4);
}

/* The same over a u16 axis (temperatures, 10 C + 10000). */
static unsigned int curve16ax(unsigned int ax, unsigned int val,
                              unsigned char n, unsigned int x)
{
    unsigned char i;
    unsigned int a0, a1, v0, v1, f;

    a0 = hc_cal_u16v(ax);
    if (x <= a0) return (unsigned int)(u8v(val) << 4);
    for (i = 1u; i < n; i++) {
        a1 = hc_cal_u16v((unsigned int)(ax + 2u * i));
        if (x < a1 && a1 > a0) {
            v0 = (unsigned int)(u8v(val + i - 1u) << 4);
            v1 = (unsigned int)(u8v(val + i) << 4);
            f = (unsigned int)(a1 - a0) > 0xFFu
              ? DIV32U((unsigned long)(unsigned int)(x - a0) * 256u, (unsigned int)(a1 - a0))
              : (unsigned int)(((unsigned int)(x - a0) * 256u) / (unsigned int)(a1 - a0));
            if (v1 >= v0) return (unsigned int)(v0 + DIV32U((unsigned long)(unsigned int)(v1 - v0) * f, 256u));
            return (unsigned int)(v0 - DIV32U((unsigned long)(unsigned int)(v0 - v1) * f, 256u));
        }
        a0 = a1;
    }
    return (unsigned int)(u8v(val + n - 1u) << 4);
}

static unsigned char any_set(unsigned int off, unsigned char n)
{
    unsigned char i;
    for (i = 0u; i < n; i++) if (u8v(off + i) != 0u) return 1u;
    return 0u;
}

static unsigned char clt_ok(void)
{
    return (unsigned char)((eng_sensor_err & ENG_ERR_CLT) == 0u);
}

/* ================================================================ life == */
void far hc_x_init(void)
{
    unsigned char i;
    unsigned char huge *p = (unsigned char huge *)&X;
    unsigned char keep = (unsigned char)(unsigned int)&((hcx_t *)0)->kad_ms;

    if (X.magic != HCX_MAGIC) {
        X.idle_adapt[0] = 0;
        X.idle_adapt[1] = 0;
        for (i = 0u; i < 16u; i++) X.kad[i] = 0u;
        X.magic = HCX_MAGIC;
    }
    /* everything after the kept part starts at 0 (?C_INIT never runs and
       the SRAM is battery-backed) */
    for (i = keep; i < (unsigned char)sizeof(hcx_t); i++) {
        p[i] = 0u;
    }
    X.crank_pct = 100u;
    X.dfco_pm = 1000u;
    X.fuel_pm = 1000u;
}

void far hc_x_clear(void)
{
    unsigned char i;
    for (i = 0u; i < 16u; i++) X.kad[i] = 0u;
    if (trg_rpm == 0u) X.limp_why = 0u;
}

void far hc_x_idle_adapt_clear(void)
{
    X.idle_adapt[0] = 0;
    X.idle_adapt[1] = 0;
}

unsigned char far hc_x_cut_why(void) { return X.cut_why; }
unsigned char far hc_x_limp_why(void) { return X.limp_why; }

/* ======================================================== 1 + 7: safety == */
static unsigned char nret_over(unsigned char q)
{
    return hc_knock_ncyl(q);
}

static void safety_step(unsigned int ms)
{
    unsigned char why = (unsigned char)(X.cut_why & (HCX_CUT_DEV | HCX_CUT_PAIR));
    unsigned char dbw_run = (unsigned char)(hc_cal_u8(CAL_DBW_ENABLE) == 1u
                                            && hc_dbw_state() == DBW_RUN);
    unsigned char lim = (unsigned char)u8v(CFG_U_ETB_DEVCUT_PCT);
    unsigned char on = (unsigned char)u8v(CFG_U_LIMP_ON);
    unsigned int t;

    if (trg_rpm == 0u) {
        /* THE CUT IS LATCHED TO THE ENGINE STOP: a stopped engine is the
           driver's restart. A latched throttle fault keeps the bridge off
           after the restart; the pair cut then re-arms below. */
        why = 0u;
        X.dev_ms = 0u;
        X.limp_why = 0u;
        X.lean_ms = X.map_ms = X.clt_ms = 0u;
    }
    /* plate off target (independent of the throttle fault monitor) */
    if (lim != 0u && dbw_run && trg_rpm != 0u
        && udiff(hc_dbw_target_x10(), hc_dbw_actual_x10())
           > (unsigned int)(lim * 10u)) {
        X.dev_ms = sat_add(X.dev_ms, ms);
        if (X.dev_ms >= (unsigned int)(u8v(CFG_U_ETB_DEVCUT_T) * 10u)
            && u8v(CFG_U_ETB_DEVCUT_T) != 0u) {
            why |= HCX_CUT_DEV;
        }
    } else {
        X.dev_ms = 0u;
    }
    /* a throttle-sensor pair fault with the throttle on the motor */
    if (u8v(CFG_U_ETB_PAIR_ACTION) == 1u && hc_cal_u8(CAL_DBW_ENABLE) == 1u
        && trg_rpm != 0u && (hc_dbw_faults() & DBW_F_TPS_PAIR)) {
        why |= HCX_CUT_PAIR;
    }
    /* the start waits for oil pressure (not latched) */
    if (eng_cranking && u8v(CFG_U_OILSTART_KPA) != 0u && hc_aux_oil_ok()
        && hc_aux_oil_kpa() < (unsigned int)(u8v(CFG_U_OILSTART_KPA) * 10u)
        && X.crank_ms < (unsigned int)(u8v(CFG_U_OILSTART_MAX) * 100u)) {
        why |= HCX_CUT_OIL;
    }
    /* a CAN airbag crash (comms/hccan711.c, latched until the next boot) */
    if (hc_can_crash()) {
        why |= HCX_CUT_CRASH;
    }
    X.cut_why = why;

    /* ---- limp mode: each check latched to the engine stop ---- */
    if (on != 0u && trg_rpm != 0u && !eng_cranking) {
        unsigned int lam = hc_io_lambda(0u);
        unsigned int tgt = HC_EC.lambda_x1000;
        if ((on & 1u) && lam != 0u && u8v(CFG_U_LIMP_LEAN) != 0u
            && eng_tps_x10 >= (unsigned int)(u8v(CFG_U_LIMP_LEAN_TPS) * 10u)
            && lam > (unsigned int)(tgt + u8v(CFG_U_LIMP_LEAN) * 10u)) {
            X.lean_ms = sat_add(X.lean_ms, ms);
            if (X.lean_ms >= (unsigned int)(u8v(CFG_U_LIMP_LEAN_T) * 100u))
                X.limp_why |= HCX_LIMP_LEAN;
        } else {
            X.lean_ms = 0u;
        }
        t = (unsigned int)(u8v(CFG_U_LIMP_MAP) * 20u);
        if ((on & 2u) && t != 0u && !(eng_sensor_err & ENG_ERR_MAP)
            && eng_map_kpa_x10 > t) {
            X.map_ms = sat_add(X.map_ms, ms);
            if (X.map_ms >= (unsigned int)(u8v(CFG_U_LIMP_MAP_T) * 100u))
                X.limp_why |= HCX_LIMP_MAP;
        } else {
            X.map_ms = 0u;
        }
        t = hc_cal_u16(CFG_U_LIMP_CLT);
        if ((on & 4u) && t != 0u && clt_ok() && eng_clt_dc > t) {
            X.clt_ms = sat_add(X.clt_ms, ms);
            if (X.clt_ms >= 1000u) X.limp_why |= HCX_LIMP_CLT;
        } else {
            X.clt_ms = 0u;
        }
        if ((on & 8u) && u8v(CFG_U_LIMP_KNOCK) != 0u
            && nret_over((unsigned char)u8v(CFG_U_LIMP_KNOCK))
               >= (unsigned char)(u8v(CFG_U_LIMP_KNOCK_CYL) ? u8v(CFG_U_LIMP_KNOCK_CYL) : 1u)) {
            X.limp_why |= HCX_LIMP_KNOCK;
        }
    }
    if (on == 0u) X.limp_why = 0u;
    /* injector duty (hclimp711.c): limp while its latch holds - released by
       lifting off, not latched to the stop; on with its own thresholds */
    X.limp_why = (unsigned char)((X.limp_why & (HCX_LIMP_LEAN | HCX_LIMP_MAP
                                                | HCX_LIMP_CLT | HCX_LIMP_KNOCK))
                 | ((hc_limp.cut & HCLIMP_DUTY) ? HCX_LIMP_DUTY : 0u));
    if (X.limp_why) X.cut_why |= HCX_CUT_LIMP;

    eng_fuelcut = (unsigned int)((eng_fuelcut & ~ENG_CUT_SAFE)
        | ((X.cut_why & (HCX_CUT_DEV | HCX_CUT_PAIR | HCX_CUT_OIL | HCX_CUT_CRASH))
           ? ENG_CUT_SAFE : 0u));
    if (eng_fuelcut & ENG_CUT_SAFE) hc_deadline_fuel_cut();
}

/* ================================================= 9: traction (rpm rate) */
static void traction_step(unsigned int ms)
{
    unsigned int r = trg_rpm;
    int d;

    X.rate_ms = sat_add(X.rate_ms, ms);
    if (X.rate_ms >= 50u) {
        /* rpm/s over the last >= 50 ms, then a 1:2 filter */
        d = (int)(r - X.last_rpm);
        if (d > 3000) d = 3000;
        if (d < -3000) d = -3000;
        d = smuldiv(d, 1000u, X.rate_ms);
        X.rpm_rate = (int)((X.rpm_rate + d) / 2);
        X.last_rpm = r;
        X.rate_ms = 0u;
    }
    if ((hc_cal_u16(CFG_U_MS_ENABLE) & 0x0010u) && u8v(CFG_U_TC_RATE) != 0u
        && r != 0u && !eng_cranking
        && X.rpm_rate > (int)(u8v(CFG_U_TC_RATE) * 100u)) {
        X.tc_ms = 300u;                     /* held, then released */
    } else if (r != 0u && !eng_cranking && hc_can_asr()) {
        /* the ESP asks (hccan711.c): the same retard / cut, released
           50 ms after its request ends */
        X.tc_ms = 50u;
    } else if (X.tc_ms > ms) {
        X.tc_ms = (unsigned int)(X.tc_ms - ms);
    } else {
        X.tc_ms = 0u;
    }
    X.tc = (unsigned char)(X.tc_ms != 0u);
}

unsigned char far hc_x_tc_skip(void)
{
    unsigned char p = (unsigned char)u8v(CFG_U_TC_CUT);
    if (!X.tc || p == 0u) return 0u;
    return (unsigned char)DIV32U((unsigned long)(unsigned int)p * 255u, 100u);
}

/* ============================================ 10 EVAP canister purge ==
   2026-11-30 (owner: the stock ECU, Ignitron and MaxxECU all drive it). The
   valve opens only warm, after the start delay, with lambda closed loop
   ACTIVE (the trim absorbs the vapour) and never in a cut or limp; the duty
   comes from a 4-point curve on the VE table's load and ramps in and out.
   018DC: cavity 64 = main CPU P7.3 / POUT3 -> CJ920 low side
   (.scratch/me75-reverse/IO_MAP.md), the cam valves' register sequence
   (hcvvt711.c unit_write). Other boards compute and publish the duty only. */
#if TGT_BOARD_VAG_ME75_DC
static void purge_out(unsigned int duty_x10)
{
    unsigned int f = u8v(CFG_U_PURGE_HZ);
    unsigned int pp, pw;

    if (f < 6u) f = 15u;                    /* 0 = 15 Hz; 16-bit period   */
    pp = (unsigned int)(((unsigned int)(TGT_PWM_SLOW_HZ / 10uL) / f) * 10u);
    pw = (unsigned int)((unsigned long)duty_x10 * pp / 1000u);
    if (duty_x10 == 0u || pw == 0u) {
        if (X.purge_on) {
            PWMCON1 &= (unsigned int)~0x0008u;  /* the pin is the latch    */
            DP7 &= (unsigned int)~0x0008u;      /* released: valve closed  */
            PWMCON0 &= (unsigned int)~0x0008u;  /* timer stopped           */
            X.purge_on = 0u;
        }
        return;
    }
    PP3 = (unsigned int)(pp - 1u);
    PW3 = pw;
    if (!X.purge_on) {
        P7 &= (unsigned int)~0x0008u;           /* latch 0: pin = PWM      */
        PT3 = 0u;
        PWMCON0 |= 0x0088u;                     /* run, fCPU/64            */
        PWMCON1 |= 0x0008u;                     /* POUT3 drives the pin    */
        DP7 |= 0x0008u;
        X.purge_on = 1u;
    }
}
#else
#define purge_out(d)    /* other boards: the duty is computed and published only */
#endif

static void purge_step(unsigned int ms)
{
    unsigned int want = 0u, ramp, d;
    unsigned int load = (unsigned int)(eng_ve_load_x10 / 10u);
    unsigned char i;

    if (trg_rpm == 0u || eng_cranking) {
        X.purge_ms = 0u;
        X.purge_s = 0u;
    } else {
        X.purge_ms = sat_add(X.purge_ms, ms);
        while (X.purge_ms >= 1000u) {
            X.purge_ms -= 1000u;
            if (X.purge_s < 255u) X.purge_s++;
        }
    }
    if (u8v(CFG_U_PURGE_EN) != 0u && trg_rpm != 0u && !eng_cranking
        && X.purge_s >= u8v(CFG_U_PURGE_DELAY)
        && !(eng_sensor_err & ENG_ERR_CLT)
        && eng_clt_dc >= hc_cal_u16(CFG_U_PURGE_CLT)
        && X.stft_act_ms != 0u && !X.dfco_was && eng_fuelcut == 0u
        && X.limp_why == 0u && X.cut_why == 0u) {
        unsigned int a0 = u8v(CFG_U_PURGE_LOAD_AX), y0 = u8v(CFG_U_PURGE_DUTY);
        want = y0;
        if (load > a0) {
            want = u8v(CFG_U_PURGE_DUTY + 3u);
            for (i = 0u; i < 3u; i++) {
                unsigned int a1 = u8v(CFG_U_PURGE_LOAD_AX + i + 1u);
                unsigned int y1 = u8v(CFG_U_PURGE_DUTY + i + 1u);
                a0 = u8v(CFG_U_PURGE_LOAD_AX + i);
                y0 = u8v(CFG_U_PURGE_DUTY + i);
                if (load <= a1 && a1 > a0) {
                    want = (y1 >= y0)
                         ? (unsigned int)(y0 + DIV32U((unsigned long)(y1 - y0) * (load - a0), a1 - a0))
                         : (unsigned int)(y0 - DIV32U((unsigned long)(y0 - y1) * (load - a0), a1 - a0));
                    break;
                }
            }
        }
        if (want > 100u) want = 100u;
        want = (unsigned int)(want * 10u);
    }
    /* ramp: 0 -> 100 % in purgeRampS seconds, both ways */
    ramp = u8v(CFG_U_PURGE_RAMP);
    d = ramp ? (unsigned int)(ms / ramp) : 1000u;
    if (d == 0u) d = 1u;
    if (X.purge_x10 < want) {
        X.purge_x10 = (want - X.purge_x10 > d) ? (unsigned int)(X.purge_x10 + d) : want;
    } else if (X.purge_x10 > want) {
        X.purge_x10 = (X.purge_x10 - want > d) ? (unsigned int)(X.purge_x10 - d) : want;
    }
    if (trg_rpm == 0u) X.purge_x10 = 0u;     /* a stop closes it at once   */
    purge_out(X.purge_x10);
}

/* ======================================================= the main loop == */
static void publish(void)
{
    OCHX(496u, X.cut_why);
    OCHX(498u, X.limp_why);
    OCHX(500u, (unsigned int)X.ign_out);
    OCHX(502u, (unsigned int)X.corr_x100);
    OCHX(504u, X.kick_x10);
    OCHX(506u, (unsigned int)X.idle_adapt[0]);
    OCHX(508u, (unsigned int)X.idle_adapt[1]);
    OCHX(510u, X.stall_x10);
    OCHX(512u, X.crank_pct);
    OCHX(514u, X.fuel_pm);
    OCHX(516u, (unsigned int)(X.o2sat[0] | (X.o2sat[1] << 1)));
    OCHX(518u, (unsigned int)(X.kad[X.kad_cell & 15u] * 25u / 10u));
    OCHX(520u, X.tc);
    OCHX(522u, (unsigned int)X.rpm_rate);
    OCHX(524u, X.blim_x10);
    OCHX(526u, X.dev_ms);
    OCHX(528u, X.wu_lam);
    OCHX(530u, X.stft_act_ms);
    OCHX(532u, X.kstr);
    /* 494 is the updater's ERDONE too (hcupd711.h HC_UPD_OCH_ERDONE: hc_update
       waits on it before each 64 KiB): purge publishes only while the engine
       turns, the updater only while it stands (hcknock711.c, 478..491) */
    if (trg_rpm != 0u) OCHX(494u, X.purge_x10);   /* purgeDuty, 0.1 % */
}

void far hc_x_service(unsigned int now_ms)
{
    unsigned int ms;
    unsigned char i;

    ms = X.have_ms ? (unsigned int)(now_ms - X.last_ms) : 0u;
    X.last_ms = now_ms;
    X.have_ms = 1u;
    X.acc_ms = sat_add(X.acc_ms, ms);
    if (X.acc_ms < STEP_MS) return;
    ms = X.acc_ms;
    X.acc_ms = 0u;
    if (ms > 200u) ms = 200u;

    safety_step(ms);
    traction_step(ms);
    purge_step(ms);

    /* knock adaptation gives back KADAPT_DECAY (0.1 deg/min) */
    if (u8v(CFG_U_KADAPT_DECAY) != 0u && trg_rpm != 0u) {
        /* centiseconds per 0.25 deg at raw x 0.1 deg/min */
        unsigned int per = (unsigned int)(15000u / u8v(CFG_U_KADAPT_DECAY));
        X.kad_ms = sat_add(X.kad_ms, (unsigned int)(ms / 10u));
        if (X.kad_ms >= per) {
            X.kad_ms = 0u;
            for (i = 0u; i < 16u; i++) if (X.kad[i]) X.kad[i]--;
        }
    }
    publish();
}

/* ============================================ the runtime pass (hc_ec_pre) */
void far hc_x_pre(unsigned int rpm, unsigned int dt_ms)
{
    /* cranking clock and revolutions since sync */
    /* the clock runs only while the engine TURNS under cranking:
       eng_cranking is also 1 at standstill with the key on (bench
       2026-11-03: the hold had expired before the first tooth) */
    if (rpm == 0u) {
        X.crank_ms = 0u;
        X.revs_x100 = 0u;
        X.post_ms = 0xFFFFu;            /* no start window at standstill */
    } else if (eng_cranking) {
        X.post_ms = 0u;                 /* the window starts at the exit */
        X.crank_ms = sat_add(X.crank_ms, dt_ms);
        /* rpm x ms / 600 = revolutions x 100 */
        X.revs_x100 = sat_add(X.revs_x100,
                              DIV32U((unsigned long)(unsigned int)rpm * dt_ms, 600u));
    } else {
        X.post_ms = sat_add(X.post_ms, dt_ms);
    }
    /* closed loop active this long (lean lockout) */
    X.stft_act_ms = (HC_EC.stft_state == EC_STFT_ACTIVE)
                  ? sat_add(X.stft_act_ms, dt_ms) : 0u;
    /* the fuel-cut fade back in (restore), see hc_x_dfco() */
    if (!X.dfco_was) {
        X.rest_ms = sat_add(X.rest_ms, dt_ms);
    }
    /* the overrun-cut fade and restore as one factor */
    {
        unsigned int rt = (unsigned int)(u8v(CFG_U_DFCO_REST_T) * 10u);
        unsigned int pm = X.dfco_pm;
        if (!X.dfco_was && rt != 0u && X.rest_ms < rt) {
            unsigned int add = (unsigned int)(u8v(CFG_U_DFCO_REST_ADD) * 10u);
            unsigned int f = DIV32U((unsigned long)(unsigned int)X.rest_ms * 1000u, rt);
            /* fuel ramps 0 -> 100 % with the extra decaying to 0 */
            pm = (unsigned int)(f + DIV32U((unsigned long)(unsigned int)add * (unsigned int)(1000u - f), 1000u));
        } else if (!X.dfco_was) {
            pm = 1000u;
        }
        X.fuel_pm = pm;
    }
    /* warm-up lambda */
    X.wu_lam = 0u;
    if (u8v(CFG_U_WU_LAM_ON) == 1u && clt_ok()) {
        unsigned int v16 = curve16ax(CFG_U_WU_LAM_CLT, CFG_U_WU_LAM_VAL, 6u,
                                     eng_clt_dc);
        /* raw x 0.005 + 0.700 -> x1000: raw x 5 + 700 */
        X.wu_lam = (unsigned int)(700u + DIV32U((unsigned long)(unsigned int)v16 * 5u, 16u));
    }
}

/* ================================================================ 2 idle == */
int far hc_x_idle_timing(int p_x10, unsigned char closed, unsigned int target,
                         unsigned int ms)
{
    int mn = (int)hc_cal_u16(CFG_U_IDLE_TIM_MIN);
    int mx = (int)hc_cal_u16(CFG_U_IDLE_TIM_MAX);
    unsigned int ki = u8v(CFG_U_IDLE_IGN_KI);
    int out;

    if (closed) {
        if (ki != 0u && trg_rpm != 0u) {
            /* d(i) = ki x err/100 x ms, 0.1 deg x1000: ki 0.1 deg/s per 100 rpm */
            /* 0.1 deg x10000 per step: ki x err/10 x ms */
            unsigned int e = (target > trg_rpm) ? (unsigned int)(target - trg_rpm)
                                                : (unsigned int)(trg_rpm - target);
            int k;
            if (e > 500u) e = 500u;
            k = (int)(ki * (e / 10u));                       /* <= 12750 */
            if (target < trg_rpm) k = -k;
            X.ign_i += (long)k * (int)ms;
        }
        /* the integral never carries the sum past the window */
        {
            long hi = (long)(int)(mx - p_x10) * (int)10000;
            long lo = (long)(int)(mn - p_x10) * (int)10000;
            if (X.ign_i > hi) X.ign_i = hi;
            if (X.ign_i < lo) X.ign_i = lo;
        }
        out = (int)(p_x10 + ldivs(X.ign_i, 10000u));
        X.ign_from = out;
        X.fade_ms = 0u;
    } else {
        unsigned int ft = (unsigned int)(u8v(CFG_U_IDLE_IGN_FADE) * 10u);
        X.ign_i = 0L;
        X.fade_ms = sat_add(X.fade_ms, ms);
        if (ft == 0u || X.fade_ms >= ft || X.ign_from == 0) {
            out = 0;
            X.ign_from = 0;
        } else {
            unsigned int left = (unsigned int)(ft - X.fade_ms);
            int a = X.ign_from;
            unsigned int m = (unsigned int)(a < 0 ? -a : a);
            int v = (int)DIV32U((unsigned long)(unsigned int)m * left, ft);
            out = (a < 0) ? -v : v;
        }
        if (p_x10 != 0) out = p_x10;     /* the core still drives it (soft entry) */
    }
    if (out > mx) out = mx;
    if (out < mn) out = mn;
    X.closed_last = closed;
    X.ign_out = out;
    return out;
}

/* A NEAR POINT TABLE {x0, v0, x1, v1, ...} (x rising), clamped at both ends,
   integer results exactly as the hand-written segments it replaced
   (2026-12-12, -FCODE for the idle fixes) */
static unsigned int walk(const unsigned int near *p, unsigned char n,
                         unsigned int x)
{
    unsigned char i;
    if (x <= p[0]) return p[1];
    for (i = 2u; i < n; i += 2u) {
        if (x < p[i]) {
            unsigned int a = p[i - 1u], b = p[i + 1u];
            unsigned int d = DIV32U((unsigned long)(unsigned int)(x - p[i - 2u])
                                    * (unsigned int)(b >= a ? b - a : a - b),
                                    (unsigned int)(p[i] - p[i - 2u]));
            return (b >= a) ? (unsigned int)(a + d) : (unsigned int)(a - d);
        }
    }
    return p[n - 1u];
}

/* Bosch DMLLNGEZ (fall rpm/s) and GFDLDN (rpm under target), per mille */
static const unsigned int near ca_fall[6] = { 150u, 0u, 250u, 500u, 400u, 1000u };
static const unsigned int near ca_dns[8] = { 30u, 0u, 50u, 980u, 100u, 500u, 200u, 0u };

unsigned int far hc_x_idle_air(unsigned int floor_x10, unsigned int target,
                               unsigned char released, unsigned char closed,
                               unsigned int ms)
{
    unsigned int rpm = trg_rpm;
    unsigned char ac = (unsigned char)(hc_aux_idle_up_x10() != 0u
                                       || hc_aux_idle_rpm() != 0u);
    long v;
    unsigned char i;

    if (rpm == 0u || eng_cranking) {
        X.corr_x100 = 0;
        X.kick_x10 = 0u;
        X.kick_done = 0u;
        X.stall_x10 = 0u;
        return floor_x10;
    }
    /* ---- throttle correctors: the spark has used its window ---- */
    {
        unsigned int thr = u8v(CFG_U_IDLE_CORR_THR);
        int mn = (int)hc_cal_u16(CFG_U_IDLE_TIM_MIN);
        int mx = (int)hc_cal_u16(CFG_U_IDLE_TIM_MAX);
        int cmax = (int)(u8v(CFG_U_IDLE_CORR_MAX) * 10u);      /* 0.01 % */
        if (thr != 0u && closed) {
            X.corr_ms = sat_add(X.corr_ms, ms);
            if (X.corr_ms >= (unsigned int)(u8v(CFG_U_IDLE_CORR_PER) * 10u)) {
                int st = (int)u8v(CFG_U_IDLE_CORR_STEP);
                X.corr_ms = 0u;
                /* at the advance end: the engine wants air */
                if (mx > 0 && (long)(int)X.ign_out * (int)100 >= (long)(int)mx * (int)thr) {
                    X.corr_x100 = (int)(X.corr_x100 + st);
                } else if (mn < 0 && (long)(int)X.ign_out * (int)100 <= (long)(int)mn * (int)thr) {
                    X.corr_x100 = (int)(X.corr_x100 - st);
                }
                if (X.corr_x100 > cmax) X.corr_x100 = cmax;
                if (X.corr_x100 < -cmax) X.corr_x100 = -cmax;
            }
        } else if (thr == 0u) {
            X.corr_x100 = 0;
        }
    }
    /* ---- one-shot kicks on an rpm drop, taken back above target ---- */
    if (rpm >= (unsigned int)(target + u8v(CFG_U_IDLE_KICK_RESET) * 10u)) {
        X.kick_x10 = 0u;
        X.kick_done = 0u;
    } else if (released && rpm < target) {
        unsigned int drop = (unsigned int)(target - rpm);
        unsigned char m = 1u;
        for (i = 0u; i < 3u; i++) {
            unsigned int d = (unsigned int)(u8v(CFG_U_IDLE_KICK_DROP + i) * 10u);
            if (d != 0u && drop >= d && !(X.kick_done & m)) {
                X.kick_done |= m;
                X.kick_x10 = (unsigned int)(X.kick_x10 + u8v(CFG_U_IDLE_KICK_STEP + i));
            }
            m = (unsigned char)(m << 1);
        }
    }
    /* ---- adaptation: warm, settled, closed: learn the trim + corrector ---- */
    {
        unsigned int rate = u8v(CFG_U_IDLE_ADAPT_RATE);           /* 0.01 %/s */
        int amax = (int)(u8v(CFG_U_IDLE_ADAPT_MAX) * 10u);        /* 0.01 %   */
        int want = (int)(hc_idl.trim_x10 * 10 + X.corr_x100);
        if (rate != 0u && closed && released && clt_ok()
            && eng_clt_dc >= hc_cal_u16(CFG_U_IDLE_ADAPT_CLT)
            && udiff(rpm, target) < 50u) {
            X.adapt_ms = sat_add(X.adapt_ms, ms);
            if (X.adapt_ms >= 1000u) {
                int cur = X.idle_adapt[ac];
                X.adapt_ms = 0u;
                if (want > 0 && cur < amax) cur = (int)(cur + (int)rate);
                else if (want < 0 && cur > -amax) cur = (int)(cur - (int)rate);
                if (cur > amax) cur = amax;
                if (cur < -amax) cur = -amax;
                X.idle_adapt[ac] = cur;
            }
        }
        if (amax == 0) X.idle_adapt[ac] = 0;
    }
    /* ---- anti-stall ---- */
    X.stall_x10 = 0u;
    if (u8v(CFG_U_STALL_RPM) != 0u) {
        unsigned int lim = (unsigned int)(u8v(CFG_U_STALL_RPM) * 10u);
        if (target > lim && rpm < (unsigned int)(target - lim)) {
            unsigned int s = (unsigned int)(target - lim - rpm);
            unsigned int add, mx;
            if (s > 2000u) s = 2000u;
            add = DIV32U((unsigned long)(unsigned int)s * u8v(CFG_U_STALL_GAIN), 100u);
            mx = u8v(CFG_U_STALL_MAX);
            X.stall_x10 = (add > mx) ? mx : add;
        }
    }
    /* ---- THE CATCH AIR: Bosch's idle D part on the air path (2026-12-09).
       1.8T ME7.5 X505P %LLRRM: dmllrdl = DMLLNGEZ(ngasf) x GFDLDN(dns),
       dns = target - rpm. DMLLNGEZ: 0 at a fall of 150 rpm/s, 2.0 % at
       250, 4.0 % at 400 and more; GFDLDN: 0 at dns <= 30, 0.98 at 50, 0.5
       at 100, 0 at >= 200. ZKLLRD 0.02 s (the D decays in one step), so
       it is the product itself; ngasf is filtered over ~50 ms, as
       X.rpm_rate. Bosch adds torque; here idleDAirX10 is the throttle at
       full strength. Pedal released only. Shown with the anti-stall. ---- */
    if (released && u8v(CFG_U_IDLE_DAIR) != 0u && rpm < target
        && X.rpm_rate < -150) {
        unsigned int wr = walk(ca_fall, 6u, (unsigned int)(-X.rpm_rate));
        unsigned int wd = walk(ca_dns, 8u, (unsigned int)(target - rpm));
        X.stall_x10 = (unsigned int)(X.stall_x10
            + DIV32U((unsigned long)DIV32U((unsigned long)u8v(CFG_U_IDLE_DAIR) * wr, 1000u) * wd, 1000u));
    }
    v = (long)floor_x10 + (long)(X.corr_x100 / 10) + (long)(X.idle_adapt[ac] / 10)
      + (long)X.kick_x10 + (long)X.stall_x10;
    if (v < 0L) v = 0L;
    if (v > 1000L) v = 1000L;
    /* ---- the overrun cap: pedal released, well above idle ---- */
    if (released && any_set(CFG_U_DBWO_MAX, 4u)
        && rpm > (unsigned int)(target + 300u)) {
        unsigned int cap = DIV32U((unsigned long)(unsigned int)curve8(CFG_U_DBWO_RPM_AX, CFG_U_DBWO_MAX,
                                                        4u, rpm, 100u), 16u);
        if (cap != 0u && (unsigned int)v > cap) v = (long)cap;
    }
    return (unsigned int)v;
}

/* THE RESUME LIFT (2026-12-09): Bosch 1.8T X505P %BBSAWE NWENG - the
   resume rpm rises with the rate the rpm falls (ngfil): +0 at 800 rpm/s,
   +160 at 1000, +240 at 1200, +400 at 2000, +440 at 3000 (of 440).
   dfcoResumeLift is the lift at 3000 rpm/s and more. */
/* fall rpm/s -> share of the lift (per mille), the points above (a table
   walk since 2026-12-12: -FCODE for the idle fixes, the same numbers) */
static const unsigned int near rl_pt[10] = {
    800u, 0u, 1000u, 364u, 1200u, 545u, 2000u, 909u, 3000u, 1000u };
unsigned int far hc_x_resume_lift(void)
{
    unsigned int lift = (unsigned int)(u8v(CFG_U_DFCO_WE_LIFT) * 10u);
    if (lift == 0u || X.rpm_rate > -800) return 0u;
    return (unsigned int)DIV32U((unsigned long)lift
                                * walk(rl_pt, 10u, (unsigned int)(-X.rpm_rate)), 1000u);
}

/* ============================================================ 3 starting == */
unsigned int far hc_x_crank_fuel(unsigned int mg_x10)
{
    unsigned int pct = 100u;
    unsigned int hold = (unsigned int)(u8v(CFG_U_CRANK_HOLD) * 100u);
    unsigned int dec = (unsigned int)(u8v(CFG_U_CRANK_DECAY) * 100u);
    unsigned int flo = u8v(CFG_U_CRANK_FLOOR);
    unsigned long m;

    if (hold != 0u && X.crank_ms > hold) {
        unsigned int t = (unsigned int)(X.crank_ms - hold);
        if (flo < 10u || flo > 100u) flo = 100u;
        if (dec == 0u || t >= dec) {
            pct = flo;
        } else {
            pct = (unsigned int)(100u - DIV32U((unsigned long)(unsigned int)(100u - flo) * t, dec));
        }
    }
    if (u8v(CFG_U_FIRST_REVS_ADD) != 0u
        && X.revs_x100 < (unsigned int)(u8v(CFG_U_FIRST_REVS_N) * 100u)) {
        pct = (unsigned int)(pct + u8v(CFG_U_FIRST_REVS_ADD));
    }
    X.crank_pct = pct;
    if (pct > 300u) pct = 300u;
    m = (unsigned long)(unsigned int)mg_x10 * pct;
    if (m > 6553500uL) m = 6553500uL;
    return DIV32U(m, 100u);
}

/* BACK TO CRANKING INSIDE THE START WINDOW (2026-12-06, the 018DC car's cold
   starts of 4 and 6 Dec): the first fire flared to 450-486 rpm, above
   crankRpmMax + 100, so the engine left cranking; it fell back to 170-380
   rpm and the starter turned it for ~3 s IN RUN MODE (21.5 deg, half the
   crank fuel) - one start died. The normal return (hcengine.c,
   ENG_RESTART_RPM, Bosch NNSTA 160 rpm) stays as it is for a RUNNING
   engine: an idle dip below crankRpmMax must not get cranking fuel (the
   28.11 hunting). Only within crankBackWin after the exit does a fall
   below crankRpmMax mean "not yet started". 0 = off (the old behaviour).
   The crank clock (crank_ms) keeps running, so the cranking fuel resumes
   its hold/decay where it was - not a fresh full prime. */
unsigned char far hc_x_crank_back(unsigned int rpm, unsigned int crank_max)
{
    unsigned int win = (unsigned int)(u8v(CFG_U_CRANK_BACK_WIN) * 100u);
    return (unsigned char)(win != 0u && rpm != 0u && rpm < crank_max
                           && X.post_ms < win);
}

/* TIP-IN (2026-12-06, the 018DC car: "the engine hangs first, then revs" on
   a sharp pedal, and jerks after a gear change). Sequential injection ends
   440 deg before the firing TDC - the valve is shut - so the cylinders whose
   fuel is already in the port when the plate snaps open take the new air
   with the old fuel: lambda 1.07-1.53 in the first row (1.8-4.4 after a
   fuel cut), rpm dipping 913 -> 789 at idle. Acceleration enrichment rides
   the NEXT injections and cannot reach those cylinders; and it was computed
   from a 130 ms filtered throttle position in the main loop.
   Called by the throttle slot (5 ms) after a step, with the throttle TARGET
   - it leads the plate by the controller's lag and the plate's travel.
   1) the target's rate (rising only), the peak kept for accel_service()
      (accelFromTarget);
   2) THE BOSCH LATE SHOT (2026-12-09, %ACIFI "Nachspritzer", 1.8T ME7.5
      FR): whenever the cycle's open time has grown, the planner is asked
      to compare it, per cylinder between its injection and intake-valve
      closing, with what that cylinder was given (HCX.ti_given) and to
      inject the difference (x lateShotPct) at once if it is at least
      lateShotMinUs (Bosch DTIABS 0.2 ms). The size is the FUEL the
      cylinder misses - the throttle-rate trigger before it (tipinRate) did
      not fire on a 3 -> 10 % step at idle that triples the air (car logs
      4 + 6 Dec: 30 of 36 such presses lean, lambda 1.08-1.38). */
void far hc_x_tipin(unsigned int tgt_x10, unsigned int now_ms)
{
    unsigned int el = (unsigned int)(now_ms - X.tip_ms);
    unsigned int r;
    int d;

    if (el == 0u) return;
    d = (int)tgt_x10 - (int)X.tip_last;
    X.tip_last = tgt_x10;
    X.tip_ms = now_ms;
    if (el > 100u || d <= 0) return;          /* stale previous step, or closing */
    /* 0.1 %/s = d (0.1 %) x 1000 / el (ms); the 32:16 divide only with a
       16-bit quotient */
    if ((unsigned long)(unsigned int)d * 1000uL >= (unsigned long)el * 65535uL) {
        r = 65535u;
    } else {
        r = DIV32U((unsigned long)(unsigned int)d * 1000uL, el);
    }
    if (r > X.ae_peak) X.ae_peak = r;
}

/* The late-shot request (above, 2): called with the cycle's open time after
   every fuel calculation. The planner does the per-cylinder comparison. */
void far hc_x_lateshot(unsigned int ti_us, unsigned int now_ms)
{
    /* the planner is asked only when the open time has grown by the
       minimum since the last request (or its lowest since): no planner
       run for every microsecond of noise */
    unsigned int mn = (unsigned int)(u8v(CFG_U_AE_NSP_MIN) * 10u);
    if (mn < 100u) mn = 100u;
    if (u8v(CFG_U_AE_NSP_PCT) == 0u || trg_rpm == 0u || eng_cranking
        || ti_us < X.ae_req_ti || hc_idle_released()) {   /* (hc_x_accel) */
        X.ae_req_ti = ti_us;
        return;
    }
    if ((unsigned int)(ti_us - X.ae_req_ti) < mn) return;
    X.ae_req_ti = ti_us;
    X.ae_req = 1u;
    X.ae_req_ms = now_ms;
    TGT_PLAN_IR = 1;                          /* the planner compares now */
}

unsigned int far hc_x_ae_rate(void)
{
    unsigned int r;
    if (u8v(CFG_U_AE_FROM_TGT) == 0u) return 0xFFFFu;
    r = X.ae_peak;
    X.ae_peak = 0u;
    return r;
}

/* ACCELERATION ENRICHMENT (moved verbatim in behaviour from hcengine.c
   accel_service(), 2026-12-06 - NCODE kept its reserve for the K-line updater).
   A shot of fuel proportional to how fast the plate is opening, decaying
   away; scaled by the warm-up factor. The rate and the decay are per REAL
   10 ms step (n10): the main loop calls this every 10..60 ms. accelFromTarget:
   the throttle TARGET's peak rate from the 5 ms slot replaces the filtered
   position's. 16-bit arithmetic only (far code, no ?C_ helpers). */
void far hc_x_accel(void)
{
    unsigned int now = T7, n10, thresh, gain, decay, r;
    int d;

    if ((unsigned int)(now - X.acc_mark) < (unsigned int)US_TO_TICKS(10000u)) return;
    n10 = (unsigned int)((unsigned int)(now - X.acc_mark)
                         / (unsigned int)US_TO_TICKS(10000u));
    if (n10 == 0u) n10 = 1u;
    X.acc_mark = now;
    d = (int)eng_tps_x10 - (int)X.acc_last_tps;
    X.acc_last_tps = eng_tps_x10;
    if (eng_sensor_err & ENG_ERR_TPS1) d = 0;     /* no AE from an invalid TPS */
    if (d > 300) d = 300;
    if (d < -300) d = -300;
    eng_tps_rate = (int)((d * 100) / (int)n10);
    r = hc_x_ae_rate();
    if (r != 0xFFFFu) eng_tps_rate = (int)((r > 30000u) ? 30000u : r);
    thresh = hc_cal_u16(CAL_ACCEL_THRESH_X10);
    gain = hc_cal_u16(CAL_ACCEL_GAIN);
    decay = hc_cal_u16(CAL_ACCEL_DECAY_MS);
    if (decay < 10u) decay = 10u;
    /* NO SHOT WHILE ONLY THE IDLE CONTROL MOVES THE THROTTLE (2026-12-12,
       018DC car 11 Dec): its catch reopening 0.1 -> 9 % was fuelled as a
       tip-in and every dip came out rich (lambda 0.73..0.93). A cable
       throttle's idle valve never moves the TPS either. */
    if (gain != 0u && eng_tps_rate > (int)thresh && !hc_idle_released()) {
        /* gain is microseconds per 1 %/s, the rate in 0.1 %/s */
        unsigned long p = (unsigned long)(unsigned int)(eng_tps_rate - (int)thresh) * gain;
        unsigned int shot = (p >= 200000uL) ? 20000u : DIV32U(p, 10u);
        shot = DIV32U((unsigned long)shot * (unsigned int)eng_warmup_pct, 100u);
        if (shot > 20000u) shot = 20000u;
        if (shot > X.acc_shot_us) X.acc_shot_us = shot;
    } else if (X.acc_shot_us != 0u) {
        unsigned long p = (unsigned long)X.acc_shot_us * (unsigned int)(10u * n10);
        unsigned int step = (p >= (unsigned long)decay * 65535uL) ? 65535u : DIV32U(p, decay);
        if (step == 0u) step = 1u;
        X.acc_shot_us = (X.acc_shot_us > step) ? (unsigned int)(X.acc_shot_us - step) : 0u;
    }
    eng_accel_us = X.acc_shot_us;
}

unsigned int far hc_x_lambda(unsigned int lam_x1000)
{
    if (X.wu_lam != 0u && X.wu_lam < lam_x1000) return X.wu_lam;
    return lam_x1000;
}

/* ============================================================ 4 overrun == */
unsigned char far hc_x_dfco(unsigned char want, unsigned int dt_ms)
{
    unsigned int ct = (unsigned int)(u8v(CFG_U_DFCO_CUT_T) * 10u);

    if (want) {
        if (!X.dfco_was) X.dfco_pm = 1000u;   /* the cut begins */
        X.dfco_was = 1u;
        X.rest_ms = 0u;
        if (ct == 0u) {
            X.dfco_pm = 0u;
        } else {
            unsigned int step = DIV32U((unsigned long)(unsigned int)(dt_ms > ct ? ct : dt_ms) * 1000u, ct);
            X.dfco_pm = (X.dfco_pm > step) ? (unsigned int)(X.dfco_pm - step) : 0u;
        }
        X.fuel_pm = X.dfco_pm;
        X.dfco_hard = (unsigned char)(X.dfco_pm == 0u);
    } else {
        if (X.dfco_was) {
            /* the cut ends: restore from where the fade got to */
            X.rest_ms = X.dfco_hard ? 0u : 0xFFFFu;
            X.dfco_pm = 1000u;
        }
        X.dfco_was = 0u;
        X.dfco_hard = 0u;
    }
    return X.dfco_hard;
}

unsigned int far hc_x_fuel_pm(void)
{
    return X.fuel_pm;
}

unsigned char far hc_x_o2_sat(unsigned char bank, unsigned int lam,
                              unsigned int dt_ms)
{
    unsigned int sat = u8v(CFG_U_O2SAT_LAM);
    unsigned int rec;
    bank &= 1u;
    if (sat == 0u) {
        X.o2sat[bank] = 0u;
        return 0u;
    }
    sat = (unsigned int)(1000u + sat * 10u);
    rec = (unsigned int)(1000u + u8v(CFG_U_O2SAT_REC) * 10u);
    if (!X.o2sat[bank]) {
        /* only right after an overrun cut, below the throttle limit */
        if (HC_EC.since_dfco_ms < 5000u && lam > sat
            && eng_tps_x10 < (unsigned int)(u8v(CFG_U_O2SAT_TPS) * 10u)) {
            X.o2sat[bank] = 1u;
            X.o2rec_ms[bank] = 0u;
        }
    } else if (lam != 0u && lam < rec) {
        X.o2rec_ms[bank] = sat_add(X.o2rec_ms[bank], dt_ms);
        if (X.o2rec_ms[bank] >= (unsigned int)(u8v(CFG_U_O2SAT_T) * 100u))
            X.o2sat[bank] = 0u;
    } else {
        X.o2rec_ms[bank] = 0u;
    }
    return X.o2sat[bank];
}

unsigned char far hc_x_stft_lean_locked(void)
{
    unsigned int t = (unsigned int)(u8v(CFG_U_STFT_LEAN_LOCK) * 100u);
    return (unsigned char)(t != 0u && X.stft_act_ms < t);
}

/* P part, per mille of fuel: err_pm (lambda error per mille, + = lean) x
   Kp (0.01 %/%). */
int far hc_x_stft_p(unsigned char region, int err_pm)
{
    int kp = (int)u8v((unsigned int)(CFG_U_STFT_KP + (region & 3u)));
    if (kp == 0) return 0;
    if (err_pm > 300) err_pm = 300;
    if (err_pm < -300) err_pm = -300;
    if (err_pm < 0 && hc_x_stft_lean_locked()) return 0;
    return smuldiv(err_pm, (unsigned int)kp, 100u);
}

/* ============================================================== 5 knock == */
unsigned char far hc_x_knock_q(unsigned char level16, unsigned int rpm)
{
    unsigned char a, r, i;
    unsigned int lv;

    /* strength = window / quiet reference, x10 (level16 is x16) */
    lv = (unsigned int)(((unsigned int)level16 * 10u) >> 4);
    X.kstr = (unsigned char)((lv > 255u) ? 255u : lv);
    if (u8v(CFG_U_KAMP_ON) != 1u) return 0u;
    a = 0u;
    for (i = 0u; i < 4u; i++) if (lv >= u8v(CFG_U_KAMP_AX + i)) a = i;
    r = 0u;
    for (i = 0u; i < 4u; i++) if (rpm >= (unsigned int)(u8v(CFG_U_KAMP_RPM_AX + i) * 100u)) r = i;
    return (unsigned char)u8v((unsigned int)(CFG_U_KAMP_MAP + a * 4u + r));
}

static unsigned char kad_index(void)
{
    unsigned char r = 0u, l = 0u, i;
    unsigned int load = (unsigned int)(eng_rl_x10 / 10u);
    for (i = 0u; i < 4u; i++) if (trg_rpm >= (unsigned int)(u8v(CFG_U_KAMP_RPM_AX + i) * 100u)) r = i;
    for (i = 0u; i < 4u; i++) if (load >= (unsigned int)(u8v(CFG_U_KADAPT_LOAD_AX + i) * 2u)) l = i;
    return (unsigned char)(l * 4u + r);
}

void far hc_x_knock_learn(unsigned char q, unsigned char ncyl)
{
    unsigned char c, mx, add;
    unsigned int n;

    if (u8v(CFG_U_KADAPT_MODE) == 0u || !clt_ok()) return;
    if (ncyl < (unsigned char)(u8v(CFG_U_KADAPT_CYL) ? u8v(CFG_U_KADAPT_CYL) : 1u)) return;
    c = kad_index();
    X.kad_cell = c;
    add = (unsigned char)DIV32U((unsigned long)(unsigned int)q * u8v(CFG_U_KADAPT_ATTACK) + 50u, 100u);
    if (add == 0u) add = 1u;
    mx = (unsigned char)u8v(CFG_U_KADAPT_MAX);
    n = (unsigned int)(X.kad[c] + add);
    X.kad[c] = (unsigned char)((n > mx) ? mx : n);
    X.kad_ms = 0u;
}

/* =============================================================== spark == */
int far hc_x_spark(int a)
{
    /* the learned knock retard (learn+apply), all cylinders */
    if (u8v(CFG_U_KADAPT_MODE) == 2u) {
        unsigned char c = kad_index();
        X.kad_cell = c;
        a = (int)(a - (int)((X.kad[c] * 5u) >> 1));      /* q -> 0.1 deg */
    }
    if (X.tc) {
        a = (int)(a - (int)(u8v(CFG_U_TC_RETARD) * 10u));
    }
    /* the minimum advance - not under anti-lag / launch / flat shift, which
       retard on purpose */
    if (!HC_EC.als && !HC_EC.launch && !HC_EC.flat && trg_rpm != 0u
        && any_set(CFG_U_MINADV_VAL, 4u)) {
        int m = (int)(DIV32U((unsigned long)(unsigned int)curve8(CFG_U_MINADV_RPM_AX, CFG_U_MINADV_VAL,
                                                   4u, trg_rpm, 50u) * 5u, 16u)) - 200;
        if (a < m) a = m;
    }
    return a;
}

/* ============================================================== 6 boost == */
unsigned int far hc_x_boost_target(unsigned int tgt_x10)
{
    unsigned int lim = 0xFFFFu, v;

    if (!(eng_sensor_err & ENG_ERR_IAT) && any_set(CFG_U_BLIM_IAT, 4u)) {
        v = DIV32U((unsigned long)(unsigned int)curve16ax(CFG_U_BLIM_IAT_AX, CFG_U_BLIM_IAT, 4u,
                                            eng_iat_dc) * 20u, 16u);
        if (v != 0u && v < lim) lim = v;
    }
    if (clt_ok() && any_set(CFG_U_BLIM_CLT, 4u)) {
        v = DIV32U((unsigned long)(unsigned int)curve16ax(CFG_U_BLIM_CLT_AX, CFG_U_BLIM_CLT, 4u,
                                            eng_clt_dc) * 20u, 16u);
        if (v != 0u && v < lim) lim = v;
    }
    X.blim_x10 = (lim == 0xFFFFu) ? 0u : lim;
    if (tgt_x10 > lim) tgt_x10 = lim;
    /* KNOCK -> BOOST (2026-12-13, Bosch LDRLMX/FLDRRX: the mean knock
       retard lowers the boost): 0.1 deg x kPa/deg = 0.1 kPa (16 bits:
       the retard ceiling 63.75 deg x 50). ponytail: proportional, no own
       filter - it recovers as the retard does; add FLDRRX's long/short
       low-passes if the boost hunts. */
    v = (unsigned int)(hc_knock_mean_x10() * u8v(CFG_U_KBOOST_KPA));
    return (tgt_x10 > v) ? (unsigned int)(tgt_x10 - v) : 0u;
}

unsigned char far hc_x_boost_off(void)
{
    return (unsigned char)(X.limp_why != 0u);
}

/* FUEL BY BOOST PRESSURE (owner, 2026-12-12; hcconfig.h CFG_FUEL_PRESS_*):
   per mille on hc_ec_fuel's fuel, from the measured pressure on a u8 axis
   (2 kPa) and u8 values (1 %, 100 = 0). Off with the last breakpoint 0 (a
   page without it: all 0) or a failed pressure sensor. */
int far hc_x_press_fuel_pm(void)
{
    if (u8v(CFG_FUEL_PRESS_AX + 7u) == 0u || (eng_sensor_err & ENG_ERR_MAP)) return 0;
    /* curve8 returns x16: (v16 - 100 x 16) x 10 / 16 per mille */
    return smuldiv((int)curve8(CFG_FUEL_PRESS_AX, CFG_FUEL_PRESS_CORR, 8u,
                               eng_map_kpa_x10, 20u) - 1600, 5u, 8u);
}

void far hc_x_boost_ilim(long *integ100)
{
    long lo, hi;
    if (!any_set(CFG_U_BI_MIN, 6u) && !any_set(CFG_U_BI_MAX, 6u)) return;
    /* % -> duty x10 x100 */
    lo = -((long)(int)DIV32U((unsigned long)(unsigned int)curve8(CFG_U_BI_RPM_AX, CFG_U_BI_MIN, 6u,
                                                  trg_rpm, 100u) * 10u, 16u) * (int)100);
    hi = (long)(int)DIV32U((unsigned long)(unsigned int)curve8(CFG_U_BI_RPM_AX, CFG_U_BI_MAX, 6u,
                                                 trg_rpm, 100u) * 10u, 16u) * (int)100;
    if (*integ100 > hi) *integ100 = hi;
    if (*integ100 < lo) *integ100 = lo;
}

/* =========================================================== 8 throttle == */
unsigned int far hc_x_dbw_want(unsigned int want_x10)
{
    unsigned int cap;
    if (X.limp_why == 0u) return want_x10;
    cap = (unsigned int)(u8v(CFG_U_LIMP_THR) * 10u);
    if (cap == 0u) return want_x10;
    return (want_x10 > cap) ? cap : want_x10;
}

unsigned int far hc_x_dbw_slew(unsigned int prev_x10, unsigned int next_x10,
                               unsigned int step_ms)
{
    unsigned int lim, off;
    if (next_x10 == prev_x10) return next_x10;
    off = (next_x10 > prev_x10) ? CFG_U_DBWS_OPEN : CFG_U_DBWS_CLOSE;
    if (!any_set(off, 4u)) return next_x10;
    /* raw 0.1 %/10 ms -> 0.1 % per step: raw x step / 10 (x16 curve) */
    lim = DIV32U((unsigned long)(unsigned int)curve8(CFG_U_DBWS_AX, off, 4u,
                                       (unsigned int)(prev_x10 / 10u), 1u) * step_ms, 160u);
    if (lim == 0u) lim = 1u;
    if (next_x10 > prev_x10) {
        return (unsigned int)(next_x10 - prev_x10) > lim ? (unsigned int)(prev_x10 + lim) : next_x10;
    }
    return (unsigned int)(prev_x10 - next_x10) > lim ? (unsigned int)(prev_x10 - lim) : next_x10;
}

unsigned int far hc_x_dbw_gain(unsigned int pos_x10)
{
    unsigned int g;
    if (!any_set(CFG_U_DBWG_PCT, 4u)) return 100u;
    g = (unsigned int)(curve8(CFG_U_DBWG_AX, CFG_U_DBWG_PCT, 4u,
                              (unsigned int)(pos_x10 / 10u), 1u) >> 4);
    return (g == 0u) ? 100u : g;
}

/* AutoCal plausibility: 0 = every endpoint within the tolerance of what
   this body's sensors read, else 1..4 = the first one that is not. counts
   (10-bit, 5 V) vs 0.02 V: V x50 = counts x 250 / 1023. */
unsigned char far hc_x_etbcal_check(unsigned int t1c, unsigned int t1o,
                                    unsigned int t2c, unsigned int t2o)
{
    unsigned int tol = u8v(CFG_U_TPS_EXP_TOL);
    unsigned int m[4];
    unsigned char i;
    if (tol == 0u) return 0u;
    m[0] = t1c; m[1] = t1o; m[2] = t2c; m[3] = t2o;
    for (i = 0u; i < 4u; i++) {
        unsigned int e = u8v(CFG_U_TPS_EXP + i);
        unsigned int v;
        if (e == 0u) continue;                      /* not known: no check */
        if (m[i] > 1023u) m[i] = 1023u;
        v = DIV32U((unsigned long)(unsigned int)m[i] * 250u + 511u, 1023u);   /* 0.02 V */
        if (udiff(v, e) > tol) return (unsigned char)(i + 1u);
    }
    return 0u;
}

#if TGT_CRANK_T0IN
/* at 40 MHz in half steps, twice the result (75000 is past 16 bits) */
#if (TGT_TICKS_PER_MS_X10 * 6uL) > 65535uL
#define BLK_HALF 2u
#else
#define BLK_HALF 1u
#endif
#if (TGT_TICKS_PER_MS_X10 * 6uL / BLK_HALF) > 65535uL
#error "hc_x_blk_config: the 16-bit tooth-period steps overflow at this clock"
#endif
/* ======================================================================
 * CRANK TEETH COUNTED IN HARDWARE - the cold steps (crankBlock, 2026-12-07).
 * The T0 interrupt and the run's end stay with the decoder (hctrig_me711.c,
 * near); arming, the block sizes and the configuration live here (far: the
 * 018DC's near code is at its reserve). the maintainer's design notes
 * ====================================================================== */
unsigned char HC_C4FAR blk_en, HC_C4FAR blk_on, HC_C4FAR blk_kmax, HC_C4FAR blk_t0con;
unsigned int  HC_C4FAR blk_dt_on, HC_C4FAR blk_k, HC_C4FAR blk_end, HC_C4FAR blk_nxt;
unsigned int  HC_C4FAR blk_stop, HC_C4FAR blk_ph, HC_C4FAR blk_stop0;
unsigned int  HC_C4FAR trg_blk_blocks, HC_C4FAR trg_blk_runs, HC_C4FAR trg_blk_falls;
unsigned char HC_C4FAR trg_blk_cfg;

/* engine stopped (the decoder's geometry_read): the settings and what this
   wheel allows. ok = a gap, a whole-number tooth angle, the crank on CC15. */
void far hc_x_blk_config(unsigned char on, unsigned int rpm, unsigned char kmax,
                         unsigned int teeth, unsigned int real, unsigned char ok,
                         unsigned char rising, unsigned int ph_slot)
{
    unsigned int den;
    if (rpm == 0u) rpm = 3000u;
    if (rpm < 1000u) rpm = 1000u;          /* below it blocks gain nothing; keeps the steps 16-bit */
    if (kmax == 0u) kmax = 8u;
    if (kmax < 2u) kmax = 2u;
    if (kmax > (unsigned char)HC_CRANK_BLOCK_MAX) kmax = (unsigned char)HC_CRANK_BLOCK_MAX;
    blk_kmax = kmax;
    blk_en = (unsigned char)(on && ok && real > 8u && teeth != 0u);
    /* one tooth's period at `rpm`, in T1 ticks = TGT_TICKS_PER_MS_X10 * 6000
       / (teeth * rpm), in two exact 16-bit steps (no long division helper
       in far code): one revolution / 10 = TGT_TICKS_PER_MS_X10 * 6 / (rpm /
       100), then x 10 / teeth. 018DC 3000 rpm 60-2: 45000 / 30 = 1500 ->
       15000 / 60 = 250 ticks. rpm comes in whole hundreds (the field). */
    den = (unsigned int)(rpm / 100u);
    blk_dt_on = (den && teeth)
        ? (unsigned int)((unsigned int)((unsigned int)((unsigned int)(TGT_TICKS_PER_MS_X10 * 6uL / BLK_HALF) / den) * 10u / teeth) * BLK_HALF)
        : 0u;
    blk_stop0 = (real > 2u) ? (unsigned int)(real - 2u) : 0u;
    blk_stop = blk_stop0;
    blk_ph = ph_slot;
    /* T0I: 010 falling / 001 rising - the edge CC15 captures (stock
       T01CON 0x414A: falling, as its CC15); T0M counter, T0R run */
    blk_t0con = (unsigned char)(0x48u | (rising ? 1u : 2u));
    trg_blk_cfg = blk_en;
    if (!blk_en)
        T01CON = (unsigned int)((T01CON & 0xFF00u) | 0x0042u);   /* T0 a timer again */
}

/* the block from tooth `from`: up to blk_k teeth, ending AT the cam check
   tooth if it lies inside, never past blk_stop */
unsigned int far hc_x_blk_size(unsigned int from)
{
    unsigned int to = (unsigned int)(from + blk_k);
    if (from < blk_ph && blk_ph < to) to = blk_ph;
    if (to > blk_stop) to = blk_stop;
    return (to > from) ? (unsigned int)(to - from) : 0u;
}

/* the decoder's state the block step works on (hctrig_me711.c, near data) */
extern unsigned int  trg_prev1, trg_prev2, trg_good_teeth, trg_slot, trg_last_rot;
extern unsigned int  trg_pub_step, trg_min_edge_ticks, trg_g_real;
extern unsigned long trg_rev_ticks;
extern unsigned char hc_tlog_on;

/* back to every tooth: CC15's interrupt on (a stale request cleared - the
   capture register still holds the newest edge, which was just used), T0's
   off. T0 keeps counting; nothing reads it until the next run loads it. */
void far hc_x_blk_stop(void)
{
    T0IE = 0;
    T0IR = 0;
    if (blk_on) {
        CC15IR = 0;
        CC15IE = 1;
    }
    blk_on = 0u;
}

/* THE END OF A BLOCK (the decoder's T0 interrupt, CC15's level, t = the
   newest captured edge): count the teeth, check them against the last tooth
   time, move the decoder on, load the block after next. Returns the engine
   angle for the planner, or 0xFFFF when the count is not trusted (the
   caller withdraws the position). */
unsigned int far hc_x_blk_end(unsigned int t)
{
    unsigned int n, nt, dtot, avg, lim, rot, over, p1 = trg_prev1;
    unsigned char fix = 0u;

    /* edges T0 counted after the block's last one (a late interrupt): CC15
       then holds the newest of them, so they are taken with this block */
    over = (unsigned int)(T0 + blk_nxt);          /* T0 - (0 - blk_nxt) */
    n = (unsigned int)(blk_end + over - trg_tooth);
    dtot = (unsigned int)(t - trg_last_edge_t1);
    avg = (n != 0u && n <= 2u * HC_CRANK_BLOCK_MAX && p1) ? (unsigned int)(dtot / n) : 0u;
    lim = (unsigned int)(p1 >> 4);
    if (avg && ((unsigned int)(avg + lim) < p1 || avg > (unsigned int)(p1 + lim))) {
        /* ONE TOOTH TOO MANY OR TOO FEW IS A CORRECTION, NOT A LOSS
           (2026-12-10, 018DC car 2EDD79F7: 3 crank sync losses at 6400 and
           4367 rpm WOT, P0335 + MIL, felt as a cut; never without crankBlock.
           c167sim at 6400 rpm: one extra edge every 4th revolution = 15
           losses with blocks, 0 tooth by tooth; 3 % tooth jitter = 3 / 0).
           T0 counts every edge, a spike too; tooth by tooth the decoder
           drops it (trg_noise_edges), and at the gap a +/-1 count is a
           correction (B_fbm, CORTINC - crank_edge()). The same here: the
           count the time says when the hardware's is one off and the time
           fits (not in a run's first block: its reference is one tooth,
           jittered - the hardware's count stands), then every tooth again
           until a clean revolution - the gap checks the count as always. */
        fix = 1u;
        if (trg_prev2 == p1) {
            nt = (unsigned int)((unsigned int)(dtot + (p1 >> 1)) / p1);
            /* n >= 2: a block is never shorter, so nt >= 1 */
            if (n + 1u == nt || nt + 1u == n) { n = nt; avg = (unsigned int)(dtot / nt); }
        }
        lim = (unsigned int)(p1 >> 2);          /* more than ~1 tooth: lost */
    }
    if (!avg || (blk_nxt && over >= blk_nxt)    /* the next block also ended */
        || avg < trg_min_edge_ticks || (unsigned int)(avg + lim) < p1
        || avg > (unsigned int)(p1 + lim)
        || (unsigned int)(trg_tooth + n) > (unsigned int)(trg_g_real - 1u)) {
        return 0xFFFFu;
    }
    trg_teeth_seen = (unsigned int)(trg_teeth_seen + n);
    trg_last_edge_t1 = t; trg_last_dt = avg; trg_stall_state = 0;
    trg_rev_ticks += (unsigned long)dtot;
    trg_gap_detected = 0; trg_prev2 = avg; trg_prev1 = avg; trg_tooth_dt = avg;
    trg_good_teeth = (trg_good_teeth > (unsigned int)(0xFFFFu - n)) ? 0xFFFFu
                   : (unsigned int)(trg_good_teeth + n);
    trg_tooth = (unsigned int)(trg_tooth + n);
    trg_slot = (unsigned int)(trg_slot + n);
    rot = (unsigned int)(trg_last_rot + trg_pub_step * n);
    if (rot >= 3600u) { rot -= 3600u; trg_phase ^= 1u; }
    trg_last_rot = rot;
    if (trg_phase) rot += 3600u;
    trg_engine_deg_x10 = rot;
    if (trg_blk_blocks != 0xFFFFu) trg_blk_blocks++;
    /* the next block - or every tooth again */
    if (fix) {
        trg_good_teeth = 0u;                    /* no new run before a clean revolution */
        hc_x_blk_stop();
    } else if (blk_nxt && avg <= (unsigned int)(blk_dt_on + (blk_dt_on >> 3))
        && !hc_tlog_on && trg_state >= TRG_SYNC_CRANK) {
        blk_end = (unsigned int)(blk_end + blk_nxt);
        blk_nxt = hc_x_blk_size(blk_end);
        T0REL = (unsigned int)(0u - blk_nxt);
    } else {
        hc_x_blk_stop();
    }
    return rot;
}

/* An ordinary tooth (the decoder's fast path, CC15 level) whose checks
   passed (BLK_ARM): start a run of blocks after tooth `tooth`. dt is its
   period. The next edge is at least a tooth away, so T0 cannot count while
   it is loaded here. */
void far hc_x_blk_arm(unsigned int dt, unsigned int tooth)
{
    unsigned int k1, k2, kb;

    /* the planner wants a fresh position within ~3/4 of its walk period */
    kb = (unsigned int)((unsigned int)(HC_PLAN_PERIOD_TICKS * 3u / 4u) / dt);
    if (kb > blk_kmax) kb = blk_kmax;
    if (kb < 2u) return;
    blk_k = kb;
    /* THE RUN ENDS EARLIER AT HIGH RPM (2026-12-09, bench 7400 rpm with
       the car logger: 61 sync losses "extra edge" / "missing gap", 46
       overdwells; 6500 clean). The block's end interrupt can come late
       (higher levels: S5500, K-line, PEC); the teeth before the gap must
       still be taken one by one, so the run stops as many teeth earlier as
       fit in 400 us of lateness (7400 rpm 60-2: 3 more). Bosch moves every
       capture by PEC, so its block has no such lateness. */
    {
        unsigned int lat = (unsigned int)(TGT_TICKS_PER_MS_X10 / 25u) / dt;   /* 400 us */
        blk_stop = (blk_stop0 > lat) ? (unsigned int)(blk_stop0 - lat) : 0u;
    }
    k1 = hc_x_blk_size(tooth);
    if (k1 < 2u) return;
    k2 = hc_x_blk_size((unsigned int)(tooth + k1));
    if ((T01CON & 0x00FFu) != (unsigned int)blk_t0con)
        T01CON = (unsigned int)((T01CON & 0xFF00u) | (unsigned int)blk_t0con);
    T0 = (unsigned int)(0u - k1);
    T0REL = (unsigned int)(0u - k2);
    blk_end = (unsigned int)(tooth + k1);
    blk_nxt = k2;
    CC15IE = 0;
    T0IR = 0;
    T0IC = HC_IC(TGT_ILVL_CRANK, TGT_GLVL_CRANK);   /* CC15's level and group: never both enabled */
    blk_on = 1u;
    if (trg_blk_runs != 0xFFFFu) trg_blk_runs++;
}
#endif
