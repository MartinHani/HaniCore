/*
 * test_hckw1281.c - host test for the KW1281 block protocol in hckline.c
 * (VCDS-Lite / VAG-COM / 1551-1552 style tester, 2026-11-24).
 *
 * The tester side is modelled byte by byte against the core: every byte of a
 * block but its 03 is answered with its complement, the ECU sends the next
 * byte only after it has the complement. The block layout and the four ident
 * blocks are the ones captured from the owner's stock 4B0907551F on the bench
 * (the maintainer's records). hckline_ext() is a MOCK of the
 * target's VAG services: it returns known cells, so the test can check that
 * the block carries exactly what the service gave.
 */
#include <assert.h>
#include <stdio.h>
#include <string.h>

#include "hckline.h"

static unsigned int g_cleared, g_basic;

/* the mock target services */
unsigned char hckline_ext(const unsigned char *d, unsigned char len, unsigned char *r)
{
    unsigned char i;
    if (d[0] == 0x1A && len >= 2 && d[1] == 0x9B) {
        memset(r, 0, 48);
        r[0] = 0x5A; r[1] = 0x9B;
        memcpy(&r[2], "HCO000001V1 ", 12);
        memcpy(&r[14], "V1.1", 4);
        r[19] = 0; r[20] = 0x16; r[21] = 0x50;          /* coding 5712 */
        memcpy(&r[28], "1452E2FF ME7.1 C4   ", 20);
        return 48;
    }
    if (d[0] == 0x21 && len >= 2 && (d[1] == 1 || d[1] == 60)) {
        r[0] = 0x61; r[1] = d[1];
        for (i = 0; i < 12; i++) r[2 + i] = (unsigned char)(0x10 * (d[1] == 60) + i);
        return 14;
    }
    if (d[0] == 0x18) {
        r[0] = 0x58; r[1] = 2;
        r[2] = 0x40; r[3] = 0x69; r[4] = 0x24;
        r[5] = 0x40; r[6] = 0x73; r[7] = 0x20;
        return 8;
    }
    if (d[0] == 0x14) { g_cleared++; r[0] = 0x54; r[1] = 0xFF; r[2] = 0; return 3; }
    if (d[0] == 0xB2 && len >= 5) {
        static unsigned int fan = 95;
        if (d[2] < 1 || d[2] > 3) return 0;
        if (d[1] == 2) { unsigned int v = (unsigned int)((d[3] << 8) | d[4]); if (v < 60 || v > 120) return 0; fan = v; }
        r[0] = 0xE6; r[1] = d[2]; r[2] = (unsigned char)(fan >> 8); r[3] = (unsigned char)fan;
        r[4] = 0xE7; { int q; for (q = 0; q < 4; q++) { r[5 + 3 * q] = 17; r[6 + 3 * q] = (unsigned char)('A' + q); r[7 + 3 * q] = (unsigned char)('a' + q); } }
        return 17;
    }
    if (d[0] == 0xB3 && len >= 2) {
        static unsigned char n = 0;
        if (d[1] == 0xFF) { n = 0; return 0; }
        if (n < 2) { n++; r[0] = 0xF5; r[1] = 3; r[2] = n; return 3; }
        n = 0; r[0] = 0x09; return 1;
    }
    if (d[0] == 0xB4) { r[0] = 0xF6; memcpy(&r[1], "HaniCore V1.1.1", 15); return 16; }
    if (d[0] == 0x30 && len >= 2) { if (d[1] == 60) g_basic++; r[0] = 0x70; r[1] = d[1]; return 2; }
    return 0;
}

static unsigned char pop(hckline_t *k)
{
    unsigned char b;
    assert(hckline_tx_pop(k, &b));
    return b;
}

/* the ECU sends a block; the tester complements every byte but the 03.
   Returns the length byte; the block (len..data, no 03) goes to blk. */
static unsigned char recv_block(hckline_t *k, unsigned long *t, unsigned char *blk)
{
    unsigned char len, i, b;
    len = pop(k);
    blk[0] = len;
    for (i = 0; i < len; i++) {                 /* bytes 0..len-1 are complemented */
        if (i > 0) { b = pop(k); blk[i] = b; }
        *t += 5000u;
        hckline_on_rx(k, (unsigned char)~blk[i], *t);
    }
    b = pop(k);
    assert(b == 0x03);                          /* the end byte, last of len+1 */
    assert(!hckline_tx_busy(k));
    return len;
}

/* the tester sends a block, the ECU complements every byte but the 03 */
static void send_block(hckline_t *k, unsigned long *t, unsigned char cnt,
                       unsigned char title, const unsigned char *data, unsigned char n)
{
    unsigned char blk[16], i, len = (unsigned char)(n + 3);
    blk[0] = len; blk[1] = cnt; blk[2] = title;
    for (i = 0; i < n; i++) blk[3 + i] = data[i];
    blk[3 + n] = 0x03;
    for (i = 0; i <= len; i++) {
        *t += 5000u;
        hckline_on_rx(k, blk[i], *t);
        if (i < len) assert(pop(k) == (unsigned char)~blk[i]);
    }
}

static void start(hckline_t *k, unsigned long *t, int kw)
{
    hckline_cfg_t cfg;
    unsigned char seq[3], b;
    unsigned int n = 0;
    hckline_default_cfg(&cfg);
    cfg.kw1281 = (unsigned char)kw;
    hckline_init(k, &cfg);
    *t = 1000u;
    hckline_on_slow_init(k, 0x01, *t);
    while (n < 3) {
        *t += 1000u; hckline_tick(k, *t);
        while (hckline_tx_pop(k, &b)) seq[n++] = b;
        assert(*t < 2000000u);
    }
    if (kw) { assert(seq[0] == 0x55 && seq[1] == 0x01 && seq[2] == 0x8A); }
    else    { assert(seq[0] == 0x55 && seq[1] == 0xEF && seq[2] == 0x8F); }
    *t += 5000u;
    hckline_on_rx(k, (unsigned char)~seq[2], *t);
    hckline_tick(k, *t);
}

int main(void)
{
    hckline_t k;
    unsigned long t;
    unsigned char b[64], d[4], cnt;
    unsigned char len;

    /* KWP stays the default: key bytes EF 8F, ECU complement ~01 */
    start(&k, &t, 0);
    assert(pop(&k) == 0xFE && k.state == HCKLINE_ST_SESSION);

    /* KW1281: key bytes 01 8A, then the four ident blocks */
    start(&k, &t, 1);
    assert(k.state == HCKLINE_ST_KW);
    len = recv_block(&k, &t, b);                       /* block 1: the part number */
    assert(len == 15 && b[1] == 1 && b[2] == 0xF6 && b[3] == ('H' | 0x80) && !memcmp(&b[4], "CO000001V1 ", 11));
    send_block(&k, &t, 2, 0x09, 0, 0);
    len = recv_block(&k, &t, b);                       /* block 2: 20 characters */
    assert(len == 23 && b[1] == 3 && b[2] == 0xF6 && !memcmp(&b[3], "1452E2FF ME7.1 C4   ", 20));
    send_block(&k, &t, 4, 0x09, 0, 0);
    len = recv_block(&k, &t, b);                       /* block 3: software version */
    assert(len == 7 && b[1] == 5 && !memcmp(&b[3], "V1.1", 4));
    send_block(&k, &t, 6, 0x09, 0, 0);
    len = recv_block(&k, &t, b);                       /* block 4: coding x2, workshop */
    assert(len == 8 && b[1] == 7 && b[3] == 0 && b[4] == 0x2C && b[5] == 0xA0
           && b[6] == 0 && b[7] == 0);
    send_block(&k, &t, 8, 0x09, 0, 0);
    len = recv_block(&k, &t, b);                       /* then an ACK */
    assert(len == 3 && b[1] == 9 && b[2] == 0x09);
    /* 'more data available' (bit 7 of the first character) -> VCDS asks for the ident again */
    send_block(&k, &t, 10, 0x00, 0, 0);
    len = recv_block(&k, &t, b);                       /* the Extra line */
    assert(len == 18 && b[1] == 11 && b[2] == 0xF6 && !memcmp(&b[3], "HaniCore V1.1.1", 15));
    send_block(&k, &t, 12, 0x09, 0, 0);
    len = recv_block(&k, &t, b);
    assert(len == 3 && b[1] == 13 && b[2] == 0x09);
    cnt = 14;

    /* ACK from the tester -> ACK */
    send_block(&k, &t, cnt, 0x09, 0, 0);
    len = recv_block(&k, &t, b);
    assert(len == 3 && b[1] == (unsigned char)(cnt + 1) && b[2] == 0x09);
    cnt += 2;

    /* group read 29 01 -> E7 with the four cells of the KWP service */
    d[0] = 1;
    send_block(&k, &t, cnt, 0x29, d, 1);
    len = recv_block(&k, &t, b);
    assert(len == 15 && b[2] == 0xE7 && b[3] == 0 && b[14] == 11);
    cnt += 2;

    /* Basic Settings 28 60: the adaptation starts, then the group is read */
    d[0] = 60;
    assert(g_basic == 0);
    send_block(&k, &t, cnt, 0x28, d, 1);
    len = recv_block(&k, &t, b);
    assert(g_basic == 1 && len == 15 && b[2] == 0xE7 && b[3] == 0x10);
    cnt += 2;

    /* a group the target does not have -> NAK */
    d[0] = 99;
    send_block(&k, &t, cnt, 0x29, d, 1);
    len = recv_block(&k, &t, b);
    assert(len == 3 && b[2] == 0x0A);
    cnt += 2;

    /* fault codes 07 -> FC with two codes */
    send_block(&k, &t, cnt, 0x07, 0, 0);
    len = recv_block(&k, &t, b);
    assert(len == 9 && b[2] == 0xFC && b[3] == 0x40 && b[4] == 0x69 && b[5] == 0x24
           && b[6] == 0x40 && b[7] == 0x73 && b[8] == 0x20);
    cnt += 2;

    /* clear 05 -> the service runs, ACK */
    assert(g_cleared == 0);
    send_block(&k, &t, cnt, 0x05, 0, 0);
    len = recv_block(&k, &t, b);
    assert(g_cleared == 1 && len == 3 && b[2] == 0x09);
    cnt += 2;

    /* adaptation: read channel 1, save 90, read again, a bad value is NAK */
    d[0] = 1;
    send_block(&k, &t, cnt, 0x21, d, 1);
    len = recv_block(&k, &t, b);
    assert(len == 19 && b[2] == 0xE6 && b[3] == 1 && b[4] == 0 && b[5] == 95
           && b[6] == 0xE7 && b[7] == 17 && b[8] == 'A' && b[9] == 'a' && b[16] == 17 && b[17] == 'D' && b[18] == 'd');
    cnt += 2;
    d[0] = 1; d[1] = 0; d[2] = 90;
    send_block(&k, &t, cnt, 0x2A, d, 3);
    len = recv_block(&k, &t, b);
    assert(len == 19 && b[2] == 0xE6 && b[5] == 90);
    cnt += 2;
    d[0] = 1; d[1] = 0; d[2] = 200;
    send_block(&k, &t, cnt, 0x2A, d, 3);
    len = recv_block(&k, &t, b);
    assert(len == 3 && b[2] == 0x0A);
    cnt += 2;

    /* output tests: the actuators come one per request, then ACK */
    d[0] = 0;
    send_block(&k, &t, cnt, 0x04, d, 1);
    len = recv_block(&k, &t, b);
    assert(len == 5 && b[2] == 0xF5 && b[3] == 3 && b[4] == 1);
    cnt += 2;
    send_block(&k, &t, cnt, 0x04, d, 1);
    len = recv_block(&k, &t, b);
    assert(len == 5 && b[2] == 0xF5 && b[4] == 2);
    cnt += 2;
    send_block(&k, &t, cnt, 0x04, d, 1);
    len = recv_block(&k, &t, b);
    assert(len == 3 && b[2] == 0x09);
    cnt += 2;

    /* end 06: the session closes */
    send_block(&k, &t, cnt, 0x06, 0, 0);
    assert(k.state == HCKLINE_ST_IDLE);

    /* AUTO (kw1281 = 2): key bytes 01 8A; 0x75 -> KW1281, 0x70 -> KWP2000 */
    {
        hckline_cfg_t cfg;
        unsigned char seq[3], q, bb;
        unsigned int nn = 0;
        int mode;
        for (mode = 0; mode < 2; mode++) {
            hckline_default_cfg(&cfg);
            cfg.kw1281 = 2;
            hckline_init(&k, &cfg);
            t = 1000u;
            hckline_on_slow_init(&k, 0x01, t);
            nn = 0;
            while (nn < 3) {
                t += 1000u; hckline_tick(&k, t);
                while (hckline_tx_pop(&k, &bb)) seq[nn++] = bb;
            }
            assert(seq[0] == 0x55 && seq[1] == 0x01 && seq[2] == 0x8A);
            t += 5000u;
            hckline_on_rx(&k, mode == 0 ? 0x75 : 0x70, t);   /* VCDS-Lite / our tools */
            hckline_tick(&k, t);
            if (mode == 0) {
                assert(k.state == HCKLINE_ST_KW);
            } else {
                assert(k.state == HCKLINE_ST_SESSION);
                assert(pop(&k) == 0xFE);                    /* the KWP ECU complement */
            }
        }
        (void)q;
    }

    /* a wrong complement from the tester ends the session */
    start(&k, &t, 1);
    b[0] = pop(&k);
    hckline_on_rx(&k, (unsigned char)(~b[0] ^ 0x55u), t + 5000u);
    assert(k.state == HCKLINE_ST_IDLE);

    printf("PASS: all hckw1281 host tests\n");
    return 0;
}
