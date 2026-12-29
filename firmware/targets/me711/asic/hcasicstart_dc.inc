/*
 * hcasicstart_dc.inc - THE ME7.5 DC's "ASIC" service: the CC650 bus ASIC and
 * the 68HC05 monitor instead of the S5500 frame exchange. Compiled as
 * hcasicstart.c (module HCASICSTART, same object, linker file unchanged)
 * when TGT_BOARD_VAG_ME75_DC is set; every symbol hcasicstart.h exports is
 * defined here so the rest of the firmware is untouched.
 *
 * Called from hc_asic_isr() (CC27, ILVL 9) every millisecond:
 *   1. CC650 bus writes, TGT_CC650_WRITES_PER_MS per call, in the order
 *      hccc650.c decides (stock boot, stock setup, then dirty-first +
 *      round-robin refresh of the output shadows);
 *   2. every TGT_CC650_ANA_MS: the CC650 analog bytes into the HAL's tagged
 *      window (IAT = ASIC tag 1, ambient = tag 8, as the S5500 carried them),
 *      hc_io_frame() (duties -> outputs), the outputs into the shadows, and
 *      the HAL's accept hook - exactly what an accepted S5500 reply did;
 *   3. the monitor on P2.5: CC5 captures both edges of a question (RX
 *      slots); an answer is a LOW pulse whose two edges are CC5 compare
 *      mode 1 TOGGLES on T1 (exact width, no busy wait, no interrupt).
 *
 * Evidence: .scratch/me75-reverse/ (CC650_REGISTER_MAP.md, PORT_SPEC.md);
 * the stock responder 4B0906018DC 0x08CF80 (CC5 compare on T1).
 */
#include <reg167.h>
#include "hctarget.h"
#include "hcasic.h"
#include "hcasicstart.h"
#include "hcumkom.h"
#include "hcio711.h"
#include "hcrtmon711.h"
#include "hchal.h"
#include "hcatomic.h"       /* the answer's compare is armed atomically */
/* the two SFR-free cores, compiled into this module (host-tested:
   tests/host/test_hccc650_host.py, test_hcme75mon_host.py) */
#include "hccc650.c"
#include "hcme75mon.c"

#define FRAME ((unsigned int volatile far *)((unsigned long)TGT_ASIC_FRAME))
#define CC650(reg) (*(unsigned char volatile huge *)(TGT_CC650_BASE + (reg)))

/* ---------------------------------------------- hcasicstart.h exports -- */
unsigned char  hc_asic_state;
unsigned int   hc_asic_start_tx;
unsigned int   hc_asic_start_rx;
unsigned int   hc_asic_start_ok;
unsigned int   hc_asic_start_csum_err;
unsigned int   hc_asic_start_timeout;
unsigned int   hc_asic_run_tx;
unsigned int   hc_asic_run_rx;
unsigned int   hc_asic_run_ok;
unsigned char  hc_asic_run_live;
unsigned int   hc_asic_run_csum_err;
unsigned int   hc_asic_run_timeout;
unsigned int   hc_asic_last_ok_ms;
unsigned int   hc_asic_last_xfer_ms;
unsigned int   hc_asic_retries;
unsigned int   hc_asic_reply_w0;
unsigned int   hc_asic_reply_w1;
unsigned int   hc_asic_ssc_errors;
unsigned int   hc_asic_pec_tx_end;
unsigned int   hc_asic_pec_rx_end;
unsigned int   hc_asic_busy_refusals;
unsigned int   hc_asic_reinits;
unsigned int   hc_asic_last_calc;
unsigned int   hc_asic_last_recv;
unsigned int   hc_asic_next_attempt;

/* set by hcio711.c (the DC branches), applied to the shadows here */
unsigned char  hc_dc_hold;        /* run-on keep-alive  -> 0x44 bit 2       */
unsigned char  hc_dc_la;          /* CJ110 LA (cal)     -> 0x46 bit 0       */
unsigned char  hc_dc_io_on;       /* hc_io_frame()'s channel ON mask        */

static hccc650_t   cc;
hcme75mon_t hc_dc_mon;            /* the trace (hcrtmon711.c) reads it */
#define mon hc_dc_mon
unsigned char hc_asic_up;         /* hc_asic_start_init() has run           */
static unsigned char ana_step;    /* the 10 ms block, one step a ms (0 idle) */
unsigned char hc_asic_mon_on;     /* the tick requests the service          */
unsigned char hc_dc_mon_mode;     /* MON_* below (read by the trace)        */
#define mon_mode hc_dc_mon_mode
unsigned int hc_dc_mon_end_t1;    /* T1 of the answer's rising edge (trace) */
#define mon_end_t1 hc_dc_mon_end_t1

#define MON_RX      0u            /* released, CC5 captures both edges      */
#define MON_TX_IDLE 1u            /* driven HIGH, no pulse                  */
#define MON_TX_FALL 2u            /* compare armed for the falling edge     */
#define MON_TX_RISE 3u            /* compare armed for the rising edge      */
#if TGT_BOARD_VAG_ME75_BFB
#define MON_LEAD_T1 100u          /* 100 us at T1 = 1.000 MHz */
#else
#define MON_LEAD_T1 75u           /* 100 us: the falling edge is in the future */
#endif
/* slot start -> the answer's falling edge. 5 ms since 2026-11-29 (was 1.5):
   the 1 ms service that notices a slot start was held off up to 2.9 ms under
   engine load on the bench, so with 1.5 ms the answer went out up to 1.4 ms
   LATE - the monitor times its next question from our answer (the trace's
   question position moved by exactly gap - 1.5 ms) and UMTOUT resets MAIN at
   once on a timing error: every bench 0x1C reset was under load with 0 bad
   questions. 5 ms takes a 4.9 ms hold-off on the grid. HCME75MON_START_REM is
   3.5 ms shorter, so the first answer stays where it was proven (~57.5 ms). */
#define MON_SLOT_T1 ((unsigned int)US_TO_TICKS(5000u))

/* THE MONITOR'S CLOCK. hcme75mon works in 1.5 MHz ticks. T1 is 0.75 MHz on the
   24 MHz 18T (fCPU/32), so monitor ticks = T1 << 1. On the 32 MHz BFB T1 is
   1.000 MHz and no shift gives 1.5 MHz: monitor ticks = T1 x 3/2, kept as an
   accumulator (a plain 3/2 multiply would break at T1's 16-bit wrap). It is
   advanced by every T1 reading that reaches the monitor, at least once per
   ms (monitor_service runs from the 1 ms tick). */
#if TGT_BOARD_VAG_ME75_BFB
static unsigned int  mon_acc;       /* monitor-tick clock                    */
static unsigned int  mon_last;      /* T1 at the last advance                */
static unsigned char mon_carry;     /* a half tick owed                      */
static unsigned int mon_clock(unsigned int t1)
{
    unsigned int dt = (unsigned int)(t1 - mon_last);
    unsigned int add = (unsigned int)(dt + (dt >> 1));
    mon_last = t1;
    if (dt & 1u) {
        if (mon_carry) { add++; mon_carry = 0u; } else { mon_carry = 1u; }
    }
    mon_acc = (unsigned int)(mon_acc + add);
    return mon_acc;
}
/* a CC5 capture `cap` (taken before the T1 reading `t1`) in monitor ticks */
#define MON_FROM_CAP(t1, cap, nowmon) \
    ((unsigned int)((nowmon) - (unsigned int)(((unsigned int)((t1) - (cap))) \
        + (((unsigned int)((t1) - (cap))) >> 1))))
#define MON_TO_T1(w)  ((unsigned int)(((unsigned long)(w) * 2uL) / 3uL))
#define MON_CLOCK_RESET()  do { mon_last = T1; mon_acc = 0u; mon_carry = 0u; } while (0)
#else
#define mon_clock(t1)  ((unsigned int)((t1) << TGT_MON_TICK_SHIFT))
#define MON_FROM_CAP(t1, cap, nowmon) ((unsigned int)((cap) << TGT_MON_TICK_SHIFT))
#define MON_TO_T1(w)   ((unsigned int)((w) >> TGT_MON_TICK_SHIFT))
#define MON_CLOCK_RESET()  do { } while (0)
#endif

/* CCM1 bits 7..4 = CC5: bit 3 of the nibble = T1, mode 011 capture both
   edges, 101 compare mode 1 (toggle on match) [C167CR UM 15] */
#define CC5_CAPTURE_BOTH  0x00B0u
sbit MON_PIN  = P2  ^ TGT_MON_PORT_BIT;
sbit MON_DIR  = DP2 ^ TGT_MON_PORT_BIT;

static void cc5_mode(unsigned int nibble)
{
    CCM1 = (unsigned int)((CCM1 & 0xFF0Fu) | nibble);
    CC5IR = 0;
}

/* THE ANSWER'S EDGES ARE CPU WRITES, NEVER HARDWARE TOGGLES - THE CAR'S
   RANDOM 0x1C RESETS (2026-11-29). Until then both edges were CC5 compare-
   mode-1 TOGGLES of the P2.5 output latch. C167CR UM 7 (Port 2, compare
   outputs): "When the user wants to write to the port pin at the same time a
   compare trigger tries to clock the output latch, the write operation of the
   user software has priority ... the hardware triggered change will be
   lost" - and every bit instruction on P2 is a read-modify-write of the whole
   word (UM 4). The coils (P2.0..P2.3, CC25), the tacho (P2.13), the heaters
   and the throttle enable write P2 all the time: a write that meets an answer
   edge spoils it and the monitor's window watchdog resets MAIN at once (FR
   UMTOUT) with nothing wrong in any of our counters. BENCH, 2026-11-29
   (evidence BENCH_20261129_DC_RESETFIX): with 20 extra CPU writes of P2 a ms
   the toggle design reset every 5..11 s (0x1C, = the computed collision
   rate), and it still reset when an interrupt rewrote the right level within
   1.3 us of each spoiled edge - a repaired toggle is not enough. The stock
   4B0906018DC never toggles P2.5 in hardware: its CC5 compare (mode 0)
   interrupts and the ISR writes the pin (BMOVN P2.5,P2.5, 0x89:0BAC). So
   here: CC5 compare MODE 0 (no pin action), and this interrupt at level 13
   (only the few-instruction config-critical sections and PEC sit at or above
   it) writes both edges and arms the rising one. CPU writes cannot be lost
   against each other: every other P2 writer is a single read-modify-write
   instruction, and an interrupt cannot split one. */
#define CC5_COMPARE_INT   0x00C0u       /* T1, compare mode 0: interrupt only */
#define MON_IC  (0x0040u | (13u << 2))  /* IE, ILVL 13, GLVL 0 (alone)  */
static unsigned char mon_isr_step;      /* 2 fall armed, 1 rise armed, 0 */
void hc_mon_isr(void) interrupt 0x15    /* CC5INT [C167CR UM Table 5-1]  */
{
    if (mon_isr_step == 2u) {
        MON_PIN = 0;                    /* the answer starts              */
        CC5 = mon_end_t1;               /* the next match = the rise      */
        mon_isr_step = 1u;
    } else {
        MON_PIN = 1;                    /* the answer ends                */
        MON_DIR = 0;                    /* answered: released             */
        CC5IE = 0;
        mon_isr_step = 0u;
    }
}

/* hcnvm.c live_admit(): a flash window masks hc_mon_isr, so none starts while an
   answer edge is due inside MON_FLASH_GUARD_US. The longest window is the
   updater's programming window, 600 us + the last word's 1 ms poll bound
   (hcnvm.c, HC_UPDATER note); an erase slice is ~1.03 ms. 2.5 ms x 2 edges per
   40 ms = 12 % of the time closed to flash. BENCH 2026-11-29: an update cut
   short left a flash job that ran after every boot, and with no such check
   every boot ended in a monitor reset ~0.3 s later. */
#define MON_FLASH_GUARD_US 2500u
unsigned char hc_mon_flash_admit(void)
{
    if (mon_isr_step == 0u) return 1u;
    return (unsigned char)((int)(CC5 - T1) >= (int)US_TO_TICKS(MON_FLASH_GUARD_US));
}

/* the analog bytes the stock routine reads (DC 0x03E860): IAT 0x1E,
   ambient 0x16 - into the HAL's window as S5500-style tagged words
   (tag << 12 | 10-bit value), the channels the S5500 carried them on */
static void window_fill(void)
{
    extern unsigned char hc_s5500_base;
    unsigned char i, base = hc_s5500_base;
    for (i = 0u; i < 16u; i++) {
        FRAME[(unsigned char)(base + i)] = 0xFFFFu;   /* no sample: tag 15 */
    }
    FRAME[(unsigned char)(base + 1u)] =
        (unsigned int)(0x1000u | ((unsigned int)CC650(0x1Eu) << 2));
    FRAME[(unsigned char)(base + 8u)] =
        (unsigned int)(0x8000u | ((unsigned int)CC650(0x16u) << 2));
    HC_DC_SW42 = CC650(0x42u);     /* switch inputs: bit 6 = clutch (39) */
    HC_DC_BLS = (unsigned char)(CC650(0x10u) >         /* brake light (56) */
        (unsigned char)(((adc_raw[TGT_ADC_KL15_CH] & 0x03FFu) >> 2) * 231u >> 8));
}

static void outputs_apply(void)
{
    unsigned char on = hc_dc_io_on;
    hccc650_out(&cc, HCCC650_OUT_MIL,
                (unsigned char)((on & (1u << HC_IO_MIL)) != 0u));
    /* the EPC lamp (cavity 48, active LOW in the CC650 - 2026-11-28) */
    hccc650_out(&cc, HCCC650_OUT_EPC, (unsigned char)(HC_DC_EPC != 0u));
    hccc650_out(&cc, HCCC650_OUT_N205,
                (unsigned char)((on & (1u << HC_IO_LDR)) != 0u));
    hccc650_out(&cc, HCCC650_OUT_RUNON, hc_dc_hold);
    hccc650_out(&cc, HCCC650_OUT_LSU_CAL, hc_dc_la);
}

/* THE MONITOR TRACE (2026-11-29): far code in hcrtmon711.c (NCODE is at
   its floor); records only, nothing here changes when the line moves.
   It reads hc_dc_mon / hc_dc_mon_mode itself. */
static void monitor_service(void)
{
    unsigned int t1 = T1, w;
    unsigned int now = mon_clock(t1);


    if (mon_mode == MON_RX) {
        if (CC5IR) {
            CC5IR = 0;
            hcme75mon_edge(&mon, (unsigned char)MON_PIN,
                           MON_FROM_CAP(t1, CC5, now));
        }
    } else if (mon_mode == MON_TX_FALL && mon_isr_step == 0u) {
        /* THE ANSWER IS COMPLETE (hc_mon_isr released the line): listen at
           once. The monitor may ask any time after our answer (the
           responder that ran on this ECU in 2026-08 listened for the whole
           rest of the 40 ms frame); driving P2.5 HIGH until the RX slot
           would fight its open-drain question. */
        cc5_mode(CC5_CAPTURE_BOTH);
        mon_mode = MON_RX;
        hcme75mon_listen(&mon);
    }
    if (hcme75mon_poll(&mon, now, &w)) {
        /* a TX slot opens: drive HIGH, toggle LOW at +lead, HIGH at +width.
           ARMED AT THE CONFIG-CRITICAL LEVEL, T1 read inside (2026-10-28):
           with T1 read at entry, a CC25 entry (40-145 us at 24 MHz) between
           the read and the mode write put the compare 100 us in the PAST -
           CC5 then matched only after T1 wrapped (87 ms) and the answer was
           lost (me75_dc_runtime_proof E: 2 of 232 slots, gaps 60000). */
        unsigned int ps;
        MON_PIN = 1;
        MON_DIR = 1;
        HC_ATOMIC_ENTER(ps);
        t1 = T1;
        /* ON THE SLOT GRID, not at the service's time: slot start + 5 ms
           (MON_SLOT_T1: a service held off up to 4.9 ms still places the
           answer exactly); a service later than that answers at once (+lead) */
        /* the slot's start in T1 through the ELAPSED time: the monitor's
           clock is T1 << shift in 16 bits (it drops T1's top bit), so
           t0 >> shift is not a T1 time - but a 16-bit difference is */
        now = (unsigned int)(t1 - MON_TO_T1((unsigned int)(mon_clock(t1) - mon.t0))
              + MON_SLOT_T1);
        if ((int)(now - (unsigned int)(t1 + MON_LEAD_T1)) < 0)
            now = (unsigned int)(t1 + MON_LEAD_T1);
        mon_end_t1 = (unsigned int)(now + MON_TO_T1(w));
        CC5 = now;                      /* the falling edge               */
        cc5_mode(CC5_COMPARE_INT);
        mon_isr_step = 2u;
        CC5IC = MON_IC;                 /* hc_mon_isr: IR clear, IE on    */
        HC_ATOMIC_EXIT(ps);
        mon_mode = MON_TX_FALL;
    } else if (mon.phase == HCME75MON_PH_RX && mon_mode != MON_RX
               && mon_mode != MON_TX_FALL && mon_mode != MON_TX_RISE) {
        /* the monitor's turn: release the line, capture its question */
        MON_PIN = 1;
        MON_DIR = 0;
        cc5_mode(CC5_CAPTURE_BOTH);
        mon_mode = MON_RX;
    }
    /* hc_umkom_answers / hc_umkom_mismatch and the trace (far code,
       hcrtmon711.c - NCODE is at its floor) */
#if TGT_DC_MON_TRACE
    hc_mt_after_f(t1);
#else
    hc_mt_after_f();
#endif
}

void hc_asic_start_init(void)
{
    hc_asic_zero_f();   /* the exported counters: cold, far (NCODE floor) */
    {   /* the in-place buffer the HAL snapshots: defined, all zero (the
           S5500 switch-input words read "off", the window "no sample") */
        unsigned char i;
        for (i = 0u; i < (unsigned char)(TGT_ASIC_FRAME_MAX / 2u); i++) FRAME[i] = 0u;
    }
    HC_DC_EPC = 0u;                      /* battery RAM: no stale lamp */
    hccc650_init(&cc, (unsigned char)TGT_CC650_SETUP_3E);
    ana_step = 0u;
    /* the monitor has been running since hc_asic_mon_early() */
    hc_asic_up = 1u;
}

/* boot: the monitor alone (hc_asic_isr() until hc_asic_up) */
void hc_asic_mon_service(void)
{
    monitor_service();
}

/* At the top of boot, T1 running, before IEN: released line, capture,
   startup silence from now (first answer ~56 ms later). */
void hc_asic_mon_early(void)
{
    hc_asic_up = 0u;
    MON_PIN = 1;
    MON_DIR = 0;
    cc5_mode(CC5_CAPTURE_BOTH);
    CC5IC = 0x0000u;                   /* flag polled, never an interrupt   */
    /* CC13: compare mode 0 on T1 for good, its interrupt NEVER enabled (on
       this mask-ROM board the CC13 vector is not forwarded - hctarget.h
       TGT_TACHO_CMP). While CC5 is in compare mode 1 it is CC5's
       double-register partner: its match toggles P2.5 = the answer's
       rising edge. CCM3 bits 7..4; nothing else writes them (hctrig keeps
       0x0FFF of CCM3, hcvss 0xF0FF). Written before IEN: no race. */
    /* (the CCM3 write for CC13 is in hc_mt_boot_f(), far code - NCODE is
       at its floor; it runs right below, before IEN) */
    mon_mode = MON_RX;
    mon_isr_step = 0u;                 /* no ?C_INIT */
    MON_CLOCK_RESET();
    hcme75mon_init(&mon, mon_clock(T1));
    hc_mt_boot_f();                    /* + hc_umkom_* = 0 (hcrtmon711.c) */
    hc_asic_mon_on = 1u;
}

#ifndef TGT_CC650_RUN_WRITES_PER_MS
#define TGT_CC650_RUN_WRITES_PER_MS TGT_CC650_WRITES_PER_MS
#endif
void hc_asic_start_service(unsigned int ms)
{
    unsigned char k, reg, val;

    for (k = 0u; k < (unsigned char)((cc.phase == HCCC650_PH_RUN)
                                       ? TGT_CC650_RUN_WRITES_PER_MS
                                       : TGT_CC650_WRITES_PER_MS); k++) {
        if (!hccc650_next(&cc, &reg, &val)) break;
        CC650(reg) = val;
        hc_asic_run_tx++;
    }
    hc_asic_state = cc.phase;

    /* THE 10 ms BLOCK IN THREE 1 ms STEPS (2026-11-01). In one call it took
       ~280 us at this level - the planner's level - against the 150 us the
       S5500 exchange is held to (me711_runtime_stress, 1.8T at 7000 rpm). */
    if (ana_step == 1u) {
        hc_io_frame();                  /* duties -> ON mask, heater pins */
        outputs_apply();
        ana_step = 2u;
    } else if (ana_step == 2u) {
        hc_asic_run_ok++;
        hc_asic_run_rx++;
        hc_asic_run_live = 1u;
        hc_asic_last_ok_ms = ms;
        hc_hal_ain_capture();
        ana_step = 0u;
    } else if (cc.phase == HCCC650_PH_RUN
        && (unsigned int)(ms - hc_asic_next_attempt) >= TGT_CC650_ANA_MS) {
        hc_asic_next_attempt = ms;
        hc_rtwit_frame_start((unsigned int)T7);    /* the raster telemetry */
        window_fill();
        ana_step = 1u;
    }
    monitor_service();
}

/* healthy = the CC650 is set up and refreshed; the monitor answers are its
   own business (a monitor that stops resets MAIN, as on the stock ECU) */
unsigned char hc_asic_healthy(void)
{
    return (unsigned char)(cc.phase == HCCC650_PH_RUN && hc_asic_run_live);
}
