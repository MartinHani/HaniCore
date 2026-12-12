/* Host test of firmware/engine/hctrans.c against a floating-point X-tau PLANT: the
 * port wall the model believes in, simulated independently. The claim under
 * test is the one the firmware makes: whatever the steady model wants, the
 * CYLINDER receives it, cycle by cycle, through tip-in, tip-out, a fuel cut
 * and its re-entry. */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "hctrans.h"

typedef struct { double film; } plant_t;

/* One cycle of the real wall: returns what reached the cylinder. */
static double plant_cycle(plant_t *p, double inj, double x, double alpha)
{
    double cyl = (1.0 - x) * inj + alpha * p->film;
    p->film = p->film + x * inj - alpha * p->film;
    return cyl;
}

static hctrans_in_t in_of(unsigned int base, unsigned int rpm)
{
    hctrans_in_t in;
    memset(&in, 0, sizeof in);
    in.base_us = base;
    in.rpm = rpm;
    in.dt_ms = (unsigned int)(2u * (60000u / rpm));   /* exactly one cycle */
    in.x_pm = 300u;
    in.tau_ms = 300u;
    return in;
}

/* Run n cycles, the model steering the plant; worst |cyl - want| / want over
   cycles `from`.. (the model and the plant start from the same empty wall). */
static double run(hctrans_t *s, plant_t *p, hctrans_in_t *in, int n, int from,
                  double *last_cyl)
{
    int i;
    double worst = 0.0, x = in->x_pm / 1000.0;
    for (i = 0; i < n; i++) {
        unsigned int out = hctrans_step(s, in);
        double a = s->alpha / 1000.0;
        double cyl = plant_cycle(p, (double)out, x, a);
        if (i >= from && s->want > 0u) {
            double e = fabs(cyl - s->want) / s->want;
            if (e > worst) worst = e;
        }
        *last_cyl = cyl;
    }
    return worst;
}

static void test_steady_and_steps(void)
{
    hctrans_t s;
    plant_t p = {0.0};
    hctrans_in_t in = in_of(5000u, 2000u);
    double cyl, w;

    hctrans_reset(&s);
    in.cranking = 1u;                     /* cranking builds the film     */
    run(&s, &p, &in, 40, 0, &cyl);
    in.cranking = 0u;
    w = run(&s, &p, &in, 200, 0, &cyl);
    assert(w < 0.01);
    assert(fabs(s.out - 5000.0) / 5000.0 < 0.01);        /* no bias          */
    printf("steady: out %u film %u us worst %.3f %%\n", s.out,
           s.film * HCTRANS_FILM_UNIT, w * 100);

    in.base_us = 9000u;                   /* tip-in                       */
    w = run(&s, &p, &in, 1, 0, &cyl);
    assert(s.out > 9000u);                /* the film takes its share     */
    w += run(&s, &p, &in, 100, 0, &cyl);
    assert(w < 0.01);
    printf("tip-in 5 -> 9 ms: first pulse over the want, cylinder within %.3f %%\n",
           w * 100);

    in.base_us = 3000u;                   /* tip-out                      */
    w = run(&s, &p, &in, 1, 0, &cyl);
    assert(s.out < 3000u);
    w += run(&s, &p, &in, 100, 0, &cyl);
    assert(w < 0.01);
    printf("tip-out 9 -> 3 ms: under the want, cylinder within %.3f %%\n", w * 100);
}

/* 2026-11-27, 018DC car: the tip-out share (out_pm). From the same state,
   a release 9 -> 3 ms with out_pm 500 takes HALF of what the full model
   takes; out_pm 0 and 1000 are the full model; a tip-in is not touched. */
static unsigned int first_pulse(unsigned int from_us, unsigned int to_us,
                                unsigned int out_pm)
{
    hctrans_t s;
    plant_t p = {0.0};
    hctrans_in_t in = in_of(from_us, 2000u);
    double cyl;
    hctrans_reset(&s);
    s.was_crank = 0u;
    run(&s, &p, &in, 300, 0, &cyl);       /* steady film at from_us       */
    in.base_us = to_us;
    in.out_pm = out_pm;
    run(&s, &p, &in, 1, 0, &cyl);
    return s.out;
}

static void test_tipout_share(void)
{
    unsigned int full = first_pulse(9000u, 3000u, 0u);
    unsigned int full2 = first_pulse(9000u, 3000u, 1000u);
    unsigned int half = first_pulse(9000u, 3000u, 500u);
    unsigned int in_full = first_pulse(5000u, 9000u, 0u);
    unsigned int in_half = first_pulse(5000u, 9000u, 500u);
    unsigned int expect = (unsigned int)(3000u - (3000u - full) / 2u);
    printf("tip-out share: release 9 -> 3 ms first pulse %u us (full), %u (50 %%, "
           "expected %u); tip-in 5 -> 9 ms %u / %u (untouched)\n",
           full, half, expect, in_full, in_half);
    assert(full < 3000u && full == full2);
    assert(half > full && (half + 1u >= expect && half <= expect + 1u));
    assert(in_half == in_full);
}

static void test_cut_and_reentry(void)
{
    hctrans_t s;
    plant_t p = {0.0};
    hctrans_in_t in = in_of(6000u, 3000u);
    double cyl, w;
    unsigned int film_before;

    hctrans_reset(&s);
    in.cranking = 0u;
    s.was_crank = 0u;
    run(&s, &p, &in, 300, 0, &cyl);
    film_before = s.film;
    in.cut = 1u;
    run(&s, &p, &in, 30, 0, &cyl);
    assert(s.out == 0u);
    assert(s.film < film_before / 4u);    /* the wall dried               */
    in.cut = 0u;
    w = run(&s, &p, &in, 1, 0, &cyl);
    assert(s.out > 6000u);                /* re-entry rebuilds the film   */
    w += run(&s, &p, &in, 60, 0, &cyl);
    assert(w < 0.01);
    printf("cut + re-entry: film %u us -> dry, re-entry pulse over the want, "
           "cylinder within %.3f %%\n", film_before * HCTRANS_FILM_UNIT, w * 100);
}

static void test_after_start(void)
{
    hctrans_t s;
    hctrans_in_t in = in_of(4000u, 1000u);
    unsigned int i, prev = 0xFFFFu;

    hctrans_reset(&s);
    in.x_pm = 0u;                         /* after-start alone            */
    in.as_pm = 500u;                      /* +50 %                        */
    in.as_decay_ms = 3000u;
    in.cranking = 1u;
    hctrans_step(&s, &in);
    assert(s.as_pm == 0u && s.out == 4000u);
    in.cranking = 0u;
    in.dt_ms = 100u;
    hctrans_step(&s, &in);
    assert(s.as_pm == 500u && s.out == 6000u);
    for (i = 0u; i < 40u; i++) {
        hctrans_step(&s, &in);
        assert(s.as_pm <= prev || prev == 0xFFFFu);
        prev = s.as_pm;
        if (i == 14u) {                   /* 1.5 s of 3: half left        */
            assert(s.as_pm >= 230u && s.as_pm <= 270u);
        }
    }
    assert(s.as_pm == 0u && s.out == 4000u);
    /* 2026-10-02: +150 % on a 20 ms pulse is 50 ms, exact - the product passes
       the 16-bit quotient the C167's DIVLU can return */
    hctrans_reset(&s);
    in = in_of(20000u, 1000u);
    in.x_pm = 0u;
    in.as_pm = 1500u;
    in.as_decay_ms = 60000u;
    in.dt_ms = 1u;
    s.was_crank = 0u;
    hctrans_step(&s, &in);
    assert(s.want >= 49990u && s.want <= 50000u);
    /* 2026-11-03 aseHold: held 1 s at the start value, then the full decay */
    hctrans_reset(&s);
    in = in_of(4000u, 1000u);
    in.x_pm = 0u;
    in.as_pm = 500u;
    in.as_decay_ms = 2000u;
    in.as_hold_ms = 1000u;
    in.cranking = 1u;
    hctrans_step(&s, &in);
    in.cranking = 0u;
    in.dt_ms = 100u;
    for (i = 0u; i < 10u; i++) {          /* 0..0.9 s: held               */
        hctrans_step(&s, &in);
        assert(s.as_pm == 500u);
    }
    for (i = 0u; i < 11u; i++) {          /* 1.0..2.0 s: decaying         */
        hctrans_step(&s, &in);
    }
    assert(s.as_pm >= 230u && s.as_pm <= 270u);   /* half of the decay */
    for (i = 0u; i < 12u; i++) hctrans_step(&s, &in);
    assert(s.as_pm == 0u);
    printf("after-start: +50 %% decays linearly to 0 over 3 s; +150 %% of "
           "20 ms is 50 ms; aseHold holds it first\n");
}

static void test_bounds(void)
{
    hctrans_t s;
    hctrans_in_t in = in_of(60000u, 20000u);
    unsigned int i;

    hctrans_reset(&s);
    in.x_pm = 2000u;                      /* refused above 90 %           */
    in.tau_ms = 65535u;
    in.as_pm = 60000u;
    in.as_decay_ms = 65535u;
    s.was_crank = 0u;
    for (i = 0u; i < 2000u; i++) {
        unsigned int out = hctrans_step(&s, &in);
        assert(out <= HCTRANS_OUT_MAX && s.film <= HCTRANS_FILM_MAX);
    }
    in.rpm = 30u;                         /* stopped: the film dries      */
    in.dt_ms = 200u;
    in.tau_ms = 100u;
    for (i = 0u; i < 50u; i++) hctrans_step(&s, &in);
    assert(s.film * HCTRANS_FILM_UNIT < 100u);
    assert(hctrans_lerp8(100u, 200u, 10u, 30u, 150u) == 20u);
    assert(hctrans_lerp8(100u, 200u, 30u, 10u, 150u) == 20u);
    assert(hctrans_lerp8(100u, 200u, 10u, 30u, 50u) == 10u);
    assert(hctrans_lerp8(100u, 200u, 10u, 30u, 250u) == 30u);
    assert(hctrans_lerp8(200u, 100u, 10u, 30u, 150u) == 10u);
    assert(hctrans_lerp8(0u, 65535u, 0u, 255u, 65534u) == 254u);
    printf("bounds: saturated inputs stay inside 0..60000 us, film dries "
           "when stopped, lerp clamps\n");
}

/* 2026-12-03, the 018DC car 30.11: X 60 %, tau 0.3 s, 13.5 ms per cycle at
   3200 rpm needs a film of ~75 ms. In 1 us counts it stopped at 60 ms and
   the steady pulse was ~30 % over the want (lambda 0.73 against 0.90).
   Steady here must be the want, and the cylinder must get it; then a film
   that still saturates (X 90 %, tau 5 s) must never ask for more. */
static void test_car_full_load(void)
{
    hctrans_t s;
    plant_t p = {0.0};
    hctrans_in_t in = in_of(13500u, 3200u);
    double cyl, w;
    unsigned int i, over = 0u;

    hctrans_reset(&s);
    s.was_crank = 0u;
    in.x_pm = 600u;
    in.tau_ms = 300u;
    run(&s, &p, &in, 400, 0, &cyl);
    w = run(&s, &p, &in, 100, 0, &cyl);
    printf("car full load 3200 rpm X 60 %% tau 0.3 s: film %u us, out %u for "
           "a want of %u, cylinder within %.3f %%\n",
           s.film * HCTRANS_FILM_UNIT, s.out, s.want, w * 100);
    assert(s.film < HCTRANS_FILM_MAX);
    assert(s.out <= 13700u && s.out >= 13300u);
    assert(w < 0.015);

    hctrans_reset(&s);
    s.was_crank = 0u;
    in = in_of(30000u, 7000u);
    in.x_pm = 900u;
    in.tau_ms = 5000u;
    for (i = 0u; i < 3000u; i++) {
        unsigned int full = (unsigned int)(s.film >= HCTRANS_FILM_MAX);
        hctrans_step(&s, &in);
        if (full && s.out > s.want) over++;   /* already at the ceiling */
    }
    printf("saturated film (X 90 %%, tau 5 s, 30 ms, 7000 rpm): film %u us, "
           "out %u, want %u\n", s.film * HCTRANS_FILM_UNIT, s.out, s.want);
    assert(s.film >= HCTRANS_FILM_MAX && over == 0u && s.out <= s.want);
}

/* 2026-12-04: the first running pulse must not depend on how long the starter
   turned (018DC car, 0 C: 30 ms cranking fuel, 9.5 ms running). */
static void test_crank_handoff(void)
{
    static const int cycles[4] = {1, 3, 6, 20};
    int i, k;
    for (i = 0; i < 4; i++) {
        hctrans_t s;
        hctrans_in_t in = in_of(30000u, 200u);
        hctrans_reset(&s);
        in.x_pm = 690u; in.tau_ms = 1200u; in.out_pm = 500u; in.cranking = 1u;
        for (k = 0; k < cycles[i]; k++) hctrans_step(&s, &in);
        in = in_of(9500u, 450u);
        in.x_pm = 690u; in.tau_ms = 1200u; in.out_pm = 500u;
        hctrans_step(&s, &in);
        printf("hand-off after %2d cranking cycles: %u us for %u\n", cycles[i],
               s.out, s.want);
        assert(fabs((double)s.out - s.want) / s.want < 0.01);
    }
}

/* ---- THE BOSCH ME7 WALL FILM (uk_model 1, %ESUK) ----------------------
   The claim: a load step adds (or leaves out) exactly the film difference
   WFRL(new) - WFRL(old), weighted by KFBAKL / KFVAKL, spread over the
   following injections, and nothing at steady load. The owner's stock
   018DC calibration (hanicore_presets.py _UK_BOSCH). */
static const unsigned int UK_AX[12] = {0, 8, 16, 24, 32, 40, 56, 72, 96, 128, 176, 240};
static const unsigned int UK_WF[12] = {21, 22, 24, 29, 38, 47, 66, 82, 103, 127, 153, 180};

static double uk_wf(double rl)                 /* 0.1 % rk */
{
    int i;
    if (rl <= UK_AX[0]) return UK_WF[0] * 40.0;
    for (i = 1; i < 12; i++) {
        if (rl < UK_AX[i]) {
            return 40.0 * (UK_WF[i - 1] + (UK_WF[i] - UK_WF[i - 1])
                   * (rl - UK_AX[i - 1]) / (double)(UK_AX[i] - UK_AX[i - 1]));
        }
    }
    return UK_WF[11] * 40.0;
}

static hctrans_in_t uk_in(unsigned int rpm, double rl, double us_per_pct)
{
    hctrans_in_t in;
    memset(&in, 0, sizeof in);
    in.rpm = rpm;
    in.dt_ms = 10u;
    in.uk_model = 1u;
    in.ncyl = 4u;
    in.rl_x10 = (unsigned int)(rl * 10.0 + 0.5);
    in.base_us = (unsigned int)(rl * us_per_pct + 0.5);
    in.wf_x10 = (unsigned int)(uk_wf(rl) + 0.5);
    in.acc_x16 = 29u;          /* KFBAKL 80 C, 1.81 */
    in.dec_x16 = 21u;          /* 75 % of it        */
    in.short_acc = 44u;
    in.short_dec = 36u;
    in.fast_pct = 25u;
    in.fast_min = 4u;
    in.slow_pm10 = 340u;
    return in;
}

/* run t_ms at one load; returns the extra open time the injections got,
   us: an injection every segment takes the value of the last call before
   it (the main loop computes, the injections use it) */
static double uk_t_inj;
static double uk_run(hctrans_t *s, hctrans_in_t *in, unsigned int t_ms,
                     unsigned int *first)
{
    unsigned int t;
    double seg = 120000.0 / ((double)in->rpm * in->ncyl), sum = 0.0;
    if (uk_t_inj < 0.0) uk_t_inj = 0.0;
    for (t = 0u; t < t_ms; t = (unsigned int)(t + in->dt_ms)) {
        unsigned int out = hctrans_step(s, in);
        if (first && t == 0u) *first = out;
        while (uk_t_inj < (double)(t + in->dt_ms)) {
            sum += (double)out - (double)s->want;
            uk_t_inj += seg;
        }
    }
    uk_t_inj -= t_ms;
    return sum;
}

static void test_bosch_film(void)
{
    hctrans_t s;
    hctrans_in_t lo, hi;
    double got, want, e;
    unsigned int first = 0u;

    /* idle 18 % -> 45 % load (3 -> 10 % throttle at idle on the car),
       warm; 111 us of open time per % of load */
    hctrans_reset(&s);
    lo = uk_in(800u, 18.0, 111.0);
    hi = uk_in(800u, 45.0, 111.0);
    got = uk_run(&s, &lo, 3000u, NULL);
    assert(fabs(got) < 1.0);                       /* steady: nothing */
    got = uk_run(&s, &hi, 15000u, &first);
    want = (uk_wf(45.0) - uk_wf(18.0)) * 29.0 / 16.0 * 11.1;
    e = fabs(got - want) / want;
    printf("bosch tip-in: extra %.0f us, the film difference %.0f us (%.1f %%),"
           " first pulse %u us for a want of %u\n", got, want, 100.0 * e,
           first, s.want);
    assert(e < 0.03);
    assert(first > s.want + s.want / 3u);          /* the fast part at once */
    assert(s.out <= s.want + s.want / 100u);       /* and it ends */

    /* tip-out at 2000 rpm (above the stall guard): the fuel left out is the
       difference weighted by KFVAKL */
    hctrans_reset(&s);
    lo = uk_in(2000u, 18.0, 111.0);
    hi = uk_in(2000u, 45.0, 111.0);
    lo.out_pm = 0u;
    (void)uk_run(&s, &hi, 3000u, NULL);
    got = uk_run(&s, &lo, 15000u, NULL);
    want = -(uk_wf(45.0) - uk_wf(18.0)) * 21.0 / 16.0 * 11.1;
    e = fabs(got - want) / -want;
    printf("bosch tip-out: left out %.0f us, the film difference %.0f us (%.1f %%)\n",
           got, want, 100.0 * e);
    assert(e < 0.03);

    /* cranking: no compensation, the stores stay empty */
    hctrans_reset(&s);
    hi = uk_in(250u, 45.0, 111.0);
    hi.cranking = 1u;
    lo = uk_in(250u, 18.0, 111.0);
    lo.cranking = 1u;
    (void)uk_run(&s, &lo, 500u, NULL);
    got = uk_run(&s, &hi, 500u, NULL);
    assert(fabs(got) < 1.0 && s.uk_fast == 0 && s.uk_slow == 0);
    printf("bosch: steady and cranking add nothing\n");
}

int main(void)
{
    test_bosch_film();
    test_steady_and_steps();
    test_cut_and_reentry();
    test_tipout_share();
    test_after_start();
    test_bounds();
    test_car_full_load();
    test_crank_handoff();
    printf("hctrans: ALL PASS\n");
    return 0;
}
