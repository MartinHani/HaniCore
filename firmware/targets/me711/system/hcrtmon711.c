/* FAR runtime monitoring: main-context stack scans and the bounded,
   independent tick supervisor. Engine edges preempt both contexts. */
#include <reg167.h>
#include "hctarget.h"
#include "hcsafety.h"
#include "hcconfig.h"
#include "hcrtmon711.h"
#include "hcdeadline711.h"
#include "hcdeadline_state.h"
#include "hcsched_dry.h"
#include "hctrigger.h"
#include "hcengine.h"       /* eng_batt_dv (reset witness) */
#include "hcasicstart.h"    /* the S5500 counters          */
#include "hcumkom.h"        /* the monitoring exchange     */
#include "hcatomic.h"

unsigned int hc_stack_hwm, hc_sysstack_hwm;

/* Lay the pattern down. Called from main() before anything deep runs, so the
   only frames above each stack's top - HC_STK_KEEP are main()'s own and this
   one. The user stack's GUARD BAND is primed with it: the band is outside
   every linker class, so nothing but an overflow ever writes it. */
void far hc_stack_prime(void)
{
    unsigned int volatile *p;
    unsigned int volatile *end=(unsigned int volatile *)(HC_SSTK_TOP-HC_STK_KEEP);
    /* Skip the retained user frames and the gap between the two stacks. */
    for(p=(unsigned int volatile *)HC_STK_GUARD_LO;p<end;p++) {
        if(p==(unsigned int volatile *)(HC_STK_TOP-HC_STK_KEEP))
            p=(unsigned int volatile *)HC_SSTK_BOT;
        *p=HC_STK_PATTERN;
    }
    hc_stack_hwm = 0;
    hc_sysstack_hwm = 0;
}

/* The deepest point a stack has reached, in bytes from its top, by scanning
   UPWARD from `lo` for the first word that is not the pattern. A frame that
   happened to store the pattern value reads as untouched, which can only
   UNDER-report; that is why the guard band is a separate question. A user
   stack that reached into the guard band reports more than HC_STK_SIZE. */
static unsigned int stack_used(unsigned int lo, unsigned int top, unsigned int *hwm)
{
    unsigned int volatile *p;
    unsigned int volatile *end=(unsigned int volatile *)(top-HC_STK_KEEP);
    unsigned int used;
    for(p=(unsigned int volatile *)lo;p<end;p++) if(*p!=HC_STK_PATTERN) break;
    used=(unsigned int)(top-(unsigned int)p);
    if(used>*hwm) *hwm=used;
    return used;
}

unsigned int far hc_stack_used(void)
{
    return stack_used(HC_STK_GUARD_LO,HC_STK_TOP,&hc_stack_hwm);
}

unsigned int far hc_sysstack_used(void)
{
    return stack_used(HC_SSTK_BOT,HC_SSTK_TOP,&hc_sysstack_hwm);
}

/* ======================================================= health record == */
static unsigned int rt_scan_ms;

/* ================================================== THE RESET WITNESS ==
 * (2026-10-11) The car reset with the engine running - long hardware reset,
 * KL15 on, 14 V, DBW active - and no record said why: the CJ91x drops /RST
 * only on a 5 V power-down (CJ911 product info), the S5500 resets the CPU
 * after 5 wrong or late monitoring answers (FR UMKOM 7.10 +3/-1, react at
 * 13). This record, in battery-backed SRAM (the startup zeroes IRAM, so the
 * health record above does not survive), is rewritten every main-loop pass
 * and copied to its second half at the next boot. Words: */
#define WT_MAGIC  0x5257u          /* 'RW' */
#define WT_N      32u
#define WT ((unsigned int huge *)(TGT_EXTRAM_BASE + TGT_RAM_RSTWIT))
typedef char hc_rtwit_fits[(2u * WT_N * 2u <= TGT_RAM_RSTWIT_LIMIT) ? 1 : -1];
extern unsigned int  far hc_nvm_state_f(void);
extern unsigned int loop_count, hc_firstvec, hc_lastvec, hc_wdt_services;
extern unsigned int hc_ssc_rx_vec, hc_ssc_err_vec, hc_tick_ms;
extern unsigned int  far hc_etbcal_status(void);

static void wt_boot(void)
{
    unsigned int i;
    if (WT[0] == WT_MAGIC) {
        for (i = 0u; i < WT_N; i++) WT[WT_N + i] = WT[i];
    } else {
        for (i = 0u; i < WT_N; i++) WT[WT_N + i] = 0u;
    }
    for (i = 0u; i < WT_N; i++) WT[i] = 0u;
    WT[0] = WT_MAGIC;
}

static void wt_update(unsigned int now_ms)
{
    /* WT[12]: ms without a good S5500 frame, worst since boot (kept in
       the SRAM record itself: this module's near data is at its reserve) */
    unsigned int g = (unsigned int)(now_ms - hc_asic_last_ok_ms);
    /* since 2026-10-13 the exchange (CC27 level) can stamp last_ok AFTER
       now_ms was read: a 'negative' gap is no gap (it read 65535) */
    if (hc_asic_run_ok != 0u && g < 0x8000u && g > WT[12]) WT[12] = g;
    WT[1]++;                                   /* seq                     */
    WT[2] = now_ms;                            /* uptime, ms              */
    WT[3] = trg_rpm;
    WT[4] = eng_batt_dv;                       /* 0.1 V                   */
    WT[5] = hc_etbcal_status();                /* ETB procedure / phase   */
    WT[6] = hc_asic_run_ok;
    WT[7] = hc_asic_run_csum_err;
    WT[8] = hc_asic_run_timeout;
    WT[9] = hc_umkom_mismatch;
    WT[10] = (unsigned int)(hc_umkom_health | ((unsigned int)hc_umkom_expect << 8));
    WT[11] = hc_umkom_last_rx;
    WT[13] = (unsigned int)(hc_nvm_state_f() | ((unsigned int)trg_state << 8));
    WT[14] = HC_RT.pass_max;                   /* T, main-loop pass worst */
    WT[15] = HC_RT.wdt_gap_max;                /* ms                      */
    WT[16] = HC_RT.beat_age_max;               /* ms                      */
    WT[17] = HC_RT.rt_fault;
    WT[18] = HC_RT.ustk_hwm;
    WT[19] = HC_RT.sstk_hwm;
    WT[20] = HC_RT.svc_dbw;                    /* T                       */
    WT[21] = HC_RT.svc_comms;                  /* T                       */
}

/* THE S5500 RUNTIME RASTER, START TO START (2026-10-13). The 2026-10-13 car
 * reset 9 times while running (long hardware reset 0x1C) and its raster
 * averaged 10.7-10.8 ms (asicTx / tickMs); WT[12] above has 1 ms and
 * main-loop-pass resolution. hcasicstart.c calls this at every runtime
 * frame start with T7 (0.8 us):
 *   WT[22] longest period, T7     WT[23] shortest period, T7
 *   WT[24..27] periods > 10.5 / 11 / 12 / 15 ms    WT[28] periods < 9.5 ms
 *   WT[29] the previous start's T7 (a period > 52 ms wraps: those are
 *          transfer timeouts, which WT[8] counts). */
/* 0.1 ms -> T7 at the board's clock (125 at 40 MHz, 75 on the 24 MHz 2.7T -
   until 2026-10-28 it was 125 on every board) */
#define WT_T7_MS(x10) ((unsigned int)((x10) * (unsigned int)(TGT_TICKS_PER_MS_X10 / 100uL)))
void far hc_rtwit_frame_start(unsigned int t7)
{
    unsigned int per;
    if (WT[29] == 0u && WT[22] == 0u) {        /* the first runtime frame  */
        WT[29] = t7 | 1u;
        return;
    }
    per = (unsigned int)(t7 - WT[29]);
    WT[29] = t7 | 1u;
    if (per > WT[22]) WT[22] = per;
    if (WT[23] == 0u || per < WT[23]) WT[23] = per;
    if (per > WT_T7_MS(105u)) WT[24]++;
    if (per > WT_T7_MS(110u)) WT[25]++;
    if (per > WT_T7_MS(120u)) WT[26]++;
    if (per > WT_T7_MS(150u)) WT[27]++;
    if (per < WT_T7_MS(95u))  WT[28]++;
}

/* A BENCH EXPERIMENT, NOT A FEATURE: '!Z' ms every_ms holds the main loop
 * for `ms` (<= 50) every `every_ms` (0 = every pass) WITHOUT servicing the
 * S5500 - what does it tolerate before it resets MAIN? Engine stopped only
 * (rpm 0 is checked at every stall), WT[30] = ms | every_ms << 8, WT[31] the
 * last stall's tick. Both are in the witness, so EVERY boot clears them: a
 * reset ends the experiment. Interrupts keep running; the C167 watchdog
 * (200 ms) is not at risk. */
void far hc_rtwit_stall_set(unsigned char ms, unsigned char every_ms)
{
    if (ms > 50u) ms = 50u;
    WT[31] = 0u;
    WT[30] = (unsigned int)(ms | ((unsigned int)every_ms << 8));
}

void far hc_rtwit_stall_service(unsigned int now_ms)
{
    unsigned int ms = WT[30] & 0xFFu, t0, n;
    if (ms == 0u) return;
    if (trg_rpm != 0u) { WT[30] = 0u; return; }
    if ((unsigned int)(now_ms - WT[31]) < (WT[30] >> 8)) return;
    WT[31] = now_ms;
    n = (unsigned int)(ms * (unsigned int)(TGT_TICKS_PER_MS_X10 / 10uL)); /* <= 62500 T7 < one wrap */
    t0 = T7;
    while ((unsigned int)(T7 - t0) < n) { }
}

unsigned char far hc_rtwit_byte(unsigned int off)
{
    unsigned int w;
    if (off >= TGT_WT_EXPORT_BYTES) return 0u;
    w = WT[off >> 1];
    return (unsigned char)((off & 1u) ? w : (w >> 8));
}

typedef char hc_passrec_fits[((10u + HC_PASS_SEGS) * 2u <= TGT_RAM_PASSREC_LIMIT) ? 1 : -1];

/* The top of every main-loop pass: judge the pass that just ended (its
   length from the 1 ms tick, so it cannot wrap; pass_T is the T7 length
   the loop measured), then start the next one. */
void far hc_pass_begin(unsigned int now_ms, unsigned int pass_T)
{
    unsigned int ms = (unsigned int)(now_ms - HC_PASSREC[7]);
    if (ms > 20u && HC_PASSREC[1] != 0xFFFFu) HC_PASSREC[1]++;
    if (ms > HC_PASSREC[2] || (ms == HC_PASSREC[2] && pass_T > HC_PASSREC[3])) {
        HC_PASSREC[2] = ms;
        HC_PASSREC[3] = pass_T;
        HC_PASSREC[4] = HC_PASSREC[9];
        HC_PASSREC[5] = HC_PASSREC[8];
    }
    HC_PASSREC[6] = (unsigned int)T7;
    HC_PASSREC[7] = now_ms;
    HC_PASSREC[8] = 0u;
    HC_PASSREC[9] = 0u;
}

void far hc_rtmon_init(void)
{
    unsigned int volatile *p = (unsigned int volatile *)&HC_RT;
    unsigned int i;
    for (i = 0u; i < (10u + HC_PASS_SEGS); i++) HC_PASSREC[i] = 0u;
    HC_PASSREC[0] = 0x5052u;
    HC_PASSREC[7] = hc_tick_ms;
    wt_boot();
    for (i = 0; i < sizeof(hc_rt_t) / 2u; i++) p[i] = 0u;
    HC_RT.ver = HC_RT_VER;
    rt_scan_ms = 0u;
}

/* Main loop. The two stack scans are ~1300 instructions together; each
   runs ten times a second, ALTERNATING every 50 ms (2026-10-12: both in one
   pass were ~1.3 ms of the longest main-loop pass in c167sim,
   me711_pinwrite_gap_proof). WHICH stack is next is the low bit of
   rt_scan_ms (1 = the system stack): near RAM has no byte left for a flag,
   and a scan 1 ms early or late changes nothing. The mirrors are a few
   loads. */
void far hc_rtmon_service(unsigned int now_ms)
{
    wt_update(now_ms);
    if(HC_RT.abort_pending) hc_deadline_abort_history();
    HC_RT.rt_fault = hc_rt_fault;
    HC_RT.exec_faults = hc_rt_exec_faults;
    if ((unsigned int)(now_ms - rt_scan_ms) >= 50u) {
        if (rt_scan_ms & 1u) {
            (void)hc_sysstack_used();
            HC_RT.sstk_hwm = hc_sysstack_hwm;
        } else {
            (void)hc_stack_used();
            HC_RT.ustk_hwm = hc_stack_hwm;
        }
        rt_scan_ms = (unsigned int)((now_ms & ~1u) | ((rt_scan_ms & 1u) ^ 1u));
    }
}

unsigned char far hc_rt_byte(unsigned int off)
{
    unsigned int w;
    if (off >= TGT_RT_EXPORT_BYTES) return 0u;
    w = ((unsigned int volatile *)&HC_RT)[off >> 1];
    return (unsigned char)((off & 1u) ? w : (w >> 8));
}

/* ============================================ the runtime supervisor ==
   See hcsafety.h. FAR code, entered from the 1 ms tick ISR. */
static unsigned int sup_beat, sup_age, sup_ok;
/* The beat and the head-overdue check see a
   CC25 that stops; they cannot see one that keeps running while an output's
   OFF never comes (a corrupt queue time or link hides it behind a head that
   is not due). Every output the executor holds ON is timed here, from its ON
   bit alone - not from the queue that failed: a coil ON longer than the
   MAXDWELL backstop allows, an injector ON longer than the longest pulse the
   admission can produce (fuel + dead time, two u16 us, in ticks), is an
   executor fault. Elapsed capture-clock ms per output, saturating; zero
   while OFF, or after a new actual injector OPEN following its own CLOSE. */
static unsigned char sup_on_ms[16];
static unsigned int sup_live;   /* outputs ON at the previous supervision */
#if TGT_BOARD_VAG_ME71_C4 || TGT_DC_LINE
/* THE COIL PINS (2026-12-14, hardware-compare coils without a logic
   analyser): how long each coil REALLY charges, read at the pin with every
   output scan - whichever executor drives it (a compare toggles the latch
   without the software knowing). A charge reaching HC_RT_COIL_LONG_MS sets
   its coil's bit in hc_coil_long_mask (never cleared); the longest
   charge since boot is hc_coil_pin_max - the normal dwell when all is well,
   so it also proves the pins are read. The event log reports both. 2 ms
   scans: an age reads up to 2 ms LONG (a scan adds its whole interval). */
static unsigned char HC_C4FAR pin_ms[8];
unsigned char HC_C4FAR hc_coil_long_mask, HC_C4FAR hc_coil_pin_max;
#endif
/* THE 018DC SCANS ONLY ITS OWN LANES (2026-12-14, CPU headroom, stability
   issue 05): four coil pins (TGT_IGN_P2_MASK 0x0F - lanes 4..7 can never be
   set, so nothing reads them), and the output loop steps over four idle
   outputs at once (coils 0..3, injectors 8..11: lanes 4..7 are always idle).
   Same ages, same faults; ~40 instructions less a 2 ms scan. */
#if TGT_DC_LINE
#if TGT_BOARD_VAG_ME75_DC
#define RT_PIN_LANES   4u
#else
#define RT_PIN_LANES   8u     /* the ME7.1.1's eight coils */
#endif
#define RT_NIBBLE_SKIP 1
typedef char rt_pin_lanes_ok[((TGT_IGN_P2_MASK >> RT_PIN_LANES) == 0u) ? 1 : -1];
#else
#define RT_PIN_LANES   8u
#define RT_NIBBLE_SKIP 0
#endif
/* ms since the last output scan: the scan runs every second ms (2026-10-24,
   ~350 instructions a ms at 24 MHz with twelve outputs switching); a coil's
   new dwell is seen through hc_rt_ign_fresh, an injector's through its
   ticket, so a short OFF between two scans cannot carry an age over */
static unsigned char sup_pend;
static const unsigned char huge sup_limit[16]={
    HC_RT_COIL_MS,HC_RT_COIL_MS,HC_RT_COIL_MS,HC_RT_COIL_MS,
    HC_RT_COIL_MS,HC_RT_COIL_MS,HC_RT_COIL_MS,HC_RT_COIL_MS,
    HC_RT_INJ_MS,HC_RT_INJ_MS,HC_RT_INJ_MS,HC_RT_INJ_MS,
    HC_RT_INJ_MS,HC_RT_INJ_MS,HC_RT_INJ_MS,HC_RT_INJ_MS};

/* See hcsafety.h. Bounded 16-output scan in the 1 ms tick ISR (ILVL 8). */
void far hc_rt_supervise(void)
{
    unsigned int f = 0u;
    unsigned char h;
    unsigned int b,elapsed,t=T1;
    unsigned long ticks;

    if (!hc_rt_armed) {
        sup_beat = hc_dl_beat; sup_age = 0u; sup_ok = 0u; sup_live = 0u; sup_pend = 0u;
        HC_RT.clock_last=t;HC_RT.clock_frac=0u;
        for (b = 0u; b < 16u; b++) sup_on_ms[b] = 0u;
        return;
    }
    /* Tick entries can be delayed; output ages use elapsed capture-clock
       time, including a fractional millisecond, rather than entry count. */
    ticks=(unsigned long)(unsigned int)(t-HC_RT.clock_last)+HC_RT.clock_frac;
    HC_RT.clock_last=t;
    elapsed=(unsigned int)(ticks/(unsigned int)(TGT_TICKS_PER_MS_X10/10u));
    HC_RT.clock_frac=(unsigned int)((unsigned int)ticks-elapsed*(TGT_TICKS_PER_MS_X10/10u));
    /* the executor's health and the output ages every second ms (sup_pend) */
    sup_pend = (unsigned char)((sup_pend > 255u - elapsed) ? 255u : sup_pend + elapsed);
    h = (sup_pend >= 2u) ? hc_deadline_health() : 0u;
    b = hc_dl_beat;

    if (b != sup_beat) {
        sup_beat = b;
        sup_age = 0u;
    } else {
        sup_age+=elapsed;
        if(sup_age>HC_RT_BEAT_MS) f|=HC_RT_F_EXEC_DEAD;
    }
    HC_RT_MAX(beat_age_max, sup_age);
    if (h & 1u) f |= HC_RT_F_EXEC_LATE;
    if (h & 2u) f |= HC_RT_F_EXEC_CFG;
    if (sup_pend >= 2u) {
        unsigned int on = hc_dl_on_ign | ((unsigned int)hc_dl_on_inj << 8);
        /* Only outputs ON now or at the previous pass can have a nonzero
           age; every other age is already zero. */
        unsigned int m = on | sup_live;
        unsigned int ps;
        unsigned char fresh;
        unsigned char el = sup_pend;
        sup_pend = 0u;
        sup_live = on;
        HC_ATOMIC_ENTER(ps);              /* read-and-clear vs CC25 */
        fresh = hc_rt_ign_fresh; hc_rt_ign_fresh = 0u;
        HC_ATOMIC_EXIT(ps);
#if TGT_HWCMP_IGN
        /* hardware-compare coils: a lane whose OFF toggle did not happen is
           corrected here at the latest 2 ms after its tick (CC25 does it at
           its next entry, up to 12.8 ms - 2026-11-27 analyser) */
        HC_ATOMIC_ENTER(ps); hc_hal_ign_hw_service_f(); HC_ATOMIC_EXIT(ps);
#endif
#if TGT_BOARD_VAG_ME71_C4 || TGT_DC_LINE
        {   /* the coil pins: charging = driven at the active level */
#if TGT_IGN_ACTIVE_HIGH
            unsigned int pin = (unsigned int)(P2 & DP2) & TGT_IGN_P2_MASK;
#else
            unsigned int pin = (unsigned int)(~P2 & DP2) & TGT_IGN_P2_MASK;
#endif
            unsigned char l, v;
            for (l = 0u; l < RT_PIN_LANES; l++, pin >>= 1) {
                if (!(pin & 1u)) { pin_ms[l] = 0u; continue; }
                v = (unsigned char)(pin_ms[l] + el);
                if (v < el) v = 255u;            /* saturate */
                pin_ms[l] = v;
                if (v >= HC_RT_COIL_LONG_MS) hc_coil_long_mask |= (unsigned char)(1u << l);
                if (v > hc_coil_pin_max) hc_coil_pin_max = v;
            }
        }
#endif
        for (b = 0u; m; b++, on >>= 1, m >>= 1) {
            if (!(m & 1u)) {
#if RT_NIBBLE_SKIP
                /* four idle outputs at once (with the increment) */
                if (!(m & 0x000Fu)) { b += 3u; on >>= 3; m >>= 3; }
#endif
                continue;
            }
            if (!(on & 1u)) sup_on_ms[b] = 0u;
            else if (b < 8u && (fresh & (unsigned char)(1u << b))) sup_on_ms[b] = 0u;
            else if(b>=8u && hc_dl_active_inj[b-8u]
                    && HC_DL_WIDTH.progress_ticket[b-8u]!=hc_dl_active_inj[b-8u]) {
                /* A new NONZERO active ticket follows an actual OPEN with its
                   prior output OFF. Queue tickets or a heartbeat cannot do
                   this. A ticket that drops to zero is no progress: a CLOSE
                   node whose lane bit was lost clears it without releasing
                   the port, and must not restart the ON age. */
                HC_DL_WIDTH.progress_ticket[b-8u]=hc_dl_active_inj[b-8u];
                sup_on_ms[b]=0u;
            } else {
                if(sup_on_ms[b]>255u-el) sup_on_ms[b]=255u;
                else sup_on_ms[b]=(unsigned char)(sup_on_ms[b]+el);
                /* >=: the age is counted in 2 ms scans and a tick can be
                   delayed, so > released up to 144.0x ms after ON - past
                   the HC_RT_INJ_MS + two scans the design promises
                   (me711_runtime_fault_proof P2, 2026-10-27) */
                if (sup_on_ms[b] >= sup_limit[b])
                    f |= HC_RT_F_EXEC_STALL;
            }
        }
    }
    if (f) {
        /* Latched diagnostic flags must not suppress a later fault episode
           in the same key cycle. Each episode releases and inhibits anew. */
        if (hc_dl_inhibit != HC_Q_EXECUTOR) {
            if (hc_rt_exec_faults != 0xFFFFu) hc_rt_exec_faults++;
            /* Latch before cancellation unlocks between cleanup units:
               planner/CC25 may preempt this lower-priority supervisor. */
            hc_dl_inhibit = HC_Q_EXECUTOR;
            hc_deadline_cancel();          /* release now, re-arm CC25 */
        }
        hc_rt_fault |= f;
        hc_dl_inhibit = HC_Q_EXECUTOR;
        sup_age = 0u;
        sup_ok = 0u;
    } else if (hc_dl_inhibit == HC_Q_EXECUTOR) {
        if (trg_state != TRG_NO_SIGNAL) {
            sup_ok = 0u;
        } else {
            sup_ok+=elapsed;
            if(sup_ok>HC_RT_RECOVER_MS && !HC_RT.abort_pending) hc_dl_inhibit=0u;
        }
    }
    if (*(unsigned int volatile *)(HC_STK_GUARD_HI - 2u) != HC_STK_PATTERN)
        hc_rt_fault |= HC_RT_F_USTACK;   /* = hc_stack_overflowed() */
}

/* Every interrupt control register cleared before IEN goes up - the comment
   is at its call site in hcmain_me711.c main(). Moved here from hcmain (near)
   on 2026-10-13: boot-only, and NCODE needed the room. */
void far hc_irq_disable_all(void)
{
    CC0IC  = 0; CC1IC  = 0; CC2IC  = 0; CC3IC  = 0;
    CC4IC  = 0; CC5IC  = 0; CC6IC  = 0; CC7IC  = 0;
    CC8IC  = 0; CC9IC  = 0; CC10IC = 0; CC11IC = 0;
    CC12IC = 0; CC13IC = 0; CC14IC = 0; CC15IC = 0;
    CC16IC = 0; CC17IC = 0; CC18IC = 0; CC19IC = 0;
    CC20IC = 0; CC21IC = 0; CC22IC = 0; CC23IC = 0;
    CC24IC = 0; CC25IC = 0; CC26IC = 0; CC27IC = 0;
    CC28IC = 0; CC29IC = 0; CC30IC = 0; CC31IC = 0;
    T0IC   = 0; T1IC   = 0; T2IC   = 0; T3IC   = 0;
    T4IC   = 0; T5IC   = 0; T6IC   = 0; T7IC   = 0;
    T8IC   = 0;
    ADCIC  = 0; ADEIC  = 0;
    S0TIC  = 0; S0RIC  = 0; S0EIC  = 0; S0TBIC = 0;
    SSCTIC = 0; SSCRIC = 0; SSCEIC = 0;
    CRIC   = 0; PWMIC  = 0;
    XP0IC  = 0; XP1IC  = 0; XP2IC  = 0; XP3IC  = 0;
}

/* ------------------------------------------------------ the reset log ---
 * Written here, read by hc_rst_get() (hcconfig.c, where its place is). */
#define RSTLOG ((unsigned char huge *)(TGT_EXTRAM_BASE + TGT_RAM_RSTLOG))

static unsigned int rst_u16(unsigned int off)
{
    return (unsigned int)(((unsigned int)RSTLOG[off] << 8) | RSTLOG[off + 1u]);
}

static void rst_set_u16(unsigned int off, unsigned int v)
{
    RSTLOG[off] = (unsigned char)(v >> 8);
    RSTLOG[off + 1u] = (unsigned char)(v & 0xFF);
}

/* ENTRY: each word of the last run and the word it is frozen into (2026-10-15:
   a table instead of fifteen copies and fifteen clears - 0.4 KiB of near
   code; the same writes in the same order). Row 0, the stage, is not
   cleared: the caller's stage overwrites it. */
#define RST_KEEP_N 15u
static const unsigned int rst_keep[RST_KEEP_N][2] = {
    {RST_PREV_STAGE, RST_STAGE}, {RST_PREV_MS, RST_MS},
    {RST_PREV_LOOP, RST_LOOP}, {RST_PREV_FIRSTVEC, RST_FIRSTVEC},
    {RST_PREV_LASTVEC, RST_LASTVEC}, {RST_PREV_TRAP, RST_TRAP},
    {RST_PREV_TGT0, RST_TGT0}, {RST_PREV_TGT1, RST_TGT1},
    {RST_PREV_TGT2, RST_TGT2}, {RST_PREV_WDT_COUNT, RST_WDT_COUNT},
    {RST_PREV_MARKER, RST_MARKER}, {RST_PREV_TGT3, RST_TGT3},
    {RST_PREV_TGT4, RST_TGT4}, {RST_PREV_TRAP_MS, RST_TRAP_MS},
    {RST_PREV_COND, RST_COND},
};

void far hc_rst_stage(unsigned int stage)
{
    /* No hc_ram_bad guard: the very first stage is recorded BEFORE the SRAM
       has been probed, and that is the stage that matters most - it is the one
       a boot that dies early never gets past. Writing to an SRAM that is not
       there simply does not stick, which is the same outcome as not writing. */

    if (stage == RST_ST_ENTRY) {
        unsigned long magic = ((unsigned long)rst_u16(0) << 16) | rst_u16(2u);
        unsigned int off;
        unsigned char i;

        if (magic != RST_MAGIC_VAL) {
            /* First ever boot on this ECU, or the battery was disconnected. */
            rst_set_u16(0u, (unsigned int)(RST_MAGIC_VAL >> 16));
            rst_set_u16(2u, (unsigned int)(RST_MAGIC_VAL & 0xFFFFuL));
            for (off = RST_BOOTS; off <= RST_LAST; off += 2u) {
                rst_set_u16(off, 0u);
            }
            rst_set_u16(RST_LAYOUT, RST_LAYOUT_CUR);
        } else if (rst_u16(RST_LAYOUT) != RST_LAYOUT_CUR) {
            /* Upgrade the original four-word log in place. Preserve the one
               useful post-mortem it already had, and never print unwritten
               SRAM as RESETDIAG_V1 progress. */
            unsigned int legacy_stage = rst_u16(RST_STAGE);
            unsigned int legacy_trap = rst_u16(RST_TRAP);

            for (off = RST_PREV_STAGE; off <= RST_LAST; off += 2u) {
                rst_set_u16(off, 0u);
            }
            rst_set_u16(RST_PREV_STAGE, legacy_stage);
            rst_set_u16(RST_PREV_TRAP, legacy_trap);
            rst_set_u16(RST_LAYOUT, RST_LAYOUT_CUR);
        } else {
            /* Freeze the last run before ENTRY starts overwriting it. */
            for (i = 0u; i < RST_KEEP_N; i++) {
                rst_set_u16(rst_keep[i][0], rst_u16(rst_keep[i][1]));
            }
        }
        rst_set_u16(RST_BOOTS, (unsigned int)(rst_u16(RST_BOOTS) + 1u));
        rst_set_u16(RST_RESET_RAW, 0xFFFFu);
        /* this run's words start at zero (all but the stage, set below) */
        for (i = 1u; i < RST_KEEP_N; i++) {
            rst_set_u16(rst_keep[i][1], 0u);
        }
    }

    rst_set_u16(RST_STAGE, stage);
    if (stage > rst_u16(RST_MAXSTAGE)) {
        rst_set_u16(RST_MAXSTAGE, stage);
    }
}

void far hc_rst_reset_raw(unsigned int raw)
{
    rst_set_u16(RST_RESET_RAW, raw);
}

/* The five target words are written through a table so the log's LAYOUT stays
   here - where the offsets are declared - while their MEANING stays with the
   board that chose it. */
static const unsigned int rst_tgt_off[RST_TGT_WORDS] = {
    RST_TGT0, RST_TGT1, RST_TGT2, RST_TGT3, RST_TGT4
};

static void rst_progress(unsigned int ms, unsigned int loops,
                         unsigned int firstvec, unsigned int lastvec,
                         unsigned int wdt_count, unsigned int *tgt)
{
    unsigned char i;

    rst_set_u16(RST_MS, ms);
    rst_set_u16(RST_LOOP, loops);
    rst_set_u16(RST_FIRSTVEC, firstvec);
    rst_set_u16(RST_LASTVEC, lastvec);
    rst_set_u16(RST_WDT_COUNT, wdt_count);
    if (tgt != 0) {
        for (i = 0; i < RST_TGT_WORDS; i++) {
            rst_set_u16(rst_tgt_off[i], tgt[i]);
        }
    }
}

void far hc_rst_marker(unsigned int marker)
{
    rst_set_u16(RST_MARKER, marker);
}

void far hc_rst_cond(unsigned int cond)
{
    rst_set_u16(RST_COND, cond);
}

/* THE FIVE TARGET WORDS of the persistent reset log, every 10 ms from the
   main loop (moved here from hcmain_me711.c, 2026-10-14: NCODE). On this ECU
   they are the ASIC link's state - the S5500 is the only thing besides the
   watchdog that can reset the CPU: how far the handshake got, whether the
   ASIC ever answered, and when. */
void far hc_rst_publish(void)
{
    unsigned int t[5];

    t[0] = (unsigned int)((hc_asic_state & 0x00FFu)
                          | ((hc_asic_reinits & 0xFFu) << 8));
    t[1] = (unsigned int)((hc_asic_start_tx & 0x00FFu)
                          | ((hc_asic_start_rx & 0xFFu) << 8));
    t[2] = (unsigned int)((hc_ssc_rx_vec & 0x00FFu)
                          | ((hc_ssc_err_vec & 0xFFu) << 8));
    t[3] = (unsigned int)((hc_asic_pec_tx_end & 0x00FFu)
                          | ((hc_asic_pec_rx_end & 0xFFu) << 8));
    t[4] = hc_asic_reply_w0;
    rst_progress(hc_tick_ms, loop_count, hc_firstvec, hc_lastvec,
                 hc_wdt_services, t);
}

#if TGT_BOARD_VAG_ME75_DC
/* ------------------------------------------------ THE MONITOR TRACE ---
 * 2026-11-29 (the car's random 0x1C resets). Called by the DC monitor
 * service (asic/hcasicstart_dc.inc, CC27). Records only. Words of HC_MT_W:
 *   0 magic 0x4D54  1 boot count  3 config crit copies (flash windows are
 *   hcnvm.c's own writer-entry count, low byte)
 *   8..23 THIS boot (MT_C_*), 24..39 the boot BEFORE (copied at boot),
 *   40 ring head, 41..104 ring of 16 x 4 words:
 *      tick_ms, value, kind << 8 | flash windows & 0xFF,
 *      cfg copies << 8 | mp (line mode << 4 | monitor phase)
 *   kinds: 1 service interval > 2 ms (value = interval in T1),
 *          2 answer rise armed < 100 us ahead (value = signed T1 ahead),
 *          3 invalid question (value = count), 4 question timeout (count),
 *          5 answer started late (value = T1 late), 15 boot (boot count). */
#define MT_MAGIC   0x4D54u
#define MT_CUR     8u
#define MT_PREV    24u
#define MT_N       16u
#define MT_HEAD    40u
#define MT_RING    41u
#define MT_C_GAPMAX  0u
#define MT_C_GT2     1u
#define MT_C_GT3     2u
#define MT_C_GT4     3u
#define MT_C_LATER   4u
#define MT_C_RMIN    5u
#define MT_C_ANS     6u
#define MT_C_INV     7u
#define MT_C_TMO     8u
#define MT_C_TICK    9u
#define MT_C_RPM     10u
#define MT_C_GAPTK   11u
#define MT_C_GAPFL   12u
#define MT_C_CALLS   13u
#define MT_C_LATES   14u
#define MT_C_MODE    15u
#define MT_T1_MS   ((unsigned int)US_TO_TICKS(1000u))
/* 2026-11-29 (2): WHERE EACH MONITOR QUESTION STARTS in our own slot grid,
   in monitor ticks after our TX slot start: 105 last, 106 min, 107 max,
   108 questions (this boot); 109..112 the boot before. A position that
   walks steadily = our free-running grid drifts against the monitor's
   clock. Ring kind 6 every 1024 questions (value = position). */
#define MT_QPOS    105u
#if TGT_DC_MON_TRACE
static unsigned int mt_fall;
#endif /* TGT_DC_MON_TRACE */
/* 2026-11-29 (3): HOW CLOSE EACH QUESTION'S WIDTH IS TO A BAND EDGE
   (hcme75mon.c edge[]): a monitor clock a few % off puts a question on an
   edge, it is read as the wrong band, answered wrong, REPEATED by the
   monitor (FR UMKOM) - five in a row = a reset. 113 smallest margin (monitor
   ticks), 114 its width, 115 its band, 116 questions within 2 % of an edge,
   117 last width; 118..122 the boot before. Width = the CC5 rise capture
   (T1 << 1 on the DC) minus the fall, taken on the first service after the
   rise (the capture holds the rise: the next edge is >= 4 ms away). */
#define MT_QW      113u
#if TGT_DC_MON_TRACE
static const unsigned int mt_edge[15] = {
    0x19EBu, 0x1B6Eu, 0x1D06u, 0x1EAFu, 0x2067u, 0x2234u, 0x2410u, 0x2601u,
    0x2806u, 0x2A1Eu, 0x2C4Fu, 0x2E97u, 0x30F8u, 0x336Du, 0x3601u
};
#endif /* TGT_DC_MON_TRACE */
#define mt_low HC_MT_W(123)    /* in the SRAM block: near RAM is full */
extern unsigned int hc_tick_ms;
extern unsigned int trg_rpm;
#include "hcme75mon.h"
extern hcme75mon_t hc_dc_mon;
extern unsigned char hc_dc_mon_mode;
#define MT_MPV ((unsigned char)(((hc_dc_mon_mode & 15u) << 4) | (hc_dc_mon.phase & 15u)))
#if TGT_DC_MON_TRACE
static unsigned int  mt_last_t1;
static unsigned char mt_armed;
static unsigned int  mt_inv, mt_tmo;

static void mt_ring(unsigned char kind, unsigned int a)
{
    unsigned int h = HC_MT_W(MT_HEAD);
    unsigned int i;
    if (h >= MT_N) h = 0u;
    i = (unsigned int)(MT_RING + 4u * h);
    HC_MT_W(i) = hc_tick_ms;
    HC_MT_W(i + 1u) = a;
    HC_MT_W(i + 2u) = (unsigned int)(((unsigned int)kind << 8)
                      | (unsigned int)HC_MT_FLASHW());
    HC_MT_W(i + 3u) = (unsigned int)(((HC_MT_W(HC_MT_CFGN) & 0xFFu) << 8) | MT_MPV);
    h++;
    if (h >= MT_N) h = 0u;
    HC_MT_W(MT_HEAD) = h;
}
#endif /* TGT_DC_MON_TRACE */

/* hc_asic_start_init()'s zeroing of the exported ASIC counters, moved out
   of NCODE (2026-11-29: the monitor edge repair ISR needed the bytes). */
extern unsigned char hc_asic_state, hc_asic_run_live;
extern unsigned int hc_asic_start_tx, hc_asic_start_rx, hc_asic_start_ok,
    hc_asic_start_csum_err, hc_asic_start_timeout, hc_asic_run_tx,
    hc_asic_run_rx, hc_asic_run_ok, hc_asic_run_csum_err, hc_asic_run_timeout,
    hc_asic_last_ok_ms, hc_asic_last_xfer_ms, hc_asic_retries,
    hc_asic_reply_w0, hc_asic_reply_w1, hc_asic_ssc_errors,
    hc_asic_pec_tx_end, hc_asic_pec_rx_end, hc_asic_busy_refusals,
    hc_asic_reinits, hc_asic_last_calc, hc_asic_last_recv,
    hc_asic_next_attempt;
extern unsigned char hc_dc_hold, hc_dc_la, hc_dc_io_on;
#if defined(TGT_MON_STRESS)
#include "hcatomic.h"
/* BENCH EXPERIMENT ONLY (2026-11-29): 20 CPU writes of the whole P2 word a ms,
   each at the config-critical level so only a HARDWARE toggle can be lost. */
void far hc_mt_stress_f(void)
{
    unsigned char si; unsigned int sps, sv;
    for (si = 0u; si < 20u; si++) { HC_ATOMIC_ENTER(sps); sv = P2; P2 = sv; HC_ATOMIC_EXIT(sps); }
}
#endif
void far hc_asic_zero_f(void)
{
    hc_asic_state = 0u;
    hc_asic_start_tx = hc_asic_start_rx = hc_asic_start_ok = 0u;
    hc_asic_start_csum_err = hc_asic_start_timeout = 0u;
    hc_asic_run_tx = hc_asic_run_rx = hc_asic_run_ok = 0u;
    hc_asic_run_live = 0u;
    hc_asic_run_csum_err = hc_asic_run_timeout = 0u;
    hc_asic_last_ok_ms = hc_asic_last_xfer_ms = hc_asic_retries = 0u;
    hc_asic_reply_w0 = hc_asic_reply_w1 = 0u;
    hc_asic_ssc_errors = hc_asic_pec_tx_end = hc_asic_pec_rx_end = 0u;
    hc_asic_busy_refusals = hc_asic_reinits = 0u;
    hc_asic_last_calc = hc_asic_last_recv = 0u;
    hc_asic_next_attempt = 0u;
    hc_dc_hold = 0u;
    hc_dc_la = 0u;
    hc_dc_io_on = 0u;
}

void far hc_mt_boot_f(void)
{
#if TGT_DC_MON_TRACE
    unsigned char i;
#endif
    /* CC13: compare mode 0 on T1 for good, its interrupt NEVER enabled
       (CC13IC is 0 from reset; the CC13 vector is not forwarded on this
       board). While CC5 is in compare mode 1 it is CC5's double-register
       partner - its match is the monitor answer's rising edge
       (asic/hcasicstart_dc.inc). CCM3 bits 7..4; hctrig keeps 0x0FFF of
       CCM3, hcvss 0xF0FF. Called before IEN: no race. */
    /* 2026-11-29 (later): CC13 is DISABLED again. The rising edge is CC5's
       own second match, armed by hc_mon_isr() a few us after the fall - a
       CC13 left in compare mode 0 would toggle P2.5 at its stale value
       whenever CC5 is in compare mode 1 (double-register mode). */
    CCM3 = (unsigned int)(CCM3 & 0xFF0Fu);
#if TGT_DC_MON_TRACE
    if (HC_MT_W(0) != MT_MAGIC) {
        for (i = 0u; i < (unsigned char)(MT_RING + 4u * MT_N); i++) HC_MT_W(i) = 0u;
        HC_MT_W(0) = MT_MAGIC;
    }
    for (i = 0u; i < 16u; i++) {
        HC_MT_W(MT_PREV + i) = HC_MT_W(MT_CUR + i);
        HC_MT_W(MT_CUR + i) = 0u;
    }
    HC_MT_W(MT_CUR + MT_C_RMIN) = 0x7FFFu;
    for (i = 0u; i < 4u; i++) {
        HC_MT_W(MT_QPOS + 4u + i) = HC_MT_W(MT_QPOS + i);
        HC_MT_W(MT_QPOS + i) = 0u;
    }
    HC_MT_W(MT_QPOS + 1u) = 0xFFFFu;
    for (i = 0u; i < 5u; i++) {
        HC_MT_W(MT_QW + 5u + i) = HC_MT_W(MT_QW + i);
        HC_MT_W(MT_QW + i) = 0u;
    }
    HC_MT_W(MT_QW) = 0xFFFFu;
    mt_low = 0u;
#endif /* TGT_DC_MON_TRACE */
    HC_MT_W(124) = 0u;    /* the stock 0x60 write not done yet (A1CC) */
    HC_MT_W(125) = 0xFFFFu;
#if TGT_DC_MON_TRACE
    mt_fall = hc_dc_mon.fall_t;
    HC_MT_W(1)++;
    mt_armed = 0u;
    mt_inv = 0u;
    mt_tmo = 0u;
    mt_ring(15u, HC_MT_W(1));
#endif /* TGT_DC_MON_TRACE */
    hc_umkom_answers = 0u;
    hc_umkom_mismatch = 0u;
}

#if TGT_DC_MON_TRACE
static void mt_service(unsigned int t1)
{
    unsigned int dt = (unsigned int)(t1 - mt_last_t1);
    mt_last_t1 = t1;
    HC_MT_W(MT_CUR + MT_C_CALLS)++;
    HC_MT_W(MT_CUR + MT_C_TICK) = hc_tick_ms;
    if (!mt_armed) { mt_armed = 1u; return; }
    if (dt > HC_MT_W(MT_CUR + MT_C_GAPMAX)) {
        HC_MT_W(MT_CUR + MT_C_GAPMAX) = dt;
        HC_MT_W(MT_CUR + MT_C_GAPTK) = hc_tick_ms;
        HC_MT_W(MT_CUR + MT_C_GAPFL) = (unsigned int)HC_MT_FLASHW();
        HC_MT_W(MT_CUR + MT_C_RPM) = trg_rpm;
    }
    if (dt > (unsigned int)(2u * MT_T1_MS)) {
        HC_MT_W(MT_CUR + MT_C_GT2)++;
        if (dt > (unsigned int)(3u * MT_T1_MS)) HC_MT_W(MT_CUR + MT_C_GT3)++;
        if (dt > (unsigned int)(4u * MT_T1_MS)) HC_MT_W(MT_CUR + MT_C_GT4)++;
        mt_ring(1u, dt);
    }
}

extern unsigned int hc_dc_mon_end_t1;
void far hc_mt_rise_f(void)
{
    unsigned int ahead_t1 = (unsigned int)(hc_dc_mon_end_t1 - (unsigned int)T1);
    int m = (int)ahead_t1;
    if (m < (int)HC_MT_W(MT_CUR + MT_C_RMIN))
        HC_MT_W(MT_CUR + MT_C_RMIN) = (unsigned int)m;
    if (m < (int)US_TO_TICKS(100u)) {
        HC_MT_W(MT_CUR + MT_C_LATER)++;
        mt_ring(2u, ahead_t1);
    }
}
#endif /* TGT_DC_MON_TRACE */

#if TGT_DC_MON_TRACE
void far hc_mt_after_f(unsigned int t1)
#else
void far hc_mt_after_f(void)
#endif
{
    unsigned int answers = hc_dc_mon.answers, invalid = hc_dc_mon.invalid;
    unsigned int timeouts = hc_dc_mon.timeouts;
    /* THE STOCK CC650 0x60 WRITE (2026-11-29; 4B0906018DC 0x070B70..0x070BA0,
       EXACT TARGET BINARY): every output refresh the stock reads CC650 reg
       0x5A; while its bit 1 is clear and flag A1CC (cleared at the end of
       the setup, 0x070AC6) is 0, it writes reg 0x60 = 0x08 once and sets
       A1CC. HaniCore never wrote 0x60. Done here (the CC27 level, the same
       context as every other CC650 access) once the CC650 runs. Words: 124
       1 written / 2 bit 1 was set, 125 the 0x5A value read. */
    if (hc_asic_run_live && HC_MT_W(124) == 0u) {
        unsigned char v5a = *(unsigned char volatile huge *)(TGT_CC650_BASE + 0x5Au);
        HC_MT_W(125) = v5a;
        if (!(v5a & 2u)) {
            *(unsigned char volatile huge *)(TGT_CC650_BASE + 0x60u) = 0x08u;
            HC_MT_W(124) = 1u;
        } else {
            HC_MT_W(124) = 2u;    /* bit 1 set: stock skips it too */
        }
    }
    hc_umkom_answers  = answers;
    hc_umkom_mismatch = (unsigned int)(invalid + timeouts);
#if TGT_DC_MON_TRACE
    mt_service(t1);
    if (hc_dc_mon.fall_t != mt_fall) {
        unsigned int pos = (unsigned int)(hc_dc_mon.fall_t - hc_dc_mon.t0);
        mt_fall = hc_dc_mon.fall_t;
        if (hc_dc_mon.phase == HCME75MON_PH_RX)
            pos = (unsigned int)(pos + HCME75MON_FRAME);
        HC_MT_W(MT_QPOS) = pos;
        if (pos < HC_MT_W(MT_QPOS + 1u)) HC_MT_W(MT_QPOS + 1u) = pos;
        if (pos > HC_MT_W(MT_QPOS + 2u)) HC_MT_W(MT_QPOS + 2u) = pos;
        HC_MT_W(MT_QPOS + 3u)++;
        if ((HC_MT_W(MT_QPOS + 3u) & 1023u) == 0u) mt_ring(6u, pos);
    }
    if (hc_dc_mon.low) {
        mt_low = 1u;
    } else if (mt_low && hc_dc_mon_mode == 0u) {    /* MON_RX: a rise done */
        unsigned int w = (unsigned int)((unsigned int)(CC5 << 1) - hc_dc_mon.fall_t);
        unsigned int m = 0xFFFFu, d;
        unsigned char q, qb = 0u;
        mt_low = 0u;
        for (q = 0u; q < 15u; q++) {
            d = (w > mt_edge[q]) ? (unsigned int)(w - mt_edge[q])
                                 : (unsigned int)(mt_edge[q] - w);
            if (d < m) { m = d; qb = q; }
        }
        HC_MT_W(MT_QW + 4u) = w;
        if (m < HC_MT_W(MT_QW)) {
            HC_MT_W(MT_QW) = m;
            HC_MT_W(MT_QW + 1u) = w;
            HC_MT_W(MT_QW + 2u) = qb;
        }
        if (m < (unsigned int)(w / 50u)) {
            HC_MT_W(MT_QW + 3u)++;
            mt_ring(7u, w);
        }
    }
    if (invalid != mt_inv) { mt_inv = invalid; mt_ring(3u, invalid); }
    if (timeouts != mt_tmo) { mt_tmo = timeouts; mt_ring(4u, timeouts); }
    HC_MT_W(MT_CUR + MT_C_ANS) = answers;
    HC_MT_W(MT_CUR + MT_C_INV) = invalid;
    HC_MT_W(MT_CUR + MT_C_TMO) = timeouts;
    HC_MT_W(MT_CUR + MT_C_MODE) = MT_MPV;
#endif /* TGT_DC_MON_TRACE */
}
#endif
