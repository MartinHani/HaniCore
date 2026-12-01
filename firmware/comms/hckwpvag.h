/*
 * hckwpvag.h - VAG KWP2000 diagnostic answers for a VCDS-style tester
 * (2026-11-23). Pure encoders, no hardware: included by the target
 * (hckwp_me711.c, which owns the values) and by tests/host/test_hckwpvag.c.
 *
 * WHAT A TESTER ASKS (captured from VCDS-Lite 1.2 on the bench, K-line):
 *     10 89           start diagnostic session
 *     1A 9B           ECU identification
 *     18 02 FF 00     read fault codes
 *     14 FF 00        clear fault codes (not captured; ISO 14230-3)
 *     21 gg           read measuring block gg
 *   and, every ~120 ms, 3E (TesterPresent).
 *
 * FORMATS. Fault codes: 58 n [hi lo status]*n, hi:lo = the VAG number =
 * 16384 + the P-code digits (P0113 = 16497, checked against the stock 2.7T's
 * own list: 16497 = P0113). Measuring block: 61 gg then four cells of
 * [type a b]; the cell types and their formulas are the VAG ones (blafusel
 * KW1281 table, SOFTWARE REFERENCE / THIRD-PARTY; the stock 2.7T answered
 * the same types in KW1281 and its units were compared: rpm, deg C, %, ms,
 * V, mbar). The status byte of a fault and the layout of the 1A 9B reply
 * are NOT verified against an OEM KWP2000 ECU (the stock 4B0907551F speaks
 * KW1281): they are the first guess, to be judged on VCDS's own screen.
 *
 * 16-bit arithmetic only (far code on the 2.7T: no ?C_ long helpers).
 */
#ifndef HCKWPVAG_H
#define HCKWPVAG_H

#include "hckline.h"

#define HCVAG_SID_ECUID      0x1Au
#define HCVAG_SID_CLEAR      0x14u
#define HCVAG_SID_READ_DTC   0x18u
#define HCVAG_SID_READ_LOCAL 0x21u
#define HCVAG_ID_VAG         0x9Bu

/* cell types (VAG) */
#define HCVAG_T_RPM    1u     /* 0.2   * a * b  rpm           */
#define HCVAG_T_PCT    2u     /* 0.002 * a * b  %             */
#define HCVAG_T_ANGLE  3u     /* 0.002 * a * b  %             */
#define HCVAG_T_ADV    4u     /* |b-127| * 0.01 * a  deg, b>127 after TDC */
#define HCVAG_T_DEGC   5u     /* a * (b-100) * 0.1  deg C     */
#define HCVAG_T_VOLT   6u     /* 0.001 * a * b  V             */
#define HCVAG_T_KMH    7u     /* 0.01  * a * b  km/h          */
#define HCVAG_T_PCTS  20u     /* a * (b-128) / 128  %, signed */
#define HCVAG_T_CHARS 17u     /* a, b = two ASCII characters  */
#define HCVAG_T_BITS  16u     /* a, b as two bit fields       */
#define HCVAG_T_MS    15u     /* 0.01  * a * b  ms            */
#define HCVAG_T_MBAR  18u     /* 0.04  * a * b  mbar          */

/* ONE CELL from "units" = the value divided by its type's factor, a * b =
   units with both bytes as even as possible (a = units / 255 + 1). */
static void hcvag_cell(unsigned char HCKL_FAR *o, unsigned char type,
                       unsigned int units)
{
    unsigned int a0 = (unsigned int)(units / 255u) + 1u;
    unsigned int a, b, p, err;
    unsigned int best_a = a0, best_b, best_err = 0xFFFFu;

    if (a0 > 255u) {
        a0 = 255u;
        best_a = a0;
    }
    best_b = (unsigned int)((units + a0 / 2u) / a0);
    /* every factor pair a0..255 (<= 255 cheap steps per request): the one whose product is closest to the wanted
       count (a plain split can be a/2 counts off, 17 rpm at 9000) */
    for (a = a0; a <= 255u; a++) {
        b = (unsigned int)((units + a / 2u) / a);
        if (b > 255u) {
            continue;
        }
        p = (unsigned int)(a * b);
        err = (unsigned int)(p > units ? p - units : units - p);
        if (err < best_err) {
            best_err = err;
            best_a = a;
            best_b = b;
        }
        if (err == 0u) {
            break;
        }
    }
    if (best_b > 255u) {
        best_b = 255u;
    }
    o[0] = type;
    o[1] = (unsigned char)best_a;
    o[2] = (unsigned char)best_b;
}

static void hcvag_cell_rpm(unsigned char HCKL_FAR *o, unsigned int rpm)
{
    hcvag_cell(o, HCVAG_T_RPM, (unsigned int)(rpm > 13000u ? 65000u : rpm * 5u));
}

/* throttle given in 0.1 %: shown as an angle, 0..100 % = 0..90 deg
   (0.002 * a * b deg: units = x10 * 45) */
static void hcvag_cell_angle(unsigned char HCKL_FAR *o, unsigned int tps_x10)
{
    hcvag_cell(o, HCVAG_T_ANGLE, (unsigned int)(tps_x10 > 1400u ? 63000u : tps_x10 * 45u));
}

/* a percentage given in 0.1 % (0..1000): units = value / 0.002 = x10 * 50 */
static void hcvag_cell_pct(unsigned char HCKL_FAR *o, unsigned int pct_x10)
{
    hcvag_cell(o, HCVAG_T_PCT, (unsigned int)(pct_x10 > 1300u ? 65000u : pct_x10 * 50u));
}

/* deg C: a = 10, b = degC + 100 (-100..+155 deg C) */
static void hcvag_cell_degc(unsigned char HCKL_FAR *o, int degc)
{
    int b = degc + 100;
    o[0] = HCVAG_T_DEGC;
    o[1] = 10u;
    o[2] = (unsigned char)(b < 0 ? 0 : (b > 255 ? 255 : b));
}

/* battery in 0.1 V: units = V / 0.001 = x10 * 100 */
static void hcvag_cell_volt(unsigned char HCKL_FAR *o, unsigned int v_dv)
{
    hcvag_cell(o, HCVAG_T_VOLT, (unsigned int)(v_dv > 650u ? 65000u : v_dv * 100u));
}

/* injection time in 0.01 ms: units = ms / 0.01 */
static void hcvag_cell_ms(unsigned char HCKL_FAR *o, unsigned int ms_x100)
{
    hcvag_cell(o, HCVAG_T_MS, ms_x100);
}

/* pressure in mbar (= 0.1 kPa): units = mbar / 0.04 = mbar * 25 */
static void hcvag_cell_mbar(unsigned char HCKL_FAR *o, unsigned int mbar)
{
    hcvag_cell(o, HCVAG_T_MBAR, (unsigned int)(mbar > 2600u ? 65000u : mbar * 25u));
}

/* speed in 0.1 km/h: units = km/h / 0.01 = x10 * 10 */
static void hcvag_cell_kmh(unsigned char HCKL_FAR *o, unsigned int kmh_x10)
{
    hcvag_cell(o, HCVAG_T_KMH, (unsigned int)(kmh_x10 > 6500u ? 65000u : kmh_x10 * 10u));
}

/* ignition advance in 0.1 deg BEFORE TDC, signed: a = 50 (0.5 deg a step),
   b = 127 - adv / 0.5 (before TDC: b < 127) */
static void hcvag_cell_adv(unsigned char HCKL_FAR *o, int adv_x10)
{
    int b = 127 - (int)(adv_x10 / 5);
    o[0] = HCVAG_T_ADV;
    o[1] = 50u;
    o[2] = (unsigned char)(b < 0 ? 0 : (b > 255 ? 255 : b));
}

/* a signed trim in per mille as a percentage: a = 25 (+-24.8 %, 0.2 % a step),
   b = 128 + pm * 64 / 125 */
static void hcvag_cell_pcts(unsigned char HCKL_FAR *o, int pm)
{
    int b = 128 + (int)((pm * 64) / 125);
    o[0] = HCVAG_T_PCTS;
    o[1] = 25u;
    o[2] = (unsigned char)(b < 0 ? 0 : (b > 255 ? 255 : b));
}

static void hcvag_cell_chars(unsigned char HCKL_FAR *o, char c1, char c2)
{
    o[0] = HCVAG_T_CHARS;
    o[1] = (unsigned char)c1;
    o[2] = (unsigned char)c2;
}

static void hcvag_cell_bits(unsigned char HCKL_FAR *o, unsigned char bits)
{
    o[0] = HCVAG_T_BITS;
    o[1] = bits;
    o[2] = 0u;
}

/* a VAG fault number from the P-code digits (105 = P0105 -> 16489) */
static unsigned int hcvag_dtc_number(unsigned int pcode)
{
    return (unsigned int)(16384u + pcode);
}

/* one fault in a 58 reply: hi lo status */
static unsigned char hcvag_put_dtc(unsigned char HCKL_FAR *o, unsigned int pcode,
                                   unsigned char active)
{
    unsigned int n = hcvag_dtc_number(pcode);
    o[0] = (unsigned char)(n >> 8);
    o[1] = (unsigned char)(n & 0xFFu);
    o[2] = (unsigned char)(active ? 0x24u : 0x20u);
    return 3u;
}

/* copy a text into n bytes, space padded */
static void hcvag_text(unsigned char HCKL_FAR *o, const char *s, unsigned char n)
{
    unsigned char i = 0u;
    while (i < n && s[i] != 0) {
        o[i] = (unsigned char)s[i];
        i++;
    }
    while (i < n) {
        o[i++] = 0x20u;
    }
}

/* THE 1A 9B REPLY, as VCDS-Lite 1.2 reads it (probe 2026-11-23: a reply of
   distinct characters, read off its screen):
     5A 9B
     [0..11]   VAG number, 12 characters ("ABC DEF GHI JKL" on screen)
     [12..15]  software version, 4 characters (appended to the component)
     [16]      not shown
     [17..19]  soft coding, 3 bytes (low 19 bits shown, "Soft. Coding")
     [20..25]  bit-packed device / importer / workshop numbers ("Geraet",
               "Imp:", "WSC") - zero here
     [26..45]  component text, 20 characters
   = 46 data bytes, 48 with the two header bytes. */
#define HCVAG_ID_LEN  48u
static unsigned char hcvag_ident(unsigned char HCKL_FAR *o, const char *vag12,
                                 const char *sw4, unsigned long coding,
                                 const char *component20)
{
    unsigned char i;
    o[0] = (unsigned char)(HCVAG_SID_ECUID + HCKLINE_RESP_OFFSET);
    o[1] = HCVAG_ID_VAG;
    hcvag_text(&o[2], vag12, 12u);
    hcvag_text(&o[14], sw4, 4u);
    o[18] = 0u;
    o[19] = (unsigned char)((coding >> 16) & 0x07u);
    o[20] = (unsigned char)((coding >> 8) & 0xFFu);
    o[21] = (unsigned char)(coding & 0xFFu);
    for (i = 22u; i < 28u; i++) {
        o[i] = 0u;
    }
    hcvag_text(&o[28], component20, 20u);
    return (unsigned char)HCVAG_ID_LEN;
}

#endif /* HCKWPVAG_H */
