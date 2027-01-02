/*
 * hcknock711.c - the ME7.1.1 knock driver. See hcknock711.h for who
 * shares HC_KN711 and the maintainer's design notes for the evidence of every pin.
 *
 * FAR (FCODE), MOD167 MEDIUM with DEFINE(HC_FAR_BRIDGE): page reads through
 * hcfarinline.h, the scheduler snapshot through its far thunk. 16-bit
 * arithmetic only; every 32-bit product is divided by a 16-bit divisor with
 * the quotient bounded first (inline DIVLU, no ?C_ helper).
 *
 * THE CHAIN, one cylinder at a time:
 *   arm (main loop + serial yield) - the next cylinder's window opening, from
 *     the last planned tooth: engine angle of its TDC + knockWinStart, as a
 *     T7 time; the sensor select and gain for it on P3 (KSA1/KSA2, G0..G2)
 *     BEFORE the window opens (the OEM sets them at the previous close);
 *     CC16 = that time, compare mode 0, interrupt 11/0.
 *   CC16 ISR (hctrig_me711.c) - MF (P8.0) high, CC16 += length; then MF low.
 *   service (main loop only - it converts) - AN15 (KI) once, the strategy
 *     for that cylinder, the recovery clock, the retard per ignition slot the
 *     scheduler adds (ACTIVE only), the telemetry.
 * One window at a time: the next is armed only after this one is sampled.
 * A window whose opening is already past is not taken (counted, never
 * opened late); a window that never closes is aborted and counted.
 *
 * PINS (the ME7.1.1 schematic S1300, CC195): G0..G2 = P3.1..P3.3, KSA1 P3.4, KSA2 P3.7,
 * KSA3 P3.6, KTI P3.5, MF P8.0, KI AN15; BF0..BF3 = ASIC P1.12..15 (word 54
 * of the runtime frame, hcio711.c). The OEM port init [BIN seg8C:0DCC]
 * drives P3.1..P3.7 as push-pull outputs, LOW; HaniCore takes them only
 * while knockMode is not Off and releases them (inputs) otherwise.
 */
#include "hcfarbridge.h"
#include <reg167.h>
#include "hctarget.h"
#include "hcatomic.h"
#include "hcconfig.h"
#include "hc_config_generated.h"
#include "hcfarinline.h"
#include "hc_config_manager.h"
#include "hctrigger.h"
#include "hcengine.h"
#include "hcsched_dry.h"
#include "hcio711.h"
#include "hcknock711.h"
#include "hcxfn711.h"

/* THE ME7.5 DC (2026-11-29): no CC195 select pins on P3 - its knock chip is
   inside the CC650 bus ASIC (P3.7 is the fuel pump relay there and P3.5 the
   68HC05 monitor's FPW line: this driver never touches P3 on the DC). The
   window (MF = P8.0 on CC16) and KI (AN15, main ADC) are the Porsche's; the
   select, gain and band are CC650 registers. EXACT TARGET BINARY
   4B0906018DC (the maintainer's records):
     reg 0x30 bits 4..5  sensor select code, per sensor 0, 2, 1, 3
                         [0x023FFC..0x02402E, code map 0x07465E..0x074670]
     reg 0x32            gain code, the same 0,1,2,3,5,6,7 [0x81153F]
     reg 0x34            0x80 | band code [init 0x83 at 0x070A2A]; bits 4..6
                         are the TMCC650 test mux - never written here
   The stock sets select + gain for the next window after each close
   [0x023FC6..0x02402E]; this driver sets them when it arms that window.
   2026-12-01 (owner: knock ready to go): ACTIVE works on this board too -
   the tuner chooses it once a car log has set the thresholds; every base
   tune stays MONITOR. The BFB keeps knock OFF (nothing reversed). */
#if TGT_BOARD_VAG_ME75_DC && !TGT_BOARD_VAG_ME75_BFB
#define KN_DC 1
#define KN_CC650(reg) (*(unsigned char volatile huge *)(TGT_CC650_BASE + (reg)))
extern volatile unsigned char hccc650_kn30;   /* hccc650.c (HCASICSTART) */
extern volatile unsigned char hccc650_kn34;
#else
#define KN_DC 0
#endif
/* the zero test and all that rests on it (the KI zero taken off, the gain
   adapting per cylinder): the 018DC, and since 2026-12-30 the CC195 boards */
#define KN_ZT (KN_DC || TGT_DC_LINE)

#define KN HC_KN711
typedef char hc_kn_fits[(sizeof(hc_kn711_t) <= TGT_RAM_KNOCK_LIMIT) ? 1 : -1];

#define OCH2B ((unsigned char huge *)(TGT_EXTRAM_BASE + TGT_RAM_OCH2))
#define OCH2_BASE  1024u            /* TGT_OCH_SPLIT: OCH offset of OCH2B[0] */
#define OCHM ((unsigned char huge *)(TGT_EXTRAM_BASE + TGT_RAM_OCH))  /* < 1024 */

/* [BIN] band code per centre frequency (5,6,7,8,9,10,12,14,16 kHz) and the
   gain code per x2 step; the select code per sensor index [BIN 0x094690:
   C019..C01C = 3, 2, 0, 1]. */
static const unsigned char huge band_code[9] = { 8u, 10u, 11u, 12u, 6u, 0u, 2u, 3u, 4u };
static const unsigned char huge gain_code[7] = { 0u, 1u, 2u, 3u, 5u, 6u, 7u };
#if KN_DC
/* [4B0906018DC 0x07465E..0x074670: E3F1..E3F4 = 0, 2, 1, 3] */
static const unsigned char huge sel_code[4]  = { 0u, 2u, 1u, 3u };
#else
static const unsigned char huge sel_code[4]  = { 3u, 2u, 0u, 1u };
#endif

#define MIN_LEAD_TICKS  US_TO_TICKS(80u)     /* arm at least this far ahead   */
#define MAX_LEAD_TICKS  30000u               /* 24 ms: T7 compare horizon     */
#define STALE_TICKS     40000u               /* 32 ms without a close: abort  */
#define ADC_TMO_TICKS   US_TO_TICKS(3000u)   /* two ticks + a conversion */
extern volatile unsigned char hc_adc_ctl;    /* hcmain_me711.c adc_service() */
extern unsigned int adc_raw[];
#define ADC_KI_REQ  0x10u
#define ADC_KI_DONE 0x20u
/* the tick reads-modifies-writes the same byte: change it at the critical
   level (hcatomic.h, above the tick) */
#define KI_SET(m, v) do { unsigned int _p; HC_ATOMIC_ENTER(_p);             \
        hc_adc_ctl = (unsigned char)((hc_adc_ctl & ~(m)) | (v));            \
        HC_ATOMIC_EXIT(_p); } while (0)
#define DYN_TPS_RATE    500                  /* 50 %/s: threshold dynamics    */
/* THE DYNAMICS LAST, AND THE LOAD STARTS THEM TOO (2026-12-10, 018DC car):
   `dyn` was true only WHILE the throttle moved faster than 50 %/s. Under
   boost the noise grows for a second AFTER the pedal stops (the charge
   builds), and on a lift-off the pass ends before the noise settles: the
   car read 2.8..6x reference at 0.5..6 deg advance with 0..3 C intake air
   in the first second of every pull, and on lift-offs. Bosch KRDY keeps a
   dynamic phase after a load change. Here: a filling change of >= 5 % rl
   within 50 ms (100 %/s), or the throttle rate above, starts it, and it
   lasts DYN_HOLD_MS after the last such change. The steady threshold is
   untouched. */
#define DYN_RL_STEP_X10 50u                  /* 5.0 % rl ...                   */
#define DYN_RL_WIN_MS   50u                  /* ... within 50 ms               */
#define DYN_HOLD_MS     1000u
extern unsigned int hc_tick_ms;

/* ------------------------------------------------------------- pins -- */
static void p3_select(unsigned char gain, unsigned char sel, unsigned char zt)
{
#if KN_DC
    /* the CC650: the gain code whole into reg 0x32, the select code into
       reg 0x30 bits 4..5, bit 6 = the ZERO TEST (sensors off: the stock sets
       FDC2.6 = reg 0x30 bit 6 in its Nulltest branch, DC 0x023F34 /
       0x023F5C, and clears it at 0x023F70; bit 3 is the test pulse, never
       set here). The request byte first: the shadow refresh (CC27,
       hccc650.c) then writes the same 0x30, also if it runs between the two
       bus writes. */
    unsigned char r30 = (unsigned char)(((sel & 3u) << 4) | (zt ? 0x40u : 0u));
    hccc650_kn30 = r30;
    KN_CC650(0x32u) = (unsigned char)(gain & 7u);
    KN_CC650(0x30u) = r30;
#else
    unsigned int set = (unsigned int)((gain & 7u) << 1);
    /* the CC195's zero test: KSA3 (P3.6) high for the whole window. The
       stock sets it at the close before [0x094B16], reads KI in that window
       and takes the value as the offset [0x094A2C..], start value 0x25 * 4 =
       148 counts [0x0947C8], limited to 0x19..0x30 * 4 [0x09493C..] */
    if (zt) set |= 0x0040u;
    if (sel & 1u) set |= 0x0010u;           /* KSA1 P3.4 */
    if (sel & 2u) set |= 0x0080u;           /* KSA2 P3.7 */
    /* KTI (P3.5) stays LOW, KSA3 (P3.6) too but in a zero test: the OEM's
       idle levels. Two
       single-instruction ops: nothing else on P3 is touched. */
    P3 |= set;
    P3 &= (unsigned int)~(0x00FEu & ~set);
#endif
    KN.gain_code = (unsigned char)(gain & 7u);
    KN.sel_code = (unsigned char)(sel & 3u);
}

static void pins_take(void)
{
    CC16IC = 0u;
    P8 &= (unsigned int)~0x0001u;           /* MF low, then drive it */
    DP8 |= 0x0001u;
#if !KN_DC
    P3 &= (unsigned int)~0x00FEu;           /* OEM levels: all LOW */
    DP3 |= 0x00FEu;
#endif
    CCM4 &= 0xFFF0u;                        /* CC16: compare mode 0 on T7 */
    CCM4 |= 0x0004u;
    KN.pins_owned = 1u;
}

static void pins_release(void)
{
    CC16IC = 0u;
    CCM4 &= 0xFFF0u;
    P8 &= (unsigned int)~0x0001u;           /* value first, then direction */
    DP8 &= (unsigned int)~0x0001u;
#if KN_DC
    hccc650_kn30 = 0u;                      /* sensor 1, band 14 kHz: stock */
    hccc650_kn34 = 0u;
#else
    P3 &= (unsigned int)~0x00FEu;
    DP3 &= (unsigned int)~0x00FEu;
#endif
    KN.pins_owned = 0u;
    KN.st = KN_ST_IDLE;
}

/* -------------------------------------------------------------- math -- */
/* a * b / c with the quotient known to fit (callers bound it) */
static unsigned int muldiv(unsigned int a, unsigned int b, unsigned int c)
{
    return (unsigned int)((unsigned long)a * b / c);
}

static unsigned int lerp_u16(unsigned int x0, unsigned int x1, unsigned int v0,
                             unsigned int v1, unsigned int x)
{
    unsigned int span, d;
    if (x1 <= x0 || x <= x0) return v0;
    if (x >= x1) return v1;
    span = (unsigned int)(x1 - x0);
    d = (unsigned int)(x - x0);
    if (v1 >= v0) return (unsigned int)(v0 + muldiv((unsigned int)(v1 - v0), d, span));
    return (unsigned int)(v0 - muldiv((unsigned int)(v0 - v1), d, span));
}

/* THE WINDOW (2026-12-19): byte axes (rpm x50, load x2 % rl) and byte
   values in 0.75 deg - Bosch's own steps (KFMAKR / KEMLN). A byte curve
   at x, returned x16 so the interpolation keeps its fraction (<= 4080). */
static unsigned int curve_u8(unsigned int ax, unsigned char n, unsigned char mul,
                             unsigned int x, unsigned int val_off)
{
    unsigned char i;
    unsigned int a0 = (unsigned int)hc_cal_u8v(ax) * mul, a1;
    if (x <= a0) return (unsigned int)hc_cal_u8v(val_off) << 4;
    for (i = 1u; i < n; i++) {
        a1 = (unsigned int)hc_cal_u8v((unsigned int)(ax + i)) * mul;
        if (x < a1) {
            return lerp_u16(a0, a1,
                            (unsigned int)hc_cal_u8v((unsigned int)(val_off + i - 1u)) << 4,
                            (unsigned int)hc_cal_u8v((unsigned int)(val_off + i)) << 4, x);
        }
        a0 = a1;
    }
    return (unsigned int)hc_cal_u8v((unsigned int)(val_off + n - 1u)) << 4;
}

/* x16 of 0.75 deg -> 0.1 deg (v <= 4080: v * 15 fits 16 bits) */
#define KN_X16_TO_X10(v)  ((unsigned int)(((unsigned int)(v) * 15u) >> 5))

/* the window start: the rpm curve of each load row, then across the rows
   by load (Bosch KFMAKR is rpm x rl: the 018DC opens at 9 deg ATDC at
   50 % rl and at 33 at 130 % - the knock of a part-load engine comes
   earlier than the boosted one's). [load][rpm], 8 rpm x 4 load. */
static unsigned int win_start_x10(unsigned int rpm, unsigned int load)
{
    unsigned char j;
    unsigned int a0 = (unsigned int)hc_cal_u8(CFG_U_KNOCK_WIN_LOAD_AX) * 2u, a1, w;
    unsigned int v = curve_u8(CFG_U_KNOCK_RPM_AX, 8u, 50u, rpm, CFG_U_KNOCK_WIN_START);
    if (load > a0) {
        for (j = 1u; j < 4u; j++) {
            w = curve_u8(CFG_U_KNOCK_RPM_AX, 8u, 50u, rpm,
                         (unsigned int)(CFG_U_KNOCK_WIN_START + 8u * j));
            a1 = (unsigned int)hc_cal_u8v((unsigned int)(CFG_U_KNOCK_WIN_LOAD_AX + j)) * 2u;
            if (load < a1) {
                v = lerp_u16(a0, a1, v, w, load);
                break;
            }
            v = w;
            a0 = a1;
        }
    }
    return KN_X16_TO_X10(v);
}

/* ------------------------------------------------------ configuration -- */
static unsigned int cfg_rev;

static void cfg_load(void)
{
    unsigned char i, j, n;
    unsigned int t, c;
    unsigned char e;

    n = KN.geom_n;
    KN.cfg.cyls = (unsigned char)(n ? n : 1u);
    for (i = 0u; i < HCKNOCK_CYL; i++) {
        KN.cfg.sensor[i] = hc_cal_u8v((unsigned int)(CFG_U_KNOCK_SENSOR + i));
    }
    KN.cfg.rpm_min = hc_cal_u16(CFG_U_KNOCK_RPM_MIN);
    KN.cfg.load_min = hc_cal_u8(CFG_U_KNOCK_LOAD_MIN);
    t = hc_cal_u16(CFG_U_KNOCK_CLT_MIN);           /* 10*C + 10000 */
    if (t >= 10000u) {
        t = (unsigned int)((t - 10000u) / 10u);
        KN.cfg.clt_min = (signed char)(t > 127u ? 127 : (int)t);
    } else {
        t = (unsigned int)((10000u - t) / 10u);
        KN.cfg.clt_min = (signed char)(t > 128u ? -128 : -(int)t);
    }
    KN.cfg.tp = hc_cal_u8(CFG_U_KNOCK_TP);
    KN.cfg.tp_dyn = hc_cal_u8(CFG_U_KNOCK_TP_DYN);
    for (i = 0u; i < HCKNOCK_KEFN; i++) {
        KN.cfg.kef_rpm[i] = (unsigned int)hc_cal_u8v((unsigned int)(CFG_U_KNOCK_KEF_RPM + i)) * 50u;
        KN.cfg.kef16[i] = hc_cal_u8v((unsigned int)(CFG_U_KNOCK_KEF + i));
    }
    KN.cfg.kef_dyn16 = hc_cal_u8(CFG_U_KNOCK_KEF_DYN);
    KN.cfg.ref_init = hc_cal_u16(CFG_U_KNOCK_REF_INIT);
    KN.cfg.learn = hc_cal_u8(CFG_U_KNOCK_LEARN);
    KN.cfg.step_q = hc_cal_u8(CFG_U_KNOCK_STEP_Q);
    KN.cfg.max_q = hc_cal_u8(CFG_U_KNOCK_MAX_Q);
    KN.cfg.safe_q = hc_cal_u8(CFG_U_KNOCK_SAFE_Q);
    KN.cfg.reapply_ms = hc_cal_u16(CFG_U_KNOCK_REAPPLY_MS);
    KN.cfg.diag_rpm = hc_cal_u16(CFG_U_KNOCK_DIAG_RPM);
    KN.cfg.ref_min = hc_cal_u16(CFG_U_KNOCK_REF_MIN);
    KN.cfg.ref_max = hc_cal_u16(CFG_U_KNOCK_REF_MAX);
    KN.cfg.diag_n = hc_cal_u8(CFG_U_KNOCK_DIAG_N);
    KN.cfg.stop_n = hc_cal_u8(CFG_U_KNOCK_STOP_N);
    /* the page gain per sensor is the START step; it then adapts per
       cylinder (hcknock.c gain_adapt, Bosch KRKE) */
    /* only where the zero is taken off: an uncompensated zero would read as
       signal and step the gain down */
    KN.cfg.gain_auto = (unsigned char)(KN_ZT ? 1u : 0u);
    for (i = 0u; i < HCKNOCK_CYL; i++) {
        KN.cfg.gain0[i] = (unsigned char)(hc_cal_u8v((unsigned int)(CFG_U_KNOCK_GAIN
                                          + (KN.cfg.sensor[i] & 3u))) % 7u);
    }

    e = hcknock_check(&KN.cfg);
    if (!e && n == 0u) e = HCKNOCK_E_CYLS;          /* no engine described */
    if (!e && KN.cfg.max_q > 100u) e = HCKNOCK_E_RETARD;   /* <= 25.0 deg */
    if (!e && hc_cal_u8(CFG_U_KNOCK_BAND) > 8u) e = 8u;
    for (i = 0u; !e && i < 4u; i++) {
        if (hc_cal_u8v((unsigned int)(CFG_U_KNOCK_GAIN + i)) > 6u) e = 9u;
    }
    KN.cfg_err = e;

    /* the cylinder 360 deg away (its twin while the cycle is unknown) */
    c = KN.geom_cycle;
    for (i = 0u; i < 8u; i++) {
        KN.twin[i] = 0xFFu;
        if (i >= n || c != 7200u) continue;
        for (j = 0u; j < n; j++) {
            unsigned int d = (KN.geom_tdc[j] >= KN.geom_tdc[i])
                ? (unsigned int)(KN.geom_tdc[j] - KN.geom_tdc[i])
                : (unsigned int)(KN.geom_tdc[i] - KN.geom_tdc[j]);
            if (d >= 3550u && d <= 3650u) {
                KN.twin[i] = j;
            }
        }
    }
    KN.band_code = band_code[hc_cal_u8(CFG_U_KNOCK_BAND) > 8u ? 7u
                             : hc_cal_u8(CFG_U_KNOCK_BAND)];
    hcknock_reset(&KN.k, &KN.cfg);
    cfg_rev = hc_cfg_active_rev;
}

/* ----------------------------------------------------------- lifecycle -- */
void far hc_knock_init(void)
{
    unsigned int i;
    unsigned char huge *p = (unsigned char huge *)&KN;
    unsigned char huge *g0 = (unsigned char huge *)&KN.geom_n;
    unsigned char huge *g1 = (unsigned char huge *)&KN.snap_angle;
    /* ?C_INIT never runs and the SRAM keeps junk: zero everything EXCEPT the
       geometry, which the scheduler writes whenever it (re)builds its lists -
       possibly before this runs */
    for (i = 0u; i < (unsigned int)sizeof(hc_kn711_t); i++) {
        if (p + i >= g0 && p + i < g1) continue;
        p[i] = 0u;
    }
    /* OCH2 belongs to the 2026-09-29 channels (knock, VVT): cleared at every boot */
    for (i = 0u; i < (unsigned int)TGT_RAM_OCH2_LIMIT; i++) {
        OCH2B[i] = 0u;
    }
    KN.st = KN_ST_IDLE;
    KN.mode = KN_MODE_OFF;
    KN.why = KN_WHY_OFF;
    KN.zero = TGT_KNOCK_KI_ZERO;
    for (i = 0u; i < 7u; i++) KN.zero_g[i] = TGT_KNOCK_KI_ZERO;
    cfg_rev = 0xFFFFu;
    pins_release();
}

/* ------------------------------------------------------------- arming -- */
void far hc_knock_arm(void)
{
    unsigned int now1, now7, age, cyc, tooth, dt, best_lead, lead, a, da;
    unsigned char i, c, best, n;

    if (KN.mode == KN_MODE_OFF || KN.cfg_err || KN.st != KN_ST_IDLE) {
        return;
    }
    n = KN.geom_n;
    if (n == 0u || trg_state < TRG_SYNC_CRANK) {
        KN.why = KN_WHY_SYNC;
        return;
    }
    if (trg_rpm < KN.cfg.rpm_min || trg_rpm == 0u) {
        KN.why = KN_WHY_RPM;
        return;
    }
    hc_drysched_snap();
    if (!KN.snap_valid) {
        KN.why = KN_WHY_SYNC;
        return;
    }
    if (KN.snap_stamp != KN.stamp_seen) {
        KN.stamp_seen = KN.snap_stamp;
        KN.stamp_ms = KN.last_ms;
    } else if ((unsigned int)(KN.last_ms - KN.stamp_ms) > 20u) {
        KN.why = KN_WHY_SYNC;           /* no tooth for 20 ms: stopped */
        return;
    }
    now1 = T1;
    now7 = T7;
    cyc = KN.geom_cycle;
    tooth = KN.snap_tooth;
    dt = KN.snap_dt;
    if (cyc == 0u || tooth == 0u || dt == 0u) {
        return;
    }
    age = (unsigned int)(now1 - KN.snap_stamp);
    if (age >= MAX_LEAD_TICKS) {
        KN.why = KN_WHY_SYNC;           /* no tooth for 24 ms: not turning */
        return;
    }
    best = 0xFFu;
    best_lead = 0xFFFFu;
    for (i = 0u; i < n; i++) {
        c = (unsigned char)(KN.next + i);
        if (c >= n) c = (unsigned char)(c - n);
        a = (unsigned int)(KN.geom_tdc[c] + KN.win_start_x10);
        while (a >= cyc) a = (unsigned int)(a - cyc);
        da = (a >= KN.snap_angle) ? (unsigned int)(a - KN.snap_angle)
                                  : (unsigned int)(a + cyc - KN.snap_angle);
        /* ticks = da * dt / tooth, only if it fits the horizon */
        if ((unsigned long)da * dt >= (unsigned long)tooth * MAX_LEAD_TICKS) {
            continue;
        }
        lead = muldiv(da, dt, tooth);
        if (lead <= age || (unsigned int)(lead - age) < MIN_LEAD_TICKS) {
            continue;                   /* already past, or too close */
        }
        lead = (unsigned int)(lead - age);
        if (lead < best_lead) {
            best_lead = lead;
            best = c;
        }
    }
    if (best == 0xFFu) {
        KN.why = KN_WHY_LATE;
        if (KN.late != 0xFFFFu) KN.late++;
        return;
    }
    if ((unsigned long)KN.win_len_x10 * dt >= (unsigned long)tooth * MAX_LEAD_TICKS) {
        return;
    }
#if KN_ZT
    /* one zero test 16 windows after boot, then one every 255 (the stock:
       every ~255 working cycles, alternating with its test pulse) */
    KN.zt_win = 0u;
    KN.zt_cnt++;
    if (KN.zt_cnt >= ((KN.zero_n == 0u) ? 16u : 255u)) {
        KN.zt_cnt = 0u;
        KN.zt_win = 1u;
    }
#endif
    p3_select(gain_code[KN.k.vkr[best] % 7u], sel_code[KN.cfg.sensor[best] & 3u],
              KN.zt_win);
    KN.cyl = best;
    KN.len_ticks = muldiv(KN.win_len_x10, dt, tooth);
    if (KN.len_ticks < 10u) KN.len_ticks = 10u;
    KN.t_arm = now7;
    /* the elapsed part since now7 was read is inside MIN_LEAD */
    KN.st = KN_ST_ARMED;
    CC16 = (unsigned int)(now7 + best_lead);
    CC16IC = HC_IC(TGT_ILVL_KNOCK, TGT_GLVL_KNOCK);   /* IR clear, IE set */
    if (KN.windows != 0xFFFFu) KN.windows++;
    KN.next = (unsigned char)(best + 1u);
    if (KN.next >= n) KN.next = 0u;
    KN.why = KN_WHY_OK;
}

/* ------------------------------------------------------------ sampling -- */
static void sample(void)
{
    unsigned int ikr, rl;
    unsigned char cyl = KN.cyl, zt = KN.zt_win;   /* both before IDLE */
    hcknock_in_t in;
    int clt;

    /* the 1 ms tick owns the main ADC (hcmain_me711.c); KI is
       REQUESTED and read back from adc_raw[15] on a later pass. */
    if (!(hc_adc_ctl & (ADC_KI_REQ | ADC_KI_DONE))) {
        KI_SET(ADC_KI_REQ | ADC_KI_DONE, ADC_KI_REQ);
        KN.t_arm = T7;        /* the request time: t_arm is unused once CLOSED */
        return;
    }
    if (!(hc_adc_ctl & ADC_KI_DONE)) {
        if ((unsigned int)(T7 - KN.t_arm) >= ADC_TMO_TICKS) {
            KI_SET(ADC_KI_REQ | ADC_KI_DONE, 0u);
            KN.st = KN_ST_IDLE;
            KN.why = KN_WHY_ADC;
            if (KN.adc_fail != 0xFFFFu) KN.adc_fail++;
        }
        return;
    }
    KI_SET(ADC_KI_REQ | ADC_KI_DONE, 0u);
    ikr = (unsigned int)(adc_raw[15] & 0x03FFu);
    KN.st = KN_ST_IDLE;                 /* the next window may be armed */
    if (cyl >= 8u) {
        return;
    }
    if (zt) {
        /* a zero-test window measures the zero, never a combustion. The
           stock limits the reset value to 715 mV +- 220 mV (101..191) plus
           a bounded drift x window length (FR GGKS, DKROKMX): outside
           101..221 the reading is refused and the last zero stays */
        if (ikr >= 101u && ikr <= 221u) {
            KN.zero = ikr;
            KN.zero_g[KN.k.vkr[cyl] % 7u] = ikr;   /* the step it ran at */
            if (KN.zero_n != 0xFFFFu) KN.zero_n++;
        } else if (KN.zero_bad != 0xFFFFu) {
            KN.zero_bad++;
        }
        return;
    }
    KN.ikr[cyl] = ikr;
    if (KN.samples != 0xFFFFu) KN.samples++;
    /* the strategy sees the signal above the integrator's zero; the log
       keeps the raw reading (hctarget.h TGT_KNOCK_KI_ZERO) */
    {
        unsigned int z = KN.zero_g[KN.k.vkr[cyl] % 7u];
        in.ikr = (ikr > z) ? (unsigned int)(ikr - z) : 0u;
    }
    in.rpm = trg_rpm;
    rl = (unsigned int)(eng_rl_x10 / 10u);
    in.load = (unsigned char)(rl > 255u ? 255u : rl);
    clt = (eng_clt_dc >= 10000u) ? (int)((eng_clt_dc - 10000u) / 10u)
                                 : -(int)((10000u - eng_clt_dc) / 10u);
    if (eng_sensor_err & ENG_ERR_CLT) {
        clt = 90;      /* a failed coolant sensor must not switch knock
                          control OFF (its minimum coolant): taken as warm */
    }
    in.clt = (signed char)(clt > 127 ? 127 : (clt < -40 ? -40 : clt));
    {
        /* |a - b| >= S  <=>  (a - b + S - 1) > 2S - 2, unsigned */
        unsigned int now = hc_tick_ms, rlx = eng_rl_x10;
        unsigned char on = KN.dyn_on;
        if ((unsigned int)(eng_tps_rate + DYN_TPS_RATE) > 2u * DYN_TPS_RATE) {
            on = 2u;
        }
        if ((unsigned int)(now - KN.dyn_t) >= DYN_RL_WIN_MS) {
            if ((unsigned int)(rlx - KN.dyn_rl + DYN_RL_STEP_X10 - 1u)
                > 2u * DYN_RL_STEP_X10 - 2u) {
                on = 2u;
            }
            KN.dyn_rl = rlx;
            KN.dyn_t = now;
        }
        if (on == 2u) {
            KN.dyn_end = (unsigned int)(now + DYN_HOLD_MS);
            on = 1u;
        } else if (on && (int)(KN.dyn_end - now) <= 0) {
            on = 0u;
        }
        KN.dyn_on = on;
        in.dyn = on;
    }
    if (hcknock_ignition(&KN.k, &KN.cfg, cyl, &in)) {
        /* 2026-11-03 (hcxfn711.c): the retard by knock STRENGTH replaces the
           fixed step when it is larger, and a knock several cylinders share
           teaches the adaptation map */
        unsigned char q = hc_x_knock_q(KN.k.level16[cyl], in.rpm);
        unsigned char i, n = 0u;
        if (q > KN.cfg.step_q) {
            unsigned int r = (unsigned int)(KN.k.ret_q[cyl] + (unsigned char)(q - KN.cfg.step_q));
            KN.k.ret_q[cyl] = (unsigned char)((r > KN.cfg.max_q) ? KN.cfg.max_q : r);
        }
        for (i = 0u; i < KN.geom_n && i < HCKNOCK_CYL; i++) {
            if (KN.k.ret_q[i] != 0u) n++;
        }
        /* MONITOR moves no spark: the learned map (kadaptMode 2) would */
        if (KN.mode == KN_MODE_ACTIVE)
        hc_x_knock_learn(q > KN.cfg.step_q ? q : KN.cfg.step_q, n);
    }
}

/* cylinders whose knock retard is at least q (limp mode, hcxfn711.c) */
unsigned char far hc_knock_ncyl(unsigned char q)
{
    unsigned char i, n = 0u;
    if (KN.mode != KN_MODE_ACTIVE || q == 0u) return 0u;
    for (i = 0u; i < KN.geom_n && i < HCKNOCK_CYL; i++) {
        if (KN.k.ret_q[i] >= q) n++;
    }
    return n;
}

/* ------------------------------------------------- per-cylinder trim -- */
#define TRIM_MAX_X10  100     /* +-10.0 deg, the page field's range       */

static int trim_of(unsigned char i)
{
    int t = (int)HCFB_PAGE[CFG_U_IGN_TRIM + i] - 128;   /* universal block:
                                         no near mirror, read it directly */
    if (t > TRIM_MAX_X10) t = TRIM_MAX_X10;
    if (t < -TRIM_MAX_X10) t = -TRIM_MAX_X10;
    return t;
}

/* 0x7FFF = no trims in force (fixed timing, or no geometry yet) */
static int trim_max(void)
{
    unsigned char i;
    int m = -0x7FFF, t;

    if (hc_cal_u8(CFG_U_TIMING_MODE) != 0u || KN.geom_n == 0u) {
        return 0x7FFF;
    }
    for (i = 0u; i < KN.geom_n && i < 8u; i++) {
        t = trim_of(i);
        if (t > m) m = t;
    }
    return m;
}

int far hc_ign_trim_off_x10(void)
{
    int m = trim_max();
    return (m == 0x7FFF) ? 0 : m;
}

/* ---------------------------------------------------------- the retard -- */
static void slot_retard(void)
{
    unsigned char r[9], e[9], i, s, q, full;
    unsigned int x;
    int m, d;

    for (i = 0u; i < 9u; i++) r[i] = 0u;
    if (KN.mode == KN_MODE_ACTIVE && !KN.cfg_err) {
        full = (unsigned char)(trg_state >= TRG_SYNC_FULL);
        for (i = 0u; i < KN.geom_n && i < 8u; i++) {
            q = hcknock_retard(&KN.k, &KN.cfg, i);
            x = (unsigned int)(((unsigned int)q * 5u) >> 1);    /* q -> 0.1 deg */
            if (x > 250u) x = 250u;
            s = (unsigned char)(KN.geom_slot[i] & 0x0Fu);
            if (s > 8u) s = 0u;
            if ((unsigned char)x > r[s]) r[s] = (unsigned char)x;
            if ((unsigned char)x > r[0]) r[0] = (unsigned char)x;
            /* the cycle unknown: this cylinder may be its twin - retard both */
            if (!full && KN.twin[i] < 8u) {
                s = (unsigned char)(KN.geom_slot[KN.twin[i]] & 0x0Fu);
                if (s <= 8u && (unsigned char)x > r[s]) r[s] = (unsigned char)x;
            }
        }
        if (r[0]) {
            /* a slot of 0 means every output (batch / distributor) */
            for (i = 0u; i < KN.geom_n && i < 8u; i++) {
                if ((KN.geom_slot[i] & 0x0Fu) == 0u) {
                    for (s = 1u; s < 9u; s++) if (r[s] < r[0]) r[s] = r[0];
                }
            }
        }
    }
    KN.ret_knock = r[0];
    /* each slot's share of the trim: (largest - its cylinder's), the most
       any cylinder on it needs; a slot of 0 serves every cylinder */
    for (i = 0u; i < 9u; i++) e[i] = 0u;
    m = trim_max();
    if (m != 0x7FFF) {
        for (i = 0u; i < KN.geom_n && i < 8u; i++) {
            d = m - trim_of(i);                     /* 0..200 */
            s = (unsigned char)(KN.geom_slot[i] & 0x0Fu);
            if (s > 8u) s = 0u;
            if ((unsigned char)d > e[s]) e[s] = (unsigned char)d;
        }
        if (e[0]) {
            for (s = 1u; s < 9u; s++) if (e[s] < e[0]) e[s] = e[0];
        }
        for (s = 1u; s < 9u; s++) if (e[s] > e[0]) e[0] = e[s];
    }
    for (i = 0u; i < 9u; i++) {
        x = (unsigned int)r[i] + (unsigned int)e[i];
        KN.slot_ret[i] = (unsigned char)(x > 255u ? 255u : x);
                                        /* bytes: no torn read on the tooth */
    }
}

unsigned char far hc_knock_faults(void)
{
    return (unsigned char)((KN.mode == KN_MODE_OFF || KN.cfg_err)
                           ? 0u : (KN.k.fault & 0x0Fu));
}

void far hc_knock_clear_faults(void)
{
    unsigned char i;
    KN.k.fault = 0u;
    KN.k.fault_hi = 0u;
    for (i = 0u; i < sizeof(KN.k.bad); i++) KN.k.bad[i] = 0u;
}

unsigned int far hc_knock_cyl_x10(unsigned char i)
{
    return (i < HCKNOCK_CYL && KN.mode != 0u) ? (unsigned int)(((unsigned int)KN.k.ret_q[i] * 5u) >> 1) : 0u;
}

unsigned int far hc_knock_max_x10(void)
{
    return (unsigned int)KN.ret_knock;
}

/* the mean knock retard over the cylinders, 0.1 deg, ACTIVE mode only
   (Bosch wkrma: KRRA's mean of the cylinder-individual retards) */
unsigned int far hc_knock_mean_x10(void)
{
    unsigned int s = 0u;
    unsigned char i, n = KN.geom_n;

    if (KN.mode != KN_MODE_ACTIVE || n == 0u) return 0u;
    if (n > HCKNOCK_CYL) n = HCKNOCK_CYL;
    for (i = 0u; i < n; i++) s += KN.k.ret_q[i];
    return (unsigned int)(((s * 5u) >> 1) / n);
}

/* ----------------------------------------------------------- telemetry -- */
static void o16(unsigned int off, unsigned int v)
{
    OCH2B[off - OCH2_BASE] = (unsigned char)(v >> 8);
    OCH2B[off - OCH2_BASE + 1u] = (unsigned char)(v & 0xFFu);
}

static void o8(unsigned int off, unsigned char v)
{
    OCH2B[off - OCH2_BASE] = v;
}

static void om16(unsigned int off, unsigned int v)
{
    OCHM[off] = (unsigned char)(v >> 8);
    OCHM[off + 1u] = (unsigned char)(v & 0xFFu);
}

static void publish(void)
{
    unsigned char i;
    o16(1024u, (unsigned int)(KN.mode | ((unsigned int)KN.why << 8)));
    o16(1026u, KN.windows);
    o16(1028u, KN.samples);
    o16(1030u, KN.late);
    o16(1032u, KN.stale);
    o16(1034u, KN.adc_fail);
    o16(1036u, (unsigned int)(KN.cyl | ((unsigned int)KN.cfg_err << 8)));
    o16(1038u, (KN.cyl < 8u) ? KN.ikr[KN.cyl] : 0u);
    o16(1040u, KN.win_start_x10);
    o16(1042u, KN.win_len_x10);
    o16(1044u, (unsigned int)(KN.band_code | ((unsigned int)KN.gain_code << 8)));
    o16(1046u, (unsigned int)(KN.sel_code
                              | ((unsigned int)(KN.k.fault & 0x0Fu) << 8)
                              | ((unsigned int)(KN.k.fault_hi & 0x0Fu) << 12)));
    o16(1048u, KN.k.knocks);
    o16(1050u, (unsigned int)KN.ret_knock);
    o16(1052u, (unsigned int)(KN.k.stop | ((unsigned int)KN.k.active << 8)
                              | ((unsigned int)KN.pins_owned << 9)));
    for (i = 0u; i < 8u; i++) {
        o16((unsigned int)(1054u + 2u * i), KN.ikr[i]);
        o16((unsigned int)(1070u + 2u * i), (unsigned int)(KN.k.ref16[i] >> 4));
        o8((unsigned int)(1086u + i), KN.k.level16[i]);
        o8((unsigned int)(1094u + i), KN.k.ret_q[i]);
        o8((unsigned int)(1102u + i), KN.k.kcount[i]);
    }
    o16(1110u, (unsigned int)(KN.t_close - KN.t_open));
    /* 478..491 are SHARED with the updater's status channel (hcupd711.h
       HC_UPD_OCH 478..495, not in the .ini): the knock writes them only while
       the engine turns, the updater only while it stands (an update is
       refused while it turns). Writing them always (release 4CE5453C)
       overwrote the 'UP' marker at 490, and hc_update could not update the
       ECU (bench 2026-12-05: "ECU received 514 bytes", OCH 490 = 0x0202). */
    if (trg_rpm != 0u) {
        om16(478u, KN.zero);
        om16(480u, KN.zero_n);
        om16(482u, KN.zero_bad);
        for (i = 0u; i < 8u; i++) {
            OCHM[(unsigned int)(484u + i)] = KN.k.vkr[i];
        }
    }
}

/* THE MEASURED COMBUSTION (2026-12-05, 018DC car: 4 samples a second against
   29..133 combustions). hc_knock_service() went to the 100 ms raster and took
   the closed window's reading with it - two visits a sample. The reading, the
   strategy and the next window now run at every service boundary of the main
   loop; the rest (page, window angles, recovery, telemetry) stays at 100 ms. */
void far hc_knock_step(void)
{
    if (KN.st != KN_ST_CLOSED || KN.mode == KN_MODE_OFF || KN.cfg_err) return;
    sample();
    if (KN.st == KN_ST_IDLE) {
        if (KN.mode == KN_MODE_ACTIVE) slot_retard();
        hc_knock_arm();
    }
}

void far hc_knock_service(unsigned int now_ms)
{
    unsigned int ms;
    unsigned char mode = hc_cal_u8(CFG_U_KNOCK_MODE);

    ms = KN.have_ms ? (unsigned int)(now_ms - KN.last_ms) : 0u;
    KN.last_ms = now_ms;
    KN.have_ms = 1u;
    if (mode > KN_MODE_ACTIVE) {
        mode = KN_MODE_OFF;
    }
#if TGT_BOARD_VAG_ME75_BFB
    /* the BFB: its knock chain is not reversed (no stock read) */
    mode = KN_MODE_OFF;
#elif KN_DC
    /* the 018DC: the CC650 path above. 2026-11-06..28 knock was forced OFF
       here, 2026-11-29..12-01 ACTIVE was taken as MONITOR; since
       2026-12-01 the page decides (owner: ready to go) */
    /* (2026-11-29 afternoon: the "forced OFF" is gone again. CC16 reaches
       hc_cc16_isr by the same two-level chain as CC25..CC30, which run on the
       DC (image + 05.12 ROM model read). The 28.11 CC13 reset was most
       likely (INFERENCE) CC13 being CC5's double-register partner - its
       tacho compare toggles the monitor line P2.5 while CC5 is in compare
       mode 1 - not a vector. CC16 runs compare mode 0 and its partner CC24
       is unused. Not bench-proven: on the first engine run with knockMode
       MONITOR watch for resets.) */
#endif
    /* ...and when the scheduler's geometry arrived after the load
       (2026-10-29): it is built on the FIRST TOOTH, while this runs from
       boot, so a load with no geometry (SRAM lost: first start after a
       flash or a battery disconnect) latched HCKNOCK_E_CYLS and knock
       control stayed refused until the next page apply. cfg.cyls is the
       geom_n it was loaded with (1 for none). */
    if (mode != KN.mode || (mode != KN_MODE_OFF && (cfg_rev != hc_cfg_active_rev
            || KN.cfg.cyls != (unsigned char)(KN.geom_n ? KN.geom_n : 1u)))) {
        if (mode == KN_MODE_OFF) {
            pins_release();
#if !KN_DC
            hc_io_knock_band(0xFFu);            /* the OEM idle image again */
#endif
        } else {
            cfg_load();
            if (!KN.pins_owned) pins_take();
#if !KN_DC
            hc_io_knock_band(KN.band_code);
#endif
        }
        KN.mode = mode;
    }
    if (mode == KN_MODE_OFF) {
        KN.why = KN_WHY_OFF;
    } else if (KN.cfg_err) {
        KN.why = KN_WHY_CFG;
        if (KN.st != KN_ST_IDLE) {
            CC16IC = 0u;
            P8 &= (unsigned int)~0x0001u;
            KN.st = KN_ST_IDLE;
        }
    } else {
#if KN_DC
        /* every pass: hccc650_init() (an ASIC start) clears the request */
        hccc650_kn34 = (unsigned char)(0x80u | (KN.band_code & 15u));
#endif
        KN.win_start_x10 = win_start_x10(trg_rpm, (unsigned int)(eng_rl_x10 / 10u));
        KN.win_len_x10 = KN_X16_TO_X10(curve_u8(CFG_U_KNOCK_RPM_AX, 8u, 50u, trg_rpm,
                                                CFG_U_KNOCK_WIN_LEN));
        if (KN.win_len_x10 < 50u) KN.win_len_x10 = 50u;
        if (KN.st == KN_ST_CLOSED) {
            sample();
        } else if (KN.st != KN_ST_IDLE
                   && (unsigned int)(T7 - KN.t_arm) >= STALE_TICKS) {
            /* armed or open for 32 ms: the engine stopped or lost sync */
            CC16IC = 0u;
            P8 &= (unsigned int)~0x0001u;
            KN.st = KN_ST_IDLE;
            KN.why = KN_WHY_STALE;
            if (KN.stale != 0xFFFFu) KN.stale++;
        }
        hc_knock_arm();
        hcknock_tick(&KN.k, &KN.cfg, ms);
    }
    slot_retard();
    publish();
}
