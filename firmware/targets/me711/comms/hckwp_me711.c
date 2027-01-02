/*
 * hckwp_me711.c - see hckwp_me711.h first. FAR, 16-BIT ARITHMETIC ONLY
 * (Keil's long multiply/divide helpers are near; the microsecond clock is
 * advanced by addition).
 */
#include "hcfarbridge.h"
#include <reg167.h>
#include "hctarget.h"
#include "hcts.h"
#include "hckline.h"
#include "hckwp_me711.h"
#include "hcserial711.h"   /* hc_tx_busy: our own echo is no break */
#ifdef HCKLINE_EXT
#include "hcconfig.h"
#include "hc_config_generated.h"
#include "hctrigger.h"
#include "hcengine.h"
#include "hcdtc.h"
#include "hcdtc711.h"
#include "hcvss711.h"
#include "hcengctl711.h"
#include "hckwpvag.h"
#include "hcboost711.h"
#include "hcknock711.h"
#include "hcetbcal.h"
#include "hcbench.h"
#include "hc_config_manager.h"
#include "hcfarinline.h"
#endif

/* The IDENTIFY payload is the TunerStudio signature, so a tool that enters
   through the vehicle K-line learns the page layout (and the .ini it needs)
   before it switches rate. */
static const unsigned char KW_SIG[] = TGT_SIGNATURE;

/* in the external SRAM on the 2.7T (HC_C4FAR, hctarget.h): its C167CR has
   1 KB less on-chip RAM; the shared core then takes far pointers */
#if (TGT_BOARD_VAG_ME71_C4 || TGT_DC_LINE) != HCKL_FAR_SET
#error "hckline.h must see DEFINE(HCKL_FAR=far) on the 2.7T build and only there"
#endif
static hckline_t     HC_C4FAR kw;
static hckline_cfg_t HC_C4FAR kw_cfg;
static unsigned char kw_on;           /* a KWP session owns the K-line */
static unsigned char kw_ot;           /* next actuator; bit 7: one has run */
static unsigned long kw_us;           /* microseconds, advanced by addition */
static unsigned int  kw_last_ms;
static unsigned char kw_back;         /* S0BG to restore after an unused
                                         fast-init window (0: hunt)    */

/* THE 5-BAUD DECODER RUNS IN THE 1 MS TICK (2026-10-14 evening, car).
   It sampled from the MAIN LOOP until then and threw the byte away when one
   pass exceeded 60 ms; its start bit had to be low on EVERY tick sample and
   three high main-loop samples aborted it. On the car (the K-line arrives
   through the instrument cluster) the ECU recognised NOTHING - 0 good and 0
   failed inits over two 5-baud attempts and a fast init - while the same
   image decodes the same sequence on the bench, clean or after garbled
   bursts. Now every millisecond is one sample, a bit is a majority vote over
   +-60 ms of its 200 ms, and the start bit needs 150 of its first 180 ms
   low: glitches and slow edges through the cluster cannot kill it, and the
   main loop's timing cannot either. What no 5-baud byte has - the ECU's OWN
   transmission (its echo held the line ~90 % low; bench, 2026-10-14) and a
   byte stream (a byte every millisecond) - is rejected explicitly. ISO
   9141's W5 (300 ms idle before the address) is the tester's obligation:
   20 ms of idle arms the decoder. */
#define FB_IDLE_MS      20u    /* line high this long before a start bit counts */
#define FB_START_MS     180u   /* the start bit is judged here ...              */
#define FB_START_LOW    150u   /* ... and needs this many low samples           */
#define FB_START_BYTES  24u    /* ... and at most this many received bytes      */
#define FB_WIN_MS       60u    /* majority window either side of a bit centre   */
static unsigned char fb_st;    /* 0 qualify idle, 1 armed, 2 start bit, 3 data
                                  and stop bits, 4 a byte is ready (main loop) */
static unsigned int  fb_hi_ms; /* consecutive high samples (the tick's)        */
static unsigned int  fb_t0;    /* ms since the falling edge of the start bit   */
static unsigned char fb_n, fb_hi, fb_i, fb_byte;

typedef char kl_fits[(sizeof(kl_t) <= TGT_RAM_KLINE_LIMIT) ? 1 : -1];
#define KL      HC_KL
#define KL_PV   0x80u
#define KL_PV_CLR  0x7Fu   /* byte mask: Keil truncates ~0x80u (C192) */
/* a fast-init wake-up: the tick measured a 20..30 ms low run (ISO 14230-2
   TiniL 25 +- 1 ms, margin for the 1 ms sample), finished at most KL_WUP_AGE_MS
   ago - the tester's StartCommunication follows its 25 ms high phase */
#define KL_WUP_MIN_MS   20u
#define KL_WUP_MAX_MS   30u
#define KL_WUP_AGE_MS   20u
/* GOFAST ON PROBATION (6.4): the new rate holds only if a CRC-valid request
   arrives at it within this time; otherwise the line goes back to 10400 -
   never assume 115200/124800 survive the cluster. */
#define KL_PROOF_MS     2000u
/* THE VEHICLE RATE IS PINNED (2026-10-15, car): once proven, the rate a
   vehicle entry negotiated stays held against the hunt - KL_PV is kept, not
   cleared - until the tester has sent no CRC-VALID request for KL_IDLE_MS (a
   host at another rate parses as garbage frames, never as valid ones; the KKL moved
   to the direct cable) or a new entry starts. On the car's shared line the
   cluster's traffic is framing errors and bad CRCs at any rate: three bursts
   moved a locked 115200 to 124800, and a locked 10400 - not a hunt rate -
   to 115200 for good. Every OBD session died that way every 20..40 s
   (linkState changes +3..5, failed inits 0).
   1.5 s, not 5 s (2026-10-20): a live tester sends a CRC-valid request
   every 100..200 ms (TunerStudio, the logger), and a Burn's deferred reply
   already blocks every rate move (hcts.c link_bad_seen). A tester that went
   silent longer - TunerStudio waiting 8 s for a reply lost on the line -
   comes back through the plugin's remembered path, which after an OBD
   session is the 5-baud / fast init entry: that works at whatever rate the
   ECU is on, so holding longer buys nothing, while 5 s stranded a host that
   reconnected directly at another rate (bench 783AE496: link qualify
   "GOFAST, host drops" / "never stranded", plugin lock_124800). */
#define KL_IDLE_MS      1500u
extern unsigned char hc_link_locked;      /* hcts.c: a CRC-valid frame here */

/* THE LOW RUN (fast init) AND THE 5-BAUD DECODER, once a millisecond from
   hc_tick_isr: `hi` = the RXD0 pin (P3.11), `rxp` = the low byte of DSTP6
   (a byte the UART received moves it).
   A low run ENDS AFTER THREE CONSECUTIVE HIGH SAMPLES - one or two glitches
   through the cluster do not split a 25 ms TiniL - and it is a break only
   with few bytes in it: a byte stream (the ECU's own 0x00-rich reply,
   echoed) moves DSTP6 every millisecond. The byte count lives in st's low
   7 bits (bit 7 is KL_PV): kl_t is full. The ECU's own transmission makes
   the run, and any 5-baud byte in progress, invalid. */
/* THE K-LINE CAPTURE (TGT_RAM_KLCAP, 256 bytes, C167 little-endian words):
     magic 'KC' 0x4B43, state 0 armed / 1 recording / 2 done, tick_ms of the
     trigger (the 3rd low ms), samples recorded, UART bytes received while
     recording, triggers since boot, link state at the trigger, spare;
   then KC_SAMPLES bits, 1 = line high, bit 0 of bits[0] first. */
typedef struct {
    unsigned int magic, st, t, n, bytes, trig, link;
    unsigned int good;              /* 1: a CRC-valid request since the last
                                       look (hctarget.h HCTS_TARGET_GOOD_FRAME,
                                       KL_IDLE_MS) - byte offset 14        */
    unsigned char bits[240];
} kc_t;
#define KC          (*(kc_t huge *)(TGT_EXTRAM_BASE + TGT_RAM_KLCAP))
#define KC_MAGIC    0x4B43u
#define KC_SAMPLES  1920u

#define KL_BREAK_BYTES  8u
#define KL_GLITCH_MS    3u     /* consecutive highs that end a low run */
void far hc_kl_tick(unsigned char hi, unsigned char rxp, unsigned int now)
{
    kl_t huge *k = &HC_KL;
    unsigned char moved = (unsigned char)(rxp != k->rxp);
    unsigned char own = (unsigned char)HC_TX_BUSY_NOW();
    unsigned int c;
    k->rxp = rxp;
    if (hi) {
        if (fb_hi_ms != 0xFFFFu) {
            fb_hi_ms++;
        }
    } else {
        fb_hi_ms = 0u;
    }
    if (own) {
        k->st |= KL_PV_CLR;                 /* this run is our own echo */
    }
    if (!hi) {
        if (k->lowcnt != 0xFFu) {
            k->lowcnt++;
        }
        if (moved && (k->st & KL_PV_CLR) != KL_PV_CLR) {
            k->st++;
        }
    } else if (fb_hi_ms >= KL_GLITCH_MS) {
        if (k->lowcnt != 0u) {
            k->run = (unsigned char)(((k->st & KL_PV_CLR) > KL_BREAK_BYTES)
                                     ? 0xFFu : k->lowcnt);
            k->run_t = (unsigned char)now;
            k->lowcnt = 0u;
        }
        k->st &= KL_PV;                     /* a new run: no bytes yet */
    }

    /* the K-line capture: one bit a millisecond once triggered */
    if (KC.st == 1u) {
        c = KC.n;
        if (c < KC_SAMPLES) {
            unsigned char m = (unsigned char)(1u << (c & 7u));
            if (hi) KC.bits[c >> 3] |= m;
            else    KC.bits[c >> 3] &= (unsigned char)~m;
            KC.n = c + 1u;
            KC.bytes += moved;
        } else {
            KC.st = 2u;
        }
    } else if (KC.st == 0u && k->lowcnt == 3u && !own) {
        KC.t = now;
        KC.n = 0u;
        KC.bytes = 0u;
        KC.trig++;
        KC.link = hcts_link_state();
        KC.st = 1u;
    }

    /* the 5-baud decoder */
    if (own && fb_st >= 1u && fb_st <= 3u) {
        fb_st = 0u;
        return;
    }
    switch (fb_st) {
    case 0u:
        if (fb_hi_ms >= FB_IDLE_MS) {
            fb_st = 1u;
        }
        break;
    case 1u:
        if (!hi) {
            fb_st = 2u;
            fb_t0 = 0u;
            fb_n = 1u;                      /* this sample is low */
            fb_hi = 0u;                     /* bytes received in the bit */
        }
        break;
    case 2u:
        fb_t0++;
        if (!hi) {
            fb_n++;
        }
        if (moved && fb_hi != 0xFFu) {
            fb_hi++;
        }
        if ((unsigned int)(fb_t0 + 1u - fb_n) > (FB_START_MS - FB_START_LOW)) {
            fb_st = 0u;                     /* too much high: not a start bit */
            break;
        }
        if (fb_t0 >= FB_START_MS - 1u) {
            if (fb_hi > FB_START_BYTES) {
                fb_st = 0u;                 /* a byte stream, not a break */
                break;
            }
            fb_st = 3u;
            fb_i = 0u; fb_n = 0u; fb_hi = 0u; fb_byte = 0u;
        }
        break;
    case 3u:
        fb_t0++;
        c = (unsigned int)(300u + 200u * (unsigned int)fb_i);   /* centre */
        if (fb_t0 + FB_WIN_MS >= c) {
            fb_n++;
            if (hi) {
                fb_hi++;
            }
        }
        if (fb_t0 >= c + FB_WIN_MS) {
            hi = (unsigned char)(fb_hi * 2u > fb_n);
            fb_n = 0u; fb_hi = 0u;
            if (fb_i < 8u) {
                if (hi) {
                    fb_byte |= (unsigned char)(1u << fb_i);
                }
                fb_i++;
            } else {
                fb_st = (unsigned char)(hi ? 4u : 0u);  /* stop bit */
            }
        }
        break;
    default:
        break;                              /* 4: the main loop takes it */
    }
}

static void fb_reset(void)
{
    fb_st = 0u;
    fb_hi_ms = 0u;
}

void far hc_kwp_init(void)
{
    unsigned char b;
    hckline_default_cfg(&kw_cfg);
    kw_cfg.sig = KW_SIG;
    kw_cfg.sig_len = (unsigned char)(sizeof(KW_SIG) - 1u);
    hckline_init(&kw, &kw_cfg);
    kw_on = 0u;
    kw_ot = 0u;
    kw_us = 0uL;
    kw_last_ms = 0u;
    kw_back = 0u;
    fb_reset();
    fb_t0 = 0u;
    fb_n = 0u; fb_hi = 0u; fb_i = 0u; fb_byte = 0u;
    KL.st = 0u; KL.lowcnt = 0u; KL.run = 0u; KL.asic_prep = 0u;
    /* the K-line capture re-arms at every boot (the owner keeps the key ON
       while moving the KKL from OBD to cavity 43, so it survives that) */
    KC.magic = KC_MAGIC;
    KC.st = 0u;
    KC.trig = 0u;
    KL.run_t = 0u; KL.rxp = 0u; KL.t_pv = 0u;
    for (b = 0u; b < 12u; b++) {
        HC_KLSTAT(b) = 0u;   /* the receive accounts + 7 stalled-job aborts */
    }
}

unsigned char far hc_kwp_active(void)
{
    /* the rate hunt is held while a 5-baud byte is decoded, a KWP session
       (or a fast-init window) owns the line, and while a GOFAST rate is on
       probation - noise must not move the rate the host was told to use */
    /* ... and while the line is HELD low (>= 3 ms, a break, not a byte at
       another rate): a 5-baud start bit or a TiniL must never move the rate */
    return (unsigned char)(kw_on || fb_st >= 3u || (KL.st & KL_PV)
                           || KL.lowcnt >= 3u);
}

unsigned char far hc_kwp_rx_take(unsigned char b)
{
    if (kw_on) {
        hckline_on_rx(&kw, b, kw_us);
        HC_KLSTAT_INC(2);
        return 1u;
    }
    /* inside a qualified 5-baud byte the UART sees break garbage */
    if (fb_st >= 3u) {
        HC_KLSTAT_INC(2);
        return 1u;
    }
    return 0u;
}

/* The fast-init wake-up: a finished low run of 20..30 ms, fresh. Taken once.
   -> 1 when one ended just now (the caller opens the window). */
static unsigned char kl_wakeup(unsigned int ms)
{
    unsigned char r = KL.run;
    if (r == 0u) {
        return 0u;
    }
    KL.run = 0u;
    return (unsigned char)(r >= KL_WUP_MIN_MS && r <= KL_WUP_MAX_MS
                           && (unsigned char)((unsigned char)ms - KL.run_t)
                              <= KL_WUP_AGE_MS);
}

void far hc_kwp_service(unsigned int ms)
{
    unsigned int d = (unsigned int)(ms - kw_last_ms);
    unsigned char b, sent, code;

    if (d == 0u) {
        return;
    }
    kw_last_ms = ms;
    if (d > 50u) {
        d = 50u;                  /* a long stall: time moves, bounded work */
    }
    while (d--) {
        kw_us += 1000uL;
    }
    if (KL.st & KL_PV) {
        if (!hc_link_locked) {
            if ((unsigned int)(ms - KL.t_pv) >= KL_PROOF_MS) {
                /* back to 10400 and LOCKED (and pinned) there: the tester
                   that asked for a rate the line (the cluster) cannot carry
                   is still talking at 10400 - not one of the hunt's rates */
                hcts_link_force(TGT_S0BG_10400, 1u);
                KL.t_pv = ms;
                KC.good = 0u;
            }
        } else if (KC.good) {
            KC.good = 0u;           /* the tester is still there */
            KL.t_pv = ms;
#if !TGT_KWP_1022
        } else if (hc_tx_busy()) {
            /* (2026-11-05, 018DC car) a tester being answered is no silent
               tester: a 1714-byte block at 10400 is 1.65 s on the wire, and
               the pin ran out inside our own reply - and never came back */
            KL.t_pv = ms;
#endif
        } else if ((unsigned int)(ms - KL.t_pv) >= KL_IDLE_MS) {
            KL.st &= KL_PV_CLR;     /* gone: evidence may move the rate */
        }
    }
#if !TGT_KWP_1022
    if (kw_on && fb_st == 4u) {
        /* A FRESH 5-BAUD ADDRESS RESTARTS AN OPEN SESSION (hckline.c promises
           it; 2026-11-05, 018DC car). Until now a byte decoded while kw_on was
           ignored until the session's 5 s P3 ran out, so a tester that lost
           its session had to wait: LibreTune's 2.5 s between entries. */
        b = fb_byte;
        fb_reset();
        kw.cfg.kw1281 = hc_cal_u8v(CFG_U_DIAG_PROTO);
        hckline_on_slow_init(&kw, b, kw_us);
        if (kw.state == HCKLINE_ST_SYNC) {
            kw_back = 0u;
            hcts_link_force(TGT_S0BG_10400, 1u);
        }
    }
#endif
    if (!kw_on) {
        if (kl_wakeup(ms) && fb_st < 3u) {
            /* A WAKE-UP INSIDE A PINNED SESSION KEEPS ITS WAY BACK (2026-11-04,
               018DC car: LibreTune over OBD re-entered every ~5 s). One
               20..30 ms low on the shared line - the bench reproduces it
               with a single pulse - forced 10400 mid-session; when no
               StartCommunication followed, the window's end HUNTED from the
               boot rate, unlocked, and the cluster's noise moved it. Now a
               window that closes unused puts the pinned rate back, locked
               and pinned: a spurious low costs one reply, not the session,
               and a real tester's fast init still opens it. */
            kw_back = 0u;
#if !TGT_KWP_1022
            if ((KL.st & KL_PV) && hc_link_locked) {
                /* the rate by its INDEX (hcts_link_state bits 0..1), never
                   by reading S0BG: a READ returns the running baud TIMER,
                   only a write sets the reload (C167 UM; c167sim reads the
                   reload back - the bench restored nothing, the gate passed) */
                code = (unsigned char)(hcts_link_state() & 3u);
                kw_back = (code == 0u) ? TGT_S0BG
#ifdef TGT_S0BG_ALT
                        : (code == 1u) ? TGT_S0BG_ALT
#endif
#if TGT_LINK_RATES > 2u
                        : (code == 2u) ? TGT_S0BG_ALT2
#endif
                        : TGT_S0BG_10400;       /* 3: the pinned 10400 */
            }
#endif
            /* ISO 14230 FAST INIT: 10400 now - the tester's StartCommunication
               follows the 25 ms high phase - and the core's window opens */
            hcts_link_force(TGT_S0BG_10400, 1u);
            hckline_on_fast_init(&kw, kw_us);
            HC_KLSTAT_INC(5);
            kw_on = 1u;
            KL.st &= KL_PV_CLR;
            fb_reset();
            return;
        }
        if (fb_st == 4u) {
            /* a 5-baud byte from the tick's decoder (stop bit just ended) */
            b = fb_byte;
            fb_reset();
            kw.cfg.kw1281 = hc_cal_u8v(CFG_U_DIAG_PROTO);
            hckline_on_slow_init(&kw, b, kw_us);
            if (kw.state == HCKLINE_ST_SYNC) {
                kw_on = 1u;
                hcts_link_force(TGT_S0BG_10400, 1u);     /* 10400 = 1 248 000 / 120 */
            }
        }
        return;
    }
    hckline_tick(&kw, kw_us);
    /* THE REPLY IS AN INTERRUPT JOB (2026-10-28, stability issue 03): byte
       by byte through hcts_tx() at 10400 the IDENTIFY reply held the main
       loop 35 ms - DBW, idle and every service starved at each entry. What
       the core has ready goes out as one job; the tick drops its echo. */
    if (!hc_tx_busy()) {
        sent = 0u;
        while (sent < (unsigned char)HC_TX_BUF_N && hckline_tx_pop(&kw, &b)) {
            (void)hc_tx_stage(sent, b);
            sent++;
        }
        if (sent) {
            /* re-test the wiring on every reply, as hcts.c does (2026-11-05,
               reproduced on the 018DC): one echo lost in a TS reply left
               echo_seen 0, no KWP reply re-armed it, so the ECU read its own
               8F as the tester's complement and sent 55 again - no entry
               worked until a power cycle */
            echo_seen = 1u;
            (void)hc_tx_start(HC_TXK_PLAIN, 0u, 0u, (unsigned int)sent,
                              (const unsigned char *)0);
        }
    }
    /* NOTHING MOVES UNTIL A REPLY HAS LEFT THE WIRE - not the rate after a
       GOFAST, not the hunt after a StopCommunication: the job is idle once
       its last byte is loaded, so also its echo (or 3 ms, a line without
       echo). The blocking send used to guarantee this. */
    if (hc_tx_busy()
        || (hc_tx_echo_owed() != 0u
            && hc_tx_echo_age() < (unsigned int)(3u * (TGT_TICKS_PER_MS_X10 / 10uL)))) {
        return;
    }
    if (hckline_take_baud(&kw, &code)) {
        /* UNLOCKED: the rate is on probation until a CRC-valid request
           arrives at it (KL_PV below, 2026-10-13) */
        if (code == HCKLINE_BAUD_124800) {
            hcts_link_force(TGT_S0BG_124800, 0u);
#ifdef TGT_S0BG_115200
        } else if (code == HCKLINE_BAUD_115200) {
            hcts_link_force(TGT_S0BG_115200, 0u);  /* 2026-09-28 */
#endif
        } else if (code == HCKLINE_BAUD_57600) {
            hcts_link_force(TGT_S0BG, 0u);
        } else {
            hcts_link_force(TGT_S0BG_10400, 0u);         /* TunerStudio at 10400 */
        }
        hckline_enter_private(&kw);
        kw_on = 0u;
        fb_reset();
        /* ON PROBATION: unlocked (the first CRC-valid request locks it) and
           held against the hunt; no proof in KL_PROOF_MS -> 10400 */
        KL.st |= KL_PV;
        KL.t_pv = ms;
    } else if (kw.state == HCKLINE_ST_IDLE) {
        kw_on = 0u;                             /* failed / timed out */
        KL.st &= KL_PV_CLR;
        if (kw_back != 0u) {
            /* an unused wake-up window inside a pinned session: back */
            hcts_link_force(kw_back, 1u);
            KL.st |= KL_PV;
            KL.t_pv = ms;
            kw_back = 0u;
        } else {
            hcts_link_hunt();
        }
        fb_reset();
    } else if (kw.state != HCKLINE_ST_FAST) {
        kw_back = 0u;           /* a real tester took the window: no way back */
    }
}

unsigned int far hc_kwp_state(void)
{
    return (unsigned int)(((unsigned int)(kw.init_ok & 0xFFu) << 8)
                          | ((unsigned int)(fb_st & 7u) << 4)
                          | (kw.state & 0x0Fu));
}

unsigned char far hc_kwp_drops(void)
{
    return (unsigned char)(kw.sess_drops & 0xFFu);
}

unsigned int far hc_kwp_counts(void)
{
    return (unsigned int)(((unsigned int)(kw.init_fail & 0xFFu) << 8)
                          | (kw.wrong_addr & 0xFFu));
}

#ifdef HCKLINE_EXT
/* ------------------------------------------------------------------------
   THE VAG DIAGNOSTIC SERVICES (2026-11-23): what a VCDS-style tester asks
   after the KWP session is open - ECU ID, fault codes, clear, measuring
   blocks. Formats and cell types: hckwpvag.h. Called by the shared core
   (hckline.c, service()) for any service it has no answer for; 0 = not ours.
   No static data (the near RAM class is full) and a small frame (the user
   stack gate is at 84 %). */
/* the board, for the component line of the VCDS identification screen */
#if TGT_BOARD_VAG_ME71_C4
#define VAG_BOARD "ME7.1 C4"
#elif TGT_BOARD_VAG_ME75_DC
#define VAG_BOARD "ME7.5 DC"
#elif TGT_BOARD_VAG_ME75_BFB
#define VAG_BOARD "ME7.5 BFB"
#elif defined(TGT_BOARD_AUDI_4F)
#define VAG_BOARD "ME7.1.1 4F"
#else
#define VAG_BOARD "ME7.1.1"
#endif

static int vag_degc(unsigned int dc, unsigned int fault)
{
    return (dc == fault) ? -40 : (int)(dc / 10u) - (int)CAL_TEMP_BIAS;
}

/* OUTPUT TESTS (VCDS-Lite "Output Tests", KW1281 title 04): every actuator
   the ECU has, one per request, through the bench-test facility (engine
   stopped, bounded pulses, its own refusals - hcbench.h). {mode, channel}:
   HC_TEST_* and the 1-based channel within it. The 16-bit code VCDS shows
   for an actuator is mode * 256 + channel (the stock ECU's own codes are
   Bosch's; VCDS names an unknown one by its number). A channel the page does
   not have is refused by hcbench_start and skipped. */
static const unsigned char OT_LIST[][2] = {
    { 1u, 1u },                                                 /* fuel pump       */
    { 2u, 1u },                                                 /* cooling fan     */
    { 3u, 1u }, { 3u, 2u }, { 3u, 3u }, { 3u, 4u },              /* injectors 1..8  */
    { 3u, 5u }, { 3u, 6u }, { 3u, 7u }, { 3u, 8u },
    { 4u, 1u }, { 4u, 2u }, { 4u, 3u }, { 4u, 4u },              /* coils 1..8      */
    { 4u, 5u }, { 4u, 6u }, { 4u, 7u }, { 4u, 8u },
    { 5u, 1u },                                                 /* boost valve     */
    { 6u, 1u }, { 6u, 2u },                                     /* cam solenoids   */
    { 7u, 1u },                                                 /* idle valve      */
    { 9u, 1u }, { 9u, 2u }                                      /* programmable outputs */
};
#define OT_N  ((unsigned char)(sizeof(OT_LIST) / sizeof(OT_LIST[0])))

/* ADAPTATION (VCDS-Lite "Adaptation", KW1281 21 / 22 / 2A). Channels, in
   the units VCDS shows: 1 fan on (deg C), 2 fan off (deg C), 3 rev limit
   (rpm), 4 launch rpm, 5 flat shift (no-lift-shift) rpm, 6 pit limiter rpm
   - those three only while their switch input is set (the function is on) -
   7 boost limit = the overboost fuel cut (mbar). Test = look at the value, save = write it to
   the page (RAM and the battery-backed copy; a Burn from LibreTune keeps it
   in flash). A value outside the range is refused. */
static unsigned char ad_avail(unsigned char ch)
{
    if (ch == 4u) return (unsigned char)(hc_cal_u8v(CFG_U_PIN_LAUNCH) != 255u);
    if (ch == 5u) return (unsigned char)(hc_cal_u8v(CFG_U_PIN_FLATSHIFT) != 255u);
    if (ch == 6u) return (unsigned char)(hc_cal_u8v(CFG_U_PIN_PITLIM) != 255u);
    return (unsigned char)(ch >= 1u && ch <= 7u);
}

static unsigned int ad_get(unsigned char ch)
{
    unsigned int v;
    if (ch == 1u || ch == 2u) {
        v = hc_cal_u16v(ch == 1u ? CFG_U_FAN_ON_C : CFG_U_FAN_OFF_C);
        return (unsigned int)((v >= 10000u) ? (v - 10000u) / 10u : 0u);
    }
    if (ch == 4u) return hc_cal_u16v(CFG_U_LAUNCH_RPM);
    if (ch == 5u) return hc_cal_u16v(CFG_U_FLATSHIFT_RPM);
    if (ch == 6u) return hc_cal_u16v(CFG_U_PITLIM_RPM);
    if (ch == 7u) {
        v = hc_cal_u16v(CAL_BOOST_CUT_KPA);
        return (v == 0u) ? 2200u : v;       /* stored in 0.1 kPa = mbar; 0 = 220 kPa */
    }
    return hc_cal_u16v(CFG_REV_LIMIT);
}

static unsigned char ad_set(unsigned char ch, unsigned int v)
{
    if (ch == 1u && v >= 60u && v <= 120u) {
        hc_cfg_mgr_write_u16(CFG_U_FAN_ON_C, (unsigned int)(v * 10u + 10000u));
        return 1u;
    }
    if (ch == 2u && v >= 50u && v <= 115u) {
        hc_cfg_mgr_write_u16(CFG_U_FAN_OFF_C, (unsigned int)(v * 10u + 10000u));
        return 1u;
    }
    if (ch == 3u && v >= 1000u && v <= hc_cal_u16v(CFG_REV_MAX)) {
        hc_cfg_mgr_write_u16(CFG_REV_LIMIT, v);
        return 1u;
    }
    if (ch >= 4u && ch <= 6u && v >= 1000u && v <= hc_cal_u16v(CFG_REV_LIMIT)) {
        hc_cfg_mgr_write_u16((ch == 4u) ? CFG_U_LAUNCH_RPM
                             : (ch == 5u) ? CFG_U_FLATSHIFT_RPM : CFG_U_PITLIM_RPM, v);
        return 1u;
    }
    if (ch == 7u && v >= 1500u && v <= 4000u) {
        hc_cfg_mgr_write_u16(CAL_BOOST_CUT_KPA, v);              /* 0.1 kPa = mbar */
        return 1u;
    }
    return 0u;
}

unsigned char hckline_ext(const unsigned char HCKL_FAR *d, unsigned char len,
                          unsigned char HCKL_FAR *r)
{
    unsigned char sid = d[0];
    unsigned char n, i, j;
    unsigned int c;

    if (sid == HCVAG_SID_ECUID) {
        if (len >= 2u && d[1] == HCVAG_ID_VAG) {
            /* PROBE 2026-11-23: distinct characters, to read VCDS's field
               boundaries off its screen */
            /* VCDS strips the spaces of the VAG number and shows it in groups
               of three: a VAG-style code reads well ("HCO 000 001 V1"), a
               name does not ("Han iCo reV 1"). The component line: build id and board. */
            return hcvag_ident(r, "HCO000001V1", "V1.1", 1uL,
                               TGT_BUILD_ID_HEX " " VAG_BOARD);
        }
        return 0u;
    }
    if (sid == HCVAG_SID_READ_DTC) {
        n = 0u;
        r[0] = (unsigned char)(HCVAG_SID_READ_DTC + HCKLINE_RESP_OFFSET);
        for (i = 0u; i < 8u; i++) {
            c = hc_dtc_code((unsigned char)(HCDTC_S_ACTIVE | HCDTC_S_STORED), i);
            if (c == 0u) {
                break;
            }
            j = 0u;                             /* is it active right now? */
            while (hc_dtc_code(HCDTC_S_ACTIVE, j) != 0u
                   && hc_dtc_code(HCDTC_S_ACTIVE, j) != c && j < 8u) {
                j++;
            }
            hcvag_put_dtc(&r[2u + (unsigned char)(3u * n)], c,
                          (unsigned char)(j < 8u && hc_dtc_code(HCDTC_S_ACTIVE, j) == c));
            n++;
        }
        r[1] = n;
        return (unsigned char)(2u + 3u * n);
    }
    if (sid == 0x31u && len >= 2u && d[1] == 0xB8u) {
        /* VCDS asks this right after the ID: its function buttons (Meas.
           Blocks, Advanced ID, ...) stay grey while it is refused (bench,
           2026-11-23). The routine's own result format is unknown; an
           all-zero result enables them. */
        r[0] = 0x71u;
        r[1] = 0xB8u;
        r[2] = 0x00u;
        r[3] = 0x00u;
        return 4u;
    }
    if (sid == HCVAG_SID_CLEAR) {
        if (len >= 3u && d[1] == 0xFFu && d[2] == 0x00u) {
            hc_dtc_clear_req = 1u;              /* the same request '!D' makes */
            r[0] = (unsigned char)(HCVAG_SID_CLEAR + HCKLINE_RESP_OFFSET);
            r[1] = 0xFFu;
            r[2] = 0x00u;
            return 3u;
        }
        return 0u;
    }
    if (sid == 0xB4u) {                         /* the 'Extra' ident line: "HaniCore V1.1.1" */
        for (n = 0u; n < 20u && TGT_VERSIONTXT[n] != 0 && !(TGT_VERSIONTXT[n] == ' ' && TGT_VERSIONTXT[n + 1u] == '/'); n++) {
            r[(unsigned char)(1u + n)] = (unsigned char)TGT_VERSIONTXT[n];
        }
        r[0] = 0xF6u;
        return (unsigned char)(n + 1u);
    }
    if (sid == 0xB2u && len >= 5u) {            /* adaptation: op ch value */
        n = d[2];
        if (!ad_avail(n)) {
            return 0u;
        }
        c = (unsigned int)(((unsigned int)d[3] << 8) | d[4]);
        if (d[1] == 2u && !ad_set(n, c)) {      /* save */
            return 0u;
        }
        c = ad_get(n);
        r[0] = 0xE6u;
        r[1] = n;
        r[2] = (unsigned char)(c >> 8);
        r[3] = (unsigned char)(c & 0xFFu);
        {   /* the four boxes above the channel (VCDS shows each cell by its
               type, 2 characters for a text cell): what it is, then the
               setting and a live value with their units.
               1 "FN ON" fan on  |  setting deg C  |  coolant now
               2 "FN OF" fan off |  setting deg C  |  coolant now
               3 "RV LM" rev limit | setting rpm   |  rpm now */
            r[4] = 0xE7u;
            if (n >= 3u) {      /* RV LM rev limit, LC RP launch, NL SH no-lift-shift, PI TL pit, BO LM boost limit */
                const char *lab = (n == 3u) ? "RVLM" : (n == 4u) ? "LCRP" : (n == 5u) ? "NLSH" : (n == 6u) ? "PITL" : "BOLM";
                hcvag_cell_chars(&r[5], lab[0], lab[1]);
                hcvag_cell_chars(&r[8], lab[2], lab[3]);
            } else {
                hcvag_cell_chars(&r[5], 'F', 'N');
                hcvag_cell_chars(&r[8], 'O', (n == 1u) ? 'N' : 'F');
            }
            if (n == 7u) {
                hcvag_cell_mbar(&r[11], c);
                hcvag_cell_mbar(&r[14], eng_map_kpa_x10);
            } else if (n >= 3u) {
                hcvag_cell_rpm(&r[11], c);
                hcvag_cell_rpm(&r[14], trg_rpm);
            } else {
                hcvag_cell_degc(&r[11], (int)c);
                hcvag_cell_degc(&r[14], vag_degc(eng_clt_dc, ENG_FAULT_TEMP_DC));
            }
        }
        return 17u;
    }
    if (sid == 0xB3u && len >= 2u) {            /* output test: next actuator */
        hcbench_abort(HCB_A_HOST);
        if (d[1] == 0xFFu) {
            kw_ot = 0u;
            return 0u;
        }
        while ((kw_ot & 0x7Fu) < OT_N) {
            j = (unsigned char)(kw_ot & 0x7Fu);
            kw_ot = (unsigned char)((kw_ot & 0x80u) | (unsigned char)(j + 1u));
            if (hcbench_start(OT_LIST[j][0], OT_LIST[j][1])) {
                kw_ot |= 0x80u;
                r[0] = 0xF5u;
                r[1] = OT_LIST[j][0];
                r[2] = OT_LIST[j][1];
                return 3u;
            }
        }
        j = (unsigned char)(kw_ot >> 7);        /* the list is done */
        kw_ot = 0u;
        if (j) {
            r[0] = 0x09u;
            return 1u;
        }
        return 0u;                              /* nothing could run: refused */
    }
    if (sid == 0x30u && len >= 2u) {
        /* BASIC SETTING (KW1281 28 gg, VCDS-Lite): group 60 = the throttle
           adaptation = AutoCal ETB ('!C1': its own guards - engine stopped,
           output authority, sensors - decide whether it runs). */
        if (d[1] == 60u && (hc_etbcal_status() & 0x0Fu) != ETB_RES_RUN) {
            hc_etbcal_request(1u);
        }
        r[0] = 0x70u;
        r[1] = d[1];
        return 2u;
    }
    if (sid == HCVAG_SID_READ_LOCAL && len >= 2u) {
        /* THE STANDARD GROUPS (Ross-Tech "standardized measuring block groups
           for gasoline engines", the MAP-system variants): 001..006, 010, 011.
           Every group starts with rpm. */
        n = d[1];
        if (!((n >= 1u && n <= 6u) || n == 10u || n == 11u
              || (n >= 20u && n <= 25u) || n == 54u || n == 60u || n == 62u
              || n == 101u || n == 102u || n == 110u || n == 115u
              || n == 117u || n == 118u || n == 100u)) {
            return 0u;
        }
        r[0] = (unsigned char)(HCVAG_SID_READ_LOCAL + HCKLINE_RESP_OFFSET);
        r[1] = n;
        hcvag_cell_rpm(&r[2], trg_rpm);
        switch (n) {
        case 1u:        /* rpm | coolant | lambda control value | adjustment bits */
            hcvag_cell_degc(&r[5], vag_degc(eng_clt_dc, ENG_FAULT_TEMP_DC));
            hcvag_cell_pcts(&r[8], hc_ec_trim_pm());
            c = (unsigned int)((vag_degc(eng_clt_dc, ENG_FAULT_TEMP_DC) > 80 ? 0x80u : 0u)
                | (trg_rpm < 2000u ? 0x40u : 0u)
                | (eng_tps_x10 < 20u ? 0x28u : 0u)     /* throttle closed + idle switch */
                | 0x04u                                  /* A/C off: no A/C input */
                | (hc_dtc_n() == 0u ? 0x01u : 0u));
            hcvag_cell_bits(&r[11], (unsigned char)c);
            break;
        case 2u:        /* rpm | load | injection time | intake manifold pressure */
            hcvag_cell_pct(&r[5], eng_rl_x10);
            hcvag_cell_ms(&r[8], (unsigned int)(eng_ti_us / 10u));
            hcvag_cell_mbar(&r[11], eng_map_kpa_x10);
            break;
        case 3u:        /* rpm | pressure | throttle angle | ignition angle */
            hcvag_cell_mbar(&r[5], eng_map_kpa_x10);
            hcvag_cell_angle(&r[8], eng_tps_x10);
            hcvag_cell_adv(&r[11], (int)eng_adv_x10);
            break;
        case 4u:        /* rpm | battery | coolant | intake air */
            hcvag_cell_volt(&r[5], eng_batt_dv);
            hcvag_cell_degc(&r[8], vag_degc(eng_clt_dc, ENG_FAULT_TEMP_DC));
            hcvag_cell_degc(&r[11], vag_degc(eng_iat_dc, ENG_FAULT_TEMP_DC));
            break;
        case 5u:        /* rpm | load | speed | operating condition */
            hcvag_cell_pct(&r[5], eng_rl_x10);
            hcvag_cell_kmh(&r[8], hc_vss_x10() == 0xFFFFu ? 0u : hc_vss_x10());
            if (eng_tps_x10 < 30u) {
                hcvag_cell_chars(&r[11], 'I', 'D');      /* idle         */
            } else if (eng_tps_x10 > 950u) {
                hcvag_cell_chars(&r[11], 'F', 'L');      /* full load    */
            } else {
                hcvag_cell_chars(&r[11], 'P', 'L');      /* partial load */
            }
            break;
        case 6u:        /* rpm | load | intake air | altitude correction */
            hcvag_cell_pct(&r[5], eng_rl_x10);
            hcvag_cell_degc(&r[8], vag_degc(eng_iat_dc, ENG_FAULT_TEMP_DC));
            hcvag_cell_pct(&r[11], (unsigned int)(eng_baro_kpa_x10 - eng_baro_kpa_x10 / 76u));
            break;
        case 10u:       /* rpm | load | throttle angle | ignition angle */
            hcvag_cell_pct(&r[5], eng_rl_x10);
            hcvag_cell_angle(&r[8], eng_tps_x10);
            hcvag_cell_adv(&r[11], (int)eng_adv_x10);
            break;
        case 11u:       /* rpm | coolant | intake air | ignition angle */
            hcvag_cell_degc(&r[5], vag_degc(eng_clt_dc, ENG_FAULT_TEMP_DC));
            hcvag_cell_degc(&r[8], vag_degc(eng_iat_dc, ENG_FAULT_TEMP_DC));
            hcvag_cell_adv(&r[11], (int)eng_adv_x10);
            break;
        /* The rest of Ross-Tech's standardized groups that HaniCore has the
           data for (2026-11-24; VCDS fixes what a group means, so a group
           number is never used for anything else). Boost 115/117/118,
           fuel 101/102, load 110, throttle 54/62, knock 20..25. */
        case 20u:       /* knock retard cylinders 1..4 */
        case 21u:       /* knock retard cylinders 5..8 */
            j = (unsigned char)((n - 20u) * 4u);
            hcvag_cell_adv(&r[2], (int)hc_knock_cyl_x10(j));
            hcvag_cell_adv(&r[5], (int)hc_knock_cyl_x10((unsigned char)(j + 1u)));
            hcvag_cell_adv(&r[8], (int)hc_knock_cyl_x10((unsigned char)(j + 2u)));
            hcvag_cell_adv(&r[11], (int)hc_knock_cyl_x10((unsigned char)(j + 3u)));
            break;
        case 22u:       /* rpm | load | retard cyl 1 | retard cyl 2 */
        case 23u:       /* rpm | load | retard cyl 3 | retard cyl 4 */
        case 24u:       /* rpm | load | retard cyl 5 | retard cyl 6 */
        case 25u:       /* rpm | load | retard cyl 7 | retard cyl 8 */
            j = (unsigned char)((n - 22u) * 2u);
            hcvag_cell_pct(&r[5], eng_rl_x10);
            hcvag_cell_adv(&r[8], (int)hc_knock_cyl_x10(j));
            hcvag_cell_adv(&r[11], (int)hc_knock_cyl_x10((unsigned char)(j + 1u)));
            break;
        case 54u:       /* rpm | operating condition | pedal | throttle angle */
            hcvag_cell_chars(&r[5], eng_tps_x10 < 30u ? 'I' : 'P', eng_tps_x10 < 30u ? 'D' : 'L');
            hcvag_cell_pct(&r[8], eng_pedal_x10);
            hcvag_cell_angle(&r[11], eng_tps_x10);
            break;
        case 60u:       /* throttle adaptation: sensor 1 | sensor 2 | result | state (no rpm) */
            c = hc_etbcal_status();
            hcvag_cell_angle(&r[2], eng_tps_x10);
            hcvag_cell_angle(&r[5], eng_tps2_x10);
            hcvag_cell_bits(&r[8], (unsigned char)(c & 0x0Fu));
            if ((c & 0x0Fu) == ETB_RES_RUN) {
                hcvag_cell_chars(&r[11], 'A', 'D');          /* adaptation runs */
            } else if ((c & 0x0Fu) == ETB_RES_PASS) {
                hcvag_cell_chars(&r[11], 'O', 'K');
            } else if ((c & 0x0Fu) == ETB_RES_FAIL) {
                hcvag_cell_chars(&r[11], 'E', 'R');
            } else {
                hcvag_cell_chars(&r[11], '-', '-');
            }
            break;
        case 62u:       /* throttle sensors 1, 2 | pedal sensors 1, 2 (no rpm) */
            hcvag_cell_angle(&r[2], eng_tps_x10);
            hcvag_cell_angle(&r[5], eng_tps2_x10);
            hcvag_cell_pct(&r[8], eng_pedal_x10);
            hcvag_cell_pct(&r[11], eng_pedal2_x10);
            break;
        case 100u:      /* READINESS (VCDS-Lite's Readiness button reads group 100): four bit
                           fields, all 0 as the stock ECU answers (bench capture 2026-11-24) */
            hcvag_cell_bits(&r[2], 0u);
            hcvag_cell_bits(&r[5], 0u);
            hcvag_cell_bits(&r[8], 0u);
            hcvag_cell_bits(&r[11], 0u);
            break;
        case 101u:      /* rpm | load | injection time | intake manifold pressure */
            hcvag_cell_pct(&r[5], eng_rl_x10);
            hcvag_cell_ms(&r[8], (unsigned int)(eng_ti_us / 10u));
            hcvag_cell_mbar(&r[11], eng_map_kpa_x10);
            break;
        case 102u:      /* rpm | coolant | intake air | injection time */
            hcvag_cell_degc(&r[5], vag_degc(eng_clt_dc, ENG_FAULT_TEMP_DC));
            hcvag_cell_degc(&r[8], vag_degc(eng_iat_dc, ENG_FAULT_TEMP_DC));
            hcvag_cell_ms(&r[11], (unsigned int)(eng_ti_us / 10u));
            break;
        case 110u:      /* rpm | coolant | injection time | throttle angle */
            hcvag_cell_degc(&r[5], vag_degc(eng_clt_dc, ENG_FAULT_TEMP_DC));
            hcvag_cell_ms(&r[8], (unsigned int)(eng_ti_us / 10u));
            hcvag_cell_angle(&r[11], eng_tps_x10);
            break;
        case 115u:      /* boost: rpm | load | specified | actual */
            hcvag_cell_pct(&r[5], eng_rl_x10);
            hcvag_cell_mbar(&r[8], hc_ldr_target_x10);
            hcvag_cell_mbar(&r[11], eng_map_kpa_x10);
            break;
        case 117u:      /* boost: rpm | pedal | throttle angle | specified */
            hcvag_cell_pct(&r[5], eng_pedal_x10);
            hcvag_cell_angle(&r[8], eng_tps_x10);
            hcvag_cell_mbar(&r[11], hc_ldr_target_x10);
            break;
        default:        /* 118 boost: rpm | intake air | valve duty | pressure */
            hcvag_cell_degc(&r[5], vag_degc(eng_iat_dc, ENG_FAULT_TEMP_DC));
            hcvag_cell_pct(&r[8], hc_ldr_open_x10);
            hcvag_cell_mbar(&r[11], eng_map_kpa_x10);
            break;
        }
        return 14u;
    }
    return 0u;
}
#endif /* HCKLINE_EXT */
