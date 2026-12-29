/*
 * hcdtc711.c - diagnostic trouble codes on ME7.1.1: the fault PATHS
 * this image can actually detect, mapped onto the flags the modules already
 * keep, through the shared core (diagnostics/hcdtc.c). FCODE, hcfarbridge.h
 * first.
 *
 * A path fires only for hardware the configuration USES: a pedal fault on an
 * engine without DBW, or an IAT fault with no IAT cavity routed, is not a
 * trouble code (the engine flags say "no channel" for both - hcengine.h).
 *
 * Codes are SAE J2012 generic P0/P2 codes as DECIMAL digits (105 = P0105,
 * 2135 = P2135 - a TunerStudio readout then reads naturally), the closest
 * meaning; they are a
 * HaniCore choice, not the OEM's (the Porsche A2L names its fault paths -
 * CDK*, CLA* - but no code table for this ECU is in the repository).
 *
 * The MIL request is published (hc_dtc.mil, OCH 914 bit 0) and shown in
 * TunerStudio. It drives NO lamp yet: cavity 47 (MIL_S) is an ASIC output
 * (the W12 ME7.1.1 sheet: CJ920 from LUES2_PX70, fan stage 2 / MIL / SPOEKUE
 * variants) and has not been measured on this board (the maintainer's design notes).
 */
#include "hcfarbridge.h"
#include "hctarget.h"
#include "hcconfig.h"
#include "hc_config_generated.h"
#include "hc_config_manager.h"
#include "hctrigger.h"
#include "hcengine.h"
#include "hc_dbw.h"
#include "hcasic.h"
#include "hcasicstart.h"   /* the live runtime-frame timeout count (P0606) */
#include "hccel.h"
/* the lamp policy state, external SRAM (the far XRAM is full) */
#define CEL (*(hccel_t huge *)(TGT_EXTRAM_BASE + TGT_RAM_CEL))
typedef char hc_cel_fits[(sizeof(hccel_t) <= TGT_RAM_CEL_LIMIT) ? 1 : -1];
#include "hcsched_dry.h"
#include "hcio711.h"
#include "hcboost711.h"
#include "hclimp711.h"
#include "hcknock711.h"
#include "hcvvt711.h"
#include "hcengctl711.h"     /* the rail pressure sensor (HC_EC.inj_st) */
#include "hcdtc.h"
#include "hcdtc711.h"
#if TGT_BOARD_VAG_ME75_DC
#include "hcxfn711.h"        /* the limp reason for the EPC lamp */
#endif
#include "hcxfn711.h"     /* 2026-11-03: limp mode, throttle safety */
#include "hcfarinline.h"  /* hc_cal_u8v */

#define STEP_MS   100u
#define EVT_HEAL  10000u            /* an event path stays active 10 s      */

enum {
    P_MAP, P_CLT, P_IAT, P_TPS1, P_TPS2, P_TPS_DIFF, P_APP1, P_APP2,
    P_APP_DIFF, P_BATT, P_ETB_MOTOR, P_ETB_DEV, P_CRANK, P_CAM, P_OVERBOOST,
    P_O2_1, P_O2_2, P_COIL, P_ASIC, P_CONFIG, P_HOT, P_ETB_LIMP,
    P_KNOCK1, P_KNOCK2, P_VVT1, P_VVT2, P_FUELP,
    P_LIMP, P_XDEV, P_XPAIR, P_N
};

static const hcdtc_def_t HCDTC_CMEM defs[P_N] = {
    { 105u, 1000u, 2000u, HCDTC_MIL},   /* MAP circuit                  */
    { 115u, 1000u, 2000u, HCDTC_MIL},   /* coolant temperature circuit  */
    { 110u, 1000u, 2000u, HCDTC_MIL},   /* intake air temperature       */
    { 120u,  500u, 2000u, HCDTC_MIL},   /* throttle position A          */
    { 220u,  500u, 2000u, HCDTC_MIL},   /* throttle position B          */
    {2135u,  500u, 2000u, HCDTC_MIL},   /* TPS A/B correlation          */
    {2120u,  500u, 2000u, HCDTC_MIL},   /* pedal D                      */
    {2125u,  500u, 2000u, HCDTC_MIL},   /* pedal E                      */
    {2138u,  500u, 2000u, HCDTC_MIL},   /* pedal D/E correlation        */
    { 560u, 5000u, 5000u, 0u},          /* system voltage - no MIL      */
    {2100u,    0u, 5000u, HCDTC_MIL},   /* throttle actuator motor (SF) */
    {2119u,    0u, 5000u, HCDTC_MIL},   /* throttle actuator range/perf */
    { 335u,    0u, EVT_HEAL, HCDTC_MIL},/* crank position: sync lost    */
    { 340u,    0u, EVT_HEAL, HCDTC_MIL},/* camshaft position: cycle lost*/
    { 234u,    0u, 5000u, HCDTC_MIL},   /* overboost (the fuel cut ran) */
    { 130u, 1000u, 5000u, HCDTC_MIL},   /* O2 bank 1 sensor 1           */
    { 150u, 1000u, 5000u, HCDTC_MIL},   /* O2 bank 2 sensor 1           */
    { 351u,    0u, EVT_HEAL, HCDTC_MIL},/* ignition coil: overdwell     */
    { 606u,    0u, EVT_HEAL, HCDTC_MIL},/* control module: ASIC link    */
    { 602u, 1000u, 1000u, HCDTC_MIL},   /* control module: page refused */
    { 217u,    0u, 5000u, HCDTC_MIL},   /* engine over temperature: the
                                           coolant rev limit cut fuel  */
    {2110u,    0u, 5000u, HCDTC_MIL},   /* throttle forced limited rpm */
    /* the knock sensor diagnosis (hcknock711.c): a reference outside
       the plausible range for the diagnosis count. Sensors 1/3 -> P0325,
       2/4 -> P0330 (bank 1 / bank 2 circuit). Latched by the strategy until
       a reset, so the path heals only after one. */
    { 325u,    0u, 5000u, HCDTC_MIL},   /* knock sensor 1 circuit       */
    { 330u,    0u, 5000u, HCDTC_MIL},   /* knock sensor 2 circuit       */
    /* cam phase control (hcvvt711.c): no feedback, stuck/slow, out
       of the authority, or enabled without a stage - cam 1 / cam 2 */
    {  11u,    0u, 5000u, HCDTC_MIL},   /* cam 1 timing performance     */
    {  21u,    0u, 5000u, HCDTC_MIL},   /* cam 2 timing performance     */
    /* the fuel rail pressure sensor the injector compensation reads
       (injPressMode 3, hcengctl711.c inj_pressure()): no valid reading -
       the compensation falls back to the fixed rail value meanwhile */
    { 190u, 1000u, 2000u, HCDTC_MIL},   /* fuel rail pressure sensor    */
    /* 2026-11-03 (hcxfn711.c): limp mode (the reason is the limpWhy
       channel), the plate off target and the throttle-sensor pair - both
       cut fuel and spark. HaniCore's own P1 range. */
    {1300u,    0u, EVT_HEAL, HCDTC_MIL},/* limp mode                    */
    {1304u,    0u, EVT_HEAL, HCDTC_MIL},/* throttle off target: cut     */
    {1305u,    0u, EVT_HEAL, HCDTC_MIL},/* throttle sensors: engine cut */
};
typedef char hc_dtc_paths_fit[(P_N <= HCDTC_MAX) ? 1 : -1];

typedef char hc_dtc_fits[(sizeof(hcdtc_t) <= TGT_RAM_DTC_LIMIT) ? 1 : -1];
static unsigned char HC_C4FAR cel_driven;    /* the lamp stage is configured */
unsigned int   hc_dtc_list[8];      /* active 0..3, stored 4..7, per step */
unsigned char  hc_dtc_clear_req;
static unsigned int HC_C4FAR acc_ms;
static unsigned int HC_C4FAR last_sync, HC_C4FAR last_cycle, HC_C4FAR last_asic;
static unsigned char HC_C4FAR have_last;
/* THE MAIN LOOP PASSES tick_ms - THE UPTIME, not an elapsed time (every
   service here takes now_ms, like hc_fuelpump_service()). 2026-09-29 first passed
   it as elapsed ms: the controllers stepped on every pass with a huge dt,
   which me711_boot_test caught as a 34 % slower main loop. */
static unsigned int HC_C4FAR last_ms;
static unsigned char HC_C4FAR have_ms;

static unsigned int elapsed(unsigned int now_ms)
{
    unsigned int d = have_ms ? (unsigned int)(now_ms - last_ms) : 0u;
    last_ms = now_ms;
    have_ms = 1u;
    return d;
}


void far hc_dtc_init(void)
{
    hccel_reset(&CEL);        /* a boot is a key-on edge */
    hcdtc_clear(&hc_dtc);
    hc_dtc_clear_req = 0u;
    acc_ms = 0u;
    have_ms = 0u;
    {
        unsigned char k;
        for (k = 0u; k < 8u; k++) hc_dtc_list[k] = 0u;
    }
    have_last = 0u;
}

static unsigned char routed(unsigned int pin_off)
{
    unsigned char p = hc_cal_u8(pin_off);
    return (unsigned char)(p != 0u && p != HC_PIN_NONE);
}

unsigned char far hc_dtc_n(void) { return (unsigned char)P_N; }

unsigned int far hc_dtc_code(unsigned char mask, unsigned char k)
{
    return hcdtc_code(&hc_dtc, defs, (unsigned char)P_N, mask, k);
}

void far hc_dtc_service(unsigned int now_ms)
{
    unsigned int ms;
    unsigned int fail[2];
    unsigned int ff[HCDTC_FF_N];
    unsigned int e;
    unsigned int dbwf;
    unsigned char dbw_on;

    acc_ms += elapsed(now_ms);
    if (acc_ms < STEP_MS) return;
    ms = acc_ms;
    acc_ms = 0u;

    if (hc_dtc_clear_req) {                    /* '!D' - OBD mode 04 */
        /* CLEAR RESETS EVERY LATCHED FAULT (2026-10-15, owner): the codes
           AND the latches behind them, so a fixed fault does not wait for a
           key cycle - wideband, coil overdwell, knock sensor diagnosis,
           phasers, the oil protection cut. THE THROTTLE ONLY WITH THE ENGINE
           STOPPED: a cleared throttle fault re-enables the bridge, and that
           must not happen under way (the DLR key-on rule, hc_dbw_key()). A
           fault still present re-confirms after its set time. */
        hc_dtc_clear_req = 0u;
        hcdtc_clear(&hc_dtc);
        hc_io_wb_clear();                      /* a latched wideband re-arms */
        hc_ign_ovd_latch = 0u;
        hc_knock_clear_faults();
        hc_vvt_clear_faults();
        hc_limp.cut = (unsigned char)(hc_limp.cut & (0xFFu ^ HCLIMP_OIL));
        hc_x_clear();                          /* knock adaptation, limp */
        if (trg_rpm == 0u && trg_state == TRG_NO_SIGNAL) {
            hc_dbw_clear_faults();
        }
    }
    if (!have_last) {                          /* events count from here */
        last_sync = trg_synclost;
        last_cycle = trg_cycle_lost;
        last_asic = hc_asic_run_timeout;
        have_last = 1u;
    }

    e = eng_sensor_err;
    dbw_on = (unsigned char)(hc_cal_u8(CAL_DBW_ENABLE) == 1u);
    dbwf = dbw_on ? hc_dbw_faults() : 0u;
    fail[0] = 0u;
    fail[1] = 0u;
#define SETF(i, c) do { if (c) fail[(i) >> 4] |= (unsigned int)(1u << ((i) & 15)); } while (0)
    SETF(P_MAP, (e & ENG_ERR_MAP) && routed(CFG_U_PIN_MAP));
    SETF(P_CLT, (e & ENG_ERR_CLT) && routed(CFG_U_PIN_CLT));
    SETF(P_IAT, (e & ENG_ERR_IAT) && routed(CFG_U_PIN_IAT));
    SETF(P_TPS1, (e & ENG_ERR_TPS1) && routed(CFG_U_PIN_TPS1));
    SETF(P_TPS2, (e & ENG_ERR_TPS2) && dbw_on && routed(CFG_U_PIN_TPS2));
    SETF(P_TPS_DIFF, (e & ENG_ERR_TPS_DIFF) && dbw_on);
    SETF(P_APP1, (e & ENG_ERR_PEDAL1) && dbw_on && routed(CFG_U_PIN_APP1));
    SETF(P_APP2, (e & ENG_ERR_PEDAL2) && dbw_on && routed(CFG_U_PIN_APP2));
    SETF(P_APP_DIFF, (e & ENG_ERR_PED_DIFF) && dbw_on);
    SETF(P_BATT, e & ENG_ERR_BATT);
    SETF(P_ETB_MOTOR, dbwf & DBW_F_SF);
    SETF(P_ETB_DEV, dbwf & DBW_F_DEV);
    SETF(P_CRANK, trg_synclost != last_sync);
    SETF(P_CAM, trg_cycle_lost != last_cycle);
    SETF(P_OVERBOOST, hc_ldr.cut);
    SETF(P_O2_1, hc_io_wb_fault(0u) != 0u);
    SETF(P_O2_2, hc_io_wb_fault(1u) != 0u);
    SETF(P_COIL, hc_ign_ovd_latch != 0u);
    SETF(P_ASIC, hc_asic_run_timeout != last_asic);
    SETF(P_CONFIG, hc_cfg_validation != 0u);
    SETF(P_HOT, hc_limp.cut & HCLIMP_CLT);
    SETF(P_ETB_LIMP, hc_limp.cut & HCLIMP_ETB);
    SETF(P_KNOCK1, hc_knock_faults() & 0x05u);
    SETF(P_KNOCK2, hc_knock_faults() & 0x0Au);
    SETF(P_VVT1, hc_vvt_fault(0u) != VVT_F_NONE);
    SETF(P_VVT2, hc_vvt_fault(1u) != VVT_F_NONE);
    SETF(P_FUELP, (HC_EC.inj_st & EC_INJ_SENSOR) != 0u);
    SETF(P_LIMP, hc_x_limp_why() != 0u);
    SETF(P_XDEV, hc_x_cut_why() & HCX_CUT_DEV);
    SETF(P_XPAIR, hc_x_cut_why() & HCX_CUT_PAIR);
#undef SETF
    /* a code switched off on the page is never stored (dtcOffMask) */
    {
        /* running masks: Keil V7.53 mis-compiles a variable shift
           (me711_keil_shift_scan) */
        unsigned char i, b, m = 1u;
        unsigned int fm = 1u;
        for (i = 0u; i < (unsigned char)P_N; i++) {
            if (i == 16u) fm = 1u;
            b = (unsigned char)hc_cal_u8v((unsigned int)(CFG_U_DTC_OFF + (i >> 3)));
            if (b & m) fail[i >> 4] &= (unsigned int)~fm;
            m = (unsigned char)(m << 1);
            if (m == 0u) m = 1u;
            fm = (unsigned int)(fm << 1);
        }
    }
    last_sync = trg_synclost;
    last_cycle = trg_cycle_lost;
    last_asic = hc_asic_run_timeout;

    ff[0] = trg_rpm;
    ff[1] = eng_clt_dc;
    ff[2] = eng_map_kpa_x10;
    ff[3] = eng_tps_x10;
    hcdtc_step(&hc_dtc, defs, (unsigned char)P_N, fail, ms, ff);
    /* the lamp per code (dtcNoLampMask): a set bit keeps that code off the
       lamp. Recomputed over the core's decision. */
    if (hc_dtc.mil) {
        unsigned char i, b, m = 1u, mil = 0u;
        for (i = 0u; i < (unsigned char)P_N; i++) {
            b = (unsigned char)hc_cal_u8v((unsigned int)(CFG_U_DTC_LAMP + (i >> 3)));
            if ((hc_dtc.p[i].st & HCDTC_S_ACTIVE) && (defs[i].flags & HCDTC_MIL)
                && !(b & m)) {
                mil = 1u;
            }
            m = (unsigned char)(m << 1);
            if (m == 0u) m = 1u;
        }
        hc_dtc.mil = mil;
    }
    /* the lists the telemetry publishes, once per step - not per main-loop
       pass (8 scans per pass cost the loop 16 %: me711_boot_test) */
    hcdtc_lists(&hc_dtc, defs, (unsigned char)P_N, &hc_dtc_list[0],
                &hc_dtc_list[4], 4u);
}

/* ------------------------------------------------ 2026-09-29: the lamp policy --
   State in external SRAM (TGT_RAM_CEL): the far modules' XRAM is full. */

/* THE BURN-WAITING BLINK (owner, 2026-11-29). A Burn made with the engine
   running is owed to the next stop or key-on (hc_cfg_mgr_burn_defer); until
   it is in flash the trouble-code lamp - whichever one shows the codes:
   the check engine lamp, the EPC (canEpcSource bits 2/3), wired or CAN -
   blinks twice, pauses, and repeats: 400 on, 400 off, 400 on, 1600 off -
   cluster lamps are slow (owner: 300..500 ms; the OBD flashing MIL is
   about once a second). Every step is a multiple of the 100 ms lamp raster. A FAULT
   WINS: a lit lamp (a trouble code, the key-on test) stays steadily ON. */
#define CEL_BLINK_PERIOD_MS 2800u
extern unsigned int hc_tick_ms;
unsigned char far hc_cel_lamp_req(unsigned char req)
{
    unsigned int ph;
    if (req || !hc_cfg_mgr_burn_pending()) {
        return req;
    }
    /* ponytail: the 16-bit uptime wraps every 65.5 s, which is not a whole
       period - one cycle in 23 comes out short; harmless for a lamp */
    ph = (unsigned int)(hc_tick_ms % CEL_BLINK_PERIOD_MS);
    return (unsigned char)(ph < 400u || (ph >= 800u && ph < 1200u));
}

/* LIMP AND KNOCK BLINK (owner, 2026-12-12: "the CEL/EPC should blink so I
   know it is limp; knock - the spark pulled back - blinks fast like the
   original ECU"). On the lamps that show limp mode (canEpcSource bit 1 EPC,
   bit 5 CEL): knock retard toggles every 256 ms, else limp every 512 ms
   (uptime bits; the 100 ms lamp raster rounds the edges). 0 = neither,
   1 = lamp on, 2 = lamp off. */
unsigned char far hc_cel_limp_blink(void)
{
    unsigned int m = (hc_knock_max_x10() != 0u) ? 0x0100u
                   : (hc_x_limp_why() != 0u) ? 0x0200u : 0u;
    if (m == 0u) return 0u;
    return (unsigned char)((hc_tick_ms & m) ? 1u : 2u);
}

void far hc_cel_service(unsigned int now_ms, unsigned char key_on)
{
    unsigned char cmd;
    unsigned char bl = hc_cel_limp_blink();
    unsigned char src = hc_cal_u8(CFG_U_CAN_EPC_SRC);
    unsigned char tf = (unsigned char)(hc_cal_u8(CAL_DBW_ENABLE) != 0u
                                       && hc_dbw_faults() != 0u);
    hccel_config(&CEL, hc_cal_u8(CFG_U_CEL_TEST_ENABLE),
                 hc_cal_u16(CFG_U_CEL_TEST_ON_MS),
                 hc_cal_u16(CFG_U_CEL_TEST_GAP_MS));
    cmd = hccel_step(&CEL, now_ms, key_on, (unsigned char)(hc_dtc.mil != 0u));
    if (key_on) {
        cmd = hc_cel_lamp_req(cmd);
    }
    /* THE LAMP ITSELF - only on the one stage that can (cavity 47,
       ASIC P7.0, validated in hc_validation.c), only when enabled, and only
       while no bench test owns the ASIC channel (hcio711.c gives the test
       priority). OFF is the resting state: the image bit stays SET. */
    cel_driven = (unsigned char)(hc_cal_u8(CFG_U_CEL_ENABLE) == 1u
                                 && hc_cal_u8(CFG_U_PIN_MIL) == TGT_MIL_CAV);
#if TGT_BOARD_VAG_ME75_DC
    /* THE WIRED EPC LAMP (2026-11-28, owner: some clusters have only the
       EPC lamp, and it is wired to the ECU - cavity 48, CC650 0x3A.2).
       The same choices as the CAN EPC bit (canEpcSource): bit 0 a throttle
       fault, bit 1 limp mode, bit 2 the check-engine request (with its
       key-on test), bit 3 the check-engine request NOT on the MIL lamp. */
    {
        unsigned char epc = 0u;
        /* the codes on the EPC need only the lamp policy ON - not cavity
           47: a cluster with ONLY an EPC lamp has nothing on 47 (owner,
           2026-11-29) */
        if ((src & 4u) && hc_cal_u8(CFG_U_CEL_ENABLE) == 1u && cmd) epc = 1u;
        /* limp / knock blink over the codes; a throttle fault stays lit */
        if ((src & 2u) && bl) epc = (unsigned char)(bl == 1u);
        if ((src & 1u) && tf) epc = 1u;
        HC_DC_EPC = epc;
        if (src & 8u) cmd = 0u;
    }
#endif
    /* 2026-11-30 (owner: CEL and EPC each show what the tuner wants): the
       check-engine lamp can also show a throttle fault (canEpcSource bit 4)
       and limp mode (bit 5), like the EPC's bits 0 and 1. A fault wins over
       the Burn blink. CEL.cmd = the lamp as finally commanded (celState
       bit 8, the LibreTune badge). */
    if (key_on) {
        if ((src & 0x20u) && bl) cmd = (unsigned char)(bl == 1u);
        if ((src & 0x10u) && tf) cmd = 1u;
        CEL.cmd = cmd;
    }
    hc_io_duty(HC_IO_MIL, (cel_driven && cmd) ? 1000u : 0u);
}

unsigned int far hc_cel_state(void)
{
    return (unsigned int)(CEL.mode | ((unsigned int)CEL.cmd << 8)
                          | ((hc_dtc.mil != 0u) ? 0x0200u : 0u)
                          | (cel_driven ? 0x0400u : 0u)
#if TGT_BOARD_VAG_ME75_DC
                          | (HC_DC_EPC ? 0x0800u : 0u)   /* the wired EPC lamp */
#endif
                          );
}
