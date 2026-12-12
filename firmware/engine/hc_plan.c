/*
 * hc_plan.c - cylinder event geometry. Read hc_plan.h first.
 *
 * Every function is pure: same arguments, same answer, no globals, no
 * configuration reads, no statics. tools/me711_plan_golden.py compares each
 * one against an independent Python reference, and tests/test_plan_strategy.py
 * checks the strategy mapping exhaustively over every cylinder count the
 * configuration allows.
 *
 * NO DIVISION BY ANYTHING THAT COULD BE ZERO. The configuration is validated
 * before it is applied, but this code runs on whatever the page actually says,
 * so every divisor is checked here as well. Returning a defined, harmless
 * answer beats trapping in a scheduler.
 */
#include "hc_config_generated.h"
#include "hc_plan.h"




unsigned int hc_plan_sub_x10(unsigned int a, unsigned int b,
                             unsigned int cycle_x10)
{
    if (cycle_x10 == 0u) {
        return 0u;
    }
    /* Reduce BOTH first. A TDC angle above the cycle is a configuration fault
       that hc_validate() rejects, but if one arrives here it must not be able
       to produce an answer outside the wheel - a spark at 900 degrees would be
       staged as though it were somewhere real. */
    a %= cycle_x10;
    b %= cycle_x10;
    return (a >= b) ? (unsigned int)(a - b)
                    : (unsigned int)(a + cycle_x10 - b);
}


unsigned int hc_plan_sub_fast_x10(unsigned int a, unsigned int b,
                                  unsigned int cycle_x10)
{
    /* No modulo. The caller has already reduced both arguments - see the
       header for why that is worth stating rather than re-checking. The
       clamps below cost two compares and keep the answer inside the wheel
       even if the precondition is broken. */
    if (cycle_x10 == 0u) {
        return 0u;
    }
    if (a >= cycle_x10) {
        a = (unsigned int)(cycle_x10 - 1u);
    }
    if (b >= cycle_x10) {
        b = (unsigned int)(cycle_x10 - 1u);
    }
    return (a >= b) ? (unsigned int)(a - b)
                    : (unsigned int)(a + cycle_x10 - b);
}


unsigned int hc_plan_soi_x10(unsigned int tdc_x10, unsigned int soi_btdc_x10,
                             unsigned int cycle_x10)
{
    return hc_plan_sub_x10(tdc_x10, soi_btdc_x10, cycle_x10);
}


unsigned int hc_plan_spark_x10(unsigned int tdc_x10, unsigned int adv_x10,
                               unsigned int cycle_x10)
{
    return hc_plan_sub_x10(tdc_x10, adv_x10, cycle_x10);
}


unsigned int hc_plan_dur_to_angle_x10(unsigned long ticks,
                                      unsigned int tooth_dt,
                                      unsigned int tooth_x10,
                                      unsigned int cycle_x10)
{
    unsigned long a;

    if (tooth_dt == 0u || tooth_x10 == 0u) {
        /* No measured tooth period means no rate, and a rate of zero is the
           honest answer. Guessing one would put a dwell event at an angle
           derived from nothing. */
        return 0u;
    }
    /* Per tooth, twice: a 16x16 MULU and a native 32:16 DIVLU whenever the
       quotient fits 16 bits (Keil emits DIVLU for this shape), the long
       helper only for an angle beyond 6553.5 deg, which is clamped anyway. */
    if (ticks <= 65535uL) {
        a = (unsigned long)(unsigned int)ticks * tooth_x10;
        if ((unsigned int)(a >> 16) < tooth_dt) {
            a = (unsigned int)(a / tooth_dt);
        } else {
            a = 65535uL;
        }
    } else {
        a = (ticks * (unsigned long)tooth_x10) / (unsigned long)tooth_dt;
    }
    if (cycle_x10 != 0u && a > (unsigned long)cycle_x10) {
        /* Longer than a whole cycle. That is a configuration fault or a
           stalling engine, and either way the event cannot be placed - clamp
           rather than wrap, so it lands at the cycle boundary instead of
           somewhere that looks deliberate. */
        a = (unsigned long)cycle_x10;
    }
    if (a > 65535uL) {
        a = 65535uL;
    }
    return (unsigned int)a;
}


unsigned int hc_plan_repeat_x10(unsigned int base_x10, unsigned char n,
                                unsigned int cycle_x10)
{
    unsigned long a;

    if (cycle_x10 == 0u) {
        return 0u;
    }
    a = (unsigned long)(base_x10 % cycle_x10)
        + ((unsigned long)n * (unsigned long)HC_PLAN_REV_X10);
    return (unsigned int)(a % (unsigned long)cycle_x10);
}
