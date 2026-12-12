/*
 * hctrans.h - transient fuel: the wall film, after-start and warm-up, on the
 * fuel ONE CYLINDER needs PER CYCLE. Target independent, SFR-free, far on
 * ME7.1.1 (HCTRANS_FAR), host-tested (tools/test_hctrans_host.py).
 *
 * WHY ON THE CYCLE'S FUEL (the maintainer's design notes). The scheduler
 * delivers a cycle's open time in one whole pulse (sequential) or two halves
 * (batch, semi-sequential, the sequential fallback). Correcting the CYCLE's
 * requirement means one model serves every injection mode, and the mode
 * switch conserves what this module asks for.
 *
 * THE WALL FILM - the X-tau model (Aquino; rusEFI wall_fuel.cpp):
 *   of every injected mass a fraction X lands on the port wall; the film
 *   gives a fraction alpha of itself to the cylinder each cycle,
 *       alpha = Tc / (tau + Tc),      Tc = one cycle's duration.
 *   To put the wanted mass M in the cylinder the injector must deliver
 *       I = (M - alpha * F) / (1 - X),   F <- F + X*I - alpha*F  per cycle.
 *   Steady state gives I = M exactly (no long-term bias); a step up in M
 *   injects more while the film fills; a step down injects less (to 0)
 *   while it drains; a fuel cut injects nothing and the film evaporates, so
 *   the RE-ENTRY after an overrun cut gets the film's rebuild automatically.
 *   Units: microseconds of injector open time (mass at the flow in force).
 *
 * THE HAND-OFF FROM CRANKING (2026-12-04, 018DC car): the film starts at its
 *   steady value for the running fuel, so the first running pulse is what the
 *   tables ask. Before, it carried the cranking fuel (3-4 x the running fuel
 *   when cold): with one tune at 0 C the first pulse was 5..17 ms for a want
 *   of 9.5 ms, by how long the starter had turned - no table could be right.
 *
 * AFTER-START: extra fuel right after cranking ends, decaying linearly to
 * none over a time (rusEFI postCrankingFactor / postCrankingDurationSec).
 *
 * Everything bounded: F <= FILM_MAX (960 ms), I in 0..60000 us, no negative mass, no
 * division by a value that can be 0, no Keil long helper (16-bit products
 * into a long, one inline division each).
 */
#ifndef HCTRANS_H
#define HCTRANS_H

#ifdef __C166__
#define HCTRANS_FAR far
#define HCTRANS_MEM huge      /* the state lives in external SRAM on ME7.1.1 */
#else
#define HCTRANS_FAR
#define HCTRANS_MEM
#endif

#define HCTRANS_OUT_MAX   60000u      /* us, the per-cycle ceiling           */
/* THE FILM IS COUNTED IN 16 us (2026-12-03, 018DC car 30.11). In 1 us it
   stopped at 60 ms, and X 60 % / tau 0.3 s at full load above ~2600 rpm
   needs F = X*M/alpha = 61..78 ms: held at the ceiling, alpha*F never
   reached X*M, and I = (M - alpha*F)/(1 - X) over-fuelled +10..+30 %,
   more with every rpm (lambda 0.73 = the sensor floor against a target
   0.90 - felt as a misfire on boost). 16 us counts reach 960 ms; the
   deposit and the evaporation are rounded, so no bias; and a film that
   still reaches the ceiling never asks for more than the want. */
#define HCTRANS_FILM_UNIT 16u         /* us of open time per film count      */
#define HCTRANS_FILM_MAX  60000u      /* counts (960 ms)                     */
#define HCTRANS_STALL_RPM 600u        /* below: no fuel taken away           */
#define HCTRANS_X_MAX     900u        /* per mille: X above 90 % refused     */

typedef struct {
    unsigned int film;        /* fuel on the wall, HCTRANS_FILM_UNIT us    */
    unsigned int acc_ms;      /* time towards the next cycle update        */
    unsigned int as_ms;       /* ms since cranking ended (after-start)     */
    unsigned char was_crank;
    unsigned char pad;
    /* telemetry of the last step */
    unsigned int base;        /* what the steady model asked for           */
    unsigned int want;        /* base x after-start                        */
    unsigned int out;         /* what the injector is told (per cycle)     */
    int          corr;        /* out - want, signed (the film's share)     */
    unsigned int alpha;       /* per mille evaporating per cycle           */
    unsigned int as_pm;       /* after-start extra, per mille              */
    /* THE BOSCH ME7 WALL FILM (ESUK, 2026-12-09) - see HCTRANS_UK below.
       Units: HCTRANS_UK_Q = 0.025 % of a full cylinder's fuel (rk). */
    int          uk_fast;     /* short-term store (Bosch sdwfk_w)          */
    int          uk_slow;     /* long-term store (Bosch sdwfl_w)           */
    int          uk_rel;      /* released per injection, signed (rkukkl_w) */
    unsigned int uk_wf;       /* film at the previous load (WFRL(rlp(s-1))) */
    unsigned long uk_seg;     /* injections (segments) not yet stepped     */
    unsigned char uk_ok;      /* uk_wf holds a value                       */
    unsigned char uk_pad;
} hctrans_t;

typedef struct {
    unsigned int base_us;     /* the steady model's open time per cycle    */
    unsigned int rpm;
    unsigned int dt_ms;       /* since the previous step (bounded 0..200)  */
    unsigned char cranking;   /* 1: no transient - the cranking table rules */
    unsigned char cut;        /* 1: a fuel cut - nothing injected          */
    unsigned int x_pm;        /* wall fraction, per mille (0 = no film)    */
    unsigned int tau_ms;      /* film time constant                        */
    unsigned int as_pm;       /* after-start extra at its start, per mille */
    unsigned int as_decay_ms; /* after-start decays to 0 over this         */
    unsigned int as_hold_ms;  /* ...after being held this long (2026-11-03,
                                 aseHold; 0 = decay at once as before)      */
    unsigned int out_pm;      /* TIP-OUT share, per mille (2026-11-27, 018DC
                                 car: the film took the injector to 0.8 ms /
                                 0 on a release, lambda 2.6, the engine
                                 stalled): of the fuel the film model takes
                                 AWAY (I < M), only this share is taken;
                                 1..999 = less, 0 or >= 1000 = all, as
                                 before. Tip-in (I > M) is not touched.    */
    /* ---- the Bosch ME7 model (uk_model 1), ESUK of the 1.8T ME7.5 FR ---- */
    unsigned char uk_model;   /* 0: X-tau above, 1: Bosch ESUK             */
    unsigned char ncyl;       /* injections per cycle = segments           */
    unsigned int rl_x10;      /* the load the fuel is for, 0.1 % rl        */
    unsigned int wf_x10;      /* WFRL(rl): fuel held on the wall, 0.1 % rk */
    unsigned int acc_x16;     /* KFBAKL: weight on a load rise, x16        */
    unsigned int dec_x16;     /* KFVAKL: weight on a load fall, x16        */
    unsigned char short_acc;  /* KFABAK %: share to the fast store, rising */
    unsigned char short_dec;  /* KFAVAK %: share to the fast store, falling */
    unsigned char fast_pct;   /* ZBAKM %: fast store released per segment  */
    unsigned char fast_min;   /* DUKK, 0.1 % rk: fast part kept below this */
    unsigned int slow_pm10;   /* ZBALM, 0.01 %: slow store per segment     */
} hctrans_in_t;

/* THE BOSCH ME7 WALL FILM (Funktionsrahmen 1.8T ME7.5, %ESUK 9.70 FB):
   the fuel that sits on the port wall is a curve of the LOAD, WFRL(rl).
   When the load moves by drl, the film difference
       dwf = WFRL(rl(s)) - WFRL(rl(s-1))
   must be injected in addition (or left out on a fall). It is split by
   KFABAK/KFAVAK into a fast and a slow store; every injection (segment)
   takes ZBAKM of the fast store (above the threshold DUKK) and ZBALM of
   the slow one, and the sum, weighted by KFBAKL (rise) / KFVAKL (fall),
   is added to that injection's fuel. The total added equals dwf x weight -
   the film's change, nothing more. Unlike X-tau it reacts to the LOAD
   step, so a 3 -> 10 % throttle step at idle (load x3) gets its full film
   fill. rk is converted to open time with the cycle's base pulse per
   unit of load (the same lambda, warm-up and injector the base used). */
#define HCTRANS_UK_Q      4           /* store counts per 0.1 % rk         */
#define HCTRANS_UK_STORE  32000       /* +/- store bound (800 % rk)        */

void HCTRANS_FAR hctrans_reset(hctrans_t HCTRANS_MEM *s);
/* One step. Returns the open time per cycle to deliver (0 in a cut). */
unsigned int HCTRANS_FAR hctrans_step(hctrans_t HCTRANS_MEM *s,
                                      const hctrans_in_t *in);
/* Linear interpolation between (x0, v0) and (x1, v1) at x, clamped to the
   segment (the caller picks the segment of a u8 curve vs a u16 axis - the
   warm-up and transient curves vs coolant live in the page, which the
   target reads). x1 <= x0 returns v0. */
unsigned char HCTRANS_FAR hctrans_lerp8(unsigned int x0, unsigned int x1,
                                        unsigned char v0, unsigned char v1,
                                        unsigned int x);

#endif
