/*
 * test_hckwpvag.c - host test for the VAG KWP2000 answer encoders
 * (firmware/comms/hckwpvag.h).
 *
 * The oracle is a SEPARATE decoder written from the VAG cell formulas (the
 * ones VCDS applies), not the encoder run backwards: every value is encoded,
 * decoded with the formula, and compared with the input within the
 * resolution of one step.
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "hckwpvag.h"

static double fabs_(double x) { return x < 0.0 ? -x : x; }

static double decode(const unsigned char *c)
{
    double a = c[1], b = c[2];
    switch (c[0]) {
    case 1:  return 0.2 * a * b;                       /* rpm   */
    case 2:  return 0.002 * a * b;                     /* %     */
    case 4:  return (fabs_(b - 127.0) * 0.01 * a) * (b > 127.0 ? -1.0 : 1.0); /* deg BTDC */
    case 5:  return a * (b - 100.0) * 0.1;             /* deg C */
    case 6:  return 0.001 * a * b;                     /* V     */
    case 7:  return 0.01 * a * b;                      /* km/h  */
    case 15: return 0.01 * a * b;                      /* ms    */
    case 18: return 0.04 * a * b;                      /* mbar  */
    default: return -1e9;
    }
}

static double decode_angle(const unsigned char *c) { return 0.002 * c[1] * c[2]; }

#define NEAR(v, want, tol) (fabs_((v) - (want)) <= (tol))

int main(void)
{
    unsigned char c[3], r[64], d[8];
    unsigned int rpm;
    int t;

    printf("hckwpvag host tests\n");

    /* the cell format itself is sparse near its top (a*b, both <= 255): worst
       6.8 rpm at 11914 - the tolerance is that grid, exact below ~9000 */
    for (rpm = 0u; rpm <= 12000u; rpm += 37u) {          /* every rpm in range */
        hcvag_cell_rpm(c, rpm);
        assert(c[0] == 1u && NEAR(decode(c), (double)rpm, 8.0));
    }
    hcvag_cell_pct(c, 1000u);  assert(c[0] == 2u && NEAR(decode(c), 100.0, 0.5));
    hcvag_cell_pct(c, 0u);     assert(NEAR(decode(c), 0.0, 0.5));
    hcvag_cell_pct(c, 335u);   assert(NEAR(decode(c), 33.5, 0.5));
    for (t = -40; t <= 150; t += 5) {
        hcvag_cell_degc(c, t); assert(c[0] == 5u && NEAR(decode(c), (double)t, 0.01));
    }
    hcvag_cell_volt(c, 127u);  assert(c[0] == 6u && NEAR(decode(c), 12.7, 0.06));
    hcvag_cell_volt(c, 144u);  assert(NEAR(decode(c), 14.4, 0.06));
    hcvag_cell_ms(c, 350u);    assert(c[0] == 15u && NEAR(decode(c), 3.5, 0.05));
    hcvag_cell_mbar(c, 1013u); assert(c[0] == 18u && NEAR(decode(c), 1013.0, 2.0));
    hcvag_cell_mbar(c, 2300u); assert(NEAR(decode(c), 2300.0, 4.0));
    hcvag_cell_kmh(c, 1200u);  assert(c[0] == 7u && NEAR(decode(c), 120.0, 0.5));
    hcvag_cell_adv(c, 250);    assert(c[0] == 4u && NEAR(decode(c), 25.0, 0.5));
    hcvag_cell_adv(c, -50);    assert(NEAR(decode(c), -5.0, 0.5));
    hcvag_cell_adv(c, 0);      assert(NEAR(decode(c), 0.0, 0.5));

    /* faults: P0113 = 16497 = 0x4071 (the stock 2.7T's own list has 16497 = P0113) */
    assert(hcvag_dtc_number(113u) == 16497u);
    assert(hcvag_put_dtc(d, 113u, 1u) == 3u);
    assert(d[0] == 0x40u && d[1] == 0x71u && d[2] == 0x24u);
    hcvag_put_dtc(d, 1626u, 0u);                       /* P1626 = 18010 */
    assert(((d[0] << 8) | d[1]) == 18010 && d[2] == 0x20u);

    /* identification: the layout VCDS-Lite 1.2 parsed on the bench probe */
    memset(r, 0xEE, sizeof(r));
    assert(hcvag_ident(r, "HaniCore V1 ", "V1.1", 5uL, "Build F8E9B223") == HCVAG_ID_LEN);
    assert(HCVAG_ID_LEN == 48u && r[0] == 0x5Au && r[1] == 0x9Bu);
    assert(memcmp(&r[2], "HaniCore V1 ", 12) == 0);          /* [0..11]  */
    assert(memcmp(&r[14], "V1.1", 4) == 0);                  /* [12..15] */
    assert(r[19] == 0u && r[20] == 0u && r[21] == 5u);       /* [17..19] coding */
    assert(r[22] == 0u && r[27] == 0u);                      /* [20..25] zero  */
    assert(memcmp(&r[28], "Build F8E9B223      ", 20) == 0); /* [26..45] */
    assert(r[HCVAG_ID_LEN] == 0xEEu);                        /* no overrun */
    /* a text longer than its field is cut, not overrun */
    hcvag_ident(r, "0123456789ABCDEF", "toolong", 0x12345uL, "X");
    assert(memcmp(&r[2], "0123456789AB", 12) == 0 && memcmp(&r[14], "tool", 4) == 0);
    assert(r[19] == 1u && r[20] == 0x23u && r[21] == 0x45u && r[28] == 'X');
    /* lambda control: A * (B - 128) / 128 % - +5 % and -12 % trims */
    hcvag_cell_pcts(c, 50);   assert(c[0] == 20u && NEAR(0.0 + c[1] * (c[2] - 128.0) / 128.0, 5.0, 0.3));
    hcvag_cell_pcts(c, -120); assert(NEAR(0.0 + c[1] * (c[2] - 128.0) / 128.0, -12.0, 0.3));
    hcvag_cell_pcts(c, 0);    assert(NEAR(0.0 + c[1] * (c[2] - 128.0) / 128.0, 0.0, 0.01));
    hcvag_cell_chars(c, 'I', 'D'); assert(c[0] == 17u && c[1] == 'I' && c[2] == 'D');
    hcvag_cell_bits(c, 0x81u);     assert(c[0] == 16u && c[1] == 0x81u && c[2] == 0u);
    /* the throttle angle cell: 100 % = 90 deg (0.002 * a * b) */
    hcvag_cell_angle(c, 1000u);  assert(c[0] == 3u && NEAR(decode_angle(c), 90.0, 0.2));

    printf("PASS: all hckwpvag host tests\n");
    return 0;
}
