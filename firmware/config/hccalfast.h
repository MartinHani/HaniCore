/* hccalfast.h - page reads IN PLACE for far code (2026-11-28).
 *
 * The 018DC car's main loop took 30 ms a pass at idle; the CPU profile's
 * largest item was page reads through hc_cal_u16v()/hc_cal_u8v() (a far
 * call, a thunk and the near range test) - thousands a second from the
 * curve and table scans. These read the SRAM part of the page (offsets
 * HC_CFG_CORE .. HC_CFG_MAIN) and the extension (HC_CFG_MAIN .. HC_CFG_SIZE)
 * through one pointer; the near-RAM core and anything outside the page keep
 * the call, so every value is the same as hc_cal_u16() / hc_cal_u8().
 * Arguments are evaluated more than once: pass plain expressions. */
#ifndef HCCALFAST_H
#define HCCALFAST_H
#include "hctarget.h"
#include "hcconfig.h"
#define HCF_MAIN ((unsigned char huge *)(TGT_EXTRAM_BASE + TGT_RAM_CFG + HC_CFG_HDR_LEN))
#define HCF_EXT  ((unsigned char huge *)(TGT_EXTRAM_BASE + TGT_RAM_CFGEXT))
/* HCF_U8 / HCF_U16 CALL the accessors (2026-11-28): their bodies read in
   place now (hc_config_manager.c), and the inline three-way test at every
   call site cost ~40 bytes each - FCODE ran out of its reserve. */
#define HCF_U8(off)   hc_cal_u8v((unsigned int)(off))
#define HCF_U16(off)  hc_cal_u16v((unsigned int)(off))
#endif
