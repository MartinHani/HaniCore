/*
 * hcldr.h - boost control (Bosch "LDR") decision core (2026-09-29, SFR-free,
 * host-tested). The target looks up the tables (open-loop duty with its
 * temperature multipliers, closed-loop target) and drives the valve; this
 * core decides what the valve gets and whether fuel must be cut.
 *
 * rusEFI boost_control.cpp is the model (SOFTWARE REFERENCE): open loop +
 * closed-loop PID on manifold pressure, closed loop only above
 * minimumBoostClosedLoopMap, PID reset whenever it is not running; overboost
 * is rusEFI's boostCutPressure (+hysteresis) in the limp manager - a FUEL
 * cut, independent of whether boost control is enabled (a stuck wastegate
 * overboosts with the valve unpowered).
 *
 * Where HaniCore differs, and why:
 *  - a pressure sensor that is not valid gives duty 0 in BOTH modes (rusEFI
 *    keeps open loop): a MAP fault reads 0 kPa (2026-09-29; 100 kPa before), and a
 *    closed loop fed a fault value would drive the wastegate shut;
 *  - the integrator does not run while the pressure is more than i_band
 *    BELOW target (above target it always may: down is the safe way), and
 *    never further into a saturated output. Conditional integration alone is not enough:
 *    while P saturates the output against a target the turbo cannot reach
 *    yet, I parks at (100 % - open - P) and overshoots on spool (the host
 *    test measured +15..19 kPa). Bosch bounds the I part (LDIMX) and rusEFI has
 *    iTermMin/Max for the same reason; a band is independent of rpm;
 *  - D acts on the measurement, not the error (no kick on a target step).
 *  - SPOOL BRAKE (2026-12-15, 018DC car: 249.7 kPa against a 215 target on
 *    a pull from 1700 rpm). MAP rose 60 kPa/s while the duty fell from 100
 *    to 42 %: the wastegate opens only once the duty is low, ~0.2 s after
 *    it, and the turbo feeds itself (more boost, more exhaust energy). A
 *    brake that waits for the pressure at the target is too late. Bosch
 *    LDRPID: a strong dynamic-mode P/D from the start of the spool, and for
 *    overshoot "caused only by the motor/turbo" large KFLDRQ2 (D). Here:
 *    while the pressure RISES, predicted = MAP + rise rate x lead; duty
 *    brake x (predicted - target) comes off, in the open-loop part below
 *    cl_min_map too, and the I term does not build while it acts. Closed
 *    mode only (it needs the target); lead or gain 0 = off.
 *    ONLY ON A SPOOL, like Bosch's dynamic mode ("activated above a positive
 *    control deviation threshold and only withdrawn when the sign of the
 *    control deviation changes"): armed when the pressure is more than the
 *    I band (20 kPa if 0) below target, done at the first peak (the
 *    pressure reaches the target or stops rising). Around the target the
 *    PID alone - in the simulation an always-on brake made the slow
 *    wastegate's bobbing at the target twice as large.
 *  - STAGED mode (2026-12-16, boostMode 2; the brake above is mode 1 only).
 *    One duty table cannot both spool and hold: the 018DC's map dropped
 *    95 -> 70 % between 1850 and 2300 rpm while MAP was still 30 kPa under
 *    target (slow spool), and on a held 2100 rpm pull the same 81 % map
 *    duty overboosted to 220 against 190 with I pinned at -20 %. Commercial
 *    ECUs separate them (MaxxECU control stages 1..3, Haltech spool assist +
 *    control point offset, Link stage 2 = P+D): (1) SPOOL - valve 100 %
 *    while the PREDICTED pressure (MAP + rise rate x lead) is more than
 *    i_band under target; (2) APPROACH - the duty table + P + D until the
 *    pressure is within i_band (no I: the i_band rule above already holds it); (3) HOLD - the duty table (now the duty
 *    that HOLDS the target) + PID. A fall to 2 x i_band under target spools
 *    again. Closed-loop start pressure and the brake are not used.
 *
 * Units: pressure 0.1 kPa absolute; duty 0.1 % (0..1000); gains are the
 * page's, x100 per 20 ms step (duty x10 per 0.1 kPa of error).
 */
#ifndef HCLDR_H
#define HCLDR_H

#ifdef __C166__
#define HCLDR_FAR far
#else
#define HCLDR_FAR
#endif

#define HCLDR_CUT_DEFAULT_X10   2200u   /* a page of zeros still protects */
#define HCLDR_HYST_DEFAULT_X10   150u
#define HCLDR_DUTY_MAX          1000u

typedef struct {
    unsigned char closed;          /* 0 open loop, 1 closed loop            */
    unsigned int  min_rpm;
    unsigned int  min_tps_x10;
    unsigned int  cl_min_map_x10;  /* closed loop only at/above this        */
    unsigned int  kp, ki, kd;      /* x100 per step                         */
    unsigned int  i_band_x10;      /* I does not integrate while the pressure
                                      is more than this BELOW target; 0 =
                                      always integrates                      */
    unsigned int  cut_x10;         /* overboost; 0 -> the default           */
    unsigned int  hyst_x10;        /* 0 -> the default; >= cut -> cut - 1   */
    unsigned int  lead_x10ms;      /* spool brake look-ahead, 10 ms; 0 off  */
    unsigned int  brake_x10;       /* duty 0.1 % per kPa predicted over     */
    unsigned char steps;           /* 20 ms steps this call stands for (0=1) */
    unsigned char staged;          /* closed + staged (boostMode 2)         */
} hcldr_cfg_t;

typedef struct {
    unsigned int  rpm;
    unsigned int  tps_x10;
    unsigned int  map_x10;
    unsigned char map_ok;          /* the pressure is a MEASUREMENT         */
    unsigned char enabled;         /* boost control enabled on the page     */
    unsigned char keyoff;          /* the controlled key-off is running     */
    unsigned int  open_x10;        /* open-loop duty incl. temperature      */
    unsigned int  target_x10;      /* closed-loop target                    */
} hcldr_in_t;

#define HCLDR_S_CUT      0x01u     /* overboost: valve 0, fuel cut          */
#define HCLDR_S_SENSOR   0x02u     /* no valid pressure: valve 0            */
#define HCLDR_S_OFF      0x04u     /* disabled or key-off                   */
#define HCLDR_S_BELOW    0x08u     /* below the rpm/throttle floor          */
#define HCLDR_S_OPEN     0x10u     /* open loop (or closed below its map)   */
#define HCLDR_S_CLOSED   0x20u     /* closed loop running                   */
#define HCLDR_S_SAT      0x40u     /* output saturated (0 or 100 %)         */
#define HCLDR_S_BRAKE    0x80u     /* the spool brake is taking duty off    */

typedef struct {
    long          integ100;        /* I term, duty x10 x100                 */
    unsigned int  last_map;
    unsigned char have_last;
    unsigned char cut;             /* latched overboost                     */
    unsigned char state;
    unsigned char flags;           /* HCLDR_F_*: in the pad byte (near RAM) */
    unsigned int  duty_x10;
    int           p_x10, i_x10, d_x10;   /* telemetry: the closed-loop parts */
    unsigned int  cuts;            /* overboost events, wrapping            */
    /* the pressure's rise rate, in every mode while the sensor is valid
       (the brake's own duty is in d_x10: telemetry D includes it) */
    unsigned int  r_last;
    int           rate16;          /* 0.1 kPa per 20 ms step, x16, filtered */
} hcldr_t;
#define HCLDR_F_RHAVE    0x01u     /* r_last holds a sample                 */
#define HCLDR_F_SPOOL    0x02u     /* a spool is on: the brake may act      */
#define HCLDR_F_SPENT    0x04u     /* this pull's first peak has passed: no
                                     new spool until the pull ends (2026-12-16) */
#define HCLDR_F_STG      0x10u     /* staged: spooling (valve 100 %)          */
#define HCLDR_F_APPR     0x20u     /* staged: approach (table + P + D)       */
#define HCLDR_F_RISE     0x08u     /* this spool has risen: a fall now is its
                                     peak (not the rate filter's memory of the
                                     dip before it)                           */

void HCLDR_FAR hcldr_reset(hcldr_t *b);
/* one 20 ms control step; returns the valve duty (0..1000). b->cut is the
   fuel-cut request, b->state the reason. */
unsigned int HCLDR_FAR hcldr_step(hcldr_t *b, const hcldr_cfg_t *c, const hcldr_in_t *in);

#endif
