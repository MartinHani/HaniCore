/*
 * hcldr.c - boost control decision core. Read hcldr.h first; the proof is
 * tests/host/test_hcldr.c (tools/test_hcldr_host.py).
 *
 * Arithmetic (this module is far code, and Keil's long helpers are not):
 * every product is int x int -> long, which Keil emits as one inline MUL;
 * every division is (int)(long / 100) with the quotient bounded to +-1000
 * BEFORE dividing, which Keil emits as one inline DIVL. A mixed
 * unsigned/long product or a long/long division calls ?C_LMUL/?C_SLDIV -
 * tools/test_hcldr_host.py compiles this file with Keil and fails on any
 * CALLS to a ?C_ helper.
 */
#include "hcldr.h"

static void pid_reset(hcldr_t *b)
{
    b->integ100 = 0L;
    b->have_last = 0u;
    b->p_x10 = 0;
    b->i_x10 = 0;
    b->d_x10 = 0;
}

void HCLDR_FAR hcldr_reset(hcldr_t *b)
{
    pid_reset(b);
    b->r_last = 0u;
    b->rate16 = 0;
    b->flags = 0u;
    b->last_map = 0u;
    b->cut = 0u;
    b->state = 0u;
    b->duty_x10 = 0u;
    b->cuts = 0u;
}

static int i16(unsigned int v)
{
    return v > 32767u ? 32767 : (int)v;
}

/* (int)(v / 100), saturated to +-1000 before the division so the quotient
   always fits the DIVL */
static int div100_sat(long v)
{
    if (v >= 100000L) return 1000;
    if (v <= -100000L) return -1000;
    return (int)(v / 100);
}

/* (int)(v / d), saturated to +-cap before the division (cap x d must fit a
   long; the quotient always fits the inline DIVL) */
static int div_sat(long v, int d, int cap)
{
    long lim = (long)cap * d;
    if (v >= lim) return cap;
    if (v <= -lim) return -cap;
    return (int)(v / d);
}

/* the rise rate: dMAP per 20 ms step (a call standing for n steps sees n
   steps' change), first-order filtered over ~4 steps */
static void rate_step(hcldr_t *b, const hcldr_cfg_t *c, unsigned int map)
{
    int dm;
    int n = c->steps > 1u ? (int)c->steps : 1;
    if (b->flags & HCLDR_F_RHAVE) {
        long dl = (long)map - (long)b->r_last;
        dm = (int)(dl > 1000L ? 1000L : (dl < -1000L ? -1000L : dl));
        if (n > 1) dm = dm / n;
        b->rate16 += (dm * 16 - b->rate16) / 4;
    } else {
        b->rate16 = 0;
    }
    b->r_last = map;
    b->flags |= HCLDR_F_RHAVE;
}

/* the spool brake: duty (0.1 %) to take off now - see hcldr.h */
static int brake_of(hcldr_t *b, const hcldr_cfg_t *c, const hcldr_in_t *in)
{
    long over;
    long below = (long)in->target_x10 - (long)in->map_x10;
    long band = (long)(c->i_band_x10 ? c->i_band_x10 : 200u);
    /* ONE spool per pull (2026-12-16, 018DC car 07:15): the dip the brake
       itself makes put the pressure > band under target again, re-armed it,
       and every re-rise was braked to 0 % - a 0.5 s limit cycle 187..212 kPa
       under a 216 target. The pull ends under the closed-loop start (or on
       the floor/off paths, hcldr_step). */
    if (in->map_x10 < c->cl_min_map_x10)
        b->flags = (unsigned char)(b->flags & (unsigned int)~HCLDR_F_SPENT);
    /* the first peak ends it WHEREVER it is (2026-12-16 11:31 car log: a
       fast 3000 rpm spool braked to a peak 18 kPa under target, which the
       band test did not count as the peak - it braked every re-rise again) */
    if (b->flags & HCLDR_F_SPOOL) {
        if (b->rate16 > 0)
            b->flags |= HCLDR_F_RISE;
        if (below <= 0L || ((b->flags & HCLDR_F_RISE) && b->rate16 < 0))   /* the first peak: done, this pull */
            b->flags = (unsigned char)((b->flags & (unsigned int)~(HCLDR_F_SPOOL | HCLDR_F_RISE)) | HCLDR_F_SPENT);
    } else if (below > band && !(b->flags & HCLDR_F_SPENT)) {
        b->flags = (unsigned char)((b->flags & (unsigned int)~HCLDR_F_RISE) | HCLDR_F_SPOOL);   /* far below target: a spool */
    }
    if (!(b->flags & HCLDR_F_SPOOL))
        return 0;
    if (c->staged || !c->closed || !c->lead_x10ms || !c->brake_x10 || !in->target_x10 || b->rate16 <= 0)
        return 0;
    /* rate per 10 ms = rate16 / 32 */
    over = (long)in->map_x10 - (long)in->target_x10
         + div_sat((long)b->rate16 * i16(c->lead_x10ms), 32, 30000);
    if (over <= 0L) return 0;
    if (over > 30000L) over = 30000L;
    return div_sat((long)i16(c->brake_x10) * (int)over, 10, 1000);
}

static unsigned int out(hcldr_t *b, unsigned int duty, unsigned char st)
{
    if (duty > HCLDR_DUTY_MAX) duty = HCLDR_DUTY_MAX;
    if ((st & (HCLDR_S_OPEN | HCLDR_S_CLOSED)) && (duty == 0u || duty == HCLDR_DUTY_MAX))
        st |= HCLDR_S_SAT;
    b->state = st;
    b->duty_x10 = duty;
    return duty;
}

unsigned int HCLDR_FAR hcldr_step(hcldr_t *b, const hcldr_cfg_t *c, const hcldr_in_t *in)
{
    unsigned int lim, hy, open;
    int e, p, d, br;
    long u, di;

    /* ---- overboost FIRST, whatever else is configured ----------------- */
    lim = c->cut_x10 ? c->cut_x10 : HCLDR_CUT_DEFAULT_X10;
    hy = c->hyst_x10 ? c->hyst_x10 : HCLDR_HYST_DEFAULT_X10;
    if (hy >= lim) hy = (unsigned int)(lim - 1u);
    if (!in->map_ok) {
        b->cut = 0u;                     /* it cannot be judged: no fuel cut */
        b->flags = 0u;
        b->rate16 = 0;
        pid_reset(b);
        return out(b, 0u, HCLDR_S_SENSOR);
    }
    rate_step(b, c, in->map_x10);
    if (in->map_x10 >= lim) {
        if (!b->cut) b->cuts++;
        b->cut = 1u;
    } else if (b->cut && in->map_x10 < (unsigned int)(lim - hy)) {
        b->cut = 0u;
    }
    if (b->cut) {
        pid_reset(b);
        return out(b, 0u, HCLDR_S_CUT);
    }

    if (!in->enabled || in->keyoff) {
        pid_reset(b);
        b->flags = (unsigned char)(b->flags & (unsigned int)~(HCLDR_F_SPOOL | HCLDR_F_SPENT | HCLDR_F_RISE | HCLDR_F_STG | HCLDR_F_APPR));
        return out(b, 0u, HCLDR_S_OFF);
    }
    if (in->rpm < c->min_rpm || in->tps_x10 < c->min_tps_x10) {
        pid_reset(b);                    /* the pull ended: a new spool may arm */
        b->flags = (unsigned char)(b->flags & (unsigned int)~(HCLDR_F_SPOOL | HCLDR_F_SPENT | HCLDR_F_RISE | HCLDR_F_STG | HCLDR_F_APPR));
        return out(b, 0u, HCLDR_S_BELOW);
    }
    open = in->open_x10 > HCLDR_DUTY_MAX ? HCLDR_DUTY_MAX : in->open_x10;
    if (c->closed && c->staged && in->target_x10) {
        /* ---- STAGED (hcldr.h): spool -> approach -> hold ---------------- */
        long ev = (long)in->target_x10 - (long)in->map_x10;      /* + = under */
        long band = (long)(c->i_band_x10 ? c->i_band_x10 : 200u);
        long pred = (long)in->map_x10;
        if (b->rate16 > 0 && c->lead_x10ms)
            pred += div_sat((long)b->rate16 * i16(c->lead_x10ms), 32, 30000);
        if (!(b->flags & (HCLDR_F_STG | HCLDR_F_APPR)) && ev > band + band)
            b->flags |= HCLDR_F_STG;                 /* far under: spool */
        if ((b->flags & HCLDR_F_STG) && pred >= (long)in->target_x10 - band) {
            b->flags = (unsigned char)((b->flags & (unsigned int)~HCLDR_F_STG) | HCLDR_F_APPR);
            pid_reset(b);
        }
        if (b->flags & HCLDR_F_STG) {
            pid_reset(b);
            return out(b, HCLDR_DUTY_MAX, HCLDR_S_OPEN);
        }
        if ((b->flags & HCLDR_F_APPR) && ev <= band)
            b->flags = (unsigned char)(b->flags & (unsigned int)~HCLDR_F_APPR);
    } else if (!c->closed || in->map_x10 < c->cl_min_map_x10) {
        int br = brake_of(b, c, in);
        pid_reset(b);
        if (br > 0) {
            b->d_x10 = -br;              /* telemetry: D incl. the brake */
            return out(b, open > (unsigned int)br ? (unsigned int)(open - (unsigned int)br) : 0u,
                       (unsigned char)(HCLDR_S_OPEN | HCLDR_S_BRAKE));
        }
        return out(b, open, HCLDR_S_OPEN);
    }

    /* ---- closed loop ---------------------------------------------------- */
    {
        long ev = (long)in->target_x10 - (long)in->map_x10;   /* |ev| < 65536 */
        e = (int)(ev > 30000L ? 30000L : (ev < -30000L ? -30000L : ev));
    }
    p = div100_sat((long)i16(c->kp) * e);            /* MUL, then DIVL */
    d = 0;
    if (b->have_last) {
        long dm = (long)in->map_x10 - (long)b->last_map;
        int dmi = (int)(dm > 30000L ? 30000L : (dm < -30000L ? -30000L : dm));
        d = -div100_sat((long)i16(c->kd) * dmi);
    }
    b->last_map = in->map_x10;
    b->have_last = 1u;

    /* conditional integration: the step is taken only if it does not push
       an already saturated output further into saturation */
    di = (long)i16(c->ki) * e;                       /* x100 */
    /* far BELOW target (spooling): no integration - P and the open loop
       carry it. ABOVE target it always integrates: pulling boost down is
       the safe direction, and a two-sided band left P alone parking the
       engine 23 kPa over target (host test, saturation_low) */
    /* ...but a NEGATIVE integral left by an overshoot unwinds up to 0 there
       (2026-12-15, 018DC car: frozen at about -30 % it held the boost ~20 kPa
       under target for 3+ s after every overshoot) */
    if (c->i_band_x10 && e > i16(c->i_band_x10)) {
        if (b->integ100 >= 0L)
            di = 0L;
        else if (b->integ100 + di > 0L)
            di = -b->integ100;
    }
    br = brake_of(b, c, in);
    if (br > 0 && di > 0L)
        di = 0L;                         /* no I build-up against the brake */
    u = (long)open + p + d - br + div100_sat(b->integ100);
    if (!((u >= (long)HCLDR_DUTY_MAX && di > 0L) || (u <= 0L && di < 0L))) {
        b->integ100 += di;
        if (b->integ100 > 100000L) b->integ100 = 100000L;
        if (b->integ100 < -100000L) b->integ100 = -100000L;
    }
    b->p_x10 = p;
    b->d_x10 = d - br < -1000 ? -1000 : d - br;   /* telemetry: D incl. the brake */
    b->i_x10 = div100_sat(b->integ100);
    u = (long)open + p + d - br + b->i_x10;
    if (u < 0L) u = 0L;
    return out(b, (unsigned int)(u > (long)HCLDR_DUTY_MAX ? (long)HCLDR_DUTY_MAX : u),
               (unsigned char)(HCLDR_S_CLOSED | (br > 0 ? HCLDR_S_BRAKE : 0u)));
}
