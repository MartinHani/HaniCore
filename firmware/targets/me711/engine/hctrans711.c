/*
 * hctrans711.c - transient fuel on ME7.1.1. The model is shared/
 * hctrans.c (host-tested against a wall-film plant); this file reads its
 * calibration from the page and gives it a time base.
 *
 * FAR (FCODE), compiled MOD167 MEDIUM with DEFINE(HC_FAR_BRIDGE): page reads
 * through hcfarinline.h (call-free), no ?C_ helper.
 *
 * THE TIME BASE IS THE MILLISECOND TICK. It was T1 until 2026-12-05: T1 wraps
 * after 52 ms (87 ms on the 24 MHz boards), the 018DC car calculated every
 * 200-350 ms above 3000 rpm, and the film lost most of that time.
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
#include "hctrans711.h"
#include "hcidle711.h"    /* hc_idle_released() */

extern unsigned int hc_tick_ms;

typedef char hc_trans_fits[(sizeof(hc_trans711_t) <= TGT_RAM_TRANS_LIMIT)
                           ? 1 : -1];
#define t_last (HC_TRANS711.t_last)

void far hc_trans_init(void)
{
    hctrans_reset(&hc_trans);
    t_last = hc_tick_ms;
}

/* A u8 curve on the warm-up coolant axis (cltEnrAx), interpolated. */
static unsigned char curve8(unsigned int val_off, unsigned int clt)
{
    unsigned char i;
    unsigned int a0, a1;

    a0 = HCF_U16(CAL_CLT_ENR_AX);
    if (clt <= a0) {
        return HCF_U8(val_off);
    }
    for (i = 1u; i < CAL_AXIS_N; i++) {
        a1 = HCF_U16((unsigned int)(CAL_CLT_ENR_AX + 2u * i));
        if (clt < a1) {
            return hctrans_lerp8(a0, a1, HCF_U8((unsigned int)(val_off + i - 1u)),
                                 HCF_U8((unsigned int)(val_off + i)), clt);
        }
        a0 = a1;
    }
    return HCF_U8((unsigned int)(val_off + CAL_AXIS_N - 1u));
}

/* WFRL (hctrans.h, Bosch %ESUK): the fuel on the wall by load. 12 points,
   load axis in % rl, values in 4 % rk; returned in 0.1 % rk, interpolated
   at that resolution (a 4 % step would quantise small load moves). */
static unsigned int wf_curve(unsigned int rl_x10)
{
    unsigned char i;
    unsigned int a0 = (unsigned int)(HCF_U8(CFG_U_UK_WF_AX) * 10u), a1;
    unsigned int v0 = (unsigned int)(HCF_U8(CFG_U_UK_WF) * 40u), v1;

    if (rl_x10 <= a0) return v0;
    for (i = 1u; i < 12u; i++) {
        a1 = (unsigned int)(HCF_U8((unsigned int)(CFG_U_UK_WF_AX + i)) * 10u);
        v1 = (unsigned int)(HCF_U8((unsigned int)(CFG_U_UK_WF + i)) * 40u);
        if (rl_x10 < a1) {
            if (a1 <= a0) return v0;
            if (v1 >= v0) {
                return (unsigned int)(v0 + (unsigned int)((unsigned long)(unsigned int)(v1 - v0)
                       * (unsigned int)(rl_x10 - a0) / (unsigned int)(a1 - a0)));
            }
            return (unsigned int)(v0 - (unsigned int)((unsigned long)(unsigned int)(v0 - v1)
                   * (unsigned int)(rl_x10 - a0) / (unsigned int)(a1 - a0)));
        }
        a0 = a1;
        v0 = v1;
    }
    return v0;
}

unsigned char far hc_trans_warmup(unsigned int clt_dc)
{
    unsigned char v = curve8(CAL_CLT_ENR_VAL, clt_dc);
    return (unsigned char)(v == 0u ? 100u : v);
}

unsigned int far hc_trans_fuel(unsigned int base_us, unsigned char cranking,
                               unsigned char cut)
{
    hctrans_in_t in;
    unsigned int now = hc_tick_ms;
    unsigned int ms = (unsigned int)(now - t_last);

    t_last = now;
    if (ms > 200u) {
        ms = 200u;
    }
    if (hc_cal_u8(CFG_U_TRANS_ENABLE) == 0u) {
        hctrans_reset(&hc_trans);
        hc_trans.base = base_us;
        hc_trans.want = base_us;
        hc_trans.out = cut ? 0u : base_us;
        return hc_trans.out;
    }
    in.base_us = base_us;
    in.rpm = trg_rpm;
    in.dt_ms = ms;
    in.cranking = cranking;
    in.cut = cut;
    /* per-consumer fallbacks for a failed coolant sensor - the wall
       film as at 90 C (rusEFI wall_fuel.cpp computeTau/Beta), after-start
       as at 0 C (rusEFI getPostCrankingFuelCorrection, getOrZero) */
    {
        unsigned char bad = (unsigned char)((eng_sensor_err & ENG_ERR_CLT) != 0u);
        unsigned int c_film = bad ? (unsigned int)((90 + (int)CAL_TEMP_BIAS) * 10)
                                  : eng_clt_dc;
        unsigned int c_as = bad ? (unsigned int)((0 + (int)CAL_TEMP_BIAS) * 10)
                                : eng_clt_dc;
        in.x_pm = (unsigned int)(curve8(CFG_U_WW_X_PCT, c_film) * 10u);
        in.tau_ms = (unsigned int)(curve8(CFG_U_WW_TAU_20MS, c_film) * 20u);
        in.as_pm = (unsigned int)(curve8(CFG_U_AS_PCT, c_as) * 10u);
        /* the Bosch ME7 film (wallFilmModel 1): KFBAKL by coolant; KFVAKL
           as a share of it (the 1.8T ME7.5's are ~0.7..0.85 of KFBAKL) */
        in.uk_model = (unsigned char)(HCF_U8(CFG_U_UK_MODEL) == 1u);
        if (in.uk_model) {
            in.acc_x16 = curve8(CFG_U_UK_ACC, c_film);
            in.dec_x16 = (unsigned int)((unsigned long)in.acc_x16
                                        * HCF_U8(CFG_U_UK_DEC_PCT) / 100u);
        } else {
            in.acc_x16 = 0u;
            in.dec_x16 = 0u;
        }
    }
    in.ncyl = HCF_U8(CFG_CYLINDERS);
    if (in.ncyl == 0u || in.ncyl > 8u) in.ncyl = 4u;
    in.rl_x10 = eng_rl_x10;
    in.wf_x10 = in.uk_model ? wf_curve(eng_rl_x10) : 0u;
    in.short_acc = HCF_U8(CFG_U_UK_SHORT_ACC);
    in.short_dec = HCF_U8(CFG_U_UK_SHORT_DEC);
    if (in.short_acc > 100u) in.short_acc = 100u;
    if (in.short_dec > 100u) in.short_dec = 100u;
    in.fast_pct = HCF_U8(CFG_U_UK_FAST_REL);
    if (in.fast_pct > 100u) in.fast_pct = 100u;
    in.fast_min = HCF_U8(CFG_U_UK_FAST_MIN);
    in.slow_pm10 = (unsigned int)(HCF_U8(CFG_U_UK_SLOW_REL) * 10u);
    in.as_decay_ms = hc_cal_u16(CFG_U_AS_DECAY_MS);
    in.as_hold_ms = (unsigned int)(hc_cal_u8(CFG_U_ASE_HOLD) * 100u);   /* aseHold */
    /* wwOutPct (2026-11-27): the tip-out share; 0 = the whole model */
    in.out_pm = (unsigned int)(hc_cal_u8(CFG_U_WW_OUT_PCT) * 10u);
    {
        /* NO WALL-FILM FUEL ADDED WHILE ONLY THE IDLE CONTROL MOVES THE
           THROTTLE (2026-12-12, 018DC car 11 Dec): after a boost lift-off
           the catch opened it, the load rose, and the film added +1.8 ms
           while lambda sat at 0.73 and the rpm fell to 452. A release
           (less fuel) and the after-start part stay. */
        unsigned int out = hctrans_step(&hc_trans, &in);
        if (out > hc_trans.want && hc_idle_released()) {
            out = hc_trans.want;
            hc_trans.out = out;
            hc_trans.corr = 0;
        }
        return out;
    }
}
