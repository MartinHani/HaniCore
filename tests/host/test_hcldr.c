/*
 * test_hcldr.c - the boost control core (hcldr.c), gcc -std=c89.
 * Run by tools/test_hcldr_host.py (which also runs the negative controls
 * and the Keil no-helper check).
 *
 * The plant: a turbo whose achievable pressure rises with rpm (spool), a
 * wastegate whose spring alone holds 140 kPa, the valve adding up to 120 kPa
 * at 100 % duty, and a first-order response (tau 0.4 s = 20 steps of 20 ms).
 * Crude, but it has the two properties the controller must survive: a target
 * the turbo cannot reach yet, and a lag.
 */
#include <assert.h>
#include <math.h>
#include <stdio.h>
#include <string.h>
#include "hcldr.h"

typedef struct { double map; unsigned int rpm; } plant_t;

static double pmax(unsigned int rpm)       /* kPa absolute */
{
    double f = ((double)rpm - 2000.0) / 2000.0;
    if (f < 0.0) f = 0.0;
    if (f > 1.0) f = 1.0;
    return 100.0 + 170.0 * f;
}

static void plant_step(plant_t *p, unsigned int duty_x10)
{
    double eq = 140.0 + 120.0 * duty_x10 / 1000.0;
    if (eq > pmax(p->rpm)) eq = pmax(p->rpm);
    p->map += (eq - p->map) / 20.0;
}

static hcldr_cfg_t cfg_closed(void)
{
    hcldr_cfg_t c;
    memset(&c, 0, sizeof c);
    c.closed = 1u;
    c.min_rpm = 1500u;
    c.min_tps_x10 = 300u;
    c.cl_min_map_x10 = 1100u;
    c.kp = 60u;          /* 0.60 duty x10 per 0.1 kPa per step */
    c.ki = 4u;
    c.i_band_x10 = 200u; /* integrate within 20 kPa of the target */
    c.kd = 0u;
    c.cut_x10 = 2200u;
    c.hyst_x10 = 150u;
    return c;
}

static hcldr_in_t input(const plant_t *p, unsigned int target_x10)
{
    hcldr_in_t in;
    in.rpm = p->rpm;
    in.tps_x10 = 900u;
    in.map_x10 = (unsigned int)(p->map * 10.0 + 0.5);
    in.map_ok = 1u;
    in.enabled = 1u;
    in.keyoff = 0u;
    in.open_x10 = 300u;
    in.target_x10 = target_x10;
    return in;
}

static void test_overboost(void)
{
    hcldr_cfg_t c = cfg_closed();
    hcldr_t b;
    hcldr_in_t in;
    hcldr_reset(&b);
    {
        plant_t p; p.map = 150.0; p.rpm = 5000u;
        in = input(&p, 1800u);
    }
    in.enabled = 0u;                              /* boost control OFF      */
    in.map_x10 = 2199u; assert(hcldr_step(&b, &c, &in) == 0u && !b.cut);
    in.map_x10 = 2200u; hcldr_step(&b, &c, &in); assert(b.cut && b.state == HCLDR_S_CUT && b.cuts == 1u);
    in.map_x10 = 2100u; hcldr_step(&b, &c, &in); assert(b.cut);          /* inside the hysteresis */
    in.map_x10 = 2051u; hcldr_step(&b, &c, &in); assert(b.cut);
    in.map_x10 = 2049u; hcldr_step(&b, &c, &in); assert(!b.cut);
    in.map_x10 = 2300u; hcldr_step(&b, &c, &in); assert(b.cut && b.cuts == 2u);
    in.map_x10 = 2400u; hcldr_step(&b, &c, &in); assert(b.cuts == 2u);   /* one event */
    /* a page of zeros still protects: 220 kPa / 15 kPa */
    c.cut_x10 = 0u; c.hyst_x10 = 0u; hcldr_reset(&b);
    in.map_x10 = 2200u; hcldr_step(&b, &c, &in); assert(b.cut);
    in.map_x10 = 2051u; hcldr_step(&b, &c, &in); assert(b.cut);
    in.map_x10 = 2049u; hcldr_step(&b, &c, &in); assert(!b.cut);
    /* hysteresis >= limit is clamped (release one count below) */
    c.cut_x10 = 1500u; c.hyst_x10 = 4000u; hcldr_reset(&b);
    in.map_x10 = 1500u; hcldr_step(&b, &c, &in); assert(b.cut);
    in.map_x10 = 2u;    hcldr_step(&b, &c, &in); assert(b.cut);
    in.map_x10 = 0u;    hcldr_step(&b, &c, &in); assert(!b.cut);
    printf("overboost: latches at the limit with boost control OFF, releases only below limit-hyst, "
           "one count per event, defaults protect\n");
}

static void test_sensor(void)
{
    hcldr_cfg_t c = cfg_closed();
    hcldr_t b;
    plant_t p; hcldr_in_t in;
    p.map = 150.0; p.rpm = 4000u;
    hcldr_reset(&b);
    in = input(&p, 1800u);
    in.map_x10 = 2500u; hcldr_step(&b, &c, &in); assert(b.cut);
    in.map_ok = 0u;
    assert(hcldr_step(&b, &c, &in) == 0u && b.state == HCLDR_S_SENSOR && !b.cut);
    c.closed = 0u;
    in.open_x10 = 500u;
    assert(hcldr_step(&b, &c, &in) == 0u && b.state == HCLDR_S_SENSOR);
    printf("sensor: no valid pressure -> valve 0 in open AND closed loop, no fuel cut on a guess\n");
}

static void test_gates(void)
{
    hcldr_cfg_t c = cfg_closed();
    hcldr_t b;
    plant_t p; hcldr_in_t in;
    unsigned int i;
    p.map = 150.0; p.rpm = 4000u;
    hcldr_reset(&b);
    for (i = 0u; i < 50u; i++) { in = input(&p, 1600u); hcldr_step(&b, &c, &in); }
    assert(b.integ100 != 0L);
    in = input(&p, 1600u); in.keyoff = 1u;
    assert(hcldr_step(&b, &c, &in) == 0u && b.state == HCLDR_S_OFF && b.integ100 == 0L);
    for (i = 0u; i < 50u; i++) { in = input(&p, 1600u); hcldr_step(&b, &c, &in); }
    in = input(&p, 1600u); in.rpm = 1499u;
    assert(hcldr_step(&b, &c, &in) == 0u && b.state == HCLDR_S_BELOW && b.integ100 == 0L);
    in = input(&p, 1600u); in.tps_x10 = 299u;
    assert(hcldr_step(&b, &c, &in) == 0u && b.state == HCLDR_S_BELOW);
    in = input(&p, 1600u); in.enabled = 0u;
    assert(hcldr_step(&b, &c, &in) == 0u && b.state == HCLDR_S_OFF);
    /* open loop, clamped, flagged saturated at the ends */
    c.closed = 0u;
    in = input(&p, 1600u); in.open_x10 = 1500u;
    assert(hcldr_step(&b, &c, &in) == 1000u && b.state == (HCLDR_S_OPEN | HCLDR_S_SAT));
    in.open_x10 = 420u;
    assert(hcldr_step(&b, &c, &in) == 420u && b.state == HCLDR_S_OPEN);
    /* closed loop below its pressure threshold = open loop, PID reset */
    c.closed = 1u;
    for (i = 0u; i < 50u; i++) { in = input(&p, 1600u); hcldr_step(&b, &c, &in); }
    in = input(&p, 1600u); in.map_x10 = 1099u;
    assert(hcldr_step(&b, &c, &in) == 300u && b.state == HCLDR_S_OPEN && b.integ100 == 0L);
    printf("gates: key-off / disabled / below floor -> 0 and PID reset; open loop clamped; "
           "closed loop below its map threshold runs open\n");
}

/* run the closed loop; returns the peak pressure (kPa) after t_from steps */
static double run(hcldr_t *b, const hcldr_cfg_t *c, plant_t *p, unsigned int target_x10,
                  unsigned int steps, unsigned int t_from, double *final)
{
    unsigned int i;
    double peak = 0.0;
    for (i = 0u; i < steps; i++) {
        hcldr_in_t in = input(p, target_x10);
        unsigned int duty = hcldr_step(b, c, &in);
        assert(duty <= 1000u);
        assert(!b->cut);
        plant_step(p, duty);
        if (i >= t_from && p->map > peak) peak = p->map;
    }
    if (final) *final = p->map;
    return peak;
}

static void test_tracking(void)
{
    hcldr_cfg_t c = cfg_closed();
    hcldr_t b;
    plant_t p;
    double fin, peak;
    hcldr_reset(&b);
    p.map = 140.0; p.rpm = 4500u;
    peak = run(&b, &c, &p, 1800u, 400u, 0u, &fin);
    printf("tracking: target 180 kPa at 4500 rpm -> %.1f kPa after 8 s, peak %.1f\n", fin, peak);
    assert(fin > 179.0 && fin < 181.0);
    assert(peak < 184.0);
}

static void test_windup(void)
{
    hcldr_cfg_t c = cfg_closed();
    hcldr_t b;
    plant_t p;
    double fin, peak;
    unsigned int i;
    hcldr_reset(&b);
    /* 10 s at 2600 rpm: the turbo makes at most 151 kPa, target 190 */
    p.map = 140.0; p.rpm = 2600u;
    (void)run(&b, &c, &p, 1900u, 500u, 0u, 0);
    /* then it spools: rpm ramps to 5000 in 1 s */
    peak = 0.0;
    for (i = 0u; i < 400u; i++) {
        hcldr_in_t in;
        unsigned int duty;
        p.rpm = i < 50u ? 2600u + i * 48u : 5000u;
        in = input(&p, 1900u);
        duty = hcldr_step(&b, &c, &in);
        assert(!b.cut);
        plant_step(&p, duty);
        if (p.map > peak) peak = p.map;
    }
    fin = p.map;
    printf("windup: 10 s against an unreachable target, then spool -> peak %.1f kPa, final %.1f\n",
           peak, fin);
    assert(peak < 193.0);
    assert(fin > 189.0 && fin < 191.0);
}

static void test_saturation_low(void)
{
    hcldr_cfg_t c = cfg_closed();
    hcldr_t b;
    plant_t p;
    unsigned int i, reached = 0u;
    hcldr_reset(&b);
    /* 10 s asking for 128 kPa - inside the band, but below what the
       wastegate spring holds (140): the output sits at 0 */
    p.map = 140.0; p.rpm = 4500u;
    for (i = 0u; i < 500u; i++) {
        hcldr_in_t in = input(&p, 1280u);
        plant_step(&p, hcldr_step(&b, &c, &in));
    }
    assert(b.duty_x10 < 30u);                     /* at (or next to) 0 */
    /* then the target returns to 150 kPa: it must be reached promptly */
    for (i = 0u; i < 500u; i++) {
        hcldr_in_t in = input(&p, 1500u);
        plant_step(&p, hcldr_step(&b, &c, &in));
        if (!reached && p.map > 149.0) reached = i + 1u;
    }
    printf("saturated at 0 for 10 s, then target 150 kPa: reached in %u ms, I part %d\n",
           reached * 20u, b.i_x10);
    assert(reached && reached * 20u <= 2000u);
}

static void test_d_on_measurement(void)
{
    hcldr_cfg_t c = cfg_closed();
    hcldr_t b;
    plant_t p;
    hcldr_in_t in;
    unsigned int d0, d1;
    c.kd = 400u;
    hcldr_reset(&b);
    p.map = 150.0; p.rpm = 4500u;
    in = input(&p, 1500u); d0 = hcldr_step(&b, &c, &in);
    in = input(&p, 1500u); (void)hcldr_step(&b, &c, &in);
    in = input(&p, 1800u); d1 = hcldr_step(&b, &c, &in);   /* target step, map constant */
    assert(b.d_x10 == 0);
    printf("derivative on the measurement: a 30 kPa target step gives D = 0 (duty %u -> %u)\n", d0, d1);
    /* and D does act on a moving pressure */
    in = input(&p, 1800u); in.map_x10 = 1520u; (void)hcldr_step(&b, &c, &in);
    assert(b.d_x10 == -80);
}

/* 2026-12-15 (018DC car): after an overshoot the integral was about -30 %
   and stayed frozen while the boost sat more than the band below target -
   ~20 kPa under target for 3+ s. Far below target a NEGATIVE integral now
   unwinds to 0, never above (no positive wind-up while spooling). */
static void test_unwind_negative(void)
{
    hcldr_cfg_t c = cfg_closed();
    hcldr_t b;
    plant_t p;
    unsigned int i;
    hcldr_reset(&b);
    p.map = 150.0; p.rpm = 4500u;
    b.integ100 = -30000L;                          /* -30 % from an overshoot */
    for (i = 0u; i < 60u; i++) {
        hcldr_in_t in = input(&p, 2000u);          /* 50 kPa under target */
        (void)hcldr_step(&b, &c, &in);
        assert(b.integ100 <= 0L);
    }
    assert(b.integ100 == 0L);
    /* a zero integral far below target still does not wind up */
    for (i = 0u; i < 60u; i++) {
        hcldr_in_t in = input(&p, 2000u);
        (void)hcldr_step(&b, &c, &in);
    }
    assert(b.integ100 == 0L);
    printf("far below target: a -30 %% integral unwinds to 0 and stops there\n");
}

/* ---- the spool brake (2026-12-15) --------------------------------------
   THE CAR'S PLANT: fitted to the 018DC's 249.7 kPa pull (phone log 15 Dec
   19:02, .scratch/boost-sim/fit4.py + plant_one_L0.2, rms 2.7 kPa replayed
   with the car's own duty). The wastegate stays shut until the actuator
   (boost bled by the N75: x (1 - duty)) passes ~83 kPa, then snaps open;
   exhaust energy grows with rpm and boost; the valve acts 0.2 s late.
   Driven like that pull: 1590 -> 3115 rpm in 4.4 s, the target ramp
   162 -> 219, the evening tune's duty row (tps 100) and PID. */
typedef struct { double p, w, g; double hist[21]; } turbo_t;
static double turbo_step(turbo_t *t, unsigned int duty_x10, double rpm)
{
    const double dt = 0.01;
    double ud = t->hist[0], pa, gs, drive;
    memmove(t->hist, t->hist + 1, sizeof t->hist - sizeof t->hist[0]);
    t->hist[20] = duty_x10 / 1000.0;
    pa = (t->p > 100.0 ? t->p - 100.0 : 0.0) * (1.0 - 0.99998 * ud);
    gs = (pa - 83.155) / 6.075;
    if (gs < 0.0) gs = 0.0;
    if (gs > 1.0) gs = 1.0;
    t->g += dt / 0.0793 * (gs - t->g);
    drive = 30.01 + 105.195 * pow(rpm / 3000.0, 0.23205) * pow(t->p / 100.0, 1.09677) * (1.0 - t->g);
    t->w += dt / 0.62281 * (drive - t->w);
    t->p += dt / 0.13827 * (t->w - t->p);
    return t->p;
}

static double lerp(double x, const double *xs, const double *ys, int n)
{
    int i;
    if (x <= xs[0]) return ys[0];
    for (i = 1; i < n; i++)
        if (x <= xs[i]) return ys[i - 1] + (ys[i] - ys[i - 1]) * (x - xs[i - 1]) / (xs[i] - xs[i - 1]);
    return ys[n - 1];
}

/* returns the highest pressure over target in the run; *first = the FIRST
   peak's (the spool's own overshoot: from target-10 until the pressure turns
   down) - that is the brake's job; what follows is the PID's (2026-12-16) */
static double spool_run(unsigned int lead, unsigned int brake, double *reach_s, double *first)
{
    static const double T[9] = {0, 0.5, 1, 1.5, 2, 2.5, 3, 3.5, 4};
    static const double RPM[9] = {1590, 1697, 1824, 1970, 2155, 2365, 2622, 2915, 3115};
    static const double TGT[9] = {162, 169, 178, 186, 196.5, 206, 211.8, 216, 218.9};
    static const double DX[7] = {1400, 1850, 2300, 2750, 3200, 3650, 4100};
    static const double DY[7] = {90, 95, 70, 55, 58, 51, 44.5};
    hcldr_cfg_t c = cfg_closed();
    hcldr_t b;
    turbo_t t;
    unsigned int i, duty = 0u;
    double peak = 0.0, tt, rpm, tgt, ptop = 0.0;
    int frozen = 0;
    hcldr_reset(&b);
    memset(&t, 0, sizeof t);
    t.p = t.w = 105.8;
    c.min_rpm = 1500u; c.min_tps_x10 = 300u;
    c.cl_min_map_x10 = 1400u; c.i_band_x10 = 150u;
    c.kp = 45u; c.ki = 3u; c.kd = 400u;            /* the car's evening page */
    c.cut_x10 = 2500u; c.hyst_x10 = 150u;
    c.lead_x10ms = lead; c.brake_x10 = brake;
    *reach_s = -1.0;
    *first = -999.0;
    for (i = 0u; i < 440u; i++) {                  /* 10 ms plant, 20 ms controller */
        tt = i * 0.01;
        rpm = lerp(tt, T, RPM, 9);
        tgt = lerp(tt, T, TGT, 9);
        if ((i & 1u) == 0u) {
            hcldr_in_t in;
            in.rpm = (unsigned int)rpm; in.tps_x10 = 1000u;
            in.map_x10 = (unsigned int)(t.p * 10.0 + 0.5);
            in.map_ok = 1u; in.enabled = 1u; in.keyoff = 0u;
            in.open_x10 = (unsigned int)(lerp(rpm, DX, DY, 7) * 10.0 + 0.5);
            in.target_x10 = (unsigned int)(tgt * 10.0 + 0.5);
            duty = hcldr_step(&b, &c, &in);
        }
        (void)turbo_step(&t, duty, rpm);
        if (t.p - tgt > peak) peak = t.p - tgt;
        if (*reach_s < 0.0 && t.p >= tgt - 10.0) *reach_s = tt;
        if (*reach_s >= 0.0 && !frozen) {
            if (t.p - tgt > *first) *first = t.p - tgt;
            if (t.p > ptop) ptop = t.p;
            else if (t.p < ptop - 0.5) frozen = 1;
        }
    }
    return peak;
}

static void test_spool_brake(void)
{
    hcldr_cfg_t c = cfg_closed();
    hcldr_t b;
    hcldr_in_t in;
    double r0, r1, pk0, pk1, f0, f1;
    unsigned int i;
    /* off unless both settings are set, and only in closed mode */
    for (i = 0u; i < 3u; i++) {
        hcldr_reset(&b);
        c = cfg_closed();
        c.cl_min_map_x10 = 2500u;                  /* open-loop part */
        c.lead_x10ms = i == 1u ? 0u : 30u; c.brake_x10 = i == 2u ? 0u : 30u;
        if (i == 0u) c.closed = 0u;
        in.rpm = 3000u; in.tps_x10 = 900u; in.map_ok = 1u; in.enabled = 1u; in.keyoff = 0u;
        in.open_x10 = 800u; in.target_x10 = 2000u;
        for (in.map_x10 = 1500u; in.map_x10 < 2000u; in.map_x10 += 20u)
            assert(hcldr_step(&b, &c, &in) == 800u && !(b.state & HCLDR_S_BRAKE));
    }
    /* rising 100 kPa/s, 30 kPa under target, 0.3 s look-ahead: predicted is
       at the target -> the brake starts; nearer, it takes more */
    hcldr_reset(&b);
    c = cfg_closed(); c.cl_min_map_x10 = 2500u; c.lead_x10ms = 30u; c.brake_x10 = 30u;
    in.open_x10 = 800u; in.target_x10 = 2000u;
    for (in.map_x10 = 1300u; in.map_x10 <= 1900u; in.map_x10 += 20u)
        (void)hcldr_step(&b, &c, &in);
    assert((b.state & (HCLDR_S_OPEN | HCLDR_S_BRAKE)) == (HCLDR_S_OPEN | HCLDR_S_BRAKE));
    assert(b.duty_x10 < 800u && b.d_x10 == (int)b.duty_x10 - 800);   /* D shows the brake */
    printf("brake at 190 kPa rising 100 kPa/s to 200: duty %u (open 800)\n", b.duty_x10);
    /* falling: no brake, even above target */
    for (i = 0u; i < 20u; i++) { in.map_x10 = (unsigned int)(2300u - i * 20u); (void)hcldr_step(&b, &c, &in); }
    /* not armed: rising from only 15 kPa under target (inside the band) is
       the PID's job, not a spool */
    hcldr_reset(&b);
    for (in.map_x10 = 1850u; in.map_x10 < 2100u; in.map_x10 += 20u) {
        (void)hcldr_step(&b, &c, &in);
        assert(!(b.state & HCLDR_S_BRAKE));
    }
    /* flat above target: no brake either */
    for (i = 0u; i < 20u; i++) { in.map_x10 = 2100u; (void)hcldr_step(&b, &c, &in); }
    assert(!(b.state & HCLDR_S_BRAKE) && b.duty_x10 == 800u);
    /* steps: one call for 2 steps sees the same rate as two calls */
    {
        hcldr_t b1, b2;
        hcldr_cfg_t c2 = c;
        hcldr_reset(&b1); hcldr_reset(&b2);
        for (i = 0u; i < 40u; i++) {
            in.map_x10 = 1000u + i * 40u; c2.steps = 2u; (void)hcldr_step(&b1, &c2, &in);
            in.map_x10 = 980u + i * 40u; c2.steps = 1u; (void)hcldr_step(&b2, &c2, &in);
            in.map_x10 = 1000u + i * 40u; (void)hcldr_step(&b2, &c2, &in);
        }
        assert(b1.rate16 >= b2.rate16 - 8 && b1.rate16 <= b2.rate16 + 8);
    }
    /* closed loop: no I build-up while it brakes (below target, inside the band) */
    hcldr_reset(&b);
    c = cfg_closed(); c.cl_min_map_x10 = 1000u; c.lead_x10ms = 40u; c.brake_x10 = 30u; c.i_band_x10 = 500u;
    in.target_x10 = 2000u; in.open_x10 = 500u;
    {
        long before;
        unsigned int braked = 0u;
        for (in.map_x10 = 1400u; in.map_x10 < 1990u; in.map_x10 += 15u) {   /* a spool: from 60 kPa under */
            before = b.integ100;
            (void)hcldr_step(&b, &c, &in);
            if (b.state & HCLDR_S_BRAKE) { assert(b.integ100 <= before); braked++; }
        }
        assert(braked > 3u);
    }
    assert(b.state & HCLDR_S_CLOSED);
    /* the car's case on the momentum plant */
    pk0 = spool_run(0u, 0u, &r0, &f0);
    pk1 = spool_run(40u, 30u, &r1, &f1);
    printf("the car's 249.7 kPa pull (fitted plant): no brake first peak %.1f kPa over target (at target-10 after %.2f s); "
           "brake 0.4 s x 3 %%/kPa first peak %.1f (%.2f s)\n", f0, r0, f1, r1);
    printf("  INFO later peak (PID alone, this plant only - the car held ~+10 on 21 PID pulls 15 Dec): %.1f / %.1f\n", pk0, pk1);
    assert(f0 > 25.0);                              /* the plant reproduces the overshoot */
    assert(f1 < f0 / 2.0);                          /* the brake halves the spool's peak at least */
    assert(r1 > 0.0 && r1 < r0 + 0.1);              /* and the spool is not slower */
}

/* the 018DC car, phone log 16 Dec 07:15 (BDE38E89, lead 400 ms x 3 %/kPa), t 118.74..122.02 s, 20 ms grid */
#define CAR_N 165
static const unsigned short CAR_MAP[165] = {
    1399, 1412, 1425, 1435, 1445, 1451, 1457, 1459, 1463, 1470, 1478, 1487,
    1489, 1486, 1497, 1510, 1525, 1540, 1539, 1539, 1548, 1557, 1570, 1580,
    1584, 1588, 1592, 1603, 1614, 1613, 1627, 1653, 1657, 1655, 1660, 1667,
    1677, 1687, 1693, 1697, 1706, 1717, 1721, 1716, 1734, 1751, 1761, 1763,
    1769, 1783, 1796, 1810, 1824, 1834, 1842, 1852, 1859, 1862, 1878, 1899,
    1912, 1923, 1918, 1923, 1937, 1951, 1952, 1949, 1938, 1926, 1913, 1904,
    1897, 1898, 1902, 1915, 1925, 1930, 1935, 1940, 1945, 1956, 1966, 1975,
    1987, 2013, 2031, 2035, 2045, 2068, 2078, 2056, 2035, 2014, 1993, 1966,
    1935, 1905, 1896, 1888, 1880, 1873, 1878, 1893, 1908, 1924, 1939, 1967,
    1995, 2016, 2034, 2040, 2033, 2025, 2017, 2009, 1995, 1980, 1959, 1933,
    1913, 1901, 1888, 1877, 1873, 1899, 1922, 1940, 1957, 1974, 1990, 2009,
    2030, 2051, 2066, 2069, 2067, 2061, 2051, 2035, 2018, 1980, 1944, 1921,
    1902, 1889, 1884, 1888, 1901, 1917, 1940, 1967, 1992, 2020, 2056, 2087,
    2103, 2119, 2120, 2122, 2119, 2082, 2045, 2020, 1994
};
static const unsigned short CAR_RPM[165] = {
    1858, 1874, 1890, 1899, 1908, 1906, 1904, 1910, 1915, 1916, 1924, 1938,
    1949, 1957, 1961, 1964, 1968, 1973, 1984, 1994, 1993, 1994, 2007, 2019,
    2024, 2029, 2034, 2032, 2031, 2053, 2069, 2080, 2082, 2080, 2082, 2086,
    2097, 2109, 2122, 2136, 2137, 2132, 2133, 2139, 2155, 2170, 2182, 2190,
    2194, 2190, 2197, 2209, 2220, 2230, 2238, 2240, 2242, 2244, 2256, 2273,
    2282, 2289, 2288, 2296, 2313, 2330, 2335, 2340, 2343, 2349, 2356, 2361,
    2365, 2366, 2375, 2399, 2415, 2414, 2412, 2420, 2433, 2450, 2467, 2481,
    2490, 2484, 2484, 2492, 2507, 2537, 2557, 2553, 2549, 2547, 2544, 2551,
    2563, 2575, 2570, 2566, 2579, 2605, 2621, 2626, 2631, 2636, 2642, 2654,
    2667, 2678, 2688, 2696, 2703, 2711, 2719, 2726, 2729, 2731, 2735, 2742,
    2749, 2758, 2764, 2761, 2766, 2799, 2823, 2827, 2831, 2829, 2826, 2837,
    2856, 2875, 2889, 2892, 2896, 2901, 2908, 2918, 2928, 2931, 2934, 2940,
    2950, 2961, 2964, 2972, 2986, 3000, 3008, 3011, 3012, 3017, 3029, 3043,
    3061, 3078, 3081, 3084, 3088, 3100, 3111, 3117, 3123
};
static const unsigned short CAR_TGT[165] = {
    1800, 1810, 1820, 1825, 1830, 1825, 1820, 1826, 1830, 1830, 1835, 1845,
    1850, 1850, 1850, 1850, 1855, 1860, 1865, 1870, 1870, 1871, 1882, 1891,
    1894, 1897, 1900, 1895, 1891, 1904, 1913, 1919, 1920, 1920, 1920, 1922,
    1930, 1937, 1946, 1957, 1957, 1952, 1953, 1960, 1968, 1976, 1982, 1987,
    1988, 1982, 1985, 1992, 1999, 2005, 2010, 2010, 2010, 2010, 2018, 2028,
    2035, 2040, 2040, 2042, 2046, 2050, 2050, 2050, 2050, 2053, 2059, 2060,
    2060, 2060, 2062, 2067, 2070, 2070, 2070, 2070, 2070, 2075, 2081, 2086,
    2089, 2083, 2082, 2087, 2091, 2096, 2100, 2100, 2100, 2100, 2100, 2103,
    2106, 2110, 2106, 2102, 2106, 2115, 2120, 2120, 2120, 2120, 2120, 2124,
    2129, 2130, 2130, 2130, 2130, 2132, 2136, 2139, 2140, 2140, 2140, 2140,
    2142, 2147, 2150, 2150, 2150, 2150, 2150, 2150, 2150, 2150, 2150, 2152,
    2155, 2158, 2160, 2160, 2160, 2160, 2160, 2160, 2160, 2165, 2170, 2170,
    2166, 2161, 2167, 2170, 2170, 2170, 2170, 2170, 2170, 2171, 2176, 2180,
    2180, 2180, 2180, 2180, 2180, 2185, 2190, 2190, 2190
};
static const unsigned short CAR_TPS[165] = {
    994, 992, 990, 992, 994, 994, 994, 994, 994, 995, 996, 995,
    993, 992, 994, 996, 996, 995, 994, 994, 994, 994, 994, 994,
    995, 995, 996, 995, 995, 994, 993, 992, 994, 996, 996, 996,
    995, 994, 993, 992, 993, 994, 993, 992, 993, 994, 994, 994,
    994, 992, 993, 993, 994, 992, 990, 988, 987, 987, 987, 988,
    988, 988, 988, 988, 987, 987, 988, 988, 987, 987, 987, 987,
    988, 988, 988, 987, 987, 987, 988, 988, 987, 987, 987, 987,
    987, 988, 988, 987, 987, 987, 986, 984, 983, 983, 982, 981,
    979, 977, 975, 974, 973, 974, 975, 977, 978, 980, 982, 982,
    981, 979, 977, 976, 976, 976, 977, 977, 976, 975, 974, 971,
    968, 966, 964, 963, 963, 964, 964, 964, 964, 964, 963, 963,
    963, 963, 963, 963, 963, 963, 963, 962, 962, 962, 962, 962,
    962, 962, 962, 962, 962, 962, 962, 962, 961, 960, 958, 956,
    950, 944, 929, 914, 899, 891, 883, 877, 871
};

/* ---- one spool per pull (2026-12-16) ------------------------------------
   The 018DC car on BDE38E89 + brake 400 ms x 3 %/kPa: the brake's own dip put
   the pressure > the band under target again, it re-armed, and every re-rise
   was braked to 0 % - 187..212 kPa under a 216 target for the whole pull.
   Replayed here (open loop: the logged pressure, rpm, throttle and target
   into the controller): after the first peak the brake must stay off. */
/* the 018DC car, phone log 16 Dec 11:31 (1AB15025 first fix): a 3000 rpm spool braked to a peak 18 kPa UNDER target, t 108.39..111.66 s */
#define CAR2_N 165
static const unsigned short CAR2_MAP[165] = {
    1088, 1083, 1083, 1100, 1116, 1139, 1164, 1188, 1211, 1240, 1271, 1305,
    1343, 1382, 1422, 1467, 1507, 1542, 1575, 1608, 1649, 1684, 1698, 1709,
    1717, 1712, 1701, 1693, 1686, 1699, 1719, 1749, 1782, 1825, 1871, 1907,
    1937, 1967, 1997, 2000, 1988, 1961, 1936, 1915, 1891, 1867, 1842, 1822,
    1802, 1802, 1805, 1821, 1850, 1880, 1910, 1940, 1985, 2031, 2050, 2065,
    2054, 2034, 2011, 1989, 1968, 1949, 1940, 1930, 1924, 1918, 1927, 1941,
    1950, 1955, 1967, 1980, 2001, 2036, 2070, 2089, 2103, 2089, 2076, 2051,
    2026, 2004, 1984, 1970, 1950, 1926, 1909, 1904, 1899, 1894, 1906, 1926,
    1947, 1972, 2001, 2034, 2066, 2093, 2117, 2133, 2150, 2175, 2191, 2180,
    2170, 2162, 2169, 2177, 2186, 2179, 2163, 2145, 2129, 2139, 2149, 2148,
    2141, 2133, 2145, 2160, 2158, 2152, 2151, 2158, 2153, 2147, 2159, 2165,
    2160, 2172, 2188, 2178, 2175, 2186, 2197, 2182, 2159, 2158, 2156, 2153,
    2154, 2156, 2153, 2147, 2141, 2131, 2118, 2104, 2091, 2088, 2091, 2100,
    2090, 2075, 2074, 2078, 2091, 2104, 2102, 2101, 2110
};
static const unsigned short CAR2_RPM[165] = {
    2919, 3046, 3120, 3033, 2946, 2931, 2954, 2974, 2992, 2993, 2988, 2987,
    2990, 2987, 2980, 2987, 2995, 3002, 3000, 2997, 3004, 3015, 3025, 3034,
    3042, 3036, 3024, 3027, 3036, 3039, 3041, 3047, 3055, 3059, 3062, 3068,
    3076, 3084, 3093, 3094, 3097, 3101, 3105, 3109, 3111, 3109, 3104, 3109,
    3115, 3113, 3110, 3115, 3130, 3145, 3147, 3147, 3155, 3165, 3174, 3182,
    3187, 3188, 3189, 3192, 3196, 3200, 3200, 3200, 3200, 3199, 3204, 3210,
    3214, 3217, 3223, 3229, 3238, 3248, 3258, 3256, 3256, 3261, 3267, 3277,
    3287, 3287, 3285, 3281, 3285, 3293, 3299, 3300, 3302, 3303, 3313, 3327,
    3338, 3338, 3338, 3338, 3339, 3345, 3353, 3362, 3369, 3363, 3363, 3381,
    3386, 3387, 3392, 3394, 3390, 3399, 3414, 3421, 3427, 3426, 3424, 3432,
    3443, 3455, 3454, 3450, 3453, 3458, 3466, 3478, 3480, 3478, 3483, 3491,
    3503, 3508, 3510, 3507, 3508, 3518, 3528, 3527, 3524, 3529, 3536, 3544,
    3549, 3553, 3558, 3563, 3568, 3571, 3573, 3585, 3593, 3586, 3585, 3592,
    3599, 3606, 3610, 3612, 3621, 3631, 3634, 3637, 3648
};
static const unsigned short CAR2_TGT[165] = {
    2160, 2177, 2187, 2176, 2164, 2164, 2169, 2170, 2170, 2170, 2170, 2170,
    2170, 2170, 2170, 2170, 2170, 2170, 2170, 2170, 2170, 2171, 2177, 2180,
    2180, 2180, 2180, 2180, 2180, 2180, 2180, 2180, 2180, 2180, 2180, 2180,
    2180, 2180, 2180, 2180, 2180, 2180, 2180, 2180, 2180, 2180, 2180, 2184,
    2189, 2186, 2182, 2182, 2186, 2190, 2190, 2190, 2190, 2190, 2190, 2190,
    2190, 2190, 2190, 2192, 2197, 2200, 2200, 2200, 2196, 2191, 2190, 2190,
    2190, 2190, 2190, 2190, 2190, 2190, 2190, 2190, 2190, 2190, 2190, 2190,
    2190, 2190, 2190, 2190, 2187, 2183, 2180, 2180, 2180, 2180, 2180, 2180,
    2180, 2180, 2180, 2180, 2180, 2180, 2180, 2180, 2180, 2180, 2178, 2172,
    2170, 2170, 2170, 2170, 2170, 2170, 2170, 2170, 2170, 2170, 2170, 2170,
    2170, 2170, 2170, 2170, 2170, 2170, 2168, 2161, 2160, 2160, 2160, 2160,
    2160, 2160, 2160, 2160, 2160, 2160, 2160, 2160, 2160, 2160, 2160, 2160,
    2160, 2160, 2158, 2154, 2151, 2150, 2150, 2150, 2150, 2150, 2150, 2150,
    2150, 2150, 2150, 2150, 2150, 2150, 2150, 2149, 2144
};
static const unsigned short CAR2_TPS[165] = {
    453, 537, 612, 661, 710, 758, 807, 838, 865, 885, 902, 915,
    925, 935, 945, 953, 959, 962, 966, 970, 974, 977, 979, 982,
    984, 987, 990, 993, 995, 997, 999, 999, 1000, 1000, 1000, 1000,
    1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,
    1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,
    1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 999, 998,
    999, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,
    1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,
    1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,
    1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,
    1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,
    1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,
    1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000,
    1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000, 1000
};

static hcldr_cfg_t cfg_car(void)
{
    hcldr_cfg_t c = cfg_closed();
    c.min_rpm = 1500u; c.min_tps_x10 = 300u;
    c.cl_min_map_x10 = 1400u; c.i_band_x10 = 150u;
    c.kp = 45u; c.ki = 3u; c.kd = 400u;
    c.cut_x10 = 2500u; c.hyst_x10 = 150u;
    c.lead_x10ms = 40u; c.brake_x10 = 30u;
    return c;
}

static unsigned int brake_edges(hcldr_t *b, const hcldr_cfg_t *c, const hcldr_in_t *in, unsigned char *was)
{
    (void)hcldr_step(b, c, in);
    if ((b->state & HCLDR_S_BRAKE) && !*was) { *was = 1u; return 1u; }
    if (!(b->state & HCLDR_S_BRAKE)) *was = 0u;
    return 0u;
}

static void test_one_spool_per_pull(void)
{
    hcldr_cfg_t c = cfg_car();
    hcldr_t b;
    hcldr_in_t in;
    unsigned int i, edges = 0u, late = 0u, near = 0u, again;
    unsigned char was = 0u;
    hcldr_reset(&b);
    in.map_ok = 1u; in.enabled = 1u; in.keyoff = 0u; in.open_x10 = 600u;
    for (i = 0u; i < CAR_N; i++) {
        in.rpm = CAR_RPM[i]; in.tps_x10 = CAR_TPS[i]; in.map_x10 = CAR_MAP[i]; in.target_x10 = CAR_TGT[i];
        edges += brake_edges(&b, &c, &in, &was);
        if (near && (b.state & HCLDR_S_BRAKE)) late++;
        if (!near && CAR_MAP[i] + 50u >= CAR_TGT[i]) near = 1u;   /* within 5 kPa: the spool is over */
    }
    printf("car pull 16 Dec 07:15 replayed: %u brake episode(s), %u braked steps after it came within 5 kPa\n", edges, late);
    assert(edges >= 1u && edges <= 2u);   /* the spool itself is braked ... */
    assert(late == 0u);                   /* ... the dips after it are not */

    /* 11:31: the spool braked to its first peak 18 kPa UNDER target - that
       peak ends the spool too; the re-rises after it are not braked */
    hcldr_reset(&b); edges = 0u; was = 0u;
    {
        unsigned int peaked = 0u, after = 0u, top = 0u;
        for (i = 0u; i < CAR2_N; i++) {
            in.rpm = CAR2_RPM[i]; in.tps_x10 = CAR2_TPS[i]; in.map_x10 = CAR2_MAP[i]; in.target_x10 = CAR2_TGT[i];
            edges += brake_edges(&b, &c, &in, &was);
            if (peaked && (b.state & HCLDR_S_BRAKE)) after++;
            if (CAR2_MAP[i] > top) top = CAR2_MAP[i];
            else if (top > 1800u && CAR2_MAP[i] + 30u < top) peaked = 1u;   /* fell 3 kPa from the first peak */
        }
        printf("car pull 16 Dec 11:31 replayed: %u brake episode(s), %u braked steps after its first peak\n", edges, after);
        assert(edges >= 1u && edges <= 2u);
        assert(after == 0u);
    }

    /* a NEW pull may brake again: the pedal lifted (floor path) while the
       pressure was still 150 kPa, then a second spool */
    for (i = 0u; i < 10u; i++) { in.tps_x10 = 100u; in.map_x10 = 1500u; (void)hcldr_step(&b, &c, &in); }
    again = 0u; was = 0u;
    in.tps_x10 = 1000u; in.rpm = 2500u; in.target_x10 = 2100u;
    for (in.map_x10 = 1500u; in.map_x10 <= 2080u; in.map_x10 += 30u)
        again += brake_edges(&b, &c, &in, &was);
    assert(again >= 1u);
    /* ... and so may one that fell under the closed-loop start (140 kPa)
       with the throttle still open */
    for (i = 0u; i < 10u; i++) { in.map_x10 = 1350u; (void)hcldr_step(&b, &c, &in); }
    again = 0u; was = 0u;
    for (in.map_x10 = 1380u; in.map_x10 <= 2080u; in.map_x10 += 30u)
        again += brake_edges(&b, &c, &in, &was);
    assert(again >= 1u);
    /* but a dip of 20 kPa under target in the same pull does not */
    for (i = 0u; i < 10u; i++) { in.map_x10 = (unsigned int)(2080u - i * 20u); (void)hcldr_step(&b, &c, &in); }
    again = 0u; was = 0u;
    for (in.map_x10 = 1900u; in.map_x10 <= 2080u; in.map_x10 += 30u)
        again += brake_edges(&b, &c, &in, &was);
    assert(again == 0u);
    printf("a new pull (pedal lift, or under 140 kPa) brakes again; a 20 kPa dip in the same pull does not\n");
}

static unsigned long seed = 99u;
static unsigned int rnd16(void)
{
    seed = seed * 1103515245UL + 12345UL;
    return (unsigned int)((seed >> 8) & 0xFFFFu);
}

static void test_fuzz(void)
{
    hcldr_cfg_t c;
    hcldr_t b;
    unsigned int i;
    hcldr_reset(&b);
    for (i = 0u; i < 200000u; i++) {
        hcldr_in_t in;
        unsigned int duty;
        memset(&c, 0, sizeof c);
        c.closed = (unsigned char)(rnd16() & 1u);
        c.kp = rnd16(); c.ki = rnd16(); c.kd = rnd16();
        c.cut_x10 = rnd16(); c.hyst_x10 = rnd16();
        c.cl_min_map_x10 = rnd16() & 0x0FFFu;
        c.lead_x10ms = rnd16() & 0xFFu; c.brake_x10 = rnd16() & 0xFFu;
        c.steps = (unsigned char)(rnd16() & 7u);
        in.rpm = rnd16(); in.tps_x10 = rnd16() & 0x07FFu;
        in.map_x10 = rnd16(); in.map_ok = (unsigned char)((rnd16() & 15u) != 0u);
        in.enabled = 1u; in.keyoff = 0u;
        in.open_x10 = rnd16(); in.target_x10 = rnd16();
        duty = hcldr_step(&b, &c, &in);
        assert(duty <= 1000u && duty == b.duty_x10);
        assert(b.p_x10 >= -1000 && b.p_x10 <= 1000 && b.d_x10 >= -1000 && b.d_x10 <= 1000);
        assert(b.i_x10 >= -1000 && b.i_x10 <= 1000);
        assert(b.integ100 >= -100000L && b.integ100 <= 100000L);
        assert(!b.cut || (b.state == HCLDR_S_CUT && duty == 0u));
    }
    printf("fuzz: 200000 steps of random gains/limits/inputs - every value in range\n");
}

/* STAGED mode (2026-12-16, boostMode 2): spool 100 % until the PREDICTED
   pressure is i_band under target, approach = table + P + D (no I), hold =
   table + PID; a fall 2 x i_band under spools again; a floor ends it all.
   The table is the HOLD duty: 500 holds 200 kPa on this plant exactly. */
static hcldr_cfg_t cfg_staged(void)
{
    hcldr_cfg_t c = cfg_closed();
    c.staged = 1u;
    c.i_band_x10 = 100u;   /* 10 kPa */
    c.lead_x10ms = 30u;    /* 300 ms */
    c.kp = 15u; c.ki = 2u; c.kd = 200u;
    return c;
}

static double reach_190(const hcldr_cfg_t *c, double *peak, unsigned int *left_at_x10,
                        int *integ_in_appr)
{
    hcldr_t b; plant_t p; hcldr_in_t in; unsigned int i, d; double t = -1.0;
    hcldr_reset(&b); p.map = 100.0; p.rpm = 4000u; *peak = 0.0; *left_at_x10 = 0u; *integ_in_appr = 0;
    for (i = 0u; i < 400u; i++) {
        in = input(&p, 2000u); in.open_x10 = 500u;
        d = hcldr_step(&b, c, &in);
        if (*left_at_x10 == 0u && d < 1000u) *left_at_x10 = in.map_x10;
        if ((b.flags & HCLDR_F_APPR) && b.integ100 != 0L) *integ_in_appr = 1;
        plant_step(&p, d);
        if (t < 0.0 && p.map >= 190.0) t = (i + 1) * 0.02;
        if (p.map > *peak) *peak = p.map;
    }
    assert(fabs(p.map - 200.0) < 2.0);   /* holds the target */
    return t;
}

static void test_staged(void)
{
    hcldr_cfg_t c = cfg_staged(), c1 = cfg_closed();
    hcldr_t b; plant_t p; hcldr_in_t in; unsigned int d, left; int ia; double pk, pk1, t, t1;
    /* 1: the first step of a pull far under target is the spool: 100 % */
    hcldr_reset(&b); p.map = 100.0; p.rpm = 4000u;
    in = input(&p, 2000u); in.open_x10 = 500u;
    d = hcldr_step(&b, &c, &in);
    assert(d == 1000u && (b.flags & HCLDR_F_STG) && (b.state & HCLDR_S_OPEN));
    /* 2: the spool ends on the PREDICTION, before the pressure is in the band;
       the approach builds no I; the hold settles; the overshoot is small */
    t = reach_190(&c, &pk, &left, &ia);
    assert(left > 0u && left < 1900u);
    assert(!ia);
    assert(pk < 205.0);
    /* 3: not slower than mode 1 with the same table (this first-order plant has
       no spool lag: the speed gain is shown on the fitted plants, .scratch/boost-sim2) */
    c1.kp = 15u; c1.ki = 2u; c1.kd = 200u; c1.i_band_x10 = 100u;
    t1 = reach_190(&c1, &pk1, &left, &ia);
    printf("staged: 190 kPa after %.2f s (mode 1, same table: %.2f s), peak %.1f / %.1f kPa, target 200\n", t, t1, pk, pk1);
    assert(t > 0.0 && t1 > 0.0 && t <= t1);
    /* 4: a fall to 2 x band under target spools again; a 15 kPa dip does not */
    hcldr_reset(&b); p.map = 199.0; p.rpm = 4000u;
    in = input(&p, 2000u); in.open_x10 = 500u;
    (void)hcldr_step(&b, &c, &in);
    assert(!(b.flags & (HCLDR_F_STG | HCLDR_F_APPR)));
    in.map_x10 = 1850u; d = hcldr_step(&b, &c, &in);
    assert(d < 1000u && !(b.flags & HCLDR_F_STG));
    in.map_x10 = 1750u; d = hcldr_step(&b, &c, &in);
    assert(d == 1000u && (b.flags & HCLDR_F_STG));
    /* 5: the floor ends the pull: flags and PID cleared */
    in.tps_x10 = 100u; d = hcldr_step(&b, &c, &in);
    assert(d == 0u && b.state == HCLDR_S_BELOW && !(b.flags & (HCLDR_F_STG | HCLDR_F_APPR)) && b.integ100 == 0L);
    /* 6: staged never uses the spool brake */
    hcldr_reset(&b); c.brake_x10 = 100u;
    in = input(&p, 2000u); in.map_x10 = 1950u; in.open_x10 = 500u;
    (void)hcldr_step(&b, &c, &in);
    assert(!(b.state & HCLDR_S_BRAKE));
}

int main(void)
{
    test_unwind_negative();
    test_overboost();
    test_sensor();
    test_gates();
    test_tracking();
    test_windup();
    test_saturation_low();
    test_d_on_measurement();
    test_spool_brake();
    test_one_spool_per_pull();
    test_staged();
    test_fuzz();
    printf("hcldr: ALL PASS\n");
    return 0;
}
