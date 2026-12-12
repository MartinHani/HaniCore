/*
 * hctrans.c - transient fuel core. Read hctrans.h first.
 *
 * Far on ME7.1.1: every division is DIV32U (Keil's inline 32/16 _div32u_,
 * a quotient that fits 16 bits by construction), every product a 16x16 into
 * a long - no ?C_ runtime helper.
 */
#include "hctrans.h"

/* A 32/16 unsigned division whose quotient fits 16 bits (every caller
   bounds it). Keil C166 emits the inline DIVLU for this shape; the host test's
   Keil check fails on any ?C_ helper call, so a compiler that does not is
   caught. */
#define DIV32U(n, d)  ((unsigned int)((unsigned long)(n) / (unsigned int)(d)))

void HCTRANS_FAR hctrans_reset(hctrans_t HCTRANS_MEM *s)
{
    s->film = 0u;
    s->acc_ms = 0u;
    s->as_ms = 0u;
    s->was_crank = 1u;
    s->pad = 0u;
    s->base = 0u;
    s->want = 0u;
    s->out = 0u;
    s->corr = 0;
    s->alpha = 0u;
    s->as_pm = 0u;
    s->uk_fast = 0;
    s->uk_slow = 0;
    s->uk_rel = 0;
    s->uk_wf = 0u;
    s->uk_seg = 0uL;
    s->uk_ok = 0u;
    s->uk_pad = 0u;
}

/* v x num / den with the sign of v; |v| <= 32000 and num <= den keep the
   quotient inside 16 bits (DIV32U). */
static int uk_part(int v, unsigned int num, unsigned int den)
{
    unsigned int m = (unsigned int)((v < 0) ? -v : v);
    unsigned int q = DIV32U((unsigned long)m * num, den);
    if (q == 0u && m != 0u && num != 0u) {
        q = 1u;                           /* a store always drains */
    }
    return (v < 0) ? -(int)q : (int)q;
}

static int uk_add(int a, int b)
{
    long t = (long)a + (long)b;
    if (t > HCTRANS_UK_STORE) t = HCTRANS_UK_STORE;
    if (t < -HCTRANS_UK_STORE) t = -HCTRANS_UK_STORE;
    return (int)t;
}

/* THE BOSCH ME7 WALL FILM (hctrans.h, %ESUK). Returns the open time this
   injection needs: want +/- the film's share. */
static unsigned int uk_step(hctrans_t HCTRANS_MEM *s, const hctrans_in_t *in,
                            unsigned int want)
{
    unsigned int wf = in->wf_x10, mag, w16, rkq, us, rate;
    unsigned char k = 0u;
    int rel, r, l, thr = (int)(in->fast_min * HCTRANS_UK_Q);

    if (wf > (unsigned int)(HCTRANS_UK_STORE / HCTRANS_UK_Q)) {
        wf = (unsigned int)(HCTRANS_UK_STORE / HCTRANS_UK_Q);
    }
    wf = (unsigned int)(wf * HCTRANS_UK_Q);
    /* the load step since the last call: its film difference into the
       stores, split fast / slow (KFABAK rising, KFAVAK falling) */
    if (!s->uk_ok) {
        s->uk_wf = wf;
        s->uk_ok = 1u;
    } else if (wf != s->uk_wf) {
        int d = (int)wf - (int)s->uk_wf;
        int f = uk_part(d, (d > 0) ? in->short_acc : in->short_dec, 100u);
        s->uk_wf = wf;
        s->uk_fast = uk_add(s->uk_fast, f);
        s->uk_slow = uk_add(s->uk_slow, (int)(d - f));
    }
    /* one release per injection (segment = 720 deg / cylinders): the
       stores drain by what each injection took; the value returned is the
       release the NEXT injection takes from the stores as they are now -
       so the first injection after a step already gets its fast part */
    rate = DIV32U((unsigned long)in->rpm * in->ncyl, 8u);
    s->uk_seg += (unsigned long)in->dt_ms * rate;
    for (;;) {
        r = uk_part(s->uk_fast, in->fast_pct, 100u);
        l = uk_part(s->uk_slow, in->slow_pm10, 10000u);
        if (r > thr) r -= thr; else if (r < -thr) r += thr; else r = 0;
        if (s->uk_seg < 15000uL || k >= 32u) {   /* 120000 / 8 */
            break;
        }
        s->uk_fast = (int)(s->uk_fast - r);
        s->uk_slow = (int)(s->uk_slow - l);
        s->uk_seg -= 15000uL;
        k++;
    }
    if (k >= 32u) {
        s->uk_seg = 0uL;
    }
    rel = uk_add(r, l);
    s->uk_rel = rel;
    if (rel == 0 || in->rl_x10 < 20u || in->rl_x10 > 8000u) {
        return want;
    }
    /* weight (KFBAKL / KFVAKL) and rk -> open time: base pulse per load */
    mag = (unsigned int)((rel < 0) ? -rel : rel);
    if (mag > 4000u) mag = 4000u;                 /* 100 % rk per injection */
    w16 = (rel > 0) ? in->acc_x16 : in->dec_x16;
    if (w16 > 255u) w16 = 255u;
    rkq = DIV32U((unsigned long)mag * w16 + 8u, 16u);  /* <= 63750, rounded */
    {
        /* rounded: a slow tail of < 1 us per injection must not vanish */
        unsigned int d = (unsigned int)(in->rl_x10 * (unsigned int)HCTRANS_UK_Q);
        unsigned long n = (unsigned long)rkq * s->base + (d >> 1);
        us = (n >= 30000uL * d) ? 30000u : DIV32U(n, d);
    }
    if (rel > 0) {
        unsigned long o = (unsigned long)want + us;
        return (unsigned int)((o > HCTRANS_OUT_MAX) ? HCTRANS_OUT_MAX : o);
    }
    return (want > us) ? (unsigned int)(want - us) : 0u;
}

unsigned char HCTRANS_FAR hctrans_lerp8(unsigned int x0, unsigned int x1,
                                        unsigned char v0, unsigned char v1,
                                        unsigned int x)
{
    unsigned int span, d;

    if (x1 <= x0 || x <= x0) {
        return v0;
    }
    if (x >= x1) {
        return v1;
    }
    span = (unsigned int)(x1 - x0);
    d = (unsigned int)(x - x0);
    if (v1 >= v0) {
        return (unsigned char)(v0 + (unsigned char)DIV32U(
            (unsigned long)(unsigned int)(v1 - v0) * d, span));
    }
    return (unsigned char)(v0 - (unsigned char)DIV32U(
        (unsigned long)(unsigned int)(v0 - v1) * d, span));
}

/* The evaporating fraction per cycle, per mille: Tc / (tau + Tc). */
static unsigned int alpha_pm(unsigned int tc_ms, unsigned int tau_ms)
{
    unsigned long sum = (unsigned long)tc_ms + (unsigned long)tau_ms;

    if (sum == 0uL) {
        return 1000u;
    }
    while (sum > 65535uL) {               /* keep the divisor 16-bit */
        sum >>= 1;
        tc_ms >>= 1;
    }
    return DIV32U((unsigned long)tc_ms * 1000u, (unsigned int)sum);
}

/* One engine cycle of the film: F <- F + X*I - alpha*F. */
static void film_cycle(hctrans_t HCTRANS_MEM *s, unsigned int x_pm,
                       unsigned int inj)
{
    /* film counts of HCTRANS_FILM_UNIT us, both rounded (no bias) */
    unsigned int dep = DIV32U((unsigned long)x_pm * inj + 8000u, 16000u);
    unsigned int ev = DIV32U((unsigned long)s->alpha * s->film + 500u, 1000u);
    unsigned long f = (unsigned long)s->film + dep;

    f = (f > ev) ? (f - ev) : 0uL;
    s->film = (unsigned int)((f > HCTRANS_FILM_MAX) ? HCTRANS_FILM_MAX : f);
}

unsigned int HCTRANS_FAR hctrans_step(hctrans_t HCTRANS_MEM *s,
                                      const hctrans_in_t *in)
{
    unsigned int x = in->x_pm;
    unsigned int base = in->base_us;
    unsigned int want, out, tc;
    unsigned char k, seed = 0u;

    if (x > HCTRANS_X_MAX) {
        x = HCTRANS_X_MAX;
    }
    if (base > HCTRANS_OUT_MAX) {
        base = HCTRANS_OUT_MAX;
    }
    s->base = base;

    /* ---- engine stopped: nothing injected, the film dries in time ---- */
    if (in->rpm < 50u || in->cranking || !in->uk_model) {
        s->uk_ok = 0u;                    /* Bosch: no UK in the start */
        s->uk_fast = 0;
        s->uk_slow = 0;
        s->uk_rel = 0;
        s->uk_seg = 0uL;
    }
    if (in->rpm < 50u) {
        unsigned int a = alpha_pm(in->dt_ms, in->tau_ms);
        s->film = (unsigned int)(s->film
                  - DIV32U((unsigned long)a * s->film, 1000u));
        s->acc_ms = 0u;
        s->was_crank = 1u;
        s->as_ms = 0u;
        s->want = base;
        s->out = in->cut ? 0u : base;
        s->corr = 0;
        s->as_pm = 0u;
        return s->out;
    }

    tc = (unsigned int)(2u * (60000u / in->rpm));   /* one cycle, ms */
    if (tc == 0u) {
        tc = 1u;
    }
    s->alpha = alpha_pm(tc, in->tau_ms);

    /* ---- after-start ---------------------------------------------- */
    if (in->cranking) {
        s->was_crank = 1u;
        s->as_ms = 0u;
        s->as_pm = 0u;
    } else {
        if (s->was_crank) {
            s->was_crank = 0u;
            s->as_ms = 0u;
            seed = 1u;
        }
        if (s->as_ms < in->as_hold_ms) {
            s->as_pm = in->as_pm;               /* held at its start value */
            {
                unsigned int n = (unsigned int)(s->as_ms + in->dt_ms);
                s->as_ms = (n < s->as_ms) ? 0xFFFFu : n;
            }
        } else if ((unsigned int)(s->as_ms - in->as_hold_ms) < in->as_decay_ms) {
            unsigned int t = (unsigned int)(s->as_ms - in->as_hold_ms);
            s->as_pm = DIV32U((unsigned long)in->as_pm
                              * (unsigned int)(in->as_decay_ms - t),
                              in->as_decay_ms);
            {
                unsigned int n = (unsigned int)(s->as_ms + in->dt_ms);
                s->as_ms = (n < s->as_ms) ? 0xFFFFu : n;
            }
        } else {
            s->as_pm = 0u;
        }
    }
    {
        /* as_pm reaches 2550; base x as_pm / 1000 would leave the
           16-bit quotient DIV32U needs (DIVLU overflow) for a pulse past
           25.7 ms - whole per-mille thousands multiply, the rest divides */
        unsigned int k = (unsigned int)(s->as_pm / 1000u);
        unsigned int fr = (unsigned int)(s->as_pm - k * 1000u);
        unsigned long w = (unsigned long)base * (unsigned int)(1u + k)
                        + DIV32U((unsigned long)base * fr, 1000u);
        want = (unsigned int)((w > HCTRANS_OUT_MAX) ? HCTRANS_OUT_MAX : w);
    }
    s->want = want;

    /* ---- the hand-off from cranking (hctrans.h): the film steady running
       would hold, F = X*M/alpha, whatever the starter did before ------- */
    if (seed) {
        unsigned long n = (unsigned long)x * want;
        unsigned int d = (unsigned int)(s->alpha * HCTRANS_FILM_UNIT);
        s->film = (n >= (unsigned long)HCTRANS_FILM_MAX * d)
                  ? HCTRANS_FILM_MAX : DIV32U(n, d);
        s->acc_ms = 0u;
    }

    /* ---- the injector's share: I = (M - alpha F) / (1 - X) ---------- */
    if (in->uk_model && !in->cranking) {
        /* the Bosch ME7 film (hctrans.h): stepped in a cut too - its stores
           drain while nothing is injected, as Bosch's B_redkl does */
        out = uk_step(s, in, want);
        if (in->cut) {
            out = 0u;
        } else {
            if (in->out_pm != 0u && in->out_pm < 1000u && out < want) {
                out = (unsigned int)(want - DIV32U((unsigned long)(unsigned int)(want - out)
                                                   * in->out_pm, 1000u));
            }
            if (out < want && in->rpm < HCTRANS_STALL_RPM) {
                out = want;
            }
        }
        s->film = 0u;
        s->acc_ms = 0u;
        s->out = out;
        s->corr = (int)((long)out - (long)want);
        return out;
    }
    if (in->cut) {
        out = 0u;
    } else if (in->cranking || x == 0u) {
        out = want;
    } else {
        unsigned long m = (unsigned long)want * 1000u;
        unsigned long af = (unsigned long)(s->alpha * HCTRANS_FILM_UNIT) * s->film;
        unsigned int den = (unsigned int)(1000u - x);
        if (af >= m) {
            out = 0u;
        } else {
            m -= af;
            if (m >= (unsigned long)HCTRANS_OUT_MAX * den) {
                out = HCTRANS_OUT_MAX;
            } else {
                out = DIV32U(m, den);
            }
        }
        /* A FILM AT ITS CEILING CANNOT BALANCE (hctrans.h): never more than
           the want then - the over-fuelling this ceiling caused before. */
        if (s->film >= HCTRANS_FILM_MAX && out > want) {
            out = want;
        }
        /* THE TIP-OUT SHARE (hctrans.h out_pm): a release takes only that
           share of what the model would remove. The film is then stepped
           with what was really injected, so the mass balance stays true. */
        if (out < want && in->out_pm != 0u && in->out_pm < 1000u) {
            out = (unsigned int)(want - DIV32U((unsigned long)(unsigned int)(want - out)
                                               * in->out_pm, 1000u));
        }
        /* AT STALLING SPEED THE FILM TAKES NOTHING (2026-12-05, 018DC car):
           the first start at 2 C sagged 486 -> 380 rpm, a longer cycle means
           a larger evaporating share, and the model took 20 % off a dying
           engine's fuel. */
        if (out < want && in->rpm < HCTRANS_STALL_RPM) {
            out = want;
        }
    }
    s->out = out;
    s->corr = (int)((long)out - (long)want);

    /* ---- the film, once per engine cycle of elapsed time ------------ */
    {
        unsigned int acc = (unsigned int)(s->acc_ms + in->dt_ms);
        if (acc < s->acc_ms) acc = 0xFFFFu;
        /* up to 16 cycles a call (2026-11-28): it was 4, and a main-loop
           pass of 100..180 ms above 3000 rpm (the 018DC car) holds 5..9
           cycles - the rest were dropped, the film evaporated too slowly
           in the model and a release took too much fuel away (lambda 3+) */
        for (k = 0u; k < 16u && acc >= tc; k++) {
            film_cycle(s, x, out);
            acc = (unsigned int)(acc - tc);
        }
        s->acc_ms = (k >= 16u) ? 0u : acc;
    }
    return out;
}
