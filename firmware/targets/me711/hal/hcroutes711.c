/* Cold board mapping, unchanged cavity contract; no state or port writes -
   except the TACHO output stage at the end of this file (2026-10-11). */
#include "hcfarbridge.h"      /* FIRST: FAR module reaching near code */
#include <reg167.h>
#include "hctarget.h"
#include "hcconfig.h"
#include "hc_config_generated.h"
#include "hctrigger.h"
#include "hcatomic.h"
#include "hcdeadline711.h"
#include "hcdeadline_state.h"
#include "hchal.h"
#include "hchal_me711.h"
#include "hc_pin_descriptor.h"
#define OP_NONE 0u
#define OP_P2 2u
#define OP_P7 7u
#define OP_P8 8u
#define OP_P3 3u                /* the ME7.5 DC's pump relay (P3.7)        */
#define OP_P4 4u                /* the 2.7T C4 board's pump relay (P4.4) */

/* Ordinary task HAL calls may release an output, but cannot create an ON
   without a pulse token. Routing work is deliberately outside CC25. */
unsigned int HC_COLD hc_hal_deadline_out(unsigned char base, unsigned int which, unsigned char on)
{
    unsigned char i, bits, r, physical = 0u;
    unsigned int routed = 0u;
    if (on || (base != HC_OUT_IGN1 && base != HC_OUT_INJ1)) return 0u;
    for (i = 0, bits = (unsigned char)which; bits; i++, bits >>= 1) {
        if (!(bits & 1u)) continue;
        r = hc_hal_actuator_route[(base == HC_OUT_IGN1 ? 0u : 8u) + i];
        if (!r) continue;
        physical |= r;
        routed |= (unsigned int)(1u << i);
    }
    return hc_hal_deadline_ports_f(base, routed, physical, 0u);
}
void HC_COLD hc_hal_port_of(unsigned char cav, unsigned char *port,
                        unsigned char *bitno)
{
    *port = OP_NONE; *bitno = 0u;
#if TGT_BOARD_VAG_ME75_DC
    /* THE ME7.5 DC HAS FOUR COILS AND FOUR INJECTORS (P2.0..P2.3, P7.6..P7.4
       + P8.7). The Porsche's ZUE5..8 / EV5..8 pins are other things here:
       P2.4 the post-cat heater, P2.5 the 68HC05 monitor line, P2.6 KL50 in,
       P8.3..P8.6 inputs (CC19..CC22). Until 2026-11-01 hc_hal_outputs_safe()
       walked them through this table and released the monitor line in the
       middle of an answer (me75_dc_runtime_proof E). */
    if (cav == 110u || cav == 111u || cav == 8u || cav == 7u
        || cav == 112u || cav == 113u || cav == 24u || cav == 19u) return;
#endif
    switch (cav) {
    /* injectors - EV1..EV8, all on P7/P8 CAPCOM pins */
    case 96u:  *port = OP_P7; *bitno = 6u;  break;   /* EV1 P7.6/CC30 */
    case 97u:  *port = OP_P7; *bitno = 5u;  break;   /* EV2 P7.5/CC29 */
    case 88u:  *port = OP_P7; *bitno = 4u;  break;   /* EV3 P7.4/CC28 */
    case 89u:  *port = OP_P8; *bitno = 7u;  break;   /* EV4 P8.7/CC23 */
    case 112u: *port = OP_P8; *bitno = 6u;  break;   /* EV5 P8.6/CC22 */
    case 113u: *port = OP_P8; *bitno = 5u;  break;   /* EV6 P8.5/CC21 */
    case 24u:  *port = OP_P8; *bitno = 4u;  break;   /* EV7 P8.4/CC20 */
    case 19u:  *port = OP_P8; *bitno = 3u;  break;   /* EV8 P8.3/CC19 */
    /* ignition - ZUE1..ZUE8, all on P2 CC0..CC7 */
    case 102u: *port = OP_P2; *bitno = 0u;  break;   /* ZUE1 P2.0/CC0 */
    case 103u: *port = OP_P2; *bitno = 1u;  break;   /* ZUE2 P2.1/CC1 */
    case 94u:  *port = OP_P2; *bitno = 2u;  break;   /* ZUE3 P2.2/CC2 */
    case 95u:  *port = OP_P2; *bitno = 3u;  break;   /* ZUE4 P2.3/CC3 */
    case 110u: *port = OP_P2; *bitno = 4u;  break;   /* ZUE5 P2.4/CC4 */
    case 111u: *port = OP_P2; *bitno = 5u;  break;   /* ZUE6 P2.5/CC5 */
    case 8u:   *port = OP_P2; *bitno = 6u;  break;   /* ZUE7 P2.6/CC6 */
    /* ZUE8 IS ROUTABLE. P2.7 is CC7's pin and CC7 IS the serial RX
       drain tick - but in COMPARE MODE 0 (hcts.c: CCM1[15:12] = 0x4), which
       is interrupt-only: "The corresponding port pin CCxIO is not affected by
       compare events in this mode and can be used as general purpose IO
       pin" and "the port latch and pin remain unaffected in compare mode 0"
       [C167CR UM V3.1 15.x, c167cr_um_v3.1.txt]. The drain
       needs the TIMER MATCH, not the pin, so the earlier "an eighth coil
       would fight the K-line" was never true of this configuration. Cavity 7
       A_T_ZUE8 <- ZDG8_P27 through S8621 (CK110), the same chip that already
       drives ZUE7 on cavity 8 (the ME7.1.1 schematic p1). DO NOT move CC7 to compare
       mode 1 or 3 - those drive the pin, and then this route WOULD conflict. */
    case 7u:   *port = OP_P2; *bitno = 7u;  break;   /* ZUE8 P2.7/CC7 */
    /* EKP, THE BOARD'S OWN PUMP PIN (hctarget.h TGT_EKP_PORT_NO/BIT):
       P2.12 Porsche, P4.4 2.7T, P3.7 ME7.5 DC. The DC builds on the 2.7T
       branch and inherited "P4.4" here until 2026-11-01 - on the DC P4.4 is
       the KL15 INPUT: the pump's request drove it LOW, the ECU saw key-off
       every ~40 ms, and the spark permission flickered (bench, 25 % of the
       sparks lost). */
    case 65u:  *port = TGT_EKP_PORT_NO; *bitno = TGT_EKP_PORT_BIT; break;
    default: break;
    }
}

/* ============================================================ THE TACHO ==
 * Cavity 37 A_T_TN, the engine-speed output to the instrument cluster: main
 * CPU P2.13 -> CJ920 low side -> 37, pulled up to UBR on the board
 * (hctarget.h TGT_TACHO_*). Routed by pinTacho (only 37 binds).
 *
 * SOFTWARE-TOGGLED, THE WAY THE STOCK FIRMWARE DRIVES IT (2026-10-11).
 * The overnight version made CC13 compare mode 1 toggle the latch in
 * hardware; on the car the needle never moved, and the only proof was a
 * c167sim model of compare mode 1 written from the same assumption as the
 * code. This ECU's own 022906032BT never programs CC13: it initialises
 * P2.13 as an output (DP2 = 0x38FF at key-on) and writes it with BSET/BCLR
 * P2.13 (seg88:EF14 / F152 / F156) - plain bit writes. FR "Audi R4-5V T
 * 132kW ME7.1" TN 3.20: symmetrical low/high pulses, 4 cylinders low = high
 * = 90 deg crank, i.e. rpm x cylinders / 120 Hz; nothing output while the
 * speed is not valid.
 *
 * The 1 ms tick toggles the pin when T1 has run a half-period past the last
 * toggle and advances by exactly one half-period: the average frequency is
 * exact, a single edge is at most one tick late. The bit is written with
 * single-instruction BSET/BCLR (sbit) - the tick runs at ILVL 8 and the
 * coil executor (ILVL 11) writes P2 too; a C read-modify-write of the whole
 * port could lose a coil edge.
 *
 * TEST ('!N', hc_tacho_test()): with the engine stopped the pin runs at a
 * fixed rpm for TACHO_TEST_MS so the needle can be checked at the car with
 * no instrument. Released - latch inactive, then input (stage off, line at
 * UBR) - when not routed, outputs not live, no crank sync or below 400 rpm
 * and no test running; "OFF releases the pin" like every engine output. */
/* hc_tacho_t: hchal_me711.h (the CC13 interrupt reads it too) */
#define TA HC_TACHO
typedef char hc_tacho_fits[(sizeof(hc_tacho_t) <= TGT_RAM_TACHO_LIMIT) ? 1 : -1];
sbit TACHO_PIN = P2 ^ TGT_TACHO_BIT;
sbit TACHO_DIR = DP2 ^ TGT_TACHO_BIT;
#define TACHO_TEST_MS   6000u
#define TACHO_MIN_RPM    400u
#define TACHO_FOLLOW_MS   10u

static void tacho_release(void)
{
#if TGT_TACHO_ACTIVE_HIGH
    TACHO_PIN = 0;                              /* inactive first */
#else
    TACHO_PIN = 1;
#endif
    TACHO_DIR = 0;                              /* then input     */
#if defined(TGT_TACHO_CMP)
    CC30IE = 0;                                 /* no more edges  */
#endif
    TA.on = 0u;
    TA.half = 0u;
    TA.ref_ok = 0u;
}

void HC_COLD hc_tacho_init(void)
{
    TA.test_ms = 0u;
    TA.test_rpm = 0u;
    HC_TACHO_SWEEP = 1u;        /* every boot = a key-on: sweep pending */
    tacho_release();
}

/* THE NEEDLE SWEEP AT KEY-ON (owner 2026-12-01, tachoSweep): the test
   mechanism with its rpm moved along a triangle, TACHO_MIN_RPM -> revLimit
   in SWEEP_MS / 2 and back, then released (the needle falls to 0). Only
   with the engine stopped and no crank signal; any crank edge ends it. */
#define SWEEP_MS  1500u
#define SWEEP_HALF 750u
static void sweep_step(void)
{
    unsigned char st = HC_TACHO_SWEEP;
    unsigned int top, x, el;

    if (st == 0u) {
        return;
    }
    if (trg_rpm != 0u || trg_state != TRG_NO_SIGNAL) {
        if (st == 2u) TA.test_ms = 0u;
        HC_TACHO_SWEEP = 0u;
        return;
    }
    if (st == 1u) {
        if (!hc_hal_outputs_live()) {
            return;                     /* the page is not in force yet */
        }
        if (hc_cal_u8(CFG_U_TACHO_SWEEP) == 0u) {
            HC_TACHO_SWEEP = 0u;
            return;
        }
        HC_TACHO_SWEEP = 2u;
        TA.test_rpm = TACHO_MIN_RPM;
        TA.test_ms = SWEEP_MS;
        return;
    }
    if (TA.test_ms == 0u) {
        HC_TACHO_SWEEP = 0u;
        return;
    }
    top = hc_cal_u16(CFG_REV_LIMIT);
    if (top <= TACHO_MIN_RPM || top > 12000u) top = 6000u;
    el = (unsigned int)(SWEEP_MS - TA.test_ms);
    x = (el < SWEEP_HALF) ? el : (unsigned int)(SWEEP_MS - el);
    TA.test_rpm = (unsigned int)(TACHO_MIN_RPM
        + (unsigned int)(((unsigned long)(top - TACHO_MIN_RPM) * x) / SWEEP_HALF));
}

/* '!N': rpm / 100 in `rpm100` (0 = 3000 rpm); refused while the engine
   turns (the real signal owns the pin then). */
void HC_COLD hc_tacho_test(unsigned char rpm100)
{
    if (trg_rpm != 0u || trg_state != TRG_NO_SIGNAL) {
        return;
    }
    TA.test_rpm = (rpm100 == 0u) ? 3000u : (unsigned int)rpm100 * 100u;
    TA.test_ms = TACHO_TEST_MS;
}

void HC_COLD hc_tacho_service(void)
{
    unsigned int rpm, cyl, half, q;
    unsigned char test;

    sweep_step();
    rpm = trg_rpm;
    test = (unsigned char)(TA.test_ms != 0u && rpm == 0u);

    cyl = hc_cal_u8(CFG_CYLINDERS);
    if (test) {
        rpm = TA.test_rpm;
    }
    if (hc_cal_u8(CFG_U_PIN_TACHO) != TGT_TACHO_CAV || !hc_hal_outputs_live()
        || (!test && trg_state < TRG_SYNC_CRANK) || rpm < TACHO_MIN_RPM
        || cyl < 1u || cyl > 12u) {
        if (TA.on) tacho_release();
        return;
    }
    /* half-period in T1 ticks (1.25 MHz) = 37 500 000 / rpm x 2 / cylinders.
       37 500 000 / rpm fits 16 bits from 573 rpm; below that it saturates
       (a needle under 600 rpm is the cluster's business). */
    /* the constant is T1 ticks per second x 60 / 2: 37.5e6 at 1.25 MHz,
       22.5e6 at 0.75 MHz (the 2.7T board, where it fits from 344 rpm) */
#if TGT_TICKS_PER_MS_X10 == 12500UL
    q = (rpm < 573u) ? 65000u
#elif TGT_TICKS_PER_MS_X10 == 10000UL
    q = (rpm < 462u) ? 65000u           /* 1.000 MHz: 30e6 / 65000 */
#else
    q = (rpm < 344u) ? 65000u
#endif
                     : (unsigned int)(((unsigned long)TGT_TICKS_PER_MS_X10 * 3000uL)
                                      / (unsigned int)rpm);
    /* THE CLUSTER'S CALIBRATION (2026-10-16): tachoScale % multiplies the
       frequency = divides the period; bounded so the quotient fits 16 bits */
    {
        unsigned int s = hc_cal_u8(CFG_TACHO_SCALE);
        if (s != 0u && s != 100u) {
            q = (s < 100u && q > (unsigned int)(650u * s)) ? 65000u
              : (unsigned int)(((unsigned long)q * 100u) / s);
        }
    }
    if (cyl < 2u) {
        half = (q > 32500u) ? 65000u : (unsigned int)(q << 1);
    } else {
        half = (unsigned int)(((unsigned long)q << 1) / (unsigned int)cyl);
    }
    if (!TA.on) {
        TA.last = T1;
        TA.lvl = 1u;
#if TGT_TACHO_ACTIVE_HIGH
        TACHO_PIN = 0;
#else
        TACHO_PIN = 1;
#endif
        TACHO_DIR = 1;                          /* then output    */
        TA.half = half;
        TA.ref_ok = 0u;
        TA.half_ref = half;
        TA.rpm_ref = rpm;
        TA.ref_ok = 1u;
        TA.on = 1u;
#if defined(TGT_TACHO_CMP)
        /* the stock arm (seg82:4A84) is compare mode 0 with its own
           interrupt; here on CC30 / T7 (hctarget.h TGT_TACHO_CMP) */
        CC30IE = 0;
        CCM7 = (unsigned int)((CCM7 & 0xF0FFu) | 0x0400u); /* CC30: mode 0, T7 */
        CC30 = (unsigned int)(T7 + half);
        CC30IR = 0;
        CC30IC = (unsigned int)HC_IC(TGT_ILVL_TACHO, TGT_GLVL_TACHO);
#endif
        return;
    }
    TA.half = half;                             /* one word store */
    /* the reference for the tick: the tick (ILVL 8) can preempt between
       these stores, so it is marked unusable while it is rewritten */
    TA.ref_ok = 0u;
    TA.half_ref = half;
    TA.rpm_ref = rpm;
    TA.ref_ok = 1u;
}

/* The 1 ms tick: toggle when a half-period has elapsed (ILVL 8). */
void HC_COLD hc_tacho_tick(void)
{
    unsigned int h;

    if (TA.test_ms != 0u) {
        TA.test_ms--;
    }
    if (!TA.on) {
        return;
    }
    /* follow the rpm between main-loop passes (hc_tacho_t): a 16x16
       product and a 32/16 division whose quotient is checked to fit 16
       bits first (the DIVLU shape - no ?C_ helper in far code) */
    if (++TA.follow_ms >= TACHO_FOLLOW_MS) {
        unsigned int rpm = (TA.test_ms != 0u && trg_rpm == 0u) ? TA.test_rpm
                                                              : trg_rpm;
        TA.follow_ms = 0u;
        if (TA.ref_ok && TA.rpm_ref != 0u && rpm >= TACHO_MIN_RPM) {
            unsigned long p = (unsigned long)TA.half_ref * TA.rpm_ref;
            TA.half = ((unsigned int)(p >> 16) >= rpm) ? 65000u
                    : (unsigned int)(p / (unsigned int)rpm);
        }
    }
#if defined(TGT_TACHO_CMP)
    return;                     /* the CC13 interrupt makes the edges */
#endif
    h = TA.half;
    if (h == 0u || (unsigned int)((unsigned int)T1 - TA.last) < h) {
        return;
    }
    TA.last = (unsigned int)(TA.last + h);
    if ((unsigned int)((unsigned int)T1 - TA.last) >= h) {
        TA.last = (unsigned int)T1;             /* fell behind: resync */
    }
    if (TA.lvl) {
        TACHO_PIN = 0;
        TA.lvl = 0u;
    } else {
        TACHO_PIN = 1;
        TA.lvl = 1u;
    }
}

unsigned char HC_COLD hc_tacho_running(void)
{
    return TA.on;
}

/* MOVED HERE from hchal_me711.c (2026-11-04): configuration-time only, its
   one caller is the far validator; hcfarbridge.h names it
   hc_hal_out_bindable_f. */
unsigned char HC_COLD hc_hal_out_bindable(unsigned int field, unsigned char cav)
{
    unsigned char port, bitno;

    if (field == CFG_U_PIN_BOOST) {
        return (unsigned char)((cav == TGT_LDR_CAV) ? 1u : 0u);
    }
    if (field == CFG_U_PIN_MIL) {            /* the ASIC P7.0 lamp stage */
        return (unsigned char)((cav == TGT_MIL_CAV) ? 1u : 0u);
    }
    if (field == CFG_U_PIN_TACHO) {          /* P2.13 / CC13 (hcroutes711) */
        return (unsigned char)((cav == TGT_TACHO_CAV) ? 1u : 0u);
    }
    if (field == CFG_U_PIN_CAM1_SOL || field == CFG_U_PIN_CAM2_SOL) {
        /* POUT0 / POUT1 (hcvvt711.c) */
        return (unsigned char)((cav == TGT_POUT0_CAV || cav == TGT_POUT1_CAV
#ifdef TGT_NWS_ASIC_CAV
                                || cav == TGT_NWS_ASIC_CAV
#endif
                                ) ? 1u : 0u);
    }
    if (field == CFG_U_PIN_IDLE_VALVE || field == CFG_U_PIN_IDLE_VALVE2) {
        /* POUT0 / POUT1 only (hcidle711.c): a valve needs a real PWM unit */
        return (unsigned char)((cav == TGT_POUT0_CAV || cav == TGT_POUT1_CAV)
                               ? 1u : 0u);
    }
    if (field == CFG_U_PIN_MAIN_RELAY
        && hc_pin_can(cav, HC_PINCAP_MAIN_RELAY_HW)) {
        return 1u;
    }
    if (field == CFG_U_PIN_FUEL_PUMP || field == CFG_U_PIN_MAIN_RELAY) {
        hc_hal_port_of(cav, &port, &bitno);
        return (unsigned char)((port != OP_NONE) ? 1u : 0u);
    }
    return 0u;
}
