/*
 * hc_presets.c - GENERATED. Do not edit.
 *
 * Provenance for every value below is in
 * tools/config_source/hanicore_presets.py, and the gaps - the values a
 * preset deliberately does NOT set because this repository cannot prove
 * them - are listed there too. Run
 *   py tools\config_source\hanicore_presets.py --gaps
 */
#ifdef HC_FAR_BRIDGE
#include "hcfarbridge.h"  /* FIRST: FAR code on ME7.1.1 (V98 NCODE relief) */
#endif
#include "hc_presets.h"
#include "hc_config_manager.h"
#include "hc_pin_descriptor.h"

#if defined(TGT_BOARD_VAG_ME71_C4) && TGT_BOARD_VAG_ME71_C4
#define HC_PRESET_C4 1
#else
#define HC_PRESET_C4 0
#endif
#if defined(TGT_BOARD_VAG_ME75_DC) && TGT_BOARD_VAG_ME75_DC
#define HC_PRESET_DC 1
#else
#define HC_PRESET_DC 0
#endif
#if defined(TGT_BOARD_VAG_ME75_BFB) && TGT_BOARD_VAG_ME75_BFB
#define HC_PRESET_BFB 1
#else
#define HC_PRESET_BFB 0
#endif

/* Custom / user defined */
/* VAG 1.8T DBW */
#if 0 /* hanicore_presets.NOT_COMPILED */
/* ITEM {    2u,     4u, 1u } cylinders */
/* ITEM {    3u,     4u, 1u } strokes */
/* ITEM {    4u,     0u, 2u } tdcCylDegX10[0] */
/* ITEM {    6u,  5400u, 2u } tdcCylDegX10[1] */
/* ITEM {    8u,  1800u, 2u } tdcCylDegX10[2] */
/* ITEM {   10u,  3600u, 2u } tdcCylDegX10[3] */
/* ITEM { 3306u,     1u, 1u } firingOrder */
/* ITEM { 2516u,     1u, 1u } cylBank[0] */
/* ITEM { 2517u,     1u, 1u } cylBank[1] */
/* ITEM { 2518u,     1u, 1u } cylBank[2] */
/* ITEM { 2519u,     1u, 1u } cylBank[3] */
/* ITEM {   20u,    60u, 2u } syTeeth */
/* ITEM {   22u,     2u, 1u } syGap */
/* ITEM {   23u,     0u, 1u } trigEdge */
/* ITEM {   24u,    25u, 2u } trigGapRatioX10 */
/* ITEM {   26u,     2u, 1u } trigMinTeeth */
/* ITEM {   27u,   200u, 1u } trigTimeoutMs */
/* ITEM { 2539u,     1u, 1u } trigDecoder */
/* ITEM {   32u,     1u, 1u } camEnable */
/* ITEM { 2538u,     2u, 1u } syncMode */
/* ITEM {   28u,  7500u, 2u } revMax */
/* ITEM {   30u,    80u, 2u } revMin */
/* ITEM { 2551u,    96u, 1u } injPin[0] */
/* ITEM { 2552u,    89u, 1u } injPin[1] */
/* ITEM { 2553u,    97u, 1u } injPin[2] */
/* ITEM { 2554u,    88u, 1u } injPin[3] */
/* ITEM { 2555u,   255u, 1u } injPin[4] */
/* ITEM { 2556u,   255u, 1u } injPin[5] */
/* ITEM { 2557u,   255u, 1u } injPin[6] */
/* ITEM { 2558u,   255u, 1u } injPin[7] */
/* ITEM { 2559u,   255u, 1u } injPin[8] */
/* ITEM { 2560u,   255u, 1u } injPin[9] */
/* ITEM { 2561u,   255u, 1u } injPin[10] */
/* ITEM { 2562u,   255u, 1u } injPin[11] */
/* ITEM { 2563u,   102u, 1u } ignPin[0] */
/* ITEM { 2564u,    95u, 1u } ignPin[1] */
/* ITEM { 2565u,   103u, 1u } ignPin[2] */
/* ITEM { 2566u,    94u, 1u } ignPin[3] */
/* ITEM { 2567u,   255u, 1u } ignPin[4] */
/* ITEM { 2568u,   255u, 1u } ignPin[5] */
/* ITEM { 2569u,   255u, 1u } ignPin[6] */
/* ITEM { 2570u,   255u, 1u } ignPin[7] */
/* ITEM { 2571u,   255u, 1u } ignPin[8] */
/* ITEM { 2572u,   255u, 1u } ignPin[9] */
/* ITEM { 2573u,   255u, 1u } ignPin[10] */
/* ITEM { 2574u,   255u, 1u } ignPin[11] */
/* ITEM {   34u,     0u, 1u } injChannel[0] */
/* ITEM {   35u,     3u, 1u } injChannel[1] */
/* ITEM {   36u,     1u, 1u } injChannel[2] */
/* ITEM {   37u,     2u, 1u } injChannel[3] */
/* ITEM {   42u,     0u, 1u } ignChannel[0] */
/* ITEM {   43u,     3u, 1u } ignChannel[1] */
/* ITEM {   44u,     1u, 1u } ignChannel[2] */
/* ITEM {   45u,     2u, 1u } ignChannel[3] */
/* ITEM { 2548u,    82u, 1u } pinCrank */
/* ITEM { 2549u,    86u, 1u } pinCam1 */
/* ITEM { 2550u,   255u, 1u } pinCam2 */
/* ITEM { 2579u,    92u, 1u } pinTps1 */
/* ITEM { 2580u,    84u, 1u } pinTps2 */
/* ITEM { 2581u,    35u, 1u } pinApp1 */
/* ITEM { 2582u,    34u, 1u } pinApp2 */
/* ITEM { 2575u,   101u, 1u } pinMap */
/* ITEM { 2577u,    93u, 1u } pinClt */
/* ITEM { 2578u,    85u, 1u } pinIat */
/* ITEM { 2536u,     2u, 1u } injStrategy */
/* ITEM { 2537u,     1u, 1u } ignStrategy */
/* ITEM { 2730u,     1u, 1u } injTimingMode */
/* ITEM {   58u,  4400u, 2u } injStartDegX10 */
/* ITEM { 2630u,     1u, 1u } lambda1Source */
/* ITEM { 2631u,     1u, 1u } lambda1Bank */
/* ITEM { 2626u,    15u, 2u } lambda1CylMask */
/* ITEM { 2633u,     0u, 1u } lambda2Source */
/* ITEM { 2591u,    65u, 1u } pinFuelPump */
/* ITEM { 1152u,    28u, 2u } cltSensAx[0] */
/* ITEM { 1154u,    36u, 2u } cltSensAx[1] */
/* ITEM { 1156u,    52u, 2u } cltSensAx[2] */
/* ITEM { 1158u,    68u, 2u } cltSensAx[3] */
/* ITEM { 1160u,    88u, 2u } cltSensAx[4] */
/* ITEM { 1162u,   112u, 2u } cltSensAx[5] */
/* ITEM { 1164u,   148u, 2u } cltSensAx[6] */
/* ITEM { 1166u,   188u, 2u } cltSensAx[7] */
/* ITEM { 1168u,   312u, 2u } cltSensAx[8] */
/* ITEM { 1170u,   392u, 2u } cltSensAx[9] */
/* ITEM { 1172u,   676u, 2u } cltSensAx[10] */
/* ITEM { 1174u,   760u, 2u } cltSensAx[11] */
/* ITEM { 1176u,   828u, 2u } cltSensAx[12] */
/* ITEM { 1178u,   876u, 2u } cltSensAx[13] */
/* ITEM { 1180u,   904u, 2u } cltSensAx[14] */
/* ITEM { 1182u,   920u, 2u } cltSensAx[15] */
/* ITEM { 1184u, 11432u, 2u } cltSensVal[0] */
/* ITEM { 1186u, 11298u, 2u } cltSensVal[1] */
/* ITEM { 1188u, 11102u, 2u } cltSensVal[2] */
/* ITEM { 1190u, 10998u, 2u } cltSensVal[3] */
/* ITEM { 1192u, 10900u, 2u } cltSensVal[4] */
/* ITEM { 1194u, 10802u, 2u } cltSensVal[5] */
/* ITEM { 1196u, 10698u, 2u } cltSensVal[6] */
/* ITEM { 1198u, 10600u, 2u } cltSensVal[7] */
/* ITEM { 1200u, 10398u, 2u } cltSensVal[8] */
/* ITEM { 1202u, 10300u, 2u } cltSensVal[9] */
/* ITEM { 1204u, 10000u, 2u } cltSensVal[10] */
/* ITEM { 1206u,  9902u, 2u } cltSensVal[11] */
/* ITEM { 1208u,  9798u, 2u } cltSensVal[12] */
/* ITEM { 1210u,  9700u, 2u } cltSensVal[13] */
/* ITEM { 1212u,  9602u, 2u } cltSensVal[14] */
/* ITEM { 1214u,  9520u, 2u } cltSensVal[15] */
/* ITEM { 1254u,    32u, 2u } iatSensAx[0] */
/* ITEM { 1256u,    48u, 2u } iatSensAx[1] */
/* ITEM { 1258u,    72u, 2u } iatSensAx[2] */
/* ITEM { 1260u,    92u, 2u } iatSensAx[3] */
/* ITEM { 1262u,   116u, 2u } iatSensAx[4] */
/* ITEM { 1264u,   148u, 2u } iatSensAx[5] */
/* ITEM { 1266u,   192u, 2u } iatSensAx[6] */
/* ITEM { 1268u,   244u, 2u } iatSensAx[7] */
/* ITEM { 1270u,   308u, 2u } iatSensAx[8] */
/* ITEM { 1272u,   432u, 2u } iatSensAx[9] */
/* ITEM { 1274u,   572u, 2u } iatSensAx[10] */
/* ITEM { 1276u,   664u, 2u } iatSensAx[11] */
/* ITEM { 1278u,   744u, 2u } iatSensAx[12] */
/* ITEM { 1280u,   816u, 2u } iatSensAx[13] */
/* ITEM { 1282u,   864u, 2u } iatSensAx[14] */
/* ITEM { 1284u,   900u, 2u } iatSensAx[15] */
/* ITEM { 1286u, 11402u, 2u } iatSensVal[0] */
/* ITEM { 1288u, 11200u, 2u } iatSensVal[1] */
/* ITEM { 1290u, 10998u, 2u } iatSensVal[2] */
/* ITEM { 1292u, 10900u, 2u } iatSensVal[3] */
/* ITEM { 1294u, 10802u, 2u } iatSensVal[4] */
/* ITEM { 1296u, 10698u, 2u } iatSensVal[5] */
/* ITEM { 1298u, 10600u, 2u } iatSensVal[6] */
/* ITEM { 1300u, 10502u, 2u } iatSensVal[7] */
/* ITEM { 1302u, 10398u, 2u } iatSensVal[8] */
/* ITEM { 1304u, 10248u, 2u } iatSensVal[9] */
/* ITEM { 1306u, 10098u, 2u } iatSensVal[10] */
/* ITEM { 1308u, 10000u, 2u } iatSensVal[11] */
/* ITEM { 1310u,  9902u, 2u } iatSensVal[12] */
/* ITEM { 1312u,  9798u, 2u } iatSensVal[13] */
/* ITEM { 1314u,  9700u, 2u } iatSensVal[14] */
/* ITEM { 1316u,  9602u, 2u } iatSensVal[15] */
/* ITEM { 2593u,   104u, 1u } pinBoost */
/* ITEM { 2510u,  1781u, 2u } displacementCc */
/* ITEM { 2638u,   290u, 2u } injFlowCcMin */
/* ITEM { 2640u,   300u, 2u } injRefPressureKpa */
/* ITEM { 3833u,     1u, 1u } injPressMode */
/* ITEM { 3834u,   400u, 2u } fuelRegKpa */
/* ITEM { 1136u,  2029u, 2u } deadtimeVal[0] */
/* ITEM { 1138u,  2002u, 2u } deadtimeVal[1] */
/* ITEM { 1140u,  1237u, 2u } deadtimeVal[2] */
/* ITEM { 1142u,   837u, 2u } deadtimeVal[3] */
/* ITEM { 1144u,   709u, 2u } deadtimeVal[4] */
/* ITEM { 1146u,   589u, 2u } deadtimeVal[5] */
/* ITEM { 1148u,   419u, 2u } deadtimeVal[6] */
/* ITEM { 1150u,   419u, 2u } deadtimeVal[7] */
/* ITEM { 1120u,  1000u, 2u } dwellBattVal[0] */
/* ITEM { 1122u,   800u, 2u } dwellBattVal[1] */
/* ITEM { 1124u,   420u, 2u } dwellBattVal[2] */
/* ITEM { 1126u,   320u, 2u } dwellBattVal[3] */
/* ITEM { 1128u,   290u, 2u } dwellBattVal[4] */
/* ITEM { 1130u,   270u, 2u } dwellBattVal[5] */
/* ITEM { 1132u,   240u, 2u } dwellBattVal[6] */
/* ITEM { 1134u,   200u, 2u } dwellBattVal[7] */
/* ITEM { 1104u,   598u, 2u } dwellBattAx[0] */
/* ITEM { 1106u,   803u, 2u } dwellBattAx[1] */
/* ITEM { 1108u,  1000u, 2u } dwellBattAx[2] */
/* ITEM { 1110u,  1197u, 2u } dwellBattAx[3] */
/* ITEM { 1112u,  1302u, 2u } dwellBattAx[4] */
/* ITEM { 1114u,  1401u, 2u } dwellBattAx[5] */
/* ITEM { 1116u,  1598u, 2u } dwellBattAx[6] */
/* ITEM { 1118u,  1795u, 2u } dwellBattAx[7] */
/* ITEM { 2642u,     0u, 2u } crankingDwellMsX100 */
/* ITEM { 1216u,     0u, 2u } mapSensOff */
/* ITEM { 1218u,  2642u, 2u } mapSensGrd */
/* ITEM { 1236u,     1u, 1u } loadSource */
/* ITEM { 3710u,     0u, 1u } fuelModel */
/* ITEM { 3711u,     2u, 1u } pressureRole */
/* ITEM { 3713u,     2u, 1u } ambientSource */
/* ITEM {  640u,   500u, 2u } fuelRpmAx[0] */
/* ITEM {  642u,   950u, 2u } fuelRpmAx[1] */
/* ITEM {  644u,  1400u, 2u } fuelRpmAx[2] */
/* ITEM {  646u,  1850u, 2u } fuelRpmAx[3] */
/* ITEM {  648u,  2300u, 2u } fuelRpmAx[4] */
/* ITEM {  650u,  2750u, 2u } fuelRpmAx[5] */
/* ITEM {  652u,  3200u, 2u } fuelRpmAx[6] */
/* ITEM {  654u,  3650u, 2u } fuelRpmAx[7] */
/* ITEM {  656u,  4100u, 2u } fuelRpmAx[8] */
/* ITEM {  658u,  4550u, 2u } fuelRpmAx[9] */
/* ITEM {  660u,  5000u, 2u } fuelRpmAx[10] */
/* ITEM {  662u,  5450u, 2u } fuelRpmAx[11] */
/* ITEM {  664u,  5900u, 2u } fuelRpmAx[12] */
/* ITEM {  666u,  6350u, 2u } fuelRpmAx[13] */
/* ITEM {  668u,  6800u, 2u } fuelRpmAx[14] */
/* ITEM {  670u,  7250u, 2u } fuelRpmAx[15] */
/* ITEM {  672u,     0u, 2u } fuelLoadAx[0] */
/* ITEM {  674u,    10u, 2u } fuelLoadAx[1] */
/* ITEM {  676u,    20u, 2u } fuelLoadAx[2] */
/* ITEM {  678u,    30u, 2u } fuelLoadAx[3] */
/* ITEM {  680u,    40u, 2u } fuelLoadAx[4] */
/* ITEM {  682u,    55u, 2u } fuelLoadAx[5] */
/* ITEM {  684u,    70u, 2u } fuelLoadAx[6] */
/* ITEM {  686u,   100u, 2u } fuelLoadAx[7] */
/* ITEM {  688u,   130u, 2u } fuelLoadAx[8] */
/* ITEM {  690u,   160u, 2u } fuelLoadAx[9] */
/* ITEM {  692u,   200u, 2u } fuelLoadAx[10] */
/* ITEM {  694u,   250u, 2u } fuelLoadAx[11] */
/* ITEM {  696u,   300u, 2u } fuelLoadAx[12] */
/* ITEM {  698u,   400u, 2u } fuelLoadAx[13] */
/* ITEM {  700u,   500u, 2u } fuelLoadAx[14] */
/* ITEM {  702u,  1000u, 2u } fuelLoadAx[15] */
/* ITEM {  128u,    88u, 2u } veTable[0] */
/* ITEM {  130u,    47u, 2u } veTable[1] */
/* ITEM {  132u,    31u, 2u } veTable[2] */
/* ITEM {  134u,    24u, 2u } veTable[3] */
/* ITEM {  136u,    20u, 2u } veTable[4] */
/* ITEM {  138u,    15u, 2u } veTable[5] */
/* ITEM {  140u,    14u, 2u } veTable[6] */
/* ITEM {  142u,    12u, 2u } veTable[7] */
/* ITEM {  144u,    11u, 2u } veTable[8] */
/* ITEM {  146u,    10u, 2u } veTable[9] */
/* ITEM {  148u,     8u, 2u } veTable[10] */
/* ITEM {  150u,     8u, 2u } veTable[11] */
/* ITEM {  152u,     8u, 2u } veTable[12] */
/* ITEM {  154u,     7u, 2u } veTable[13] */
/* ITEM {  156u,     7u, 2u } veTable[14] */
/* ITEM {  158u,     6u, 2u } veTable[15] */
/* ITEM {  160u,   156u, 2u } veTable[16] */
/* ITEM {  162u,    80u, 2u } veTable[17] */
/* ITEM {  164u,    63u, 2u } veTable[18] */
/* ITEM {  166u,    47u, 2u } veTable[19] */
/* ITEM {  168u,    38u, 2u } veTable[20] */
/* ITEM {  170u,    31u, 2u } veTable[21] */
/* ITEM {  172u,    27u, 2u } veTable[22] */
/* ITEM {  174u,    24u, 2u } veTable[23] */
/* ITEM {  176u,    21u, 2u } veTable[24] */
/* ITEM {  178u,    20u, 2u } veTable[25] */
/* ITEM {  180u,    18u, 2u } veTable[26] */
/* ITEM {  182u,    15u, 2u } veTable[27] */
/* ITEM {  184u,    14u, 2u } veTable[28] */
/* ITEM {  186u,    14u, 2u } veTable[29] */
/* ITEM {  188u,    13u, 2u } veTable[30] */
/* ITEM {  190u,    12u, 2u } veTable[31] */
/* ITEM {  192u,   201u, 2u } veTable[32] */
/* ITEM {  194u,   120u, 2u } veTable[33] */
/* ITEM {  196u,   104u, 2u } veTable[34] */
/* ITEM {  198u,    77u, 2u } veTable[35] */
/* ITEM {  200u,    63u, 2u } veTable[36] */
/* ITEM {  202u,    52u, 2u } veTable[37] */
/* ITEM {  204u,    45u, 2u } veTable[38] */
/* ITEM {  206u,    39u, 2u } veTable[39] */
/* ITEM {  208u,    36u, 2u } veTable[40] */
/* ITEM {  210u,    31u, 2u } veTable[41] */
/* ITEM {  212u,    28u, 2u } veTable[42] */
/* ITEM {  214u,    26u, 2u } veTable[43] */
/* ITEM {  216u,    25u, 2u } veTable[44] */
/* ITEM {  218u,    23u, 2u } veTable[45] */
/* ITEM {  220u,    20u, 2u } veTable[46] */
/* ITEM {  222u,    20u, 2u } veTable[47] */
/* ITEM {  224u,   310u, 2u } veTable[48] */
/* ITEM {  226u,   180u, 2u } veTable[49] */
/* ITEM {  228u,   144u, 2u } veTable[50] */
/* ITEM {  230u,   116u, 2u } veTable[51] */
/* ITEM {  232u,    94u, 2u } veTable[52] */
/* ITEM {  234u,    77u, 2u } veTable[53] */
/* ITEM {  236u,    67u, 2u } veTable[54] */
/* ITEM {  238u,    59u, 2u } veTable[55] */
/* ITEM {  240u,    52u, 2u } veTable[56] */
/* ITEM {  242u,    47u, 2u } veTable[57] */
/* ITEM {  244u,    43u, 2u } veTable[58] */
/* ITEM {  246u,    39u, 2u } veTable[59] */
/* ITEM {  248u,    37u, 2u } veTable[60] */
/* ITEM {  250u,    33u, 2u } veTable[61] */
/* ITEM {  252u,    31u, 2u } veTable[62] */
/* ITEM {  254u,    30u, 2u } veTable[63] */
/* ITEM {  256u,   531u, 2u } veTable[64] */
/* ITEM {  258u,   280u, 2u } veTable[65] */
/* ITEM {  260u,   171u, 2u } veTable[66] */
/* ITEM {  262u,   143u, 2u } veTable[67] */
/* ITEM {  264u,   120u, 2u } veTable[68] */
/* ITEM {  266u,   103u, 2u } veTable[69] */
/* ITEM {  268u,    88u, 2u } veTable[70] */
/* ITEM {  270u,    77u, 2u } veTable[71] */
/* ITEM {  272u,    70u, 2u } veTable[72] */
/* ITEM {  274u,    63u, 2u } veTable[73] */
/* ITEM {  276u,    57u, 2u } veTable[74] */
/* ITEM {  278u,    52u, 2u } veTable[75] */
/* ITEM {  280u,    48u, 2u } veTable[76] */
/* ITEM {  282u,    45u, 2u } veTable[77] */
/* ITEM {  284u,    42u, 2u } veTable[78] */
/* ITEM {  286u,    39u, 2u } veTable[79] */
/* ITEM {  288u,   739u, 2u } veTable[80] */
/* ITEM {  290u,   427u, 2u } veTable[81] */
/* ITEM {  292u,   226u, 2u } veTable[82] */
/* ITEM {  294u,   206u, 2u } veTable[83] */
/* ITEM {  296u,   181u, 2u } veTable[84] */
/* ITEM {  298u,   150u, 2u } veTable[85] */
/* ITEM {  300u,   128u, 2u } veTable[86] */
/* ITEM {  302u,   110u, 2u } veTable[87] */
/* ITEM {  304u,    98u, 2u } veTable[88] */
/* ITEM {  306u,    88u, 2u } veTable[89] */
/* ITEM {  308u,    82u, 2u } veTable[90] */
/* ITEM {  310u,    75u, 2u } veTable[91] */
/* ITEM {  312u,    69u, 2u } veTable[92] */
/* ITEM {  314u,    64u, 2u } veTable[93] */
/* ITEM {  316u,    60u, 2u } veTable[94] */
/* ITEM {  318u,    56u, 2u } veTable[95] */
/* ITEM {  320u,   817u, 2u } veTable[96] */
/* ITEM {  322u,   542u, 2u } veTable[97] */
/* ITEM {  324u,   339u, 2u } veTable[98] */
/* ITEM {  326u,   227u, 2u } veTable[99] */
/* ITEM {  328u,   183u, 2u } veTable[100] */
/* ITEM {  330u,   162u, 2u } veTable[101] */
/* ITEM {  332u,   158u, 2u } veTable[102] */
/* ITEM {  334u,   146u, 2u } veTable[103] */
/* ITEM {  336u,   127u, 2u } veTable[104] */
/* ITEM {  338u,   115u, 2u } veTable[105] */
/* ITEM {  340u,   106u, 2u } veTable[106] */
/* ITEM {  342u,    97u, 2u } veTable[107] */
/* ITEM {  344u,    89u, 2u } veTable[108] */
/* ITEM {  346u,    83u, 2u } veTable[109] */
/* ITEM {  348u,    77u, 2u } veTable[110] */
/* ITEM {  350u,    72u, 2u } veTable[111] */
/* ITEM {  352u,   872u, 2u } veTable[112] */
/* ITEM {  354u,   757u, 2u } veTable[113] */
/* ITEM {  356u,   532u, 2u } veTable[114] */
/* ITEM {  358u,   419u, 2u } veTable[115] */
/* ITEM {  360u,   339u, 2u } veTable[116] */
/* ITEM {  362u,   234u, 2u } veTable[117] */
/* ITEM {  364u,   243u, 2u } veTable[118] */
/* ITEM {  366u,   213u, 2u } veTable[119] */
/* ITEM {  368u,   209u, 2u } veTable[120] */
/* ITEM {  370u,   185u, 2u } veTable[121] */
/* ITEM {  372u,   164u, 2u } veTable[122] */
/* ITEM {  374u,   148u, 2u } veTable[123] */
/* ITEM {  376u,   134u, 2u } veTable[124] */
/* ITEM {  378u,   123u, 2u } veTable[125] */
/* ITEM {  380u,   115u, 2u } veTable[126] */
/* ITEM {  382u,   108u, 2u } veTable[127] */
/* ITEM {  384u,   904u, 2u } veTable[128] */
/* ITEM {  386u,   834u, 2u } veTable[129] */
/* ITEM {  388u,   738u, 2u } veTable[130] */
/* ITEM {  390u,   609u, 2u } veTable[131] */
/* ITEM {  392u,   508u, 2u } veTable[132] */
/* ITEM {  394u,   461u, 2u } veTable[133] */
/* ITEM {  396u,   402u, 2u } veTable[134] */
/* ITEM {  398u,   352u, 2u } veTable[135] */
/* ITEM {  400u,   314u, 2u } veTable[136] */
/* ITEM {  402u,   280u, 2u } veTable[137] */
/* ITEM {  404u,   252u, 2u } veTable[138] */
/* ITEM {  406u,   227u, 2u } veTable[139] */
/* ITEM {  408u,   205u, 2u } veTable[140] */
/* ITEM {  410u,   190u, 2u } veTable[141] */
/* ITEM {  412u,   176u, 2u } veTable[142] */
/* ITEM {  414u,   165u, 2u } veTable[143] */
/* ITEM {  416u,   918u, 2u } veTable[144] */
/* ITEM {  418u,   880u, 2u } veTable[145] */
/* ITEM {  420u,   820u, 2u } veTable[146] */
/* ITEM {  422u,   752u, 2u } veTable[147] */
/* ITEM {  424u,   671u, 2u } veTable[148] */
/* ITEM {  426u,   593u, 2u } veTable[149] */
/* ITEM {  428u,   524u, 2u } veTable[150] */
/* ITEM {  430u,   467u, 2u } veTable[151] */
/* ITEM {  432u,   422u, 2u } veTable[152] */
/* ITEM {  434u,   381u, 2u } veTable[153] */
/* ITEM {  436u,   350u, 2u } veTable[154] */
/* ITEM {  438u,   315u, 2u } veTable[155] */
/* ITEM {  440u,   285u, 2u } veTable[156] */
/* ITEM {  442u,   263u, 2u } veTable[157] */
/* ITEM {  444u,   245u, 2u } veTable[158] */
/* ITEM {  446u,   229u, 2u } veTable[159] */
/* ITEM {  448u,   927u, 2u } veTable[160] */
/* ITEM {  450u,   910u, 2u } veTable[161] */
/* ITEM {  452u,   879u, 2u } veTable[162] */
/* ITEM {  454u,   845u, 2u } veTable[163] */
/* ITEM {  456u,   790u, 2u } veTable[164] */
/* ITEM {  458u,   731u, 2u } veTable[165] */
/* ITEM {  460u,   673u, 2u } veTable[166] */
/* ITEM {  462u,   615u, 2u } veTable[167] */
/* ITEM {  464u,   563u, 2u } veTable[168] */
/* ITEM {  466u,   517u, 2u } veTable[169] */
/* ITEM {  468u,   478u, 2u } veTable[170] */
/* ITEM {  470u,   432u, 2u } veTable[171] */
/* ITEM {  472u,   395u, 2u } veTable[172] */
/* ITEM {  474u,   366u, 2u } veTable[173] */
/* ITEM {  476u,   342u, 2u } veTable[174] */
/* ITEM {  478u,   320u, 2u } veTable[175] */
/* ITEM {  480u,   931u, 2u } veTable[176] */
/* ITEM {  482u,   927u, 2u } veTable[177] */
/* ITEM {  484u,   913u, 2u } veTable[178] */
/* ITEM {  486u,   903u, 2u } veTable[179] */
/* ITEM {  488u,   877u, 2u } veTable[180] */
/* ITEM {  490u,   852u, 2u } veTable[181] */
/* ITEM {  492u,   826u, 2u } veTable[182] */
/* ITEM {  494u,   787u, 2u } veTable[183] */
/* ITEM {  496u,   746u, 2u } veTable[184] */
/* ITEM {  498u,   703u, 2u } veTable[185] */
/* ITEM {  500u,   654u, 2u } veTable[186] */
/* ITEM {  502u,   604u, 2u } veTable[187] */
/* ITEM {  504u,   558u, 2u } veTable[188] */
/* ITEM {  506u,   518u, 2u } veTable[189] */
/* ITEM {  508u,   484u, 2u } veTable[190] */
/* ITEM {  510u,   454u, 2u } veTable[191] */
/* ITEM {  512u,   933u, 2u } veTable[192] */
/* ITEM {  514u,   932u, 2u } veTable[193] */
/* ITEM {  516u,   926u, 2u } veTable[194] */
/* ITEM {  518u,   924u, 2u } veTable[195] */
/* ITEM {  520u,   909u, 2u } veTable[196] */
/* ITEM {  522u,   897u, 2u } veTable[197] */
/* ITEM {  524u,   885u, 2u } veTable[198] */
/* ITEM {  526u,   856u, 2u } veTable[199] */
/* ITEM {  528u,   827u, 2u } veTable[200] */
/* ITEM {  530u,   805u, 2u } veTable[201] */
/* ITEM {  532u,   779u, 2u } veTable[202] */
/* ITEM {  534u,   735u, 2u } veTable[203] */
/* ITEM {  536u,   694u, 2u } veTable[204] */
/* ITEM {  538u,   658u, 2u } veTable[205] */
/* ITEM {  540u,   624u, 2u } veTable[206] */
/* ITEM {  542u,   592u, 2u } veTable[207] */
/* ITEM {  544u,   934u, 2u } veTable[208] */
/* ITEM {  546u,   939u, 2u } veTable[209] */
/* ITEM {  548u,   938u, 2u } veTable[210] */
/* ITEM {  550u,   945u, 2u } veTable[211] */
/* ITEM {  552u,   943u, 2u } veTable[212] */
/* ITEM {  554u,   948u, 2u } veTable[213] */
/* ITEM {  556u,   957u, 2u } veTable[214] */
/* ITEM {  558u,   946u, 2u } veTable[215] */
/* ITEM {  560u,   938u, 2u } veTable[216] */
/* ITEM {  562u,   941u, 2u } veTable[217] */
/* ITEM {  564u,   941u, 2u } veTable[218] */
/* ITEM {  566u,   910u, 2u } veTable[219] */
/* ITEM {  568u,   879u, 2u } veTable[220] */
/* ITEM {  570u,   854u, 2u } veTable[221] */
/* ITEM {  572u,   831u, 2u } veTable[222] */
/* ITEM {  574u,   808u, 2u } veTable[223] */
/* ITEM {  576u,   935u, 2u } veTable[224] */
/* ITEM {  578u,   940u, 2u } veTable[225] */
/* ITEM {  580u,   941u, 2u } veTable[226] */
/* ITEM {  582u,   952u, 2u } veTable[227] */
/* ITEM {  584u,   953u, 2u } veTable[228] */
/* ITEM {  586u,   961u, 2u } veTable[229] */
/* ITEM {  588u,   976u, 2u } veTable[230] */
/* ITEM {  590u,   971u, 2u } veTable[231] */
/* ITEM {  592u,   969u, 2u } veTable[232] */
/* ITEM {  594u,   983u, 2u } veTable[233] */
/* ITEM {  596u,   991u, 2u } veTable[234] */
/* ITEM {  598u,   966u, 2u } veTable[235] */
/* ITEM {  600u,   940u, 2u } veTable[236] */
/* ITEM {  602u,   921u, 2u } veTable[237] */
/* ITEM {  604u,   905u, 2u } veTable[238] */
/* ITEM {  606u,   888u, 2u } veTable[239] */
/* ITEM {  608u,   936u, 2u } veTable[240] */
/* ITEM {  610u,   943u, 2u } veTable[241] */
/* ITEM {  612u,   946u, 2u } veTable[242] */
/* ITEM {  614u,   958u, 2u } veTable[243] */
/* ITEM {  616u,   963u, 2u } veTable[244] */
/* ITEM {  618u,   979u, 2u } veTable[245] */
/* ITEM {  620u,  1003u, 2u } veTable[246] */
/* ITEM {  622u,  1006u, 2u } veTable[247] */
/* ITEM {  624u,  1013u, 2u } veTable[248] */
/* ITEM {  626u,  1040u, 2u } veTable[249] */
/* ITEM {  628u,  1067u, 2u } veTable[250] */
/* ITEM {  630u,  1050u, 2u } veTable[251] */
/* ITEM {  632u,  1035u, 2u } veTable[252] */
/* ITEM {  634u,  1028u, 2u } veTable[253] */
/* ITEM {  636u,  1025u, 2u } veTable[254] */
/* ITEM {  638u,  1021u, 2u } veTable[255] */
/* ITEM { 1240u,     0u, 1u } dbwEnable */
/* ITEM { 2636u,  1470u, 2u } stoichAfrX100 */
/* ITEM { 1242u,  1330u, 2u } dbwKp */
/* ITEM { 1244u, 17927u, 2u } dbwKi */
/* ITEM { 1322u,  6446u, 2u } dbwKd */
/* ITEM { 1332u,     0u, 2u } dbwBiasAx[0] */
/* ITEM { 1334u,    50u, 2u } dbwBiasAx[1] */
/* ITEM { 1336u,   100u, 2u } dbwBiasAx[2] */
/* ITEM { 1338u,   200u, 2u } dbwBiasAx[3] */
/* ITEM { 1340u,   400u, 2u } dbwBiasAx[4] */
/* ITEM { 1342u,   600u, 2u } dbwBiasAx[5] */
/* ITEM { 1344u,   800u, 2u } dbwBiasAx[6] */
/* ITEM { 1346u,  1000u, 2u } dbwBiasAx[7] */
/* ITEM { 1348u,   850u, 2u } dbwBiasVal[0] */
/* ITEM { 1350u,   942u, 2u } dbwBiasVal[1] */
/* ITEM { 1352u,  1132u, 2u } dbwBiasVal[2] */
/* ITEM { 1354u,  1129u, 2u } dbwBiasVal[3] */
/* ITEM { 1356u,  1144u, 2u } dbwBiasVal[4] */
/* ITEM { 1358u,  1172u, 2u } dbwBiasVal[5] */
/* ITEM { 1360u,  1196u, 2u } dbwBiasVal[6] */
/* ITEM { 1362u,  1280u, 2u } dbwBiasVal[7] */
/* ITEM { 2620u,     1u, 1u } tpsCorrelation */
/* ITEM { 2621u,     1u, 1u } appCorrelation */
/* ITEM {   72u,     1u, 1u } trigSource */
/* ITEM { 2680u,     1u, 1u } fuelPumpMode */
/* ITEM { 2540u, 64756u, 2u } trigAngleX10 = -780 */
/* ITEM {  704u,   500u, 2u } ignRpmAx[0] */
/* ITEM {  706u,   800u, 2u } ignRpmAx[1] */
/* ITEM {  708u,  1000u, 2u } ignRpmAx[2] */
/* ITEM {  710u,  1250u, 2u } ignRpmAx[3] */
/* ITEM {  712u,  1500u, 2u } ignRpmAx[4] */
/* ITEM {  714u,  1750u, 2u } ignRpmAx[5] */
/* ITEM {  716u,  2000u, 2u } ignRpmAx[6] */
/* ITEM {  718u,  2500u, 2u } ignRpmAx[7] */
/* ITEM {  720u,  3000u, 2u } ignRpmAx[8] */
/* ITEM {  722u,  3500u, 2u } ignRpmAx[9] */
/* ITEM {  724u,  4000u, 2u } ignRpmAx[10] */
/* ITEM {  726u,  4500u, 2u } ignRpmAx[11] */
/* ITEM {  728u,  5000u, 2u } ignRpmAx[12] */
/* ITEM {  730u,  5500u, 2u } ignRpmAx[13] */
/* ITEM {  732u,  6000u, 2u } ignRpmAx[14] */
/* ITEM {  734u,  6800u, 2u } ignRpmAx[15] */
/* ITEM { 3308u,     3u, 1u } ignLoadMode */
/* ITEM {  736u,   100u, 2u } ignLoadAx[0] */
/* ITEM {  738u,   150u, 2u } ignLoadAx[1] */
/* ITEM {  740u,   200u, 2u } ignLoadAx[2] */
/* ITEM {  742u,   270u, 2u } ignLoadAx[3] */
/* ITEM {  744u,   350u, 2u } ignLoadAx[4] */
/* ITEM {  746u,   450u, 2u } ignLoadAx[5] */
/* ITEM {  748u,   550u, 2u } ignLoadAx[6] */
/* ITEM {  750u,   650u, 2u } ignLoadAx[7] */
/* ITEM {  752u,   800u, 2u } ignLoadAx[8] */
/* ITEM {  754u,   900u, 2u } ignLoadAx[9] */
/* ITEM {  756u,  1000u, 2u } ignLoadAx[10] */
/* ITEM {  758u,  1100u, 2u } ignLoadAx[11] */
/* ITEM {  760u,  1200u, 2u } ignLoadAx[12] */
/* ITEM {  762u,  1300u, 2u } ignLoadAx[13] */
/* ITEM {  764u,  1400u, 2u } ignLoadAx[14] */
/* ITEM {  766u,  1600u, 2u } ignLoadAx[15] */
/* ITEM { 3310u,   500u, 2u } lambdaRpmAx[0] */
/* ITEM { 3312u,   950u, 2u } lambdaRpmAx[1] */
/* ITEM { 3314u,  1400u, 2u } lambdaRpmAx[2] */
/* ITEM { 3316u,  1850u, 2u } lambdaRpmAx[3] */
/* ITEM { 3318u,  2300u, 2u } lambdaRpmAx[4] */
/* ITEM { 3320u,  2750u, 2u } lambdaRpmAx[5] */
/* ITEM { 3322u,  3200u, 2u } lambdaRpmAx[6] */
/* ITEM { 3324u,  3650u, 2u } lambdaRpmAx[7] */
/* ITEM { 3326u,  4100u, 2u } lambdaRpmAx[8] */
/* ITEM { 3328u,  4550u, 2u } lambdaRpmAx[9] */
/* ITEM { 3330u,  5000u, 2u } lambdaRpmAx[10] */
/* ITEM { 3332u,  5450u, 2u } lambdaRpmAx[11] */
/* ITEM { 3334u,  5900u, 2u } lambdaRpmAx[12] */
/* ITEM { 3336u,  6350u, 2u } lambdaRpmAx[13] */
/* ITEM { 3338u,  6800u, 2u } lambdaRpmAx[14] */
/* ITEM { 3340u,  7250u, 2u } lambdaRpmAx[15] */
/* ITEM { 3342u,     0u, 2u } lambdaLoadAx[0] */
/* ITEM { 3344u,    10u, 2u } lambdaLoadAx[1] */
/* ITEM { 3346u,    20u, 2u } lambdaLoadAx[2] */
/* ITEM { 3348u,    30u, 2u } lambdaLoadAx[3] */
/* ITEM { 3350u,    40u, 2u } lambdaLoadAx[4] */
/* ITEM { 3352u,    55u, 2u } lambdaLoadAx[5] */
/* ITEM { 3354u,    70u, 2u } lambdaLoadAx[6] */
/* ITEM { 3356u,   100u, 2u } lambdaLoadAx[7] */
/* ITEM { 3358u,   130u, 2u } lambdaLoadAx[8] */
/* ITEM { 3360u,   160u, 2u } lambdaLoadAx[9] */
/* ITEM { 3362u,   200u, 2u } lambdaLoadAx[10] */
/* ITEM { 3364u,   250u, 2u } lambdaLoadAx[11] */
/* ITEM { 3366u,   300u, 2u } lambdaLoadAx[12] */
/* ITEM { 3368u,   400u, 2u } lambdaLoadAx[13] */
/* ITEM { 3370u,   500u, 2u } lambdaLoadAx[14] */
/* ITEM { 3372u,  1000u, 2u } lambdaLoadAx[15] */
/* ITEM { 3390u,     0u, 2u } mapEstTpsAx[0] */
/* ITEM { 3392u,    50u, 2u } mapEstTpsAx[1] */
/* ITEM { 3394u,   100u, 2u } mapEstTpsAx[2] */
/* ITEM { 3396u,   200u, 2u } mapEstTpsAx[3] */
/* ITEM { 3398u,   400u, 2u } mapEstTpsAx[4] */
/* ITEM { 3400u,   600u, 2u } mapEstTpsAx[5] */
/* ITEM { 3402u,   800u, 2u } mapEstTpsAx[6] */
/* ITEM { 3404u,  1000u, 2u } mapEstTpsAx[7] */
/* ITEM { 3374u,   800u, 2u } mapEstRpmAx[0] */
/* ITEM { 3376u,  1500u, 2u } mapEstRpmAx[1] */
/* ITEM { 3378u,  2000u, 2u } mapEstRpmAx[2] */
/* ITEM { 3380u,  2500u, 2u } mapEstRpmAx[3] */
/* ITEM { 3382u,  3000u, 2u } mapEstRpmAx[4] */
/* ITEM { 3384u,  4000u, 2u } mapEstRpmAx[5] */
/* ITEM { 3386u,  5000u, 2u } mapEstRpmAx[6] */
/* ITEM { 3388u,  6500u, 2u } mapEstRpmAx[7] */
/* ITEM { 3406u,   100u, 1u } mapEstimate[0] */
/* ITEM { 3407u,   100u, 1u } mapEstimate[1] */
/* ITEM { 3408u,   100u, 1u } mapEstimate[2] */
/* ITEM { 3409u,   100u, 1u } mapEstimate[3] */
/* ITEM { 3410u,   100u, 1u } mapEstimate[4] */
/* ITEM { 3411u,   100u, 1u } mapEstimate[5] */
/* ITEM { 3412u,   100u, 1u } mapEstimate[6] */
/* ITEM { 3413u,   100u, 1u } mapEstimate[7] */
/* ITEM { 3414u,   100u, 1u } mapEstimate[8] */
/* ITEM { 3415u,   100u, 1u } mapEstimate[9] */
/* ITEM { 3416u,   100u, 1u } mapEstimate[10] */
/* ITEM { 3417u,   100u, 1u } mapEstimate[11] */
/* ITEM { 3418u,   100u, 1u } mapEstimate[12] */
/* ITEM { 3419u,   100u, 1u } mapEstimate[13] */
/* ITEM { 3420u,   100u, 1u } mapEstimate[14] */
/* ITEM { 3421u,   100u, 1u } mapEstimate[15] */
/* ITEM { 3422u,   100u, 1u } mapEstimate[16] */
/* ITEM { 3423u,   100u, 1u } mapEstimate[17] */
/* ITEM { 3424u,   100u, 1u } mapEstimate[18] */
/* ITEM { 3425u,   100u, 1u } mapEstimate[19] */
/* ITEM { 3426u,   100u, 1u } mapEstimate[20] */
/* ITEM { 3427u,   100u, 1u } mapEstimate[21] */
/* ITEM { 3428u,   100u, 1u } mapEstimate[22] */
/* ITEM { 3429u,   100u, 1u } mapEstimate[23] */
/* ITEM { 3430u,   100u, 1u } mapEstimate[24] */
/* ITEM { 3431u,   100u, 1u } mapEstimate[25] */
/* ITEM { 3432u,   100u, 1u } mapEstimate[26] */
/* ITEM { 3433u,   100u, 1u } mapEstimate[27] */
/* ITEM { 3434u,   100u, 1u } mapEstimate[28] */
/* ITEM { 3435u,   100u, 1u } mapEstimate[29] */
/* ITEM { 3436u,   100u, 1u } mapEstimate[30] */
/* ITEM { 3437u,   100u, 1u } mapEstimate[31] */
/* ITEM { 3438u,   100u, 1u } mapEstimate[32] */
/* ITEM { 3439u,   100u, 1u } mapEstimate[33] */
/* ITEM { 3440u,   100u, 1u } mapEstimate[34] */
/* ITEM { 3441u,   100u, 1u } mapEstimate[35] */
/* ITEM { 3442u,   100u, 1u } mapEstimate[36] */
/* ITEM { 3443u,   100u, 1u } mapEstimate[37] */
/* ITEM { 3444u,   100u, 1u } mapEstimate[38] */
/* ITEM { 3445u,   100u, 1u } mapEstimate[39] */
/* ITEM { 3446u,   100u, 1u } mapEstimate[40] */
/* ITEM { 3447u,   100u, 1u } mapEstimate[41] */
/* ITEM { 3448u,   105u, 1u } mapEstimate[42] */
/* ITEM { 3449u,   115u, 1u } mapEstimate[43] */
/* ITEM { 3450u,   125u, 1u } mapEstimate[44] */
/* ITEM { 3451u,   125u, 1u } mapEstimate[45] */
/* ITEM { 3452u,   120u, 1u } mapEstimate[46] */
/* ITEM { 3453u,   115u, 1u } mapEstimate[47] */
/* ITEM { 3454u,   100u, 1u } mapEstimate[48] */
/* ITEM { 3455u,   100u, 1u } mapEstimate[49] */
/* ITEM { 3456u,   110u, 1u } mapEstimate[50] */
/* ITEM { 3457u,   125u, 1u } mapEstimate[51] */
/* ITEM { 3458u,   140u, 1u } mapEstimate[52] */
/* ITEM { 3459u,   140u, 1u } mapEstimate[53] */
/* ITEM { 3460u,   135u, 1u } mapEstimate[54] */
/* ITEM { 3461u,   125u, 1u } mapEstimate[55] */
/* ITEM { 3462u,   100u, 1u } mapEstimate[56] */
/* ITEM { 3463u,   105u, 1u } mapEstimate[57] */
/* ITEM { 3464u,   115u, 1u } mapEstimate[58] */
/* ITEM { 3465u,   135u, 1u } mapEstimate[59] */
/* ITEM { 3466u,   150u, 1u } mapEstimate[60] */
/* ITEM { 3467u,   150u, 1u } mapEstimate[61] */
/* ITEM { 3468u,   145u, 1u } mapEstimate[62] */
/* ITEM { 3469u,   135u, 1u } mapEstimate[63] */
/* ITEM { 3493u,     1u, 1u } stftEnable */
/* ITEM { 3506u,    25u, 1u } stftMaxAdd[0] */
/* ITEM { 3507u,     0u, 1u } stftMaxAdd[1] */
/* ITEM { 3508u,     0u, 1u } stftMaxAdd[2] */
/* ITEM { 3509u,     0u, 1u } stftMaxAdd[3] */
/* ITEM { 3510u,    25u, 1u } stftMaxRemove[0] */
/* ITEM { 3511u,     0u, 1u } stftMaxRemove[1] */
/* ITEM { 3512u,     0u, 1u } stftMaxRemove[2] */
/* ITEM { 3513u,     0u, 1u } stftMaxRemove[3] */
/* ITEM { 3500u,     2u, 1u } stftOverrunLoad */
/* ITEM { 3501u,    40u, 1u } stftPowerLoad */
/* ITEM { 2418u,  2300u, 2u } overrunRpm */
/* ITEM { 2422u,  1900u, 2u } overrunResume */
/* ITEM { 2420u,    20u, 2u } overrunTpsX10 */
/* ITEM { 2670u, 11150u, 2u } cltMaxDegX10 */
/* ITEM { 2426u,     1u, 1u } idleEnable */
/* ITEM { 2476u,    52u, 2u } idleBaseVal[0] */
/* ITEM { 2478u,    47u, 2u } idleBaseVal[1] */
/* ITEM { 2480u,    40u, 2u } idleBaseVal[2] */
/* ITEM { 2482u,    35u, 2u } idleBaseVal[3] */
/* ITEM { 2484u,    31u, 2u } idleBaseVal[4] */
/* ITEM { 2486u,    30u, 2u } idleBaseVal[5] */
/* ITEM { 2488u,    28u, 2u } idleBaseVal[6] */
/* ITEM { 2490u,    26u, 2u } idleBaseVal[7] */
/* ITEM { 2498u,   150u, 2u } idleRpmBand */
/* ITEM { 2496u,    20u, 2u } idleRangeX10 */
/* ITEM { 2492u,     1u, 2u } idleKp */
/* ITEM { 2494u,     0u, 2u } idleKi */
/* ITEM { 2710u,    20u, 2u } idlePedalX10 */
/* ITEM { 2712u,  1000u, 2u } idleStartMs */
/* ITEM { 3838u,    70u, 1u } ignMap[0] */
/* ITEM { 3839u,    64u, 1u } ignMap[1] */
/* ITEM { 3840u,    64u, 1u } ignMap[2] */
/* ITEM { 3841u,    64u, 1u } ignMap[3] */
/* ITEM { 3842u,    66u, 1u } ignMap[4] */
/* ITEM { 3843u,    78u, 1u } ignMap[5] */
/* ITEM { 3844u,    92u, 1u } ignMap[6] */
/* ITEM { 3845u,   107u, 1u } ignMap[7] */
/* ITEM { 3846u,   115u, 1u } ignMap[8] */
/* ITEM { 3847u,   116u, 1u } ignMap[9] */
/* ITEM { 3848u,   118u, 1u } ignMap[10] */
/* ITEM { 3849u,   111u, 1u } ignMap[11] */
/* ITEM { 3850u,   109u, 1u } ignMap[12] */
/* ITEM { 3851u,   108u, 1u } ignMap[13] */
/* ITEM { 3852u,   111u, 1u } ignMap[14] */
/* ITEM { 3853u,   114u, 1u } ignMap[15] */
/* ITEM { 3854u,    70u, 1u } ignMap[16] */
/* ITEM { 3855u,    64u, 1u } ignMap[17] */
/* ITEM { 3856u,    64u, 1u } ignMap[18] */
/* ITEM { 3857u,    64u, 1u } ignMap[19] */
/* ITEM { 3858u,    66u, 1u } ignMap[20] */
/* ITEM { 3859u,    78u, 1u } ignMap[21] */
/* ITEM { 3860u,    92u, 1u } ignMap[22] */
/* ITEM { 3861u,   111u, 1u } ignMap[23] */
/* ITEM { 3862u,   119u, 1u } ignMap[24] */
/* ITEM { 3863u,   120u, 1u } ignMap[25] */
/* ITEM { 3864u,   122u, 1u } ignMap[26] */
/* ITEM { 3865u,   115u, 1u } ignMap[27] */
/* ITEM { 3866u,   113u, 1u } ignMap[28] */
/* ITEM { 3867u,   112u, 1u } ignMap[29] */
/* ITEM { 3868u,   115u, 1u } ignMap[30] */
/* ITEM { 3869u,   118u, 1u } ignMap[31] */
/* ITEM { 3870u,    70u, 1u } ignMap[32] */
/* ITEM { 3871u,    64u, 1u } ignMap[33] */
/* ITEM { 3872u,    64u, 1u } ignMap[34] */
/* ITEM { 3873u,    64u, 1u } ignMap[35] */
/* ITEM { 3874u,    66u, 1u } ignMap[36] */
/* ITEM { 3875u,    78u, 1u } ignMap[37] */
/* ITEM { 3876u,    92u, 1u } ignMap[38] */
/* ITEM { 3877u,   115u, 1u } ignMap[39] */
/* ITEM { 3878u,   123u, 1u } ignMap[40] */
/* ITEM { 3879u,   124u, 1u } ignMap[41] */
/* ITEM { 3880u,   126u, 1u } ignMap[42] */
/* ITEM { 3881u,   119u, 1u } ignMap[43] */
/* ITEM { 3882u,   117u, 1u } ignMap[44] */
/* ITEM { 3883u,   116u, 1u } ignMap[45] */
/* ITEM { 3884u,   119u, 1u } ignMap[46] */
/* ITEM { 3885u,   122u, 1u } ignMap[47] */
/* ITEM { 3886u,    70u, 1u } ignMap[48] */
/* ITEM { 3887u,    64u, 1u } ignMap[49] */
/* ITEM { 3888u,    64u, 1u } ignMap[50] */
/* ITEM { 3889u,    64u, 1u } ignMap[51] */
/* ITEM { 3890u,    68u, 1u } ignMap[52] */
/* ITEM { 3891u,    78u, 1u } ignMap[53] */
/* ITEM { 3892u,    90u, 1u } ignMap[54] */
/* ITEM { 3893u,   112u, 1u } ignMap[55] */
/* ITEM { 3894u,   119u, 1u } ignMap[56] */
/* ITEM { 3895u,   121u, 1u } ignMap[57] */
/* ITEM { 3896u,   122u, 1u } ignMap[58] */
/* ITEM { 3897u,   118u, 1u } ignMap[59] */
/* ITEM { 3898u,   115u, 1u } ignMap[60] */
/* ITEM { 3899u,   114u, 1u } ignMap[61] */
/* ITEM { 3900u,   117u, 1u } ignMap[62] */
/* ITEM { 3901u,   121u, 1u } ignMap[63] */
/* ITEM { 3902u,    70u, 1u } ignMap[64] */
/* ITEM { 3903u,    64u, 1u } ignMap[65] */
/* ITEM { 3904u,    64u, 1u } ignMap[66] */
/* ITEM { 3905u,    68u, 1u } ignMap[67] */
/* ITEM { 3906u,    72u, 1u } ignMap[68] */
/* ITEM { 3907u,    80u, 1u } ignMap[69] */
/* ITEM { 3908u,    90u, 1u } ignMap[70] */
/* ITEM { 3909u,   107u, 1u } ignMap[71] */
/* ITEM { 3910u,   114u, 1u } ignMap[72] */
/* ITEM { 3911u,   115u, 1u } ignMap[73] */
/* ITEM { 3912u,   117u, 1u } ignMap[74] */
/* ITEM { 3913u,   115u, 1u } ignMap[75] */
/* ITEM { 3914u,   111u, 1u } ignMap[76] */
/* ITEM { 3915u,   111u, 1u } ignMap[77] */
/* ITEM { 3916u,   115u, 1u } ignMap[78] */
/* ITEM { 3917u,   120u, 1u } ignMap[79] */
/* ITEM { 3918u,    70u, 1u } ignMap[80] */
/* ITEM { 3919u,    70u, 1u } ignMap[81] */
/* ITEM { 3920u,    74u, 1u } ignMap[82] */
/* ITEM { 3921u,    79u, 1u } ignMap[83] */
/* ITEM { 3922u,    82u, 1u } ignMap[84] */
/* ITEM { 3923u,    85u, 1u } ignMap[85] */
/* ITEM { 3924u,    90u, 1u } ignMap[86] */
/* ITEM { 3925u,   102u, 1u } ignMap[87] */
/* ITEM { 3926u,   108u, 1u } ignMap[88] */
/* ITEM { 3927u,   109u, 1u } ignMap[89] */
/* ITEM { 3928u,   111u, 1u } ignMap[90] */
/* ITEM { 3929u,   109u, 1u } ignMap[91] */
/* ITEM { 3930u,   106u, 1u } ignMap[92] */
/* ITEM { 3931u,   106u, 1u } ignMap[93] */
/* ITEM { 3932u,   110u, 1u } ignMap[94] */
/* ITEM { 3933u,   115u, 1u } ignMap[95] */
/* ITEM { 3934u,    70u, 1u } ignMap[96] */
/* ITEM { 3935u,    70u, 1u } ignMap[97] */
/* ITEM { 3936u,    71u, 1u } ignMap[98] */
/* ITEM { 3937u,    77u, 1u } ignMap[99] */
/* ITEM { 3938u,    80u, 1u } ignMap[100] */
/* ITEM { 3939u,    84u, 1u } ignMap[101] */
/* ITEM { 3940u,    88u, 1u } ignMap[102] */
/* ITEM { 3941u,    97u, 1u } ignMap[103] */
/* ITEM { 3942u,   102u, 1u } ignMap[104] */
/* ITEM { 3943u,   104u, 1u } ignMap[105] */
/* ITEM { 3944u,   106u, 1u } ignMap[106] */
/* ITEM { 3945u,   104u, 1u } ignMap[107] */
/* ITEM { 3946u,   102u, 1u } ignMap[108] */
/* ITEM { 3947u,   102u, 1u } ignMap[109] */
/* ITEM { 3948u,   106u, 1u } ignMap[110] */
/* ITEM { 3949u,   110u, 1u } ignMap[111] */
/* ITEM { 3950u,    70u, 1u } ignMap[112] */
/* ITEM { 3951u,    70u, 1u } ignMap[113] */
/* ITEM { 3952u,    70u, 1u } ignMap[114] */
/* ITEM { 3953u,    69u, 1u } ignMap[115] */
/* ITEM { 3954u,    73u, 1u } ignMap[116] */
/* ITEM { 3955u,    77u, 1u } ignMap[117] */
/* ITEM { 3956u,    81u, 1u } ignMap[118] */
/* ITEM { 3957u,    92u, 1u } ignMap[119] */
/* ITEM { 3958u,    97u, 1u } ignMap[120] */
/* ITEM { 3959u,   100u, 1u } ignMap[121] */
/* ITEM { 3960u,   102u, 1u } ignMap[122] */
/* ITEM { 3961u,   100u, 1u } ignMap[123] */
/* ITEM { 3962u,    99u, 1u } ignMap[124] */
/* ITEM { 3963u,    99u, 1u } ignMap[125] */
/* ITEM { 3964u,   103u, 1u } ignMap[126] */
/* ITEM { 3965u,   106u, 1u } ignMap[127] */
/* ITEM { 3966u,    63u, 1u } ignMap[128] */
/* ITEM { 3967u,    63u, 1u } ignMap[129] */
/* ITEM { 3968u,    63u, 1u } ignMap[130] */
/* ITEM { 3969u,    60u, 1u } ignMap[131] */
/* ITEM { 3970u,    61u, 1u } ignMap[132] */
/* ITEM { 3971u,    66u, 1u } ignMap[133] */
/* ITEM { 3972u,    69u, 1u } ignMap[134] */
/* ITEM { 3973u,    83u, 1u } ignMap[135] */
/* ITEM { 3974u,    88u, 1u } ignMap[136] */
/* ITEM { 3975u,    92u, 1u } ignMap[137] */
/* ITEM { 3976u,    94u, 1u } ignMap[138] */
/* ITEM { 3977u,    94u, 1u } ignMap[139] */
/* ITEM { 3978u,    91u, 1u } ignMap[140] */
/* ITEM { 3979u,    93u, 1u } ignMap[141] */
/* ITEM { 3980u,    99u, 1u } ignMap[142] */
/* ITEM { 3981u,   102u, 1u } ignMap[143] */
/* ITEM { 3982u,    63u, 1u } ignMap[144] */
/* ITEM { 3983u,    63u, 1u } ignMap[145] */
/* ITEM { 3984u,    63u, 1u } ignMap[146] */
/* ITEM { 3985u,    60u, 1u } ignMap[147] */
/* ITEM { 3986u,    61u, 1u } ignMap[148] */
/* ITEM { 3987u,    65u, 1u } ignMap[149] */
/* ITEM { 3988u,    68u, 1u } ignMap[150] */
/* ITEM { 3989u,    74u, 1u } ignMap[151] */
/* ITEM { 3990u,    82u, 1u } ignMap[152] */
/* ITEM { 3991u,    88u, 1u } ignMap[153] */
/* ITEM { 3992u,    88u, 1u } ignMap[154] */
/* ITEM { 3993u,    88u, 1u } ignMap[155] */
/* ITEM { 3994u,    86u, 1u } ignMap[156] */
/* ITEM { 3995u,    90u, 1u } ignMap[157] */
/* ITEM { 3996u,    96u, 1u } ignMap[158] */
/* ITEM { 3997u,    98u, 1u } ignMap[159] */
/* ITEM { 3998u,    62u, 1u } ignMap[160] */
/* ITEM { 3999u,    62u, 1u } ignMap[161] */
/* ITEM { 4000u,    62u, 1u } ignMap[162] */
/* ITEM { 4001u,    60u, 1u } ignMap[163] */
/* ITEM { 4002u,    60u, 1u } ignMap[164] */
/* ITEM { 4003u,    63u, 1u } ignMap[165] */
/* ITEM { 4004u,    64u, 1u } ignMap[166] */
/* ITEM { 4005u,    68u, 1u } ignMap[167] */
/* ITEM { 4006u,    76u, 1u } ignMap[168] */
/* ITEM { 4007u,    81u, 1u } ignMap[169] */
/* ITEM { 4008u,    79u, 1u } ignMap[170] */
/* ITEM { 4009u,    81u, 1u } ignMap[171] */
/* ITEM { 4010u,    82u, 1u } ignMap[172] */
/* ITEM { 4011u,    85u, 1u } ignMap[173] */
/* ITEM { 4012u,    90u, 1u } ignMap[174] */
/* ITEM { 4013u,    93u, 1u } ignMap[175] */
/* ITEM { 4014u,    60u, 1u } ignMap[176] */
/* ITEM { 4015u,    60u, 1u } ignMap[177] */
/* ITEM { 4016u,    60u, 1u } ignMap[178] */
/* ITEM { 4017u,    60u, 1u } ignMap[179] */
/* ITEM { 4018u,    58u, 1u } ignMap[180] */
/* ITEM { 4019u,    60u, 1u } ignMap[181] */
/* ITEM { 4020u,    60u, 1u } ignMap[182] */
/* ITEM { 4021u,    61u, 1u } ignMap[183] */
/* ITEM { 4022u,    66u, 1u } ignMap[184] */
/* ITEM { 4023u,    70u, 1u } ignMap[185] */
/* ITEM { 4024u,    69u, 1u } ignMap[186] */
/* ITEM { 4025u,    71u, 1u } ignMap[187] */
/* ITEM { 4026u,    72u, 1u } ignMap[188] */
/* ITEM { 4027u,    76u, 1u } ignMap[189] */
/* ITEM { 4028u,    81u, 1u } ignMap[190] */
/* ITEM { 4029u,    83u, 1u } ignMap[191] */
/* ITEM { 4030u,    54u, 1u } ignMap[192] */
/* ITEM { 4031u,    54u, 1u } ignMap[193] */
/* ITEM { 4032u,    54u, 1u } ignMap[194] */
/* ITEM { 4033u,    50u, 1u } ignMap[195] */
/* ITEM { 4034u,    50u, 1u } ignMap[196] */
/* ITEM { 4035u,    52u, 1u } ignMap[197] */
/* ITEM { 4036u,    54u, 1u } ignMap[198] */
/* ITEM { 4037u,    56u, 1u } ignMap[199] */
/* ITEM { 4038u,    60u, 1u } ignMap[200] */
/* ITEM { 4039u,    64u, 1u } ignMap[201] */
/* ITEM { 4040u,    64u, 1u } ignMap[202] */
/* ITEM { 4041u,    66u, 1u } ignMap[203] */
/* ITEM { 4042u,    68u, 1u } ignMap[204] */
/* ITEM { 4043u,    72u, 1u } ignMap[205] */
/* ITEM { 4044u,    76u, 1u } ignMap[206] */
/* ITEM { 4045u,    78u, 1u } ignMap[207] */
/* ITEM { 4046u,    54u, 1u } ignMap[208] */
/* ITEM { 4047u,    54u, 1u } ignMap[209] */
/* ITEM { 4048u,    54u, 1u } ignMap[210] */
/* ITEM { 4049u,    50u, 1u } ignMap[211] */
/* ITEM { 4050u,    50u, 1u } ignMap[212] */
/* ITEM { 4051u,    50u, 1u } ignMap[213] */
/* ITEM { 4052u,    50u, 1u } ignMap[214] */
/* ITEM { 4053u,    51u, 1u } ignMap[215] */
/* ITEM { 4054u,    54u, 1u } ignMap[216] */
/* ITEM { 4055u,    59u, 1u } ignMap[217] */
/* ITEM { 4056u,    60u, 1u } ignMap[218] */
/* ITEM { 4057u,    62u, 1u } ignMap[219] */
/* ITEM { 4058u,    65u, 1u } ignMap[220] */
/* ITEM { 4059u,    68u, 1u } ignMap[221] */
/* ITEM { 4060u,    72u, 1u } ignMap[222] */
/* ITEM { 4061u,    74u, 1u } ignMap[223] */
/* ITEM { 4062u,    54u, 1u } ignMap[224] */
/* ITEM { 4063u,    54u, 1u } ignMap[225] */
/* ITEM { 4064u,    54u, 1u } ignMap[226] */
/* ITEM { 4065u,    50u, 1u } ignMap[227] */
/* ITEM { 4066u,    50u, 1u } ignMap[228] */
/* ITEM { 4067u,    50u, 1u } ignMap[229] */
/* ITEM { 4068u,    50u, 1u } ignMap[230] */
/* ITEM { 4069u,    50u, 1u } ignMap[231] */
/* ITEM { 4070u,    48u, 1u } ignMap[232] */
/* ITEM { 4071u,    54u, 1u } ignMap[233] */
/* ITEM { 4072u,    57u, 1u } ignMap[234] */
/* ITEM { 4073u,    59u, 1u } ignMap[235] */
/* ITEM { 4074u,    60u, 1u } ignMap[236] */
/* ITEM { 4075u,    64u, 1u } ignMap[237] */
/* ITEM { 4076u,    68u, 1u } ignMap[238] */
/* ITEM { 4077u,    71u, 1u } ignMap[239] */
/* ITEM { 4078u,    40u, 1u } ignMap[240] */
/* ITEM { 4079u,    40u, 1u } ignMap[241] */
/* ITEM { 4080u,    40u, 1u } ignMap[242] */
/* ITEM { 4081u,    40u, 1u } ignMap[243] */
/* ITEM { 4082u,    40u, 1u } ignMap[244] */
/* ITEM { 4083u,    40u, 1u } ignMap[245] */
/* ITEM { 4084u,    40u, 1u } ignMap[246] */
/* ITEM { 4085u,    40u, 1u } ignMap[247] */
/* ITEM { 4086u,    42u, 1u } ignMap[248] */
/* ITEM { 4087u,    48u, 1u } ignMap[249] */
/* ITEM { 4088u,    51u, 1u } ignMap[250] */
/* ITEM { 4089u,    52u, 1u } ignMap[251] */
/* ITEM { 4090u,    54u, 1u } ignMap[252] */
/* ITEM { 4091u,    58u, 1u } ignMap[253] */
/* ITEM { 4092u,    62u, 1u } ignMap[254] */
/* ITEM { 4093u,    64u, 1u } ignMap[255] */
/* ITEM {  768u,   147u, 1u } afrMap[0] */
/* ITEM {  769u,   147u, 1u } afrMap[1] */
/* ITEM {  770u,   147u, 1u } afrMap[2] */
/* ITEM {  771u,   147u, 1u } afrMap[3] */
/* ITEM {  772u,   147u, 1u } afrMap[4] */
/* ITEM {  773u,   147u, 1u } afrMap[5] */
/* ITEM {  774u,   147u, 1u } afrMap[6] */
/* ITEM {  775u,   147u, 1u } afrMap[7] */
/* ITEM {  776u,   147u, 1u } afrMap[8] */
/* ITEM {  777u,   147u, 1u } afrMap[9] */
/* ITEM {  778u,   147u, 1u } afrMap[10] */
/* ITEM {  779u,   147u, 1u } afrMap[11] */
/* ITEM {  780u,   147u, 1u } afrMap[12] */
/* ITEM {  781u,   147u, 1u } afrMap[13] */
/* ITEM {  782u,   147u, 1u } afrMap[14] */
/* ITEM {  783u,   147u, 1u } afrMap[15] */
/* ITEM {  784u,   147u, 1u } afrMap[16] */
/* ITEM {  785u,   147u, 1u } afrMap[17] */
/* ITEM {  786u,   147u, 1u } afrMap[18] */
/* ITEM {  787u,   147u, 1u } afrMap[19] */
/* ITEM {  788u,   147u, 1u } afrMap[20] */
/* ITEM {  789u,   147u, 1u } afrMap[21] */
/* ITEM {  790u,   147u, 1u } afrMap[22] */
/* ITEM {  791u,   147u, 1u } afrMap[23] */
/* ITEM {  792u,   147u, 1u } afrMap[24] */
/* ITEM {  793u,   147u, 1u } afrMap[25] */
/* ITEM {  794u,   147u, 1u } afrMap[26] */
/* ITEM {  795u,   147u, 1u } afrMap[27] */
/* ITEM {  796u,   147u, 1u } afrMap[28] */
/* ITEM {  797u,   147u, 1u } afrMap[29] */
/* ITEM {  798u,   147u, 1u } afrMap[30] */
/* ITEM {  799u,   147u, 1u } afrMap[31] */
/* ITEM {  800u,   147u, 1u } afrMap[32] */
/* ITEM {  801u,   147u, 1u } afrMap[33] */
/* ITEM {  802u,   147u, 1u } afrMap[34] */
/* ITEM {  803u,   147u, 1u } afrMap[35] */
/* ITEM {  804u,   147u, 1u } afrMap[36] */
/* ITEM {  805u,   147u, 1u } afrMap[37] */
/* ITEM {  806u,   147u, 1u } afrMap[38] */
/* ITEM {  807u,   147u, 1u } afrMap[39] */
/* ITEM {  808u,   147u, 1u } afrMap[40] */
/* ITEM {  809u,   147u, 1u } afrMap[41] */
/* ITEM {  810u,   147u, 1u } afrMap[42] */
/* ITEM {  811u,   147u, 1u } afrMap[43] */
/* ITEM {  812u,   147u, 1u } afrMap[44] */
/* ITEM {  813u,   147u, 1u } afrMap[45] */
/* ITEM {  814u,   147u, 1u } afrMap[46] */
/* ITEM {  815u,   147u, 1u } afrMap[47] */
/* ITEM {  816u,   147u, 1u } afrMap[48] */
/* ITEM {  817u,   147u, 1u } afrMap[49] */
/* ITEM {  818u,   147u, 1u } afrMap[50] */
/* ITEM {  819u,   147u, 1u } afrMap[51] */
/* ITEM {  820u,   147u, 1u } afrMap[52] */
/* ITEM {  821u,   147u, 1u } afrMap[53] */
/* ITEM {  822u,   147u, 1u } afrMap[54] */
/* ITEM {  823u,   147u, 1u } afrMap[55] */
/* ITEM {  824u,   147u, 1u } afrMap[56] */
/* ITEM {  825u,   147u, 1u } afrMap[57] */
/* ITEM {  826u,   147u, 1u } afrMap[58] */
/* ITEM {  827u,   147u, 1u } afrMap[59] */
/* ITEM {  828u,   147u, 1u } afrMap[60] */
/* ITEM {  829u,   147u, 1u } afrMap[61] */
/* ITEM {  830u,   147u, 1u } afrMap[62] */
/* ITEM {  831u,   147u, 1u } afrMap[63] */
/* ITEM {  832u,   147u, 1u } afrMap[64] */
/* ITEM {  833u,   147u, 1u } afrMap[65] */
/* ITEM {  834u,   147u, 1u } afrMap[66] */
/* ITEM {  835u,   147u, 1u } afrMap[67] */
/* ITEM {  836u,   147u, 1u } afrMap[68] */
/* ITEM {  837u,   147u, 1u } afrMap[69] */
/* ITEM {  838u,   147u, 1u } afrMap[70] */
/* ITEM {  839u,   147u, 1u } afrMap[71] */
/* ITEM {  840u,   147u, 1u } afrMap[72] */
/* ITEM {  841u,   147u, 1u } afrMap[73] */
/* ITEM {  842u,   147u, 1u } afrMap[74] */
/* ITEM {  843u,   147u, 1u } afrMap[75] */
/* ITEM {  844u,   147u, 1u } afrMap[76] */
/* ITEM {  845u,   147u, 1u } afrMap[77] */
/* ITEM {  846u,   147u, 1u } afrMap[78] */
/* ITEM {  847u,   147u, 1u } afrMap[79] */
/* ITEM {  848u,   147u, 1u } afrMap[80] */
/* ITEM {  849u,   147u, 1u } afrMap[81] */
/* ITEM {  850u,   147u, 1u } afrMap[82] */
/* ITEM {  851u,   147u, 1u } afrMap[83] */
/* ITEM {  852u,   147u, 1u } afrMap[84] */
/* ITEM {  853u,   147u, 1u } afrMap[85] */
/* ITEM {  854u,   147u, 1u } afrMap[86] */
/* ITEM {  855u,   147u, 1u } afrMap[87] */
/* ITEM {  856u,   147u, 1u } afrMap[88] */
/* ITEM {  857u,   147u, 1u } afrMap[89] */
/* ITEM {  858u,   147u, 1u } afrMap[90] */
/* ITEM {  859u,   147u, 1u } afrMap[91] */
/* ITEM {  860u,   147u, 1u } afrMap[92] */
/* ITEM {  861u,   147u, 1u } afrMap[93] */
/* ITEM {  862u,   147u, 1u } afrMap[94] */
/* ITEM {  863u,   147u, 1u } afrMap[95] */
/* ITEM {  864u,   147u, 1u } afrMap[96] */
/* ITEM {  865u,   147u, 1u } afrMap[97] */
/* ITEM {  866u,   147u, 1u } afrMap[98] */
/* ITEM {  867u,   147u, 1u } afrMap[99] */
/* ITEM {  868u,   147u, 1u } afrMap[100] */
/* ITEM {  869u,   147u, 1u } afrMap[101] */
/* ITEM {  870u,   147u, 1u } afrMap[102] */
/* ITEM {  871u,   147u, 1u } afrMap[103] */
/* ITEM {  872u,   147u, 1u } afrMap[104] */
/* ITEM {  873u,   147u, 1u } afrMap[105] */
/* ITEM {  874u,   147u, 1u } afrMap[106] */
/* ITEM {  875u,   147u, 1u } afrMap[107] */
/* ITEM {  876u,   147u, 1u } afrMap[108] */
/* ITEM {  877u,   147u, 1u } afrMap[109] */
/* ITEM {  878u,   147u, 1u } afrMap[110] */
/* ITEM {  879u,   147u, 1u } afrMap[111] */
/* ITEM {  880u,   147u, 1u } afrMap[112] */
/* ITEM {  881u,   147u, 1u } afrMap[113] */
/* ITEM {  882u,   147u, 1u } afrMap[114] */
/* ITEM {  883u,   147u, 1u } afrMap[115] */
/* ITEM {  884u,   147u, 1u } afrMap[116] */
/* ITEM {  885u,   147u, 1u } afrMap[117] */
/* ITEM {  886u,   147u, 1u } afrMap[118] */
/* ITEM {  887u,   147u, 1u } afrMap[119] */
/* ITEM {  888u,   147u, 1u } afrMap[120] */
/* ITEM {  889u,   147u, 1u } afrMap[121] */
/* ITEM {  890u,   147u, 1u } afrMap[122] */
/* ITEM {  891u,   147u, 1u } afrMap[123] */
/* ITEM {  892u,   147u, 1u } afrMap[124] */
/* ITEM {  893u,   147u, 1u } afrMap[125] */
/* ITEM {  894u,   147u, 1u } afrMap[126] */
/* ITEM {  895u,   147u, 1u } afrMap[127] */
/* ITEM {  896u,   147u, 1u } afrMap[128] */
/* ITEM {  897u,   147u, 1u } afrMap[129] */
/* ITEM {  898u,   147u, 1u } afrMap[130] */
/* ITEM {  899u,   147u, 1u } afrMap[131] */
/* ITEM {  900u,   147u, 1u } afrMap[132] */
/* ITEM {  901u,   147u, 1u } afrMap[133] */
/* ITEM {  902u,   147u, 1u } afrMap[134] */
/* ITEM {  903u,   147u, 1u } afrMap[135] */
/* ITEM {  904u,   147u, 1u } afrMap[136] */
/* ITEM {  905u,   147u, 1u } afrMap[137] */
/* ITEM {  906u,   147u, 1u } afrMap[138] */
/* ITEM {  907u,   147u, 1u } afrMap[139] */
/* ITEM {  908u,   147u, 1u } afrMap[140] */
/* ITEM {  909u,   147u, 1u } afrMap[141] */
/* ITEM {  910u,   147u, 1u } afrMap[142] */
/* ITEM {  911u,   147u, 1u } afrMap[143] */
/* ITEM {  912u,   147u, 1u } afrMap[144] */
/* ITEM {  913u,   147u, 1u } afrMap[145] */
/* ITEM {  914u,   140u, 1u } afrMap[146] */
/* ITEM {  915u,   140u, 1u } afrMap[147] */
/* ITEM {  916u,   140u, 1u } afrMap[148] */
/* ITEM {  917u,   140u, 1u } afrMap[149] */
/* ITEM {  918u,   140u, 1u } afrMap[150] */
/* ITEM {  919u,   140u, 1u } afrMap[151] */
/* ITEM {  920u,   140u, 1u } afrMap[152] */
/* ITEM {  921u,   140u, 1u } afrMap[153] */
/* ITEM {  922u,   140u, 1u } afrMap[154] */
/* ITEM {  923u,   140u, 1u } afrMap[155] */
/* ITEM {  924u,   140u, 1u } afrMap[156] */
/* ITEM {  925u,   140u, 1u } afrMap[157] */
/* ITEM {  926u,   140u, 1u } afrMap[158] */
/* ITEM {  927u,   140u, 1u } afrMap[159] */
/* ITEM {  928u,   147u, 1u } afrMap[160] */
/* ITEM {  929u,   147u, 1u } afrMap[161] */
/* ITEM {  930u,   135u, 1u } afrMap[162] */
/* ITEM {  931u,   135u, 1u } afrMap[163] */
/* ITEM {  932u,   135u, 1u } afrMap[164] */
/* ITEM {  933u,   135u, 1u } afrMap[165] */
/* ITEM {  934u,   135u, 1u } afrMap[166] */
/* ITEM {  935u,   135u, 1u } afrMap[167] */
/* ITEM {  936u,   135u, 1u } afrMap[168] */
/* ITEM {  937u,   135u, 1u } afrMap[169] */
/* ITEM {  938u,   135u, 1u } afrMap[170] */
/* ITEM {  939u,   135u, 1u } afrMap[171] */
/* ITEM {  940u,   135u, 1u } afrMap[172] */
/* ITEM {  941u,   135u, 1u } afrMap[173] */
/* ITEM {  942u,   135u, 1u } afrMap[174] */
/* ITEM {  943u,   135u, 1u } afrMap[175] */
/* ITEM {  944u,   147u, 1u } afrMap[176] */
/* ITEM {  945u,   147u, 1u } afrMap[177] */
/* ITEM {  946u,   132u, 1u } afrMap[178] */
/* ITEM {  947u,   132u, 1u } afrMap[179] */
/* ITEM {  948u,   132u, 1u } afrMap[180] */
/* ITEM {  949u,   132u, 1u } afrMap[181] */
/* ITEM {  950u,   132u, 1u } afrMap[182] */
/* ITEM {  951u,   132u, 1u } afrMap[183] */
/* ITEM {  952u,   132u, 1u } afrMap[184] */
/* ITEM {  953u,   132u, 1u } afrMap[185] */
/* ITEM {  954u,   132u, 1u } afrMap[186] */
/* ITEM {  955u,   132u, 1u } afrMap[187] */
/* ITEM {  956u,   132u, 1u } afrMap[188] */
/* ITEM {  957u,   132u, 1u } afrMap[189] */
/* ITEM {  958u,   132u, 1u } afrMap[190] */
/* ITEM {  959u,   132u, 1u } afrMap[191] */
/* ITEM {  960u,   147u, 1u } afrMap[192] */
/* ITEM {  961u,   147u, 1u } afrMap[193] */
/* ITEM {  962u,   129u, 1u } afrMap[194] */
/* ITEM {  963u,   129u, 1u } afrMap[195] */
/* ITEM {  964u,   129u, 1u } afrMap[196] */
/* ITEM {  965u,   129u, 1u } afrMap[197] */
/* ITEM {  966u,   129u, 1u } afrMap[198] */
/* ITEM {  967u,   129u, 1u } afrMap[199] */
/* ITEM {  968u,   129u, 1u } afrMap[200] */
/* ITEM {  969u,   129u, 1u } afrMap[201] */
/* ITEM {  970u,   129u, 1u } afrMap[202] */
/* ITEM {  971u,   129u, 1u } afrMap[203] */
/* ITEM {  972u,   129u, 1u } afrMap[204] */
/* ITEM {  973u,   129u, 1u } afrMap[205] */
/* ITEM {  974u,   129u, 1u } afrMap[206] */
/* ITEM {  975u,   129u, 1u } afrMap[207] */
/* ITEM {  976u,   140u, 1u } afrMap[208] */
/* ITEM {  977u,   140u, 1u } afrMap[209] */
/* ITEM {  978u,   129u, 1u } afrMap[210] */
/* ITEM {  979u,   129u, 1u } afrMap[211] */
/* ITEM {  980u,   129u, 1u } afrMap[212] */
/* ITEM {  981u,   129u, 1u } afrMap[213] */
/* ITEM {  982u,   121u, 1u } afrMap[214] */
/* ITEM {  983u,   121u, 1u } afrMap[215] */
/* ITEM {  984u,   121u, 1u } afrMap[216] */
/* ITEM {  985u,   121u, 1u } afrMap[217] */
/* ITEM {  986u,   121u, 1u } afrMap[218] */
/* ITEM {  987u,   121u, 1u } afrMap[219] */
/* ITEM {  988u,   121u, 1u } afrMap[220] */
/* ITEM {  989u,   121u, 1u } afrMap[221] */
/* ITEM {  990u,   121u, 1u } afrMap[222] */
/* ITEM {  991u,   121u, 1u } afrMap[223] */
/* ITEM {  992u,   140u, 1u } afrMap[224] */
/* ITEM {  993u,   140u, 1u } afrMap[225] */
/* ITEM {  994u,   129u, 1u } afrMap[226] */
/* ITEM {  995u,   129u, 1u } afrMap[227] */
/* ITEM {  996u,   129u, 1u } afrMap[228] */
/* ITEM {  997u,   129u, 1u } afrMap[229] */
/* ITEM {  998u,   121u, 1u } afrMap[230] */
/* ITEM {  999u,   121u, 1u } afrMap[231] */
/* ITEM { 1000u,   121u, 1u } afrMap[232] */
/* ITEM { 1001u,   121u, 1u } afrMap[233] */
/* ITEM { 1002u,   121u, 1u } afrMap[234] */
/* ITEM { 1003u,   121u, 1u } afrMap[235] */
/* ITEM { 1004u,   121u, 1u } afrMap[236] */
/* ITEM { 1005u,   121u, 1u } afrMap[237] */
/* ITEM { 1006u,   121u, 1u } afrMap[238] */
/* ITEM { 1007u,   121u, 1u } afrMap[239] */
/* ITEM { 1008u,   140u, 1u } afrMap[240] */
/* ITEM { 1009u,   140u, 1u } afrMap[241] */
/* ITEM { 1010u,   129u, 1u } afrMap[242] */
/* ITEM { 1011u,   129u, 1u } afrMap[243] */
/* ITEM { 1012u,   129u, 1u } afrMap[244] */
/* ITEM { 1013u,   129u, 1u } afrMap[245] */
/* ITEM { 1014u,   121u, 1u } afrMap[246] */
/* ITEM { 1015u,   121u, 1u } afrMap[247] */
/* ITEM { 1016u,   121u, 1u } afrMap[248] */
/* ITEM { 1017u,   121u, 1u } afrMap[249] */
/* ITEM { 1018u,   121u, 1u } afrMap[250] */
/* ITEM { 1019u,   121u, 1u } afrMap[251] */
/* ITEM { 1020u,   121u, 1u } afrMap[252] */
/* ITEM { 1021u,   121u, 1u } afrMap[253] */
/* ITEM { 1022u,   121u, 1u } afrMap[254] */
/* ITEM { 1023u,   121u, 1u } afrMap[255] */
/* ITEM { 1024u,  9700u, 2u } cltEnrAx[0] */
/* ITEM { 1026u,  9800u, 2u } cltEnrAx[1] */
/* ITEM { 1028u,  9900u, 2u } cltEnrAx[2] */
/* ITEM { 1030u, 10000u, 2u } cltEnrAx[3] */
/* ITEM { 1032u, 10100u, 2u } cltEnrAx[4] */
/* ITEM { 1034u, 10200u, 2u } cltEnrAx[5] */
/* ITEM { 1036u, 10300u, 2u } cltEnrAx[6] */
/* ITEM { 1038u, 10400u, 2u } cltEnrAx[7] */
/* ITEM { 1040u, 10500u, 2u } cltEnrAx[8] */
/* ITEM { 1042u, 10600u, 2u } cltEnrAx[9] */
/* ITEM { 1044u, 10700u, 2u } cltEnrAx[10] */
/* ITEM { 1046u, 10800u, 2u } cltEnrAx[11] */
/* ITEM { 1048u, 10900u, 2u } cltEnrAx[12] */
/* ITEM { 1050u, 11000u, 2u } cltEnrAx[13] */
/* ITEM { 1052u, 11100u, 2u } cltEnrAx[14] */
/* ITEM { 1054u, 11200u, 2u } cltEnrAx[15] */
/* ITEM { 1056u,   159u, 1u } cltEnrVal[0] */
/* ITEM { 1057u,   145u, 1u } cltEnrVal[1] */
/* ITEM { 1058u,   133u, 1u } cltEnrVal[2] */
/* ITEM { 1059u,   127u, 1u } cltEnrVal[3] */
/* ITEM { 1060u,   125u, 1u } cltEnrVal[4] */
/* ITEM { 1061u,   125u, 1u } cltEnrVal[5] */
/* ITEM { 1062u,   123u, 1u } cltEnrVal[6] */
/* ITEM { 1063u,   123u, 1u } cltEnrVal[7] */
/* ITEM { 1064u,   120u, 1u } cltEnrVal[8] */
/* ITEM { 1065u,   118u, 1u } cltEnrVal[9] */
/* ITEM { 1066u,   116u, 1u } cltEnrVal[10] */
/* ITEM { 1067u,   110u, 1u } cltEnrVal[11] */
/* ITEM { 1068u,   100u, 1u } cltEnrVal[12] */
/* ITEM { 1069u,   100u, 1u } cltEnrVal[13] */
/* ITEM { 1070u,   100u, 1u } cltEnrVal[14] */
/* ITEM { 1071u,   100u, 1u } cltEnrVal[15] */
/* ITEM { 2732u,     1u, 1u } transEnable */
/* ITEM { 2736u,    70u, 1u } wwXPct[0] */
/* ITEM { 2737u,    70u, 1u } wwXPct[1] */
/* ITEM { 2738u,    70u, 1u } wwXPct[2] */
/* ITEM { 2739u,    69u, 1u } wwXPct[3] */
/* ITEM { 2740u,    68u, 1u } wwXPct[4] */
/* ITEM { 2741u,    67u, 1u } wwXPct[5] */
/* ITEM { 2742u,    66u, 1u } wwXPct[6] */
/* ITEM { 2743u,    65u, 1u } wwXPct[7] */
/* ITEM { 2744u,    64u, 1u } wwXPct[8] */
/* ITEM { 2745u,    63u, 1u } wwXPct[9] */
/* ITEM { 2746u,    62u, 1u } wwXPct[10] */
/* ITEM { 2747u,    60u, 1u } wwXPct[11] */
/* ITEM { 2748u,    60u, 1u } wwXPct[12] */
/* ITEM { 2749u,    60u, 1u } wwXPct[13] */
/* ITEM { 2750u,    60u, 1u } wwXPct[14] */
/* ITEM { 2751u,    60u, 1u } wwXPct[15] */
/* ITEM { 2752u,   100u, 1u } wwTau[0] */
/* ITEM { 2753u,    85u, 1u } wwTau[1] */
/* ITEM { 2754u,    70u, 1u } wwTau[2] */
/* ITEM { 2755u,    60u, 1u } wwTau[3] */
/* ITEM { 2756u,    50u, 1u } wwTau[4] */
/* ITEM { 2757u,    40u, 1u } wwTau[5] */
/* ITEM { 2758u,    32u, 1u } wwTau[6] */
/* ITEM { 2759u,    26u, 1u } wwTau[7] */
/* ITEM { 2760u,    22u, 1u } wwTau[8] */
/* ITEM { 2761u,    19u, 1u } wwTau[9] */
/* ITEM { 2762u,    17u, 1u } wwTau[10] */
/* ITEM { 2763u,    15u, 1u } wwTau[11] */
/* ITEM { 2764u,    15u, 1u } wwTau[12] */
/* ITEM { 2765u,    15u, 1u } wwTau[13] */
/* ITEM { 2766u,    15u, 1u } wwTau[14] */
/* ITEM { 2767u,    15u, 1u } wwTau[15] */
/* ITEM { 2768u,    45u, 1u } asPct[0] */
/* ITEM { 2769u,    40u, 1u } asPct[1] */
/* ITEM { 2770u,    35u, 1u } asPct[2] */
/* ITEM { 2771u,    30u, 1u } asPct[3] */
/* ITEM { 2772u,    28u, 1u } asPct[4] */
/* ITEM { 2773u,    19u, 1u } asPct[5] */
/* ITEM { 2774u,    13u, 1u } asPct[6] */
/* ITEM { 2775u,     9u, 1u } asPct[7] */
/* ITEM { 2776u,     9u, 1u } asPct[8] */
/* ITEM { 2777u,     6u, 1u } asPct[9] */
/* ITEM { 2778u,     4u, 1u } asPct[10] */
/* ITEM { 2779u,     3u, 1u } asPct[11] */
/* ITEM { 2780u,     3u, 1u } asPct[12] */
/* ITEM { 2781u,     3u, 1u } asPct[13] */
/* ITEM { 2782u,     3u, 1u } asPct[14] */
/* ITEM { 2783u,     3u, 1u } asPct[15] */
/* ITEM { 2734u, 15000u, 2u } asDecayMs */
/* ITEM { 2784u,     0u, 2u } ignCltCorr[0] */
/* ITEM { 2786u,     0u, 2u } ignCltCorr[1] */
/* ITEM { 2788u,     0u, 2u } ignCltCorr[2] */
/* ITEM { 2790u,     0u, 2u } ignCltCorr[3] */
/* ITEM { 2792u,     0u, 2u } ignCltCorr[4] */
/* ITEM { 2794u,     0u, 2u } ignCltCorr[5] */
/* ITEM { 2796u,     0u, 2u } ignCltCorr[6] */
/* ITEM { 2798u,     0u, 2u } ignCltCorr[7] */
/* ITEM { 2800u,     0u, 2u } ignCltCorr[8] */
/* ITEM { 2802u,     0u, 2u } ignCltCorr[9] */
/* ITEM { 2804u,     0u, 2u } ignCltCorr[10] */
/* ITEM { 2806u,     0u, 2u } ignCltCorr[11] */
/* ITEM { 2808u,     0u, 2u } ignCltCorr[12] */
/* ITEM { 2810u,     0u, 2u } ignCltCorr[13] */
/* ITEM { 2812u,     0u, 2u } ignCltCorr[14] */
/* ITEM { 2814u,     0u, 2u } ignCltCorr[15] */
/* ITEM { 2816u,  9800u, 2u } ignIatAx[0] */
/* ITEM { 2818u, 10000u, 2u } ignIatAx[1] */
/* ITEM { 2820u, 10200u, 2u } ignIatAx[2] */
/* ITEM { 2822u, 10400u, 2u } ignIatAx[3] */
/* ITEM { 2824u, 10600u, 2u } ignIatAx[4] */
/* ITEM { 2826u, 10800u, 2u } ignIatAx[5] */
/* ITEM { 2828u, 11000u, 2u } ignIatAx[6] */
/* ITEM { 2830u, 11200u, 2u } ignIatAx[7] */
/* ITEM { 2832u,     0u, 2u } ignIatCorr[0] */
/* ITEM { 2834u,     0u, 2u } ignIatCorr[1] */
/* ITEM { 2836u,     0u, 2u } ignIatCorr[2] */
/* ITEM { 2838u,     0u, 2u } ignIatCorr[3] */
/* ITEM { 2840u, 65521u, 2u } ignIatCorr[4] = -15 */
/* ITEM { 2842u, 65506u, 2u } ignIatCorr[5] = -30 */
/* ITEM { 2844u, 65486u, 2u } ignIatCorr[6] = -50 */
/* ITEM { 2846u, 65476u, 2u } ignIatCorr[7] = -60 */
/* ITEM { 2848u,     1u, 1u } idleTimingEnable */
/* ITEM { 2850u,    40u, 2u } idleTimingKp */
/* ITEM { 2852u, 65436u, 2u } idleTimingMinX10 = -100 */
/* ITEM { 2854u,   100u, 2u } idleTimingMaxX10 */
/* ITEM { 2856u,  1000u, 2u } idleTimingSoftMs */
/* ITEM { 2858u,    15u, 2u } idleDashX10 */
/* ITEM { 2860u,  2000u, 2u } idleDashHoldMs */
/* ITEM { 2862u,  3000u, 2u } idleDashDecayMs */
/* ITEM { 2716u,  3000u, 2u } etbLimpRpm */
/* ITEM { 2592u,    37u, 1u } pinTacho */
/* ITEM { 2865u,    47u, 1u } pinMil */
/* ITEM { 2864u,     1u, 1u } celEnable */
/* ITEM { 2866u,     1u, 1u } celTestEnable */
/* ITEM { 2868u,  3000u, 2u } celTestOnMs */
/* ITEM { 2870u,  1000u, 2u } celTestGapMs */
/* ITEM { 2976u,     0u, 1u } vvtMode[0] */
/* ITEM { 2977u,     0u, 1u } vvtMode[1] */
/* ITEM { 2594u,   115u, 1u } pinCam1Sol */
/* ITEM { 2980u,   250u, 2u } vvtFreqHz */
/* ITEM { 2872u,     1u, 1u } knockMode */
/* ITEM { 2975u,   100u, 1u } knockDiagN */
/* ITEM { 2974u,    48u, 1u } knockSafeQ */
/* ITEM { 2973u,    51u, 1u } knockMaxQ */
/* ITEM { 2972u,    12u, 1u } knockStepQ */
/* ITEM { 2971u,     0u, 1u } knockStopN */
/* ITEM { 2970u,    20u, 1u } knockLearn */
/* ITEM { 2968u,  1000u, 2u } knockRefMax */
/* ITEM { 2966u,     5u, 2u } knockRefMin */
/* ITEM { 2964u,  1500u, 2u } knockDiagRpm */
/* ITEM { 2962u,  1000u, 2u } knockReapplyMs */
/* ITEM { 2960u,   204u, 2u } knockRefInit */
/* ITEM { 2958u, 10390u, 2u } knockCltMin */
/* ITEM { 2956u,   400u, 2u } knockRpmMin */
/* ITEM { 2955u,    31u, 1u } knockLoadMin */
/* ITEM { 2954u,     4u, 1u } knockTpDyn */
/* ITEM { 2953u,    16u, 1u } knockTp */
/* ITEM { 2952u,    18u, 1u } knockKefDyn */
/* ITEM { 2946u,    50u, 1u } knockKef[0] */
/* ITEM { 2947u,    50u, 1u } knockKef[1] */
/* ITEM { 2948u,    46u, 1u } knockKef[2] */
/* ITEM { 2949u,    40u, 1u } knockKef[3] */
/* ITEM { 2950u,    36u, 1u } knockKef[4] */
/* ITEM { 2951u,    34u, 1u } knockKef[5] */
/* ITEM { 2938u,    20u, 1u } knockKefRpm[0] */
/* ITEM { 2939u,    40u, 1u } knockKefRpm[1] */
/* ITEM { 2940u,    60u, 1u } knockKefRpm[2] */
/* ITEM { 2941u,    80u, 1u } knockKefRpm[3] */
/* ITEM { 2942u,   100u, 1u } knockKefRpm[4] */
/* ITEM { 2943u,   120u, 1u } knockKefRpm[5] */
/* ITEM { 2926u,    36u, 1u } knockWinLen[0] */
/* ITEM { 2927u,    36u, 1u } knockWinLen[1] */
/* ITEM { 2928u,    37u, 1u } knockWinLen[2] */
/* ITEM { 2929u,    44u, 1u } knockWinLen[3] */
/* ITEM { 2930u,    48u, 1u } knockWinLen[4] */
/* ITEM { 2931u,    53u, 1u } knockWinLen[5] */
/* ITEM { 2932u,    55u, 1u } knockWinLen[6] */
/* ITEM { 2933u,    55u, 1u } knockWinLen[7] */
/* ITEM { 2894u,    16u, 1u } knockWinStart[0] */
/* ITEM { 2895u,    26u, 1u } knockWinStart[1] */
/* ITEM { 2896u,    22u, 1u } knockWinStart[2] */
/* ITEM { 2897u,    23u, 1u } knockWinStart[3] */
/* ITEM { 2898u,    26u, 1u } knockWinStart[4] */
/* ITEM { 2899u,    27u, 1u } knockWinStart[5] */
/* ITEM { 2900u,    24u, 1u } knockWinStart[6] */
/* ITEM { 2901u,    24u, 1u } knockWinStart[7] */
/* ITEM { 2902u,    16u, 1u } knockWinStart[8] */
/* ITEM { 2903u,    26u, 1u } knockWinStart[9] */
/* ITEM { 2904u,    22u, 1u } knockWinStart[10] */
/* ITEM { 2905u,    23u, 1u } knockWinStart[11] */
/* ITEM { 2906u,    26u, 1u } knockWinStart[12] */
/* ITEM { 2907u,    27u, 1u } knockWinStart[13] */
/* ITEM { 2908u,    24u, 1u } knockWinStart[14] */
/* ITEM { 2909u,    24u, 1u } knockWinStart[15] */
/* ITEM { 2910u,    16u, 1u } knockWinStart[16] */
/* ITEM { 2911u,    26u, 1u } knockWinStart[17] */
/* ITEM { 2912u,    22u, 1u } knockWinStart[18] */
/* ITEM { 2913u,    23u, 1u } knockWinStart[19] */
/* ITEM { 2914u,    26u, 1u } knockWinStart[20] */
/* ITEM { 2915u,    27u, 1u } knockWinStart[21] */
/* ITEM { 2916u,    24u, 1u } knockWinStart[22] */
/* ITEM { 2917u,    24u, 1u } knockWinStart[23] */
/* ITEM { 2918u,    16u, 1u } knockWinStart[24] */
/* ITEM { 2919u,    26u, 1u } knockWinStart[25] */
/* ITEM { 2920u,    22u, 1u } knockWinStart[26] */
/* ITEM { 2921u,    23u, 1u } knockWinStart[27] */
/* ITEM { 2922u,    26u, 1u } knockWinStart[28] */
/* ITEM { 2923u,    27u, 1u } knockWinStart[29] */
/* ITEM { 2924u,    24u, 1u } knockWinStart[30] */
/* ITEM { 2925u,    24u, 1u } knockWinStart[31] */
/* ITEM { 2934u,    25u, 1u } knockWinLoadAx[0] */
/* ITEM { 2935u,    38u, 1u } knockWinLoadAx[1] */
/* ITEM { 2936u,    50u, 1u } knockWinLoadAx[2] */
/* ITEM { 2937u,    65u, 1u } knockWinLoadAx[3] */
/* ITEM { 2886u,    16u, 1u } knockRpmAx[0] */
/* ITEM { 2887u,    32u, 1u } knockRpmAx[1] */
/* ITEM { 2888u,    48u, 1u } knockRpmAx[2] */
/* ITEM { 2889u,    64u, 1u } knockRpmAx[3] */
/* ITEM { 2890u,    80u, 1u } knockRpmAx[4] */
/* ITEM { 2891u,    96u, 1u } knockRpmAx[5] */
/* ITEM { 2892u,   112u, 1u } knockRpmAx[6] */
/* ITEM { 2893u,   128u, 1u } knockRpmAx[7] */
/* ITEM { 2878u,     1u, 1u } knockSensor[0] */
/* ITEM { 2879u,     1u, 1u } knockSensor[1] */
/* ITEM { 2880u,     0u, 1u } knockSensor[2] */
/* ITEM { 2881u,     0u, 1u } knockSensor[3] */
/* ITEM { 2882u,     0u, 1u } knockSensor[4] */
/* ITEM { 2883u,     0u, 1u } knockSensor[5] */
/* ITEM { 2884u,     0u, 1u } knockSensor[6] */
/* ITEM { 2885u,     0u, 1u } knockSensor[7] */
/* ITEM { 2874u,     2u, 1u } knockGain[0] */
/* ITEM { 2875u,     2u, 1u } knockGain[1] */
/* ITEM { 2876u,     2u, 1u } knockGain[2] */
/* ITEM { 2877u,     2u, 1u } knockGain[3] */
/* ITEM { 2873u,     7u, 1u } knockBand */
/* ITEM { 1626u,   500u, 2u } pedalRpmAx[0] */
/* ITEM { 1628u,   950u, 2u } pedalRpmAx[1] */
/* ITEM { 1630u,  1400u, 2u } pedalRpmAx[2] */
/* ITEM { 1632u,  1850u, 2u } pedalRpmAx[3] */
/* ITEM { 1634u,  2300u, 2u } pedalRpmAx[4] */
/* ITEM { 1636u,  2750u, 2u } pedalRpmAx[5] */
/* ITEM { 1638u,  3200u, 2u } pedalRpmAx[6] */
/* ITEM { 1640u,  3650u, 2u } pedalRpmAx[7] */
/* ITEM { 1642u,  4100u, 2u } pedalRpmAx[8] */
/* ITEM { 1644u,  4550u, 2u } pedalRpmAx[9] */
/* ITEM { 1646u,  5000u, 2u } pedalRpmAx[10] */
/* ITEM { 1648u,  5450u, 2u } pedalRpmAx[11] */
/* ITEM { 1650u,  5900u, 2u } pedalRpmAx[12] */
/* ITEM { 1652u,  6350u, 2u } pedalRpmAx[13] */
/* ITEM { 1654u,  6800u, 2u } pedalRpmAx[14] */
/* ITEM { 1656u,  7250u, 2u } pedalRpmAx[15] */
/* ITEM { 1658u,     0u, 2u } pedalAx[0] */
/* ITEM { 1660u,    50u, 2u } pedalAx[1] */
/* ITEM { 1662u,   100u, 2u } pedalAx[2] */
/* ITEM { 1664u,   150u, 2u } pedalAx[3] */
/* ITEM { 1666u,   200u, 2u } pedalAx[4] */
/* ITEM { 1668u,   250u, 2u } pedalAx[5] */
/* ITEM { 1670u,   300u, 2u } pedalAx[6] */
/* ITEM { 1672u,   400u, 2u } pedalAx[7] */
/* ITEM { 1674u,   500u, 2u } pedalAx[8] */
/* ITEM { 1676u,   600u, 2u } pedalAx[9] */
/* ITEM { 1678u,   700u, 2u } pedalAx[10] */
/* ITEM { 1680u,   800u, 2u } pedalAx[11] */
/* ITEM { 1682u,   850u, 2u } pedalAx[12] */
/* ITEM { 1684u,   900u, 2u } pedalAx[13] */
/* ITEM { 1686u,   950u, 2u } pedalAx[14] */
/* ITEM { 1688u,  1000u, 2u } pedalAx[15] */
/* ITEM { 1370u,     0u, 1u } pedalMap[0] */
/* ITEM { 1371u,     0u, 1u } pedalMap[1] */
/* ITEM { 1372u,     0u, 1u } pedalMap[2] */
/* ITEM { 1373u,     0u, 1u } pedalMap[3] */
/* ITEM { 1374u,     0u, 1u } pedalMap[4] */
/* ITEM { 1375u,     0u, 1u } pedalMap[5] */
/* ITEM { 1376u,     0u, 1u } pedalMap[6] */
/* ITEM { 1377u,     0u, 1u } pedalMap[7] */
/* ITEM { 1378u,     0u, 1u } pedalMap[8] */
/* ITEM { 1379u,     0u, 1u } pedalMap[9] */
/* ITEM { 1380u,     0u, 1u } pedalMap[10] */
/* ITEM { 1381u,     0u, 1u } pedalMap[11] */
/* ITEM { 1382u,     0u, 1u } pedalMap[12] */
/* ITEM { 1383u,     0u, 1u } pedalMap[13] */
/* ITEM { 1384u,     0u, 1u } pedalMap[14] */
/* ITEM { 1385u,     0u, 1u } pedalMap[15] */
/* ITEM { 1386u,     4u, 1u } pedalMap[16] */
/* ITEM { 1387u,     4u, 1u } pedalMap[17] */
/* ITEM { 1388u,     4u, 1u } pedalMap[18] */
/* ITEM { 1389u,     4u, 1u } pedalMap[19] */
/* ITEM { 1390u,     4u, 1u } pedalMap[20] */
/* ITEM { 1391u,     4u, 1u } pedalMap[21] */
/* ITEM { 1392u,     4u, 1u } pedalMap[22] */
/* ITEM { 1393u,     4u, 1u } pedalMap[23] */
/* ITEM { 1394u,     4u, 1u } pedalMap[24] */
/* ITEM { 1395u,     4u, 1u } pedalMap[25] */
/* ITEM { 1396u,     4u, 1u } pedalMap[26] */
/* ITEM { 1397u,     4u, 1u } pedalMap[27] */
/* ITEM { 1398u,     4u, 1u } pedalMap[28] */
/* ITEM { 1399u,     4u, 1u } pedalMap[29] */
/* ITEM { 1400u,     4u, 1u } pedalMap[30] */
/* ITEM { 1401u,     4u, 1u } pedalMap[31] */
/* ITEM { 1402u,     7u, 1u } pedalMap[32] */
/* ITEM { 1403u,     7u, 1u } pedalMap[33] */
/* ITEM { 1404u,     7u, 1u } pedalMap[34] */
/* ITEM { 1405u,     7u, 1u } pedalMap[35] */
/* ITEM { 1406u,     7u, 1u } pedalMap[36] */
/* ITEM { 1407u,     7u, 1u } pedalMap[37] */
/* ITEM { 1408u,     7u, 1u } pedalMap[38] */
/* ITEM { 1409u,     7u, 1u } pedalMap[39] */
/* ITEM { 1410u,     7u, 1u } pedalMap[40] */
/* ITEM { 1411u,     7u, 1u } pedalMap[41] */
/* ITEM { 1412u,     7u, 1u } pedalMap[42] */
/* ITEM { 1413u,     7u, 1u } pedalMap[43] */
/* ITEM { 1414u,     7u, 1u } pedalMap[44] */
/* ITEM { 1415u,     7u, 1u } pedalMap[45] */
/* ITEM { 1416u,     7u, 1u } pedalMap[46] */
/* ITEM { 1417u,     7u, 1u } pedalMap[47] */
/* ITEM { 1418u,     8u, 1u } pedalMap[48] */
/* ITEM { 1419u,     8u, 1u } pedalMap[49] */
/* ITEM { 1420u,     8u, 1u } pedalMap[50] */
/* ITEM { 1421u,     8u, 1u } pedalMap[51] */
/* ITEM { 1422u,     8u, 1u } pedalMap[52] */
/* ITEM { 1423u,     8u, 1u } pedalMap[53] */
/* ITEM { 1424u,     8u, 1u } pedalMap[54] */
/* ITEM { 1425u,     8u, 1u } pedalMap[55] */
/* ITEM { 1426u,     8u, 1u } pedalMap[56] */
/* ITEM { 1427u,     8u, 1u } pedalMap[57] */
/* ITEM { 1428u,     8u, 1u } pedalMap[58] */
/* ITEM { 1429u,     8u, 1u } pedalMap[59] */
/* ITEM { 1430u,     8u, 1u } pedalMap[60] */
/* ITEM { 1431u,     8u, 1u } pedalMap[61] */
/* ITEM { 1432u,     8u, 1u } pedalMap[62] */
/* ITEM { 1433u,     8u, 1u } pedalMap[63] */
/* ITEM { 1434u,     9u, 1u } pedalMap[64] */
/* ITEM { 1435u,     9u, 1u } pedalMap[65] */
/* ITEM { 1436u,     9u, 1u } pedalMap[66] */
/* ITEM { 1437u,     9u, 1u } pedalMap[67] */
/* ITEM { 1438u,     9u, 1u } pedalMap[68] */
/* ITEM { 1439u,     9u, 1u } pedalMap[69] */
/* ITEM { 1440u,     9u, 1u } pedalMap[70] */
/* ITEM { 1441u,     9u, 1u } pedalMap[71] */
/* ITEM { 1442u,     9u, 1u } pedalMap[72] */
/* ITEM { 1443u,     9u, 1u } pedalMap[73] */
/* ITEM { 1444u,     9u, 1u } pedalMap[74] */
/* ITEM { 1445u,     9u, 1u } pedalMap[75] */
/* ITEM { 1446u,     9u, 1u } pedalMap[76] */
/* ITEM { 1447u,     9u, 1u } pedalMap[77] */
/* ITEM { 1448u,     9u, 1u } pedalMap[78] */
/* ITEM { 1449u,     9u, 1u } pedalMap[79] */
/* ITEM { 1450u,    11u, 1u } pedalMap[80] */
/* ITEM { 1451u,    11u, 1u } pedalMap[81] */
/* ITEM { 1452u,    11u, 1u } pedalMap[82] */
/* ITEM { 1453u,    11u, 1u } pedalMap[83] */
/* ITEM { 1454u,    11u, 1u } pedalMap[84] */
/* ITEM { 1455u,    11u, 1u } pedalMap[85] */
/* ITEM { 1456u,    11u, 1u } pedalMap[86] */
/* ITEM { 1457u,    11u, 1u } pedalMap[87] */
/* ITEM { 1458u,    11u, 1u } pedalMap[88] */
/* ITEM { 1459u,    11u, 1u } pedalMap[89] */
/* ITEM { 1460u,    11u, 1u } pedalMap[90] */
/* ITEM { 1461u,    11u, 1u } pedalMap[91] */
/* ITEM { 1462u,    11u, 1u } pedalMap[92] */
/* ITEM { 1463u,    11u, 1u } pedalMap[93] */
/* ITEM { 1464u,    11u, 1u } pedalMap[94] */
/* ITEM { 1465u,    11u, 1u } pedalMap[95] */
/* ITEM { 1466u,    13u, 1u } pedalMap[96] */
/* ITEM { 1467u,    13u, 1u } pedalMap[97] */
/* ITEM { 1468u,    13u, 1u } pedalMap[98] */
/* ITEM { 1469u,    13u, 1u } pedalMap[99] */
/* ITEM { 1470u,    13u, 1u } pedalMap[100] */
/* ITEM { 1471u,    13u, 1u } pedalMap[101] */
/* ITEM { 1472u,    13u, 1u } pedalMap[102] */
/* ITEM { 1473u,    13u, 1u } pedalMap[103] */
/* ITEM { 1474u,    13u, 1u } pedalMap[104] */
/* ITEM { 1475u,    13u, 1u } pedalMap[105] */
/* ITEM { 1476u,    13u, 1u } pedalMap[106] */
/* ITEM { 1477u,    13u, 1u } pedalMap[107] */
/* ITEM { 1478u,    13u, 1u } pedalMap[108] */
/* ITEM { 1479u,    13u, 1u } pedalMap[109] */
/* ITEM { 1480u,    13u, 1u } pedalMap[110] */
/* ITEM { 1481u,    13u, 1u } pedalMap[111] */
/* ITEM { 1482u,    19u, 1u } pedalMap[112] */
/* ITEM { 1483u,    19u, 1u } pedalMap[113] */
/* ITEM { 1484u,    19u, 1u } pedalMap[114] */
/* ITEM { 1485u,    19u, 1u } pedalMap[115] */
/* ITEM { 1486u,    19u, 1u } pedalMap[116] */
/* ITEM { 1487u,    19u, 1u } pedalMap[117] */
/* ITEM { 1488u,    19u, 1u } pedalMap[118] */
/* ITEM { 1489u,    19u, 1u } pedalMap[119] */
/* ITEM { 1490u,    19u, 1u } pedalMap[120] */
/* ITEM { 1491u,    19u, 1u } pedalMap[121] */
/* ITEM { 1492u,    19u, 1u } pedalMap[122] */
/* ITEM { 1493u,    19u, 1u } pedalMap[123] */
/* ITEM { 1494u,    19u, 1u } pedalMap[124] */
/* ITEM { 1495u,    19u, 1u } pedalMap[125] */
/* ITEM { 1496u,    19u, 1u } pedalMap[126] */
/* ITEM { 1497u,    19u, 1u } pedalMap[127] */
/* ITEM { 1498u,    28u, 1u } pedalMap[128] */
/* ITEM { 1499u,    28u, 1u } pedalMap[129] */
/* ITEM { 1500u,    28u, 1u } pedalMap[130] */
/* ITEM { 1501u,    28u, 1u } pedalMap[131] */
/* ITEM { 1502u,    28u, 1u } pedalMap[132] */
/* ITEM { 1503u,    28u, 1u } pedalMap[133] */
/* ITEM { 1504u,    28u, 1u } pedalMap[134] */
/* ITEM { 1505u,    28u, 1u } pedalMap[135] */
/* ITEM { 1506u,    28u, 1u } pedalMap[136] */
/* ITEM { 1507u,    28u, 1u } pedalMap[137] */
/* ITEM { 1508u,    28u, 1u } pedalMap[138] */
/* ITEM { 1509u,    28u, 1u } pedalMap[139] */
/* ITEM { 1510u,    28u, 1u } pedalMap[140] */
/* ITEM { 1511u,    28u, 1u } pedalMap[141] */
/* ITEM { 1512u,    28u, 1u } pedalMap[142] */
/* ITEM { 1513u,    28u, 1u } pedalMap[143] */
/* ITEM { 1514u,    40u, 1u } pedalMap[144] */
/* ITEM { 1515u,    40u, 1u } pedalMap[145] */
/* ITEM { 1516u,    40u, 1u } pedalMap[146] */
/* ITEM { 1517u,    40u, 1u } pedalMap[147] */
/* ITEM { 1518u,    40u, 1u } pedalMap[148] */
/* ITEM { 1519u,    40u, 1u } pedalMap[149] */
/* ITEM { 1520u,    40u, 1u } pedalMap[150] */
/* ITEM { 1521u,    40u, 1u } pedalMap[151] */
/* ITEM { 1522u,    40u, 1u } pedalMap[152] */
/* ITEM { 1523u,    40u, 1u } pedalMap[153] */
/* ITEM { 1524u,    40u, 1u } pedalMap[154] */
/* ITEM { 1525u,    40u, 1u } pedalMap[155] */
/* ITEM { 1526u,    40u, 1u } pedalMap[156] */
/* ITEM { 1527u,    40u, 1u } pedalMap[157] */
/* ITEM { 1528u,    40u, 1u } pedalMap[158] */
/* ITEM { 1529u,    40u, 1u } pedalMap[159] */
/* ITEM { 1530u,    74u, 1u } pedalMap[160] */
/* ITEM { 1531u,    74u, 1u } pedalMap[161] */
/* ITEM { 1532u,    74u, 1u } pedalMap[162] */
/* ITEM { 1533u,    74u, 1u } pedalMap[163] */
/* ITEM { 1534u,    74u, 1u } pedalMap[164] */
/* ITEM { 1535u,    74u, 1u } pedalMap[165] */
/* ITEM { 1536u,    74u, 1u } pedalMap[166] */
/* ITEM { 1537u,    74u, 1u } pedalMap[167] */
/* ITEM { 1538u,    74u, 1u } pedalMap[168] */
/* ITEM { 1539u,    74u, 1u } pedalMap[169] */
/* ITEM { 1540u,    74u, 1u } pedalMap[170] */
/* ITEM { 1541u,    74u, 1u } pedalMap[171] */
/* ITEM { 1542u,    74u, 1u } pedalMap[172] */
/* ITEM { 1543u,    74u, 1u } pedalMap[173] */
/* ITEM { 1544u,    74u, 1u } pedalMap[174] */
/* ITEM { 1545u,    74u, 1u } pedalMap[175] */
/* ITEM { 1546u,   140u, 1u } pedalMap[176] */
/* ITEM { 1547u,   140u, 1u } pedalMap[177] */
/* ITEM { 1548u,   140u, 1u } pedalMap[178] */
/* ITEM { 1549u,   140u, 1u } pedalMap[179] */
/* ITEM { 1550u,   140u, 1u } pedalMap[180] */
/* ITEM { 1551u,   140u, 1u } pedalMap[181] */
/* ITEM { 1552u,   140u, 1u } pedalMap[182] */
/* ITEM { 1553u,   140u, 1u } pedalMap[183] */
/* ITEM { 1554u,   140u, 1u } pedalMap[184] */
/* ITEM { 1555u,   140u, 1u } pedalMap[185] */
/* ITEM { 1556u,   140u, 1u } pedalMap[186] */
/* ITEM { 1557u,   140u, 1u } pedalMap[187] */
/* ITEM { 1558u,   140u, 1u } pedalMap[188] */
/* ITEM { 1559u,   140u, 1u } pedalMap[189] */
/* ITEM { 1560u,   140u, 1u } pedalMap[190] */
/* ITEM { 1561u,   140u, 1u } pedalMap[191] */
/* ITEM { 1562u,   153u, 1u } pedalMap[192] */
/* ITEM { 1563u,   153u, 1u } pedalMap[193] */
/* ITEM { 1564u,   153u, 1u } pedalMap[194] */
/* ITEM { 1565u,   153u, 1u } pedalMap[195] */
/* ITEM { 1566u,   153u, 1u } pedalMap[196] */
/* ITEM { 1567u,   153u, 1u } pedalMap[197] */
/* ITEM { 1568u,   153u, 1u } pedalMap[198] */
/* ITEM { 1569u,   153u, 1u } pedalMap[199] */
/* ITEM { 1570u,   153u, 1u } pedalMap[200] */
/* ITEM { 1571u,   153u, 1u } pedalMap[201] */
/* ITEM { 1572u,   153u, 1u } pedalMap[202] */
/* ITEM { 1573u,   153u, 1u } pedalMap[203] */
/* ITEM { 1574u,   153u, 1u } pedalMap[204] */
/* ITEM { 1575u,   153u, 1u } pedalMap[205] */
/* ITEM { 1576u,   153u, 1u } pedalMap[206] */
/* ITEM { 1577u,   153u, 1u } pedalMap[207] */
/* ITEM { 1578u,   167u, 1u } pedalMap[208] */
/* ITEM { 1579u,   167u, 1u } pedalMap[209] */
/* ITEM { 1580u,   167u, 1u } pedalMap[210] */
/* ITEM { 1581u,   167u, 1u } pedalMap[211] */
/* ITEM { 1582u,   167u, 1u } pedalMap[212] */
/* ITEM { 1583u,   167u, 1u } pedalMap[213] */
/* ITEM { 1584u,   167u, 1u } pedalMap[214] */
/* ITEM { 1585u,   167u, 1u } pedalMap[215] */
/* ITEM { 1586u,   167u, 1u } pedalMap[216] */
/* ITEM { 1587u,   167u, 1u } pedalMap[217] */
/* ITEM { 1588u,   167u, 1u } pedalMap[218] */
/* ITEM { 1589u,   167u, 1u } pedalMap[219] */
/* ITEM { 1590u,   167u, 1u } pedalMap[220] */
/* ITEM { 1591u,   167u, 1u } pedalMap[221] */
/* ITEM { 1592u,   167u, 1u } pedalMap[222] */
/* ITEM { 1593u,   167u, 1u } pedalMap[223] */
/* ITEM { 1594u,   183u, 1u } pedalMap[224] */
/* ITEM { 1595u,   183u, 1u } pedalMap[225] */
/* ITEM { 1596u,   183u, 1u } pedalMap[226] */
/* ITEM { 1597u,   183u, 1u } pedalMap[227] */
/* ITEM { 1598u,   183u, 1u } pedalMap[228] */
/* ITEM { 1599u,   183u, 1u } pedalMap[229] */
/* ITEM { 1600u,   183u, 1u } pedalMap[230] */
/* ITEM { 1601u,   183u, 1u } pedalMap[231] */
/* ITEM { 1602u,   183u, 1u } pedalMap[232] */
/* ITEM { 1603u,   183u, 1u } pedalMap[233] */
/* ITEM { 1604u,   183u, 1u } pedalMap[234] */
/* ITEM { 1605u,   183u, 1u } pedalMap[235] */
/* ITEM { 1606u,   183u, 1u } pedalMap[236] */
/* ITEM { 1607u,   183u, 1u } pedalMap[237] */
/* ITEM { 1608u,   183u, 1u } pedalMap[238] */
/* ITEM { 1609u,   183u, 1u } pedalMap[239] */
/* ITEM { 1610u,   200u, 1u } pedalMap[240] */
/* ITEM { 1611u,   200u, 1u } pedalMap[241] */
/* ITEM { 1612u,   200u, 1u } pedalMap[242] */
/* ITEM { 1613u,   200u, 1u } pedalMap[243] */
/* ITEM { 1614u,   200u, 1u } pedalMap[244] */
/* ITEM { 1615u,   200u, 1u } pedalMap[245] */
/* ITEM { 1616u,   200u, 1u } pedalMap[246] */
/* ITEM { 1617u,   200u, 1u } pedalMap[247] */
/* ITEM { 1618u,   200u, 1u } pedalMap[248] */
/* ITEM { 1619u,   200u, 1u } pedalMap[249] */
/* ITEM { 1620u,   200u, 1u } pedalMap[250] */
/* ITEM { 1621u,   200u, 1u } pedalMap[251] */
/* ITEM { 1622u,   200u, 1u } pedalMap[252] */
/* ITEM { 1623u,   200u, 1u } pedalMap[253] */
/* ITEM { 1624u,   200u, 1u } pedalMap[254] */
/* ITEM { 1625u,   200u, 1u } pedalMap[255] */
/* ITEM { 3548u,   100u, 1u } etbIdleRange */
/* ITEM { 2694u,     1u, 1u } camPhaseMode */
/* ITEM { 2695u,     1u, 1u } camPhaseLevel */
/* ITEM { 2696u,  1260u, 2u } camPhaseAngleX10 */
/* ITEM { 2698u,     2u, 1u } camPhaseConfirm */
/* ITEM { 2704u,    10u, 1u } camToothTol */
/* ITEM { 2700u,     3u, 1u } cam1Pattern */
/* ITEM { 2701u,     0u, 1u } cam2Pattern */
/* ITEM { 2684u,   800u, 2u } dbwMaxDutyX10 */
/* ITEM { 2726u,   140u, 2u } dbwFaultDebounceMs */
/* ITEM { 3746u,  2000u, 2u } dbwPwmHz */
/* ITEM { 3748u,    43u, 2u } dbwFrictionX10 */
/* ITEM { 2688u,     2u, 2u } dbwDeadbandX10 */
/* ITEM { 1320u,     1u, 2u } dbwSfMode */
/* ITEM {   50u,  6000u, 2u } revLimit */
/* ITEM { 2583u,    26u, 1u } pinVbat */
/* ITEM { 2681u,     1u, 1u } lambdaHeatPolicy */
/* ITEM { 4429u,     1u, 1u } wallFilmModel */
/* ITEM { 4430u,     0u, 1u } wfLoadAx[0] */
/* ITEM { 4431u,     8u, 1u } wfLoadAx[1] */
/* ITEM { 4432u,    16u, 1u } wfLoadAx[2] */
/* ITEM { 4433u,    24u, 1u } wfLoadAx[3] */
/* ITEM { 4434u,    32u, 1u } wfLoadAx[4] */
/* ITEM { 4435u,    40u, 1u } wfLoadAx[5] */
/* ITEM { 4436u,    56u, 1u } wfLoadAx[6] */
/* ITEM { 4437u,    72u, 1u } wfLoadAx[7] */
/* ITEM { 4438u,    96u, 1u } wfLoadAx[8] */
/* ITEM { 4439u,   128u, 1u } wfLoadAx[9] */
/* ITEM { 4440u,   176u, 1u } wfLoadAx[10] */
/* ITEM { 4441u,   240u, 1u } wfLoadAx[11] */
/* ITEM { 4442u,    21u, 1u } wfFuel[0] */
/* ITEM { 4443u,    22u, 1u } wfFuel[1] */
/* ITEM { 4444u,    24u, 1u } wfFuel[2] */
/* ITEM { 4445u,    29u, 1u } wfFuel[3] */
/* ITEM { 4446u,    38u, 1u } wfFuel[4] */
/* ITEM { 4447u,    47u, 1u } wfFuel[5] */
/* ITEM { 4448u,    66u, 1u } wfFuel[6] */
/* ITEM { 4449u,    82u, 1u } wfFuel[7] */
/* ITEM { 4450u,   103u, 1u } wfFuel[8] */
/* ITEM { 4451u,   127u, 1u } wfFuel[9] */
/* ITEM { 4452u,   153u, 1u } wfFuel[10] */
/* ITEM { 4453u,   180u, 1u } wfFuel[11] */
/* ITEM { 4454u,    97u, 1u } wfAccFactor[0] */
/* ITEM { 4455u,    93u, 1u } wfAccFactor[1] */
/* ITEM { 4456u,    88u, 1u } wfAccFactor[2] */
/* ITEM { 4457u,    83u, 1u } wfAccFactor[3] */
/* ITEM { 4458u,    77u, 1u } wfAccFactor[4] */
/* ITEM { 4459u,    70u, 1u } wfAccFactor[5] */
/* ITEM { 4460u,    63u, 1u } wfAccFactor[6] */
/* ITEM { 4461u,    56u, 1u } wfAccFactor[7] */
/* ITEM { 4462u,    50u, 1u } wfAccFactor[8] */
/* ITEM { 4463u,    43u, 1u } wfAccFactor[9] */
/* ITEM { 4464u,    36u, 1u } wfAccFactor[10] */
/* ITEM { 4465u,    29u, 1u } wfAccFactor[11] */
/* ITEM { 4466u,    23u, 1u } wfAccFactor[12] */
/* ITEM { 4467u,    21u, 1u } wfAccFactor[13] */
/* ITEM { 4468u,    19u, 1u } wfAccFactor[14] */
/* ITEM { 4469u,    19u, 1u } wfAccFactor[15] */
/* ITEM { 4470u,    75u, 1u } wfDecPct */
/* ITEM { 4471u,    44u, 1u } wfFastAcc */
/* ITEM { 4472u,    36u, 1u } wfFastDec */
/* ITEM { 4473u,    25u, 1u } wfFastRelease */
/* ITEM { 4474u,    34u, 1u } wfSlowRelease */
/* ITEM { 4475u,     4u, 1u } wfFastMin */
/* ITEM { 4421u,   100u, 1u } lateShotPct */
/* ITEM { 4422u,    20u, 1u } lateShotMinUs */
/* ITEM { 4476u,    15u, 1u } coastRpm */
/* ITEM { 4477u,     8u, 1u } idleDAirX10 */
/* ITEM { 4478u,    44u, 1u } dfcoResumeLift */
/* ITEM { 4347u,     1u, 1u } canEnable */
/* ITEM { 4348u,     1u, 1u } canVag */
/* ITEM { 4349u,    10u, 1u } canVers */
/* ITEM { 4350u,    34u, 1u } canEngineCode */
/* ITEM { 4351u,    15u, 1u } canGearboxCode */
/* ITEM { 4352u,     4u, 1u } canEngineType */
/* ITEM { 4128u,   400u, 2u } canTorqueNorm */
/* ITEM { 4130u,   230u, 2u } canTorqueMax */
/* ITEM { 4132u,  2000u, 2u } canTorqueMaxRpm */
/* ITEM { 4134u,   780u, 2u } canConsumptionNorm */
/* ITEM { 4354u,     4u, 1u } canEpcSource */
/* ITEM { 4136u,  9600u, 2u } canHotClt */
/* ITEM { 4407u,     0u, 1u } purgeEnable */
/* ITEM { 4176u, 10700u, 2u } purgeCltMin */
/* ITEM { 4409u,    60u, 1u } purgeDelayS */
/* ITEM { 4410u,     5u, 1u } purgeRampS */
/* ITEM { 4408u,    15u, 1u } purgeFreqHz */
/* ITEM { 4411u,    20u, 1u } purgeLoadAx[0] */
/* ITEM { 4412u,    40u, 1u } purgeLoadAx[1] */
/* ITEM { 4413u,    60u, 1u } purgeLoadAx[2] */
/* ITEM { 4414u,    90u, 1u } purgeLoadAx[3] */
/* ITEM { 4415u,    30u, 1u } purgeDuty[0] */
/* ITEM { 4416u,    20u, 1u } purgeDuty[1] */
/* ITEM { 4417u,     8u, 1u } purgeDuty[2] */
/* ITEM { 4418u,     0u, 1u } purgeDuty[3] */
/* ITEM { 4158u,  4131u, 2u } vssPulsesPerKm */
/* ITEM { 4479u,    10u, 1u } knockBoostKpa */
/* ITEM { 4178u,    20u, 1u } etbDevCutPct */
/* ITEM { 4179u,    50u, 1u } etbDevCutTime */
/* ITEM { 4180u,     1u, 1u } etbPairAction */
/* ITEM { 4186u,    10u, 1u } idleIgnKi */
/* ITEM { 4187u,    30u, 1u } idleIgnFade */
/* ITEM { 4188u,    70u, 1u } idleCorrThr */
/* ITEM { 4189u,   100u, 1u } idleCorrPeriod */
/* ITEM { 4190u,    20u, 1u } idleCorrStep */
/* ITEM { 4191u,    15u, 1u } idleCorrMax */
/* ITEM { 4192u,    15u, 1u } idleKickDrop[0] */
/* ITEM { 4193u,    25u, 1u } idleKickDrop[1] */
/* ITEM { 4194u,    35u, 1u } idleKickDrop[2] */
/* ITEM { 4195u,     4u, 1u } idleKickStep[0] */
/* ITEM { 4196u,     6u, 1u } idleKickStep[1] */
/* ITEM { 4197u,     8u, 1u } idleKickStep[2] */
/* ITEM { 4198u,     5u, 1u } idleKickReset */
/* ITEM { 4199u,     1u, 1u } idleAdaptRate */
/* ITEM { 4200u,    20u, 1u } idleAdaptMax */
/* ITEM { 4096u, 10750u, 2u } idleAdaptClt */
/* ITEM { 4201u,     5u, 1u } stallRpm */
/* ITEM { 4202u,     4u, 1u } stallGain */
/* ITEM { 4203u,    15u, 1u } stallMax */
/* ITEM { 4212u,    10u, 1u } crankFuelHold */
/* ITEM { 4213u,    40u, 1u } crankFuelDecay */
/* ITEM { 4214u,    50u, 1u } crankFuelFloor */
/* ITEM { 4215u,     2u, 1u } firstRevsAdd */
/* ITEM { 4216u,    20u, 1u } firstRevsN */
/* ITEM { 4217u,    20u, 1u } aseHold */
/* ITEM { 4218u,     0u, 1u } wuLambdaEnable */
/* ITEM { 4098u,  9800u, 2u } wuLambdaClt[0] */
/* ITEM { 4100u, 10000u, 2u } wuLambdaClt[1] */
/* ITEM { 4102u, 10200u, 2u } wuLambdaClt[2] */
/* ITEM { 4104u, 10400u, 2u } wuLambdaClt[3] */
/* ITEM { 4106u, 10600u, 2u } wuLambdaClt[4] */
/* ITEM { 4108u, 10700u, 2u } wuLambdaClt[5] */
/* ITEM { 4219u,    30u, 1u } wuLambdaVal[0] */
/* ITEM { 4220u,    34u, 1u } wuLambdaVal[1] */
/* ITEM { 4221u,    40u, 1u } wuLambdaVal[2] */
/* ITEM { 4222u,    48u, 1u } wuLambdaVal[3] */
/* ITEM { 4223u,    56u, 1u } wuLambdaVal[4] */
/* ITEM { 4224u,    60u, 1u } wuLambdaVal[5] */
/* ITEM { 4227u,    20u, 1u } dfcoCutTime */
/* ITEM { 4228u,    20u, 1u } dfcoRestoreTime */
/* ITEM { 4229u,    10u, 1u } dfcoRestoreAdd */
/* ITEM { 4230u,    30u, 1u } o2SatLambda */
/* ITEM { 4231u,    10u, 1u } o2SatRecLambda */
/* ITEM { 4232u,    15u, 1u } o2SatRecTime */
/* ITEM { 4233u,    15u, 1u } o2SatTps */
/* ITEM { 4234u,    15u, 1u } stftLeanLock */
/* ITEM { 4235u,     0u, 1u } stftKp[0] */
/* ITEM { 4236u,     0u, 1u } stftKp[1] */
/* ITEM { 4237u,    10u, 1u } stftKp[2] */
/* ITEM { 4238u,    10u, 1u } stftKp[3] */
/* ITEM { 4239u,     0u, 1u } knockAmpEnable */
/* ITEM { 4240u,    20u, 1u } knockAmpRpmAx[0] */
/* ITEM { 4241u,    35u, 1u } knockAmpRpmAx[1] */
/* ITEM { 4242u,    50u, 1u } knockAmpRpmAx[2] */
/* ITEM { 4243u,    65u, 1u } knockAmpRpmAx[3] */
/* ITEM { 4244u,    15u, 1u } knockAmpAx[0] */
/* ITEM { 4245u,    20u, 1u } knockAmpAx[1] */
/* ITEM { 4246u,    30u, 1u } knockAmpAx[2] */
/* ITEM { 4247u,    40u, 1u } knockAmpAx[3] */
/* ITEM { 4248u,     6u, 1u } knockAmpMap[0] */
/* ITEM { 4249u,     6u, 1u } knockAmpMap[1] */
/* ITEM { 4250u,     6u, 1u } knockAmpMap[2] */
/* ITEM { 4251u,     6u, 1u } knockAmpMap[3] */
/* ITEM { 4252u,     8u, 1u } knockAmpMap[4] */
/* ITEM { 4253u,     8u, 1u } knockAmpMap[5] */
/* ITEM { 4254u,     8u, 1u } knockAmpMap[6] */
/* ITEM { 4255u,     8u, 1u } knockAmpMap[7] */
/* ITEM { 4256u,    10u, 1u } knockAmpMap[8] */
/* ITEM { 4257u,    10u, 1u } knockAmpMap[9] */
/* ITEM { 4258u,    10u, 1u } knockAmpMap[10] */
/* ITEM { 4259u,    10u, 1u } knockAmpMap[11] */
/* ITEM { 4260u,    14u, 1u } knockAmpMap[12] */
/* ITEM { 4261u,    14u, 1u } knockAmpMap[13] */
/* ITEM { 4262u,    12u, 1u } knockAmpMap[14] */
/* ITEM { 4263u,    12u, 1u } knockAmpMap[15] */
/* ITEM { 4264u,     0u, 1u } knockAdaptMode */
/* ITEM { 4265u,     2u, 1u } knockAdaptCyl */
/* ITEM { 4266u,    50u, 1u } knockAdaptAttack */
/* ITEM { 4267u,     5u, 1u } knockAdaptDecay */
/* ITEM { 4268u,    24u, 1u } knockAdaptMax */
/* ITEM { 4269u,    20u, 1u } knockAdaptLoadAx[0] */
/* ITEM { 4270u,    40u, 1u } knockAdaptLoadAx[1] */
/* ITEM { 4271u,    60u, 1u } knockAdaptLoadAx[2] */
/* ITEM { 4272u,    80u, 1u } knockAdaptLoadAx[3] */
/* ITEM { 4273u,    20u, 1u } boostIRpmAx[0] */
/* ITEM { 4274u,    30u, 1u } boostIRpmAx[1] */
/* ITEM { 4275u,    40u, 1u } boostIRpmAx[2] */
/* ITEM { 4276u,    50u, 1u } boostIRpmAx[3] */
/* ITEM { 4277u,    60u, 1u } boostIRpmAx[4] */
/* ITEM { 4278u,    70u, 1u } boostIRpmAx[5] */
/* ITEM { 4279u,    20u, 1u } boostIMin[0] */
/* ITEM { 4280u,    20u, 1u } boostIMin[1] */
/* ITEM { 4281u,    20u, 1u } boostIMin[2] */
/* ITEM { 4282u,    20u, 1u } boostIMin[3] */
/* ITEM { 4283u,    20u, 1u } boostIMin[4] */
/* ITEM { 4284u,    20u, 1u } boostIMin[5] */
/* ITEM { 4285u,    30u, 1u } boostIMax[0] */
/* ITEM { 4286u,    30u, 1u } boostIMax[1] */
/* ITEM { 4287u,    30u, 1u } boostIMax[2] */
/* ITEM { 4288u,    25u, 1u } boostIMax[3] */
/* ITEM { 4289u,    25u, 1u } boostIMax[4] */
/* ITEM { 4290u,    25u, 1u } boostIMax[5] */
/* ITEM { 4110u, 10400u, 2u } boostLimIatAx[0] */
/* ITEM { 4112u, 10600u, 2u } boostLimIatAx[1] */
/* ITEM { 4114u, 10800u, 2u } boostLimIatAx[2] */
/* ITEM { 4116u, 11000u, 2u } boostLimIatAx[3] */
/* ITEM { 4291u,   125u, 1u } boostLimIat[0] */
/* ITEM { 4292u,   120u, 1u } boostLimIat[1] */
/* ITEM { 4293u,   100u, 1u } boostLimIat[2] */
/* ITEM { 4294u,    80u, 1u } boostLimIat[3] */
/* ITEM { 4118u, 10000u, 2u } boostLimCltAx[0] */
/* ITEM { 4120u, 10600u, 2u } boostLimCltAx[1] */
/* ITEM { 4122u, 11050u, 2u } boostLimCltAx[2] */
/* ITEM { 4124u, 11150u, 2u } boostLimCltAx[3] */
/* ITEM { 4295u,    85u, 1u } boostLimClt[0] */
/* ITEM { 4296u,   125u, 1u } boostLimClt[1] */
/* ITEM { 4297u,   125u, 1u } boostLimClt[2] */
/* ITEM { 4298u,    80u, 1u } boostLimClt[3] */
/* ITEM { 4299u,     6u, 1u } limpEnable */
/* ITEM { 4300u,    30u, 1u } limpThrottle */
/* ITEM { 4301u,    15u, 1u } limpLean */
/* ITEM { 4302u,    50u, 1u } limpLeanTps */
/* ITEM { 4303u,    20u, 1u } limpLeanTime */
/* ITEM { 4304u,   130u, 1u } limpMap */
/* ITEM { 4305u,    10u, 1u } limpMapTime */
/* ITEM { 4126u, 11150u, 2u } limpClt */
/* ITEM { 4306u,    24u, 1u } limpKnock */
/* ITEM { 4307u,     3u, 1u } limpKnockCyl */
/* ITEM { 4324u,     3u, 1u } dbwSpeedAx[0] */
/* ITEM { 4325u,    10u, 1u } dbwSpeedAx[1] */
/* ITEM { 4326u,    50u, 1u } dbwSpeedAx[2] */
/* ITEM { 4327u,   100u, 1u } dbwSpeedAx[3] */
/* ITEM { 4332u,    10u, 1u } dbwSpeedClose[0] */
/* ITEM { 4333u,    30u, 1u } dbwSpeedClose[1] */
/* ITEM { 4334u,    60u, 1u } dbwSpeedClose[2] */
/* ITEM { 4335u,    60u, 1u } dbwSpeedClose[3] */
/* ITEM { 4336u,     8u, 1u } dbwOverrunRpmAx[0] */
/* ITEM { 4337u,    15u, 1u } dbwOverrunRpmAx[1] */
/* ITEM { 4338u,    25u, 1u } dbwOverrunRpmAx[2] */
/* ITEM { 4339u,    40u, 1u } dbwOverrunRpmAx[3] */
/* ITEM { 4340u,    70u, 1u } dbwOverrunMax[0] */
/* ITEM { 4341u,    45u, 1u } dbwOverrunMax[1] */
/* ITEM { 4342u,    30u, 1u } dbwOverrunMax[2] */
/* ITEM { 4343u,    30u, 1u } dbwOverrunMax[3] */
/* ITEM { 4345u,     5u, 1u } tcRetard */
/* ITEM { 4346u,    30u, 1u } tcCut */
/* ITEM { 4181u,    25u, 1u } tpsExpected[0] */
/* ITEM { 4182u,   233u, 1u } tpsExpected[1] */
/* ITEM { 4183u,   225u, 1u } tpsExpected[2] */
/* ITEM { 4184u,    17u, 1u } tpsExpected[3] */
/* ITEM { 4185u,    25u, 1u } tpsExpTol */
/* ITEM { 1072u,  9700u, 2u } crankPwAx[0] */
/* ITEM { 1074u,  9900u, 2u } crankPwAx[1] */
/* ITEM { 1076u, 10100u, 2u } crankPwAx[2] */
/* ITEM { 1078u, 10300u, 2u } crankPwAx[3] */
/* ITEM { 1080u, 10500u, 2u } crankPwAx[4] */
/* ITEM { 1082u, 10700u, 2u } crankPwAx[5] */
/* ITEM { 1084u, 10900u, 2u } crankPwAx[6] */
/* ITEM { 1086u, 11100u, 2u } crankPwAx[7] */
/* ITEM { 1088u,  1700u, 2u } crankPwVal[0] */
/* ITEM { 1090u,  1500u, 2u } crankPwVal[1] */
/* ITEM { 1092u,  1000u, 2u } crankPwVal[2] */
/* ITEM { 1094u,   900u, 2u } crankPwVal[3] */
/* ITEM { 1096u,   700u, 2u } crankPwVal[4] */
/* ITEM { 1098u,   400u, 2u } crankPwVal[5] */
/* ITEM { 1100u,   300u, 2u } crankPwVal[6] */
/* ITEM { 1102u,   213u, 2u } crankPwVal[7] */
/* ITEM {   52u,   300u, 2u } crankRpmMax */
/* ITEM { 2428u,  9800u, 2u } idleTargetAx[0] */
/* ITEM { 2430u, 10000u, 2u } idleTargetAx[1] */
/* ITEM { 2432u, 10200u, 2u } idleTargetAx[2] */
/* ITEM { 2434u, 10400u, 2u } idleTargetAx[3] */
/* ITEM { 2436u, 10600u, 2u } idleTargetAx[4] */
/* ITEM { 2438u, 10800u, 2u } idleTargetAx[5] */
/* ITEM { 2440u, 11000u, 2u } idleTargetAx[6] */
/* ITEM { 2442u, 11200u, 2u } idleTargetAx[7] */
/* ITEM { 2444u,  1300u, 2u } idleTargetVal[0] */
/* ITEM { 2446u,  1300u, 2u } idleTargetVal[1] */
/* ITEM { 2448u,  1200u, 2u } idleTargetVal[2] */
/* ITEM { 2450u,  1100u, 2u } idleTargetVal[3] */
/* ITEM { 2452u,   950u, 2u } idleTargetVal[4] */
/* ITEM { 2454u,   840u, 2u } idleTargetVal[5] */
/* ITEM { 2456u,   840u, 2u } idleTargetVal[6] */
/* ITEM { 2458u,   840u, 2u } idleTargetVal[7] */
/* ITEM { 1368u,   200u, 2u } dbwTuneAmp */
/* ITEM { 1690u,     1u, 1u } boostEnable */
/* ITEM { 2724u,   800u, 2u } floodClearX10 */
/* ITEM { 3470u,   300u, 2u } primeMgX10[0] */
/* ITEM { 3472u,   300u, 2u } primeMgX10[1] */
/* ITEM { 3474u,   200u, 2u } primeMgX10[2] */
/* ITEM { 3476u,   200u, 2u } primeMgX10[3] */
/* ITEM { 3478u,   200u, 2u } primeMgX10[4] */
/* ITEM { 3480u,   150u, 2u } primeMgX10[5] */
/* ITEM { 3482u,   150u, 2u } primeMgX10[6] */
/* ITEM { 3484u,   150u, 2u } primeMgX10[7] */
/* ITEM { 3514u,    20u, 1u } stftTimeConst[0] */
/* ITEM { 3515u,    10u, 1u } stftTimeConst[1] */
/* ITEM { 3516u,    10u, 1u } stftTimeConst[2] */
/* ITEM { 3517u,    10u, 1u } stftTimeConst[3] */
/* ITEM { 4405u,     2u, 1u } diagProtocol */
/* ITEM { 4406u,    50u, 1u } wwOutPct */
static const unsigned char HC_PRESET_MEM runs_vag_18t_me75_awt[] = {
    0x00u, 0x02u, 10u, /* offset 2 */
        0x04u, 0x04u, 0x00u, 0x00u, 0x15u, 0x18u, 0x07u, 0x08u, 0x0Eu, 0x10u,
    0x0Cu, 0xEAu, 1u, /* offset 3306 */
        0x01u,
    0x09u, 0xD4u, 4u, /* offset 2516 */
        0x01u, 0x01u, 0x01u, 0x01u,
    0x00u, 0x14u, 8u, /* offset 20 */
        0x00u, 0x3Cu, 0x02u, 0x00u, 0x00u, 0x19u, 0x02u, 0xC8u,
    0x09u, 0xEBu, 1u, /* offset 2539 */
        0x01u,
    0x00u, 0x20u, 1u, /* offset 32 */
        0x01u,
    0x09u, 0xEAu, 1u, /* offset 2538 */
        0x02u,
    0x00u, 0x1Cu, 4u, /* offset 28 */
        0x1Du, 0x4Cu, 0x00u, 0x50u,
    0x09u, 0xF7u, 24u, /* offset 2551 */
        0x60u, 0x59u, 0x61u, 0x58u, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu,
        0x66u, 0x5Fu, 0x67u, 0x5Eu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu,
    0x00u, 0x22u, 4u, /* offset 34 */
        0x00u, 0x03u, 0x01u, 0x02u,
    0x00u, 0x2Au, 4u, /* offset 42 */
        0x00u, 0x03u, 0x01u, 0x02u,
    0x09u, 0xF4u, 3u, /* offset 2548 */
        0x52u, 0x56u, 0xFFu,
    0x0Au, 0x13u, 4u, /* offset 2579 */
        0x5Cu, 0x54u, 0x23u, 0x22u,
    0x0Au, 0x0Fu, 1u, /* offset 2575 */
        0x65u,
    0x0Au, 0x11u, 2u, /* offset 2577 */
        0x5Du, 0x55u,
    0x09u, 0xE8u, 2u, /* offset 2536 */
        0x02u, 0x01u,
    0x0Au, 0xAAu, 1u, /* offset 2730 */
        0x01u,
    0x00u, 0x3Au, 2u, /* offset 58 */
        0x11u, 0x30u,
    0x0Au, 0x46u, 2u, /* offset 2630 */
        0x01u, 0x01u,
    0x0Au, 0x42u, 2u, /* offset 2626 */
        0x00u, 0x0Fu,
    0x0Au, 0x49u, 1u, /* offset 2633 */
        0x00u,
    0x0Au, 0x1Fu, 1u, /* offset 2591 */
        0x41u,
    0x04u, 0x80u, 64u, /* offset 1152 */
        0x00u, 0x1Cu, 0x00u, 0x24u, 0x00u, 0x34u, 0x00u, 0x44u, 0x00u, 0x58u, 0x00u, 0x70u,
        0x00u, 0x94u, 0x00u, 0xBCu, 0x01u, 0x38u, 0x01u, 0x88u, 0x02u, 0xA4u, 0x02u, 0xF8u,
        0x03u, 0x3Cu, 0x03u, 0x6Cu, 0x03u, 0x88u, 0x03u, 0x98u, 0x2Cu, 0xA8u, 0x2Cu, 0x22u,
        0x2Bu, 0x5Eu, 0x2Au, 0xF6u, 0x2Au, 0x94u, 0x2Au, 0x32u, 0x29u, 0xCAu, 0x29u, 0x68u,
        0x28u, 0x9Eu, 0x28u, 0x3Cu, 0x27u, 0x10u, 0x26u, 0xAEu, 0x26u, 0x46u, 0x25u, 0xE4u,
        0x25u, 0x82u, 0x25u, 0x30u,
    0x04u, 0xE6u, 64u, /* offset 1254 */
        0x00u, 0x20u, 0x00u, 0x30u, 0x00u, 0x48u, 0x00u, 0x5Cu, 0x00u, 0x74u, 0x00u, 0x94u,
        0x00u, 0xC0u, 0x00u, 0xF4u, 0x01u, 0x34u, 0x01u, 0xB0u, 0x02u, 0x3Cu, 0x02u, 0x98u,
        0x02u, 0xE8u, 0x03u, 0x30u, 0x03u, 0x60u, 0x03u, 0x84u, 0x2Cu, 0x8Au, 0x2Bu, 0xC0u,
        0x2Au, 0xF6u, 0x2Au, 0x94u, 0x2Au, 0x32u, 0x29u, 0xCAu, 0x29u, 0x68u, 0x29u, 0x06u,
        0x28u, 0x9Eu, 0x28u, 0x08u, 0x27u, 0x72u, 0x27u, 0x10u, 0x26u, 0xAEu, 0x26u, 0x46u,
        0x25u, 0xE4u, 0x25u, 0x82u,
    0x0Au, 0x21u, 1u, /* offset 2593 */
        0x68u,
    0x09u, 0xCEu, 2u, /* offset 2510 */
        0x06u, 0xF5u,
    0x0Au, 0x4Eu, 4u, /* offset 2638 */
        0x01u, 0x22u, 0x01u, 0x2Cu,
    0x0Eu, 0xF9u, 3u, /* offset 3833 */
        0x01u, 0x01u, 0x90u,
    0x04u, 0x70u, 16u, /* offset 1136 */
        0x07u, 0xEDu, 0x07u, 0xD2u, 0x04u, 0xD5u, 0x03u, 0x45u, 0x02u, 0xC5u, 0x02u, 0x4Du,
        0x01u, 0xA3u, 0x01u, 0xA3u,
    0x04u, 0x60u, 16u, /* offset 1120 */
        0x03u, 0xE8u, 0x03u, 0x20u, 0x01u, 0xA4u, 0x01u, 0x40u, 0x01u, 0x22u, 0x01u, 0x0Eu,
        0x00u, 0xF0u, 0x00u, 0xC8u,
    0x04u, 0x50u, 16u, /* offset 1104 */
        0x02u, 0x56u, 0x03u, 0x23u, 0x03u, 0xE8u, 0x04u, 0xADu, 0x05u, 0x16u, 0x05u, 0x79u,
        0x06u, 0x3Eu, 0x07u, 0x03u,
    0x0Au, 0x52u, 2u, /* offset 2642 */
        0x00u, 0x00u,
    0x04u, 0xC0u, 4u, /* offset 1216 */
        0x00u, 0x00u, 0x0Au, 0x52u,
    0x04u, 0xD4u, 1u, /* offset 1236 */
        0x01u,
    0x0Eu, 0x7Eu, 2u, /* offset 3710 */
        0x00u, 0x02u,
    0x0Eu, 0x81u, 1u, /* offset 3713 */
        0x02u,
    0x02u, 0x80u, 64u, /* offset 640 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x0Au,
        0x00u, 0x14u, 0x00u, 0x1Eu, 0x00u, 0x28u, 0x00u, 0x37u, 0x00u, 0x46u, 0x00u, 0x64u,
        0x00u, 0x82u, 0x00u, 0xA0u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x03u, 0xE8u,
    0x00u, 0x80u, 254u, /* offset 128 */
        0x00u, 0x58u, 0x00u, 0x2Fu, 0x00u, 0x1Fu, 0x00u, 0x18u, 0x00u, 0x14u, 0x00u, 0x0Fu,
        0x00u, 0x0Eu, 0x00u, 0x0Cu, 0x00u, 0x0Bu, 0x00u, 0x0Au, 0x00u, 0x08u, 0x00u, 0x08u,
        0x00u, 0x08u, 0x00u, 0x07u, 0x00u, 0x07u, 0x00u, 0x06u, 0x00u, 0x9Cu, 0x00u, 0x50u,
        0x00u, 0x3Fu, 0x00u, 0x2Fu, 0x00u, 0x26u, 0x00u, 0x1Fu, 0x00u, 0x1Bu, 0x00u, 0x18u,
        0x00u, 0x15u, 0x00u, 0x14u, 0x00u, 0x12u, 0x00u, 0x0Fu, 0x00u, 0x0Eu, 0x00u, 0x0Eu,
        0x00u, 0x0Du, 0x00u, 0x0Cu, 0x00u, 0xC9u, 0x00u, 0x78u, 0x00u, 0x68u, 0x00u, 0x4Du,
        0x00u, 0x3Fu, 0x00u, 0x34u, 0x00u, 0x2Du, 0x00u, 0x27u, 0x00u, 0x24u, 0x00u, 0x1Fu,
        0x00u, 0x1Cu, 0x00u, 0x1Au, 0x00u, 0x19u, 0x00u, 0x17u, 0x00u, 0x14u, 0x00u, 0x14u,
        0x01u, 0x36u, 0x00u, 0xB4u, 0x00u, 0x90u, 0x00u, 0x74u, 0x00u, 0x5Eu, 0x00u, 0x4Du,
        0x00u, 0x43u, 0x00u, 0x3Bu, 0x00u, 0x34u, 0x00u, 0x2Fu, 0x00u, 0x2Bu, 0x00u, 0x27u,
        0x00u, 0x25u, 0x00u, 0x21u, 0x00u, 0x1Fu, 0x00u, 0x1Eu, 0x02u, 0x13u, 0x01u, 0x18u,
        0x00u, 0xABu, 0x00u, 0x8Fu, 0x00u, 0x78u, 0x00u, 0x67u, 0x00u, 0x58u, 0x00u, 0x4Du,
        0x00u, 0x46u, 0x00u, 0x3Fu, 0x00u, 0x39u, 0x00u, 0x34u, 0x00u, 0x30u, 0x00u, 0x2Du,
        0x00u, 0x2Au, 0x00u, 0x27u, 0x02u, 0xE3u, 0x01u, 0xABu, 0x00u, 0xE2u, 0x00u, 0xCEu,
        0x00u, 0xB5u, 0x00u, 0x96u, 0x00u, 0x80u, 0x00u, 0x6Eu, 0x00u, 0x62u, 0x00u, 0x58u,
        0x00u, 0x52u, 0x00u, 0x4Bu, 0x00u, 0x45u, 0x00u, 0x40u, 0x00u, 0x3Cu, 0x00u, 0x38u,
        0x03u, 0x31u, 0x02u, 0x1Eu, 0x01u, 0x53u, 0x00u, 0xE3u, 0x00u, 0xB7u, 0x00u, 0xA2u,
        0x00u, 0x9Eu, 0x00u, 0x92u, 0x00u, 0x7Fu, 0x00u, 0x73u, 0x00u, 0x6Au, 0x00u, 0x61u,
        0x00u, 0x59u, 0x00u, 0x53u, 0x00u, 0x4Du, 0x00u, 0x48u, 0x03u, 0x68u, 0x02u, 0xF5u,
        0x02u, 0x14u, 0x01u, 0xA3u, 0x01u, 0x53u, 0x00u, 0xEAu, 0x00u, 0xF3u, 0x00u, 0xD5u,
        0x00u, 0xD1u, 0x00u, 0xB9u, 0x00u, 0xA4u, 0x00u, 0x94u, 0x00u, 0x86u, 0x00u, 0x7Bu,
        0x00u, 0x73u,
    0x01u, 0x7Eu, 254u, /* offset 382 */
        0x00u, 0x6Cu, 0x03u, 0x88u, 0x03u, 0x42u, 0x02u, 0xE2u, 0x02u, 0x61u, 0x01u, 0xFCu,
        0x01u, 0xCDu, 0x01u, 0x92u, 0x01u, 0x60u, 0x01u, 0x3Au, 0x01u, 0x18u, 0x00u, 0xFCu,
        0x00u, 0xE3u, 0x00u, 0xCDu, 0x00u, 0xBEu, 0x00u, 0xB0u, 0x00u, 0xA5u, 0x03u, 0x96u,
        0x03u, 0x70u, 0x03u, 0x34u, 0x02u, 0xF0u, 0x02u, 0x9Fu, 0x02u, 0x51u, 0x02u, 0x0Cu,
        0x01u, 0xD3u, 0x01u, 0xA6u, 0x01u, 0x7Du, 0x01u, 0x5Eu, 0x01u, 0x3Bu, 0x01u, 0x1Du,
        0x01u, 0x07u, 0x00u, 0xF5u, 0x00u, 0xE5u, 0x03u, 0x9Fu, 0x03u, 0x8Eu, 0x03u, 0x6Fu,
        0x03u, 0x4Du, 0x03u, 0x16u, 0x02u, 0xDBu, 0x02u, 0xA1u, 0x02u, 0x67u, 0x02u, 0x33u,
        0x02u, 0x05u, 0x01u, 0xDEu, 0x01u, 0xB0u, 0x01u, 0x8Bu, 0x01u, 0x6Eu, 0x01u, 0x56u,
        0x01u, 0x40u, 0x03u, 0xA3u, 0x03u, 0x9Fu, 0x03u, 0x91u, 0x03u, 0x87u, 0x03u, 0x6Du,
        0x03u, 0x54u, 0x03u, 0x3Au, 0x03u, 0x13u, 0x02u, 0xEAu, 0x02u, 0xBFu, 0x02u, 0x8Eu,
        0x02u, 0x5Cu, 0x02u, 0x2Eu, 0x02u, 0x06u, 0x01u, 0xE4u, 0x01u, 0xC6u, 0x03u, 0xA5u,
        0x03u, 0xA4u, 0x03u, 0x9Eu, 0x03u, 0x9Cu, 0x03u, 0x8Du, 0x03u, 0x81u, 0x03u, 0x75u,
        0x03u, 0x58u, 0x03u, 0x3Bu, 0x03u, 0x25u, 0x03u, 0x0Bu, 0x02u, 0xDFu, 0x02u, 0xB6u,
        0x02u, 0x92u, 0x02u, 0x70u, 0x02u, 0x50u, 0x03u, 0xA6u, 0x03u, 0xABu, 0x03u, 0xAAu,
        0x03u, 0xB1u, 0x03u, 0xAFu, 0x03u, 0xB4u, 0x03u, 0xBDu, 0x03u, 0xB2u, 0x03u, 0xAAu,
        0x03u, 0xADu, 0x03u, 0xADu, 0x03u, 0x8Eu, 0x03u, 0x6Fu, 0x03u, 0x56u, 0x03u, 0x3Fu,
        0x03u, 0x28u, 0x03u, 0xA7u, 0x03u, 0xACu, 0x03u, 0xADu, 0x03u, 0xB8u, 0x03u, 0xB9u,
        0x03u, 0xC1u, 0x03u, 0xD0u, 0x03u, 0xCBu, 0x03u, 0xC9u, 0x03u, 0xD7u, 0x03u, 0xDFu,
        0x03u, 0xC6u, 0x03u, 0xACu, 0x03u, 0x99u, 0x03u, 0x89u, 0x03u, 0x78u, 0x03u, 0xA8u,
        0x03u, 0xAFu, 0x03u, 0xB2u, 0x03u, 0xBEu, 0x03u, 0xC3u, 0x03u, 0xD3u, 0x03u, 0xEBu,
        0x03u, 0xEEu, 0x03u, 0xF5u, 0x04u, 0x10u, 0x04u, 0x2Bu, 0x04u, 0x1Au, 0x04u, 0x0Bu,
        0x04u, 0x04u,
    0x02u, 0x7Cu, 4u, /* offset 636 */
        0x04u, 0x01u, 0x03u, 0xFDu,
    0x04u, 0xD8u, 1u, /* offset 1240 */
        0x00u,
    0x0Au, 0x4Cu, 2u, /* offset 2636 */
        0x05u, 0xBEu,
    0x04u, 0xDAu, 4u, /* offset 1242 */
        0x05u, 0x32u, 0x46u, 0x07u,
    0x05u, 0x2Au, 2u, /* offset 1322 */
        0x19u, 0x2Eu,
    0x05u, 0x34u, 32u, /* offset 1332 */
        0x00u, 0x00u, 0x00u, 0x32u, 0x00u, 0x64u, 0x00u, 0xC8u, 0x01u, 0x90u, 0x02u, 0x58u,
        0x03u, 0x20u, 0x03u, 0xE8u, 0x03u, 0x52u, 0x03u, 0xAEu, 0x04u, 0x6Cu, 0x04u, 0x69u,
        0x04u, 0x78u, 0x04u, 0x94u, 0x04u, 0xACu, 0x05u, 0x00u,
    0x0Au, 0x3Cu, 2u, /* offset 2620 */
        0x01u, 0x01u,
    0x00u, 0x48u, 1u, /* offset 72 */
        0x01u,
    0x0Au, 0x78u, 1u, /* offset 2680 */
        0x01u,
    0x09u, 0xECu, 2u, /* offset 2540 */
        0xFCu, 0xF4u,
    0x02u, 0xC0u, 32u, /* offset 704 */
        0x01u, 0xF4u, 0x03u, 0x20u, 0x03u, 0xE8u, 0x04u, 0xE2u, 0x05u, 0xDCu, 0x06u, 0xD6u,
        0x07u, 0xD0u, 0x09u, 0xC4u, 0x0Bu, 0xB8u, 0x0Du, 0xACu, 0x0Fu, 0xA0u, 0x11u, 0x94u,
        0x13u, 0x88u, 0x15u, 0x7Cu, 0x17u, 0x70u, 0x1Au, 0x90u,
    0x0Cu, 0xECu, 1u, /* offset 3308 */
        0x03u,
    0x02u, 0xE0u, 32u, /* offset 736 */
        0x00u, 0x64u, 0x00u, 0x96u, 0x00u, 0xC8u, 0x01u, 0x0Eu, 0x01u, 0x5Eu, 0x01u, 0xC2u,
        0x02u, 0x26u, 0x02u, 0x8Au, 0x03u, 0x20u, 0x03u, 0x84u, 0x03u, 0xE8u, 0x04u, 0x4Cu,
        0x04u, 0xB0u, 0x05u, 0x14u, 0x05u, 0x78u, 0x06u, 0x40u,
    0x0Cu, 0xEEu, 64u, /* offset 3310 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x0Au,
        0x00u, 0x14u, 0x00u, 0x1Eu, 0x00u, 0x28u, 0x00u, 0x37u, 0x00u, 0x46u, 0x00u, 0x64u,
        0x00u, 0x82u, 0x00u, 0xA0u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x03u, 0xE8u,
    0x0Du, 0x3Eu, 16u, /* offset 3390 */
        0x00u, 0x00u, 0x00u, 0x32u, 0x00u, 0x64u, 0x00u, 0xC8u, 0x01u, 0x90u, 0x02u, 0x58u,
        0x03u, 0x20u, 0x03u, 0xE8u,
    0x0Du, 0x2Eu, 16u, /* offset 3374 */
        0x03u, 0x20u, 0x05u, 0xDCu, 0x07u, 0xD0u, 0x09u, 0xC4u, 0x0Bu, 0xB8u, 0x0Fu, 0xA0u,
        0x13u, 0x88u, 0x19u, 0x64u,
    0x0Du, 0x4Eu, 64u, /* offset 3406 */
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x69u, 0x73u, 0x7Du, 0x7Du, 0x78u, 0x73u,
        0x64u, 0x64u, 0x6Eu, 0x7Du, 0x8Cu, 0x8Cu, 0x87u, 0x7Du, 0x64u, 0x69u, 0x73u, 0x87u,
        0x96u, 0x96u, 0x91u, 0x87u,
    0x0Du, 0xA5u, 1u, /* offset 3493 */
        0x01u,
    0x0Du, 0xB2u, 8u, /* offset 3506 */
        0x19u, 0x00u, 0x00u, 0x00u, 0x19u, 0x00u, 0x00u, 0x00u,
    0x0Du, 0xACu, 2u, /* offset 3500 */
        0x02u, 0x28u,
    0x09u, 0x72u, 2u, /* offset 2418 */
        0x08u, 0xFCu,
    0x09u, 0x76u, 2u, /* offset 2422 */
        0x07u, 0x6Cu,
    0x09u, 0x74u, 2u, /* offset 2420 */
        0x00u, 0x14u,
    0x0Au, 0x6Eu, 2u, /* offset 2670 */
        0x2Bu, 0x8Eu,
    0x09u, 0x7Au, 1u, /* offset 2426 */
        0x01u,
    0x09u, 0xACu, 16u, /* offset 2476 */
        0x00u, 0x34u, 0x00u, 0x2Fu, 0x00u, 0x28u, 0x00u, 0x23u, 0x00u, 0x1Fu, 0x00u, 0x1Eu,
        0x00u, 0x1Cu, 0x00u, 0x1Au,
    0x09u, 0xC2u, 2u, /* offset 2498 */
        0x00u, 0x96u,
    0x09u, 0xC0u, 2u, /* offset 2496 */
        0x00u, 0x14u,
    0x09u, 0xBCu, 4u, /* offset 2492 */
        0x00u, 0x01u, 0x00u, 0x00u,
    0x0Au, 0x96u, 4u, /* offset 2710 */
        0x00u, 0x14u, 0x03u, 0xE8u,
    0x0Eu, 0xFEu, 255u, /* offset 3838 */
        0x46u, 0x40u, 0x40u, 0x40u, 0x42u, 0x4Eu, 0x5Cu, 0x6Bu, 0x73u, 0x74u, 0x76u, 0x6Fu,
        0x6Du, 0x6Cu, 0x6Fu, 0x72u, 0x46u, 0x40u, 0x40u, 0x40u, 0x42u, 0x4Eu, 0x5Cu, 0x6Fu,
        0x77u, 0x78u, 0x7Au, 0x73u, 0x71u, 0x70u, 0x73u, 0x76u, 0x46u, 0x40u, 0x40u, 0x40u,
        0x42u, 0x4Eu, 0x5Cu, 0x73u, 0x7Bu, 0x7Cu, 0x7Eu, 0x77u, 0x75u, 0x74u, 0x77u, 0x7Au,
        0x46u, 0x40u, 0x40u, 0x40u, 0x44u, 0x4Eu, 0x5Au, 0x70u, 0x77u, 0x79u, 0x7Au, 0x76u,
        0x73u, 0x72u, 0x75u, 0x79u, 0x46u, 0x40u, 0x40u, 0x44u, 0x48u, 0x50u, 0x5Au, 0x6Bu,
        0x72u, 0x73u, 0x75u, 0x73u, 0x6Fu, 0x6Fu, 0x73u, 0x78u, 0x46u, 0x46u, 0x4Au, 0x4Fu,
        0x52u, 0x55u, 0x5Au, 0x66u, 0x6Cu, 0x6Du, 0x6Fu, 0x6Du, 0x6Au, 0x6Au, 0x6Eu, 0x73u,
        0x46u, 0x46u, 0x47u, 0x4Du, 0x50u, 0x54u, 0x58u, 0x61u, 0x66u, 0x68u, 0x6Au, 0x68u,
        0x66u, 0x66u, 0x6Au, 0x6Eu, 0x46u, 0x46u, 0x46u, 0x45u, 0x49u, 0x4Du, 0x51u, 0x5Cu,
        0x61u, 0x64u, 0x66u, 0x64u, 0x63u, 0x63u, 0x67u, 0x6Au, 0x3Fu, 0x3Fu, 0x3Fu, 0x3Cu,
        0x3Du, 0x42u, 0x45u, 0x53u, 0x58u, 0x5Cu, 0x5Eu, 0x5Eu, 0x5Bu, 0x5Du, 0x63u, 0x66u,
        0x3Fu, 0x3Fu, 0x3Fu, 0x3Cu, 0x3Du, 0x41u, 0x44u, 0x4Au, 0x52u, 0x58u, 0x58u, 0x58u,
        0x56u, 0x5Au, 0x60u, 0x62u, 0x3Eu, 0x3Eu, 0x3Eu, 0x3Cu, 0x3Cu, 0x3Fu, 0x40u, 0x44u,
        0x4Cu, 0x51u, 0x4Fu, 0x51u, 0x52u, 0x55u, 0x5Au, 0x5Du, 0x3Cu, 0x3Cu, 0x3Cu, 0x3Cu,
        0x3Au, 0x3Cu, 0x3Cu, 0x3Du, 0x42u, 0x46u, 0x45u, 0x47u, 0x48u, 0x4Cu, 0x51u, 0x53u,
        0x36u, 0x36u, 0x36u, 0x32u, 0x32u, 0x34u, 0x36u, 0x38u, 0x3Cu, 0x40u, 0x40u, 0x42u,
        0x44u, 0x48u, 0x4Cu, 0x4Eu, 0x36u, 0x36u, 0x36u, 0x32u, 0x32u, 0x32u, 0x32u, 0x33u,
        0x36u, 0x3Bu, 0x3Cu, 0x3Eu, 0x41u, 0x44u, 0x48u, 0x4Au, 0x36u, 0x36u, 0x36u, 0x32u,
        0x32u, 0x32u, 0x32u, 0x32u, 0x30u, 0x36u, 0x39u, 0x3Bu, 0x3Cu, 0x40u, 0x44u, 0x47u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x2Au, 0x30u, 0x33u, 0x34u,
        0x36u, 0x3Au, 0x3Eu,
    0x0Fu, 0xFDu, 1u, /* offset 4093 */
        0x40u,
    0x03u, 0x00u, 255u, /* offset 768 */
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x93u, 0x93u, 0x87u, 0x87u, 0x87u, 0x87u, 0x87u, 0x87u,
        0x87u, 0x87u, 0x87u, 0x87u, 0x87u, 0x87u, 0x87u, 0x87u, 0x93u, 0x93u, 0x84u, 0x84u,
        0x84u, 0x84u, 0x84u, 0x84u, 0x84u, 0x84u, 0x84u, 0x84u, 0x84u, 0x84u, 0x84u, 0x84u,
        0x93u, 0x93u, 0x81u, 0x81u, 0x81u, 0x81u, 0x81u, 0x81u, 0x81u, 0x81u, 0x81u, 0x81u,
        0x81u, 0x81u, 0x81u, 0x81u, 0x8Cu, 0x8Cu, 0x81u, 0x81u, 0x81u, 0x81u, 0x79u, 0x79u,
        0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x8Cu, 0x8Cu, 0x81u, 0x81u,
        0x81u, 0x81u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u,
        0x8Cu, 0x8Cu, 0x81u, 0x81u, 0x81u, 0x81u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u,
        0x79u, 0x79u, 0x79u,
    0x03u, 0xFFu, 49u, /* offset 1023 */
        0x79u, 0x25u, 0xE4u, 0x26u, 0x48u, 0x26u, 0xACu, 0x27u, 0x10u, 0x27u, 0x74u, 0x27u,
        0xD8u, 0x28u, 0x3Cu, 0x28u, 0xA0u, 0x29u, 0x04u, 0x29u, 0x68u, 0x29u, 0xCCu, 0x2Au,
        0x30u, 0x2Au, 0x94u, 0x2Au, 0xF8u, 0x2Bu, 0x5Cu, 0x2Bu, 0xC0u, 0x9Fu, 0x91u, 0x85u,
        0x7Fu, 0x7Du, 0x7Du, 0x7Bu, 0x7Bu, 0x78u, 0x76u, 0x74u, 0x6Eu, 0x64u, 0x64u, 0x64u,
        0x64u,
    0x0Au, 0xACu, 1u, /* offset 2732 */
        0x01u,
    0x0Au, 0xB0u, 48u, /* offset 2736 */
        0x46u, 0x46u, 0x46u, 0x45u, 0x44u, 0x43u, 0x42u, 0x41u, 0x40u, 0x3Fu, 0x3Eu, 0x3Cu,
        0x3Cu, 0x3Cu, 0x3Cu, 0x3Cu, 0x64u, 0x55u, 0x46u, 0x3Cu, 0x32u, 0x28u, 0x20u, 0x1Au,
        0x16u, 0x13u, 0x11u, 0x0Fu, 0x0Fu, 0x0Fu, 0x0Fu, 0x0Fu, 0x2Du, 0x28u, 0x23u, 0x1Eu,
        0x1Cu, 0x13u, 0x0Du, 0x09u, 0x09u, 0x06u, 0x04u, 0x03u, 0x03u, 0x03u, 0x03u, 0x03u,
    0x0Au, 0xAEu, 2u, /* offset 2734 */
        0x3Au, 0x98u,
    0x0Au, 0xE0u, 65u, /* offset 2784 */
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x26u, 0x48u, 0x27u, 0x10u,
        0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u, 0x2Au, 0xF8u, 0x2Bu, 0xC0u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0xFFu, 0xF1u, 0xFFu, 0xE2u,
        0xFFu, 0xCEu, 0xFFu, 0xC4u, 0x01u,
    0x0Bu, 0x22u, 14u, /* offset 2850 */
        0x00u, 0x28u, 0xFFu, 0x9Cu, 0x00u, 0x64u, 0x03u, 0xE8u, 0x00u, 0x0Fu, 0x07u, 0xD0u,
        0x0Bu, 0xB8u,
    0x0Au, 0x9Cu, 2u, /* offset 2716 */
        0x0Bu, 0xB8u,
    0x0Au, 0x20u, 1u, /* offset 2592 */
        0x25u,
    0x0Bu, 0x31u, 1u, /* offset 2865 */
        0x2Fu,
    0x0Bu, 0x30u, 1u, /* offset 2864 */
        0x01u,
    0x0Bu, 0x32u, 1u, /* offset 2866 */
        0x01u,
    0x0Bu, 0x34u, 4u, /* offset 2868 */
        0x0Bu, 0xB8u, 0x03u, 0xE8u,
    0x0Bu, 0xA0u, 2u, /* offset 2976 */
        0x00u, 0x00u,
    0x0Au, 0x22u, 1u, /* offset 2594 */
        0x73u,
    0x0Bu, 0xA4u, 2u, /* offset 2980 */
        0x00u, 0xFAu,
    0x0Bu, 0x38u, 1u, /* offset 2872 */
        0x01u,
    0x0Bu, 0x9Fu, 1u, /* offset 2975 */
        0x64u,
    0x0Bu, 0x9Eu, 1u, /* offset 2974 */
        0x30u,
    0x0Bu, 0x9Du, 1u, /* offset 2973 */
        0x33u,
    0x0Bu, 0x9Cu, 1u, /* offset 2972 */
        0x0Cu,
    0x0Bu, 0x9Bu, 1u, /* offset 2971 */
        0x00u,
    0x0Bu, 0x9Au, 1u, /* offset 2970 */
        0x14u,
    0x0Bu, 0x98u, 2u, /* offset 2968 */
        0x03u, 0xE8u,
    0x0Bu, 0x96u, 2u, /* offset 2966 */
        0x00u, 0x05u,
    0x0Bu, 0x94u, 2u, /* offset 2964 */
        0x05u, 0xDCu,
    0x0Bu, 0x92u, 2u, /* offset 2962 */
        0x03u, 0xE8u,
    0x0Bu, 0x90u, 2u, /* offset 2960 */
        0x00u, 0xCCu,
    0x0Bu, 0x8Eu, 2u, /* offset 2958 */
        0x28u, 0x96u,
    0x0Bu, 0x8Cu, 2u, /* offset 2956 */
        0x01u, 0x90u,
    0x0Bu, 0x8Bu, 1u, /* offset 2955 */
        0x1Fu,
    0x0Bu, 0x8Au, 1u, /* offset 2954 */
        0x04u,
    0x0Bu, 0x89u, 1u, /* offset 2953 */
        0x10u,
    0x0Bu, 0x88u, 1u, /* offset 2952 */
        0x12u,
    0x0Bu, 0x82u, 6u, /* offset 2946 */
        0x32u, 0x32u, 0x2Eu, 0x28u, 0x24u, 0x22u,
    0x0Bu, 0x7Au, 6u, /* offset 2938 */
        0x14u, 0x28u, 0x3Cu, 0x50u, 0x64u, 0x78u,
    0x0Bu, 0x6Eu, 8u, /* offset 2926 */
        0x24u, 0x24u, 0x25u, 0x2Cu, 0x30u, 0x35u, 0x37u, 0x37u,
    0x0Bu, 0x4Eu, 32u, /* offset 2894 */
        0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u, 0x10u, 0x1Au, 0x16u, 0x17u,
        0x1Au, 0x1Bu, 0x18u, 0x18u, 0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u,
        0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u,
    0x0Bu, 0x76u, 4u, /* offset 2934 */
        0x19u, 0x26u, 0x32u, 0x41u,
    0x0Bu, 0x46u, 8u, /* offset 2886 */
        0x10u, 0x20u, 0x30u, 0x40u, 0x50u, 0x60u, 0x70u, 0x80u,
    0x0Bu, 0x3Eu, 8u, /* offset 2878 */
        0x01u, 0x01u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
    0x0Bu, 0x3Au, 4u, /* offset 2874 */
        0x02u, 0x02u, 0x02u, 0x02u,
    0x0Bu, 0x39u, 1u, /* offset 2873 */
        0x07u,
    0x06u, 0x5Au, 64u, /* offset 1626 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x32u,
        0x00u, 0x64u, 0x00u, 0x96u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x02u, 0x58u, 0x02u, 0xBCu, 0x03u, 0x20u, 0x03u, 0x52u, 0x03u, 0x84u,
        0x03u, 0xB6u, 0x03u, 0xE8u,
    0x05u, 0x5Au, 255u, /* offset 1370 */
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x04u, 0x04u, 0x04u, 0x04u, 0x04u, 0x04u, 0x04u, 0x04u,
        0x04u, 0x04u, 0x04u, 0x04u, 0x04u, 0x04u, 0x04u, 0x04u, 0x07u, 0x07u, 0x07u, 0x07u,
        0x07u, 0x07u, 0x07u, 0x07u, 0x07u, 0x07u, 0x07u, 0x07u, 0x07u, 0x07u, 0x07u, 0x07u,
        0x08u, 0x08u, 0x08u, 0x08u, 0x08u, 0x08u, 0x08u, 0x08u, 0x08u, 0x08u, 0x08u, 0x08u,
        0x08u, 0x08u, 0x08u, 0x08u, 0x09u, 0x09u, 0x09u, 0x09u, 0x09u, 0x09u, 0x09u, 0x09u,
        0x09u, 0x09u, 0x09u, 0x09u, 0x09u, 0x09u, 0x09u, 0x09u, 0x0Bu, 0x0Bu, 0x0Bu, 0x0Bu,
        0x0Bu, 0x0Bu, 0x0Bu, 0x0Bu, 0x0Bu, 0x0Bu, 0x0Bu, 0x0Bu, 0x0Bu, 0x0Bu, 0x0Bu, 0x0Bu,
        0x0Du, 0x0Du, 0x0Du, 0x0Du, 0x0Du, 0x0Du, 0x0Du, 0x0Du, 0x0Du, 0x0Du, 0x0Du, 0x0Du,
        0x0Du, 0x0Du, 0x0Du, 0x0Du, 0x13u, 0x13u, 0x13u, 0x13u, 0x13u, 0x13u, 0x13u, 0x13u,
        0x13u, 0x13u, 0x13u, 0x13u, 0x13u, 0x13u, 0x13u, 0x13u, 0x1Cu, 0x1Cu, 0x1Cu, 0x1Cu,
        0x1Cu, 0x1Cu, 0x1Cu, 0x1Cu, 0x1Cu, 0x1Cu, 0x1Cu, 0x1Cu, 0x1Cu, 0x1Cu, 0x1Cu, 0x1Cu,
        0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au,
        0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u,
        0x99u, 0x99u, 0x99u, 0x99u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u,
        0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u,
        0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u,
        0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u,
        0xC8u, 0xC8u, 0xC8u,
    0x06u, 0x59u, 1u, /* offset 1625 */
        0xC8u,
    0x0Du, 0xDCu, 1u, /* offset 3548 */
        0x64u,
    0x0Au, 0x86u, 5u, /* offset 2694 */
        0x01u, 0x01u, 0x04u, 0xECu, 0x02u,
    0x0Au, 0x90u, 1u, /* offset 2704 */
        0x0Au,
    0x0Au, 0x8Cu, 2u, /* offset 2700 */
        0x03u, 0x00u,
    0x0Au, 0x7Cu, 2u, /* offset 2684 */
        0x03u, 0x20u,
    0x0Au, 0xA6u, 2u, /* offset 2726 */
        0x00u, 0x8Cu,
    0x0Eu, 0xA2u, 4u, /* offset 3746 */
        0x07u, 0xD0u, 0x00u, 0x2Bu,
    0x0Au, 0x80u, 2u, /* offset 2688 */
        0x00u, 0x02u,
    0x05u, 0x28u, 2u, /* offset 1320 */
        0x00u, 0x01u,
    0x00u, 0x32u, 2u, /* offset 50 */
        0x17u, 0x70u,
    0x0Au, 0x17u, 1u, /* offset 2583 */
        0x1Au,
    0x0Au, 0x79u, 1u, /* offset 2681 */
        0x01u,
    0x11u, 0x4Du, 47u, /* offset 4429 */
        0x01u, 0x00u, 0x08u, 0x10u, 0x18u, 0x20u, 0x28u, 0x38u, 0x48u, 0x60u, 0x80u, 0xB0u,
        0xF0u, 0x15u, 0x16u, 0x18u, 0x1Du, 0x26u, 0x2Fu, 0x42u, 0x52u, 0x67u, 0x7Fu, 0x99u,
        0xB4u, 0x61u, 0x5Du, 0x58u, 0x53u, 0x4Du, 0x46u, 0x3Fu, 0x38u, 0x32u, 0x2Bu, 0x24u,
        0x1Du, 0x17u, 0x15u, 0x13u, 0x13u, 0x4Bu, 0x2Cu, 0x24u, 0x19u, 0x22u, 0x04u,
    0x11u, 0x45u, 2u, /* offset 4421 */
        0x64u, 0x14u,
    0x11u, 0x7Cu, 3u, /* offset 4476 */
        0x0Fu, 0x08u, 0x2Cu,
    0x10u, 0xFBu, 6u, /* offset 4347 */
        0x01u, 0x01u, 0x0Au, 0x22u, 0x0Fu, 0x04u,
    0x10u, 0x20u, 8u, /* offset 4128 */
        0x01u, 0x90u, 0x00u, 0xE6u, 0x07u, 0xD0u, 0x03u, 0x0Cu,
    0x11u, 0x02u, 1u, /* offset 4354 */
        0x04u,
    0x10u, 0x28u, 2u, /* offset 4136 */
        0x25u, 0x80u,
    0x11u, 0x37u, 1u, /* offset 4407 */
        0x00u,
    0x10u, 0x50u, 2u, /* offset 4176 */
        0x29u, 0xCCu,
    0x11u, 0x39u, 2u, /* offset 4409 */
        0x3Cu, 0x05u,
    0x11u, 0x38u, 1u, /* offset 4408 */
        0x0Fu,
    0x11u, 0x3Bu, 8u, /* offset 4411 */
        0x14u, 0x28u, 0x3Cu, 0x5Au, 0x1Eu, 0x14u, 0x08u, 0x00u,
    0x10u, 0x3Eu, 2u, /* offset 4158 */
        0x10u, 0x23u,
    0x11u, 0x7Fu, 1u, /* offset 4479 */
        0x0Au,
    0x10u, 0x52u, 3u, /* offset 4178 */
        0x14u, 0x32u, 0x01u,
    0x10u, 0x5Au, 15u, /* offset 4186 */
        0x0Au, 0x1Eu, 0x46u, 0x64u, 0x14u, 0x0Fu, 0x0Fu, 0x19u, 0x23u, 0x04u, 0x06u, 0x08u,
        0x05u, 0x01u, 0x14u,
    0x10u, 0x00u, 2u, /* offset 4096 */
        0x29u, 0xFEu,
    0x10u, 0x69u, 3u, /* offset 4201 */
        0x05u, 0x04u, 0x0Fu,
    0x10u, 0x74u, 7u, /* offset 4212 */
        0x0Au, 0x28u, 0x32u, 0x02u, 0x14u, 0x14u, 0x00u,
    0x10u, 0x02u, 12u, /* offset 4098 */
        0x26u, 0x48u, 0x27u, 0x10u, 0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x29u, 0xCCu,
    0x10u, 0x7Bu, 6u, /* offset 4219 */
        0x1Eu, 0x22u, 0x28u, 0x30u, 0x38u, 0x3Cu,
    0x10u, 0x83u, 64u, /* offset 4227 */
        0x14u, 0x14u, 0x0Au, 0x1Eu, 0x0Au, 0x0Fu, 0x0Fu, 0x0Fu, 0x00u, 0x00u, 0x0Au, 0x0Au,
        0x00u, 0x14u, 0x23u, 0x32u, 0x41u, 0x0Fu, 0x14u, 0x1Eu, 0x28u, 0x06u, 0x06u, 0x06u,
        0x06u, 0x08u, 0x08u, 0x08u, 0x08u, 0x0Au, 0x0Au, 0x0Au, 0x0Au, 0x0Eu, 0x0Eu, 0x0Cu,
        0x0Cu, 0x00u, 0x02u, 0x32u, 0x05u, 0x18u, 0x14u, 0x28u, 0x3Cu, 0x50u, 0x14u, 0x1Eu,
        0x28u, 0x32u, 0x3Cu, 0x46u, 0x14u, 0x14u, 0x14u, 0x14u, 0x14u, 0x14u, 0x1Eu, 0x1Eu,
        0x1Eu, 0x19u, 0x19u, 0x19u,
    0x10u, 0x0Eu, 8u, /* offset 4110 */
        0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u, 0x2Au, 0xF8u,
    0x10u, 0xC3u, 4u, /* offset 4291 */
        0x7Du, 0x78u, 0x64u, 0x50u,
    0x10u, 0x16u, 8u, /* offset 4118 */
        0x27u, 0x10u, 0x29u, 0x68u, 0x2Bu, 0x2Au, 0x2Bu, 0x8Eu,
    0x10u, 0xC7u, 11u, /* offset 4295 */
        0x55u, 0x7Du, 0x7Du, 0x50u, 0x06u, 0x1Eu, 0x0Fu, 0x32u, 0x14u, 0x82u, 0x0Au,
    0x10u, 0x1Eu, 2u, /* offset 4126 */
        0x2Bu, 0x8Eu,
    0x10u, 0xD2u, 2u, /* offset 4306 */
        0x18u, 0x03u,
    0x10u, 0xE4u, 4u, /* offset 4324 */
        0x03u, 0x0Au, 0x32u, 0x64u,
    0x10u, 0xECu, 12u, /* offset 4332 */
        0x0Au, 0x1Eu, 0x3Cu, 0x3Cu, 0x08u, 0x0Fu, 0x19u, 0x28u, 0x46u, 0x2Du, 0x1Eu, 0x1Eu,
    0x10u, 0xF9u, 2u, /* offset 4345 */
        0x05u, 0x1Eu,
    0x10u, 0x55u, 5u, /* offset 4181 */
        0x19u, 0xE9u, 0xE1u, 0x11u, 0x19u,
    0x04u, 0x30u, 32u, /* offset 1072 */
        0x25u, 0xE4u, 0x26u, 0xACu, 0x27u, 0x74u, 0x28u, 0x3Cu, 0x29u, 0x04u, 0x29u, 0xCCu,
        0x2Au, 0x94u, 0x2Bu, 0x5Cu, 0x06u, 0xA4u, 0x05u, 0xDCu, 0x03u, 0xE8u, 0x03u, 0x84u,
        0x02u, 0xBCu, 0x01u, 0x90u, 0x01u, 0x2Cu, 0x00u, 0xD5u,
    0x00u, 0x34u, 2u, /* offset 52 */
        0x01u, 0x2Cu,
    0x09u, 0x7Cu, 32u, /* offset 2428 */
        0x26u, 0x48u, 0x27u, 0x10u, 0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u,
        0x2Au, 0xF8u, 0x2Bu, 0xC0u, 0x05u, 0x14u, 0x05u, 0x14u, 0x04u, 0xB0u, 0x04u, 0x4Cu,
        0x03u, 0xB6u, 0x03u, 0x48u, 0x03u, 0x48u, 0x03u, 0x48u,
    0x05u, 0x58u, 2u, /* offset 1368 */
        0x00u, 0xC8u,
    0x06u, 0x9Au, 1u, /* offset 1690 */
        0x01u,
    0x0Au, 0xA4u, 2u, /* offset 2724 */
        0x03u, 0x20u,
    0x0Du, 0x8Eu, 16u, /* offset 3470 */
        0x01u, 0x2Cu, 0x01u, 0x2Cu, 0x00u, 0xC8u, 0x00u, 0xC8u, 0x00u, 0xC8u, 0x00u, 0x96u,
        0x00u, 0x96u, 0x00u, 0x96u,
    0x0Du, 0xBAu, 4u, /* offset 3514 */
        0x14u, 0x0Au, 0x0Au, 0x0Au,
    0x11u, 0x35u, 2u, /* offset 4405 */
        0x02u, 0x32u,
};
#endif

/* Board defaults - routing only, no engine */
#if !HC_PRESET_C4
/* ITEM { 2548u,    82u, 1u } pinCrank */
/* ITEM { 2549u,    86u, 1u } pinCam1 */
/* ITEM { 2550u,    87u, 1u } pinCam2 */
/* ITEM { 2538u,     1u, 1u } syncMode */
/* ITEM { 2579u,    92u, 1u } pinTps1 */
/* ITEM { 2580u,    84u, 1u } pinTps2 */
/* ITEM { 2581u,    35u, 1u } pinApp1 */
/* ITEM { 2582u,    34u, 1u } pinApp2 */
/* ITEM { 2591u,    65u, 1u } pinFuelPump */
/* ITEM { 2678u,     4u, 1u } s5500WindowBase */
/* ITEM { 2865u,    47u, 1u } pinMil */
/* ITEM { 2864u,     0u, 1u } celEnable */
/* ITEM { 2866u,     1u, 1u } celTestEnable */
/* ITEM { 2868u,  3000u, 2u } celTestOnMs */
/* ITEM { 2870u,  1000u, 2u } celTestGapMs */
/* ITEM { 2980u,   250u, 2u } vvtFreqHz */
/* ITEM { 1240u,     0u, 1u } dbwEnable */
/* ITEM { 4479u,    10u, 1u } knockBoostKpa */
static const unsigned char HC_PRESET_MEM runs_bosch_me711_board[] = {
    0x09u, 0xF4u, 3u, /* offset 2548 */
        0x52u, 0x56u, 0x57u,
    0x09u, 0xEAu, 1u, /* offset 2538 */
        0x01u,
    0x0Au, 0x13u, 4u, /* offset 2579 */
        0x5Cu, 0x54u, 0x23u, 0x22u,
    0x0Au, 0x1Fu, 1u, /* offset 2591 */
        0x41u,
    0x0Au, 0x76u, 1u, /* offset 2678 */
        0x04u,
    0x0Bu, 0x31u, 1u, /* offset 2865 */
        0x2Fu,
    0x0Bu, 0x30u, 1u, /* offset 2864 */
        0x00u,
    0x0Bu, 0x32u, 1u, /* offset 2866 */
        0x01u,
    0x0Bu, 0x34u, 4u, /* offset 2868 */
        0x0Bu, 0xB8u, 0x03u, 0xE8u,
    0x0Bu, 0xA4u, 2u, /* offset 2980 */
        0x00u, 0xFAu,
    0x04u, 0xD8u, 1u, /* offset 1240 */
        0x00u,
    0x11u, 0x7Fu, 1u, /* offset 4479 */
        0x0Au,
};
#endif

/* VAG 1.8T DBW */
#if !HC_PRESET_C4
/* ITEM {    2u,     4u, 1u } cylinders */
/* ITEM {    3u,     4u, 1u } strokes */
/* ITEM {    4u,     0u, 2u } tdcCylDegX10[0] */
/* ITEM {    6u,  5400u, 2u } tdcCylDegX10[1] */
/* ITEM {    8u,  1800u, 2u } tdcCylDegX10[2] */
/* ITEM {   10u,  3600u, 2u } tdcCylDegX10[3] */
/* ITEM { 3306u,     1u, 1u } firingOrder */
/* ITEM { 2516u,     1u, 1u } cylBank[0] */
/* ITEM { 2517u,     1u, 1u } cylBank[1] */
/* ITEM { 2518u,     1u, 1u } cylBank[2] */
/* ITEM { 2519u,     1u, 1u } cylBank[3] */
/* ITEM {   20u,    60u, 2u } syTeeth */
/* ITEM {   22u,     2u, 1u } syGap */
/* ITEM {   23u,     0u, 1u } trigEdge */
/* ITEM {   24u,    25u, 2u } trigGapRatioX10 */
/* ITEM {   26u,     2u, 1u } trigMinTeeth */
/* ITEM {   27u,   200u, 1u } trigTimeoutMs */
/* ITEM { 2539u,     1u, 1u } trigDecoder */
/* ITEM {   32u,     1u, 1u } camEnable */
/* ITEM { 2538u,     2u, 1u } syncMode */
/* ITEM {   28u,  7500u, 2u } revMax */
/* ITEM {   30u,    80u, 2u } revMin */
/* ITEM { 2551u,    96u, 1u } injPin[0] */
/* ITEM { 2552u,    89u, 1u } injPin[1] */
/* ITEM { 2553u,    97u, 1u } injPin[2] */
/* ITEM { 2554u,    88u, 1u } injPin[3] */
/* ITEM { 2555u,   255u, 1u } injPin[4] */
/* ITEM { 2556u,   255u, 1u } injPin[5] */
/* ITEM { 2557u,   255u, 1u } injPin[6] */
/* ITEM { 2558u,   255u, 1u } injPin[7] */
/* ITEM { 2559u,   255u, 1u } injPin[8] */
/* ITEM { 2560u,   255u, 1u } injPin[9] */
/* ITEM { 2561u,   255u, 1u } injPin[10] */
/* ITEM { 2562u,   255u, 1u } injPin[11] */
/* ITEM { 2563u,   102u, 1u } ignPin[0] */
/* ITEM { 2564u,    95u, 1u } ignPin[1] */
/* ITEM { 2565u,   103u, 1u } ignPin[2] */
/* ITEM { 2566u,    94u, 1u } ignPin[3] */
/* ITEM { 2567u,   255u, 1u } ignPin[4] */
/* ITEM { 2568u,   255u, 1u } ignPin[5] */
/* ITEM { 2569u,   255u, 1u } ignPin[6] */
/* ITEM { 2570u,   255u, 1u } ignPin[7] */
/* ITEM { 2571u,   255u, 1u } ignPin[8] */
/* ITEM { 2572u,   255u, 1u } ignPin[9] */
/* ITEM { 2573u,   255u, 1u } ignPin[10] */
/* ITEM { 2574u,   255u, 1u } ignPin[11] */
/* ITEM {   34u,     0u, 1u } injChannel[0] */
/* ITEM {   35u,     3u, 1u } injChannel[1] */
/* ITEM {   36u,     1u, 1u } injChannel[2] */
/* ITEM {   37u,     2u, 1u } injChannel[3] */
/* ITEM {   42u,     0u, 1u } ignChannel[0] */
/* ITEM {   43u,     3u, 1u } ignChannel[1] */
/* ITEM {   44u,     1u, 1u } ignChannel[2] */
/* ITEM {   45u,     2u, 1u } ignChannel[3] */
/* ITEM { 2548u,    82u, 1u } pinCrank */
/* ITEM { 2549u,    86u, 1u } pinCam1 */
/* ITEM { 2550u,   255u, 1u } pinCam2 */
/* ITEM { 2579u,    92u, 1u } pinTps1 */
/* ITEM { 2580u,    84u, 1u } pinTps2 */
/* ITEM { 2581u,    35u, 1u } pinApp1 */
/* ITEM { 2582u,    34u, 1u } pinApp2 */
/* ITEM { 2575u,   101u, 1u } pinMap */
/* ITEM { 2577u,    93u, 1u } pinClt */
/* ITEM { 2578u,    26u, 1u } pinIat */
/* ITEM { 2536u,     2u, 1u } injStrategy */
/* ITEM { 2537u,     2u, 1u } ignStrategy */
/* ITEM { 2730u,     1u, 1u } injTimingMode */
/* ITEM {   58u,  4400u, 2u } injStartDegX10 */
/* ITEM { 2630u,     1u, 1u } lambda1Source */
/* ITEM { 2681u,     1u, 1u } lambdaHeatPolicy */
/* ITEM { 2631u,     1u, 1u } lambda1Bank */
/* ITEM { 2626u,    15u, 2u } lambda1CylMask */
/* ITEM { 2633u,     0u, 1u } lambda2Source */
/* ITEM { 2591u,    65u, 1u } pinFuelPump */
/* ITEM { 1152u,   182u, 2u } cltSensAx[0] */
/* ITEM { 1154u,   238u, 2u } cltSensAx[1] */
/* ITEM { 1156u,   284u, 2u } cltSensAx[2] */
/* ITEM { 1158u,   337u, 2u } cltSensAx[3] */
/* ITEM { 1160u,   428u, 2u } cltSensAx[4] */
/* ITEM { 1162u,   533u, 2u } cltSensAx[5] */
/* ITEM { 1164u,   680u, 2u } cltSensAx[6] */
/* ITEM { 1166u,   751u, 2u } cltSensAx[7] */
/* ITEM { 1168u,   783u, 2u } cltSensAx[8] */
/* ITEM { 1170u,   812u, 2u } cltSensAx[9] */
/* ITEM { 1172u,   866u, 2u } cltSensAx[10] */
/* ITEM { 1174u,   908u, 2u } cltSensAx[11] */
/* ITEM { 1176u,   942u, 2u } cltSensAx[12] */
/* ITEM { 1178u,   967u, 2u } cltSensAx[13] */
/* ITEM { 1180u,   996u, 2u } cltSensAx[14] */
/* ITEM { 1182u,  1008u, 2u } cltSensAx[15] */
/* ITEM { 1184u, 11432u, 2u } cltSensVal[0] */
/* ITEM { 1186u, 11300u, 2u } cltSensVal[1] */
/* ITEM { 1188u, 11200u, 2u } cltSensVal[2] */
/* ITEM { 1190u, 11100u, 2u } cltSensVal[3] */
/* ITEM { 1192u, 10950u, 2u } cltSensVal[4] */
/* ITEM { 1194u, 10800u, 2u } cltSensVal[5] */
/* ITEM { 1196u, 10600u, 2u } cltSensVal[6] */
/* ITEM { 1198u, 10500u, 2u } cltSensVal[7] */
/* ITEM { 1200u, 10450u, 2u } cltSensVal[8] */
/* ITEM { 1202u, 10400u, 2u } cltSensVal[9] */
/* ITEM { 1204u, 10300u, 2u } cltSensVal[10] */
/* ITEM { 1206u, 10200u, 2u } cltSensVal[11] */
/* ITEM { 1208u, 10100u, 2u } cltSensVal[12] */
/* ITEM { 1210u, 10000u, 2u } cltSensVal[13] */
/* ITEM { 1212u,  9800u, 2u } cltSensVal[14] */
/* ITEM { 1214u,  9600u, 2u } cltSensVal[15] */
/* ITEM { 1254u,    28u, 2u } iatSensAx[0] */
/* ITEM { 1256u,    48u, 2u } iatSensAx[1] */
/* ITEM { 1258u,    64u, 2u } iatSensAx[2] */
/* ITEM { 1260u,    92u, 2u } iatSensAx[3] */
/* ITEM { 1262u,   116u, 2u } iatSensAx[4] */
/* ITEM { 1264u,   148u, 2u } iatSensAx[5] */
/* ITEM { 1266u,   192u, 2u } iatSensAx[6] */
/* ITEM { 1268u,   244u, 2u } iatSensAx[7] */
/* ITEM { 1270u,   308u, 2u } iatSensAx[8] */
/* ITEM { 1272u,   372u, 2u } iatSensAx[9] */
/* ITEM { 1274u,   432u, 2u } iatSensAx[10] */
/* ITEM { 1276u,   572u, 2u } iatSensAx[11] */
/* ITEM { 1278u,   664u, 2u } iatSensAx[12] */
/* ITEM { 1280u,   744u, 2u } iatSensAx[13] */
/* ITEM { 1282u,   864u, 2u } iatSensAx[14] */
/* ITEM { 1284u,   900u, 2u } iatSensAx[15] */
/* ITEM { 1286u, 11403u, 2u } iatSensVal[0] */
/* ITEM { 1288u, 11200u, 2u } iatSensVal[1] */
/* ITEM { 1290u, 11050u, 2u } iatSensVal[2] */
/* ITEM { 1292u, 10900u, 2u } iatSensVal[3] */
/* ITEM { 1294u, 10803u, 2u } iatSensVal[4] */
/* ITEM { 1296u, 10698u, 2u } iatSensVal[5] */
/* ITEM { 1298u, 10600u, 2u } iatSensVal[6] */
/* ITEM { 1300u, 10503u, 2u } iatSensVal[7] */
/* ITEM { 1302u, 10398u, 2u } iatSensVal[8] */
/* ITEM { 1304u, 10323u, 2u } iatSensVal[9] */
/* ITEM { 1306u, 10248u, 2u } iatSensVal[10] */
/* ITEM { 1308u, 10098u, 2u } iatSensVal[11] */
/* ITEM { 1310u, 10000u, 2u } iatSensVal[12] */
/* ITEM { 1312u,  9902u, 2u } iatSensVal[13] */
/* ITEM { 1314u,  9700u, 2u } iatSensVal[14] */
/* ITEM { 1316u,  9602u, 2u } iatSensVal[15] */
/* ITEM { 2593u,   104u, 1u } pinBoost */
/* ITEM { 2590u,    23u, 1u } pinMainRelay */
/* ITEM {   73u,     2u, 1u } mainRelayModeCfg */
/* ITEM { 2510u,  1781u, 2u } displacementCc */
/* ITEM { 2638u,   301u, 2u } injFlowCcMin */
/* ITEM { 2640u,   300u, 2u } injRefPressureKpa */
/* ITEM { 3833u,     1u, 1u } injPressMode */
/* ITEM { 3834u,   300u, 2u } fuelRegKpa */
/* ITEM { 1136u,  1877u, 2u } deadtimeVal[0] */
/* ITEM { 1138u,  1850u, 2u } deadtimeVal[1] */
/* ITEM { 1140u,  1085u, 2u } deadtimeVal[2] */
/* ITEM { 1142u,   685u, 2u } deadtimeVal[3] */
/* ITEM { 1144u,   557u, 2u } deadtimeVal[4] */
/* ITEM { 1146u,   437u, 2u } deadtimeVal[5] */
/* ITEM { 1148u,   267u, 2u } deadtimeVal[6] */
/* ITEM { 1150u,   267u, 2u } deadtimeVal[7] */
/* ITEM { 1120u,  1000u, 2u } dwellBattVal[0] */
/* ITEM { 1122u,   800u, 2u } dwellBattVal[1] */
/* ITEM { 1124u,   420u, 2u } dwellBattVal[2] */
/* ITEM { 1126u,   320u, 2u } dwellBattVal[3] */
/* ITEM { 1128u,   290u, 2u } dwellBattVal[4] */
/* ITEM { 1130u,   270u, 2u } dwellBattVal[5] */
/* ITEM { 1132u,   240u, 2u } dwellBattVal[6] */
/* ITEM { 1134u,   200u, 2u } dwellBattVal[7] */
/* ITEM { 1104u,   598u, 2u } dwellBattAx[0] */
/* ITEM { 1106u,   803u, 2u } dwellBattAx[1] */
/* ITEM { 1108u,  1000u, 2u } dwellBattAx[2] */
/* ITEM { 1110u,  1197u, 2u } dwellBattAx[3] */
/* ITEM { 1112u,  1302u, 2u } dwellBattAx[4] */
/* ITEM { 1114u,  1401u, 2u } dwellBattAx[5] */
/* ITEM { 1116u,  1598u, 2u } dwellBattAx[6] */
/* ITEM { 1118u,  1795u, 2u } dwellBattAx[7] */
/* ITEM { 2642u,     0u, 2u } crankingDwellMsX100 */
/* ITEM { 1216u,     0u, 2u } mapSensOff */
/* ITEM { 1218u,  2642u, 2u } mapSensGrd */
/* ITEM { 1236u,     1u, 1u } loadSource */
/* ITEM { 3710u,     0u, 1u } fuelModel */
/* ITEM { 3711u,     2u, 1u } pressureRole */
/* ITEM { 3713u,     2u, 1u } ambientSource */
/* ITEM {  640u,   500u, 2u } fuelRpmAx[0] */
/* ITEM {  642u,   950u, 2u } fuelRpmAx[1] */
/* ITEM {  644u,  1400u, 2u } fuelRpmAx[2] */
/* ITEM {  646u,  1850u, 2u } fuelRpmAx[3] */
/* ITEM {  648u,  2300u, 2u } fuelRpmAx[4] */
/* ITEM {  650u,  2750u, 2u } fuelRpmAx[5] */
/* ITEM {  652u,  3200u, 2u } fuelRpmAx[6] */
/* ITEM {  654u,  3650u, 2u } fuelRpmAx[7] */
/* ITEM {  656u,  4100u, 2u } fuelRpmAx[8] */
/* ITEM {  658u,  4550u, 2u } fuelRpmAx[9] */
/* ITEM {  660u,  5000u, 2u } fuelRpmAx[10] */
/* ITEM {  662u,  5450u, 2u } fuelRpmAx[11] */
/* ITEM {  664u,  5900u, 2u } fuelRpmAx[12] */
/* ITEM {  666u,  6350u, 2u } fuelRpmAx[13] */
/* ITEM {  668u,  6800u, 2u } fuelRpmAx[14] */
/* ITEM {  670u,  7250u, 2u } fuelRpmAx[15] */
/* ITEM {  672u,     0u, 2u } fuelLoadAx[0] */
/* ITEM {  674u,    10u, 2u } fuelLoadAx[1] */
/* ITEM {  676u,    20u, 2u } fuelLoadAx[2] */
/* ITEM {  678u,    30u, 2u } fuelLoadAx[3] */
/* ITEM {  680u,    40u, 2u } fuelLoadAx[4] */
/* ITEM {  682u,    55u, 2u } fuelLoadAx[5] */
/* ITEM {  684u,    70u, 2u } fuelLoadAx[6] */
/* ITEM {  686u,   100u, 2u } fuelLoadAx[7] */
/* ITEM {  688u,   130u, 2u } fuelLoadAx[8] */
/* ITEM {  690u,   160u, 2u } fuelLoadAx[9] */
/* ITEM {  692u,   200u, 2u } fuelLoadAx[10] */
/* ITEM {  694u,   250u, 2u } fuelLoadAx[11] */
/* ITEM {  696u,   300u, 2u } fuelLoadAx[12] */
/* ITEM {  698u,   400u, 2u } fuelLoadAx[13] */
/* ITEM {  700u,   500u, 2u } fuelLoadAx[14] */
/* ITEM {  702u,  1000u, 2u } fuelLoadAx[15] */
/* ITEM {  128u,    90u, 2u } veTable[0] */
/* ITEM {  130u,    48u, 2u } veTable[1] */
/* ITEM {  132u,    32u, 2u } veTable[2] */
/* ITEM {  134u,    24u, 2u } veTable[3] */
/* ITEM {  136u,    20u, 2u } veTable[4] */
/* ITEM {  138u,    16u, 2u } veTable[5] */
/* ITEM {  140u,    14u, 2u } veTable[6] */
/* ITEM {  142u,    12u, 2u } veTable[7] */
/* ITEM {  144u,    11u, 2u } veTable[8] */
/* ITEM {  146u,    10u, 2u } veTable[9] */
/* ITEM {  148u,     9u, 2u } veTable[10] */
/* ITEM {  150u,     8u, 2u } veTable[11] */
/* ITEM {  152u,     8u, 2u } veTable[12] */
/* ITEM {  154u,     7u, 2u } veTable[13] */
/* ITEM {  156u,     7u, 2u } veTable[14] */
/* ITEM {  158u,     6u, 2u } veTable[15] */
/* ITEM {  160u,   181u, 2u } veTable[16] */
/* ITEM {  162u,    95u, 2u } veTable[17] */
/* ITEM {  164u,    64u, 2u } veTable[18] */
/* ITEM {  166u,    48u, 2u } veTable[19] */
/* ITEM {  168u,    39u, 2u } veTable[20] */
/* ITEM {  170u,    32u, 2u } veTable[21] */
/* ITEM {  172u,    28u, 2u } veTable[22] */
/* ITEM {  174u,    24u, 2u } veTable[23] */
/* ITEM {  176u,    22u, 2u } veTable[24] */
/* ITEM {  178u,    20u, 2u } veTable[25] */
/* ITEM {  180u,    18u, 2u } veTable[26] */
/* ITEM {  182u,    16u, 2u } veTable[27] */
/* ITEM {  184u,    15u, 2u } veTable[28] */
/* ITEM {  186u,    14u, 2u } veTable[29] */
/* ITEM {  188u,    13u, 2u } veTable[30] */
/* ITEM {  190u,    12u, 2u } veTable[31] */
/* ITEM {  192u,   301u, 2u } veTable[32] */
/* ITEM {  194u,   159u, 2u } veTable[33] */
/* ITEM {  196u,   106u, 2u } veTable[34] */
/* ITEM {  198u,    79u, 2u } veTable[35] */
/* ITEM {  200u,    64u, 2u } veTable[36] */
/* ITEM {  202u,    53u, 2u } veTable[37] */
/* ITEM {  204u,    46u, 2u } veTable[38] */
/* ITEM {  206u,    40u, 2u } veTable[39] */
/* ITEM {  208u,    36u, 2u } veTable[40] */
/* ITEM {  210u,    32u, 2u } veTable[41] */
/* ITEM {  212u,    29u, 2u } veTable[42] */
/* ITEM {  214u,    27u, 2u } veTable[43] */
/* ITEM {  216u,    25u, 2u } veTable[44] */
/* ITEM {  218u,    23u, 2u } veTable[45] */
/* ITEM {  220u,    21u, 2u } veTable[46] */
/* ITEM {  222u,    20u, 2u } veTable[47] */
/* ITEM {  224u,   444u, 2u } veTable[48] */
/* ITEM {  226u,   234u, 2u } veTable[49] */
/* ITEM {  228u,   157u, 2u } veTable[50] */
/* ITEM {  230u,   118u, 2u } veTable[51] */
/* ITEM {  232u,    95u, 2u } veTable[52] */
/* ITEM {  234u,    79u, 2u } veTable[53] */
/* ITEM {  236u,    68u, 2u } veTable[54] */
/* ITEM {  238u,    60u, 2u } veTable[55] */
/* ITEM {  240u,    53u, 2u } veTable[56] */
/* ITEM {  242u,    48u, 2u } veTable[57] */
/* ITEM {  244u,    44u, 2u } veTable[58] */
/* ITEM {  246u,    40u, 2u } veTable[59] */
/* ITEM {  248u,    37u, 2u } veTable[60] */
/* ITEM {  250u,    34u, 2u } veTable[61] */
/* ITEM {  252u,    32u, 2u } veTable[62] */
/* ITEM {  254u,    30u, 2u } veTable[63] */
/* ITEM {  256u,   557u, 2u } veTable[64] */
/* ITEM {  258u,   309u, 2u } veTable[65] */
/* ITEM {  260u,   209u, 2u } veTable[66] */
/* ITEM {  262u,   157u, 2u } veTable[67] */
/* ITEM {  264u,   126u, 2u } veTable[68] */
/* ITEM {  266u,   105u, 2u } veTable[69] */
/* ITEM {  268u,    90u, 2u } veTable[70] */
/* ITEM {  270u,    79u, 2u } veTable[71] */
/* ITEM {  272u,    71u, 2u } veTable[72] */
/* ITEM {  274u,    64u, 2u } veTable[73] */
/* ITEM {  276u,    58u, 2u } veTable[74] */
/* ITEM {  278u,    53u, 2u } veTable[75] */
/* ITEM {  280u,    49u, 2u } veTable[76] */
/* ITEM {  282u,    46u, 2u } veTable[77] */
/* ITEM {  284u,    43u, 2u } veTable[78] */
/* ITEM {  286u,    40u, 2u } veTable[79] */
/* ITEM {  288u,   680u, 2u } veTable[80] */
/* ITEM {  290u,   448u, 2u } veTable[81] */
/* ITEM {  292u,   302u, 2u } veTable[82] */
/* ITEM {  294u,   226u, 2u } veTable[83] */
/* ITEM {  296u,   181u, 2u } veTable[84] */
/* ITEM {  298u,   152u, 2u } veTable[85] */
/* ITEM {  300u,   130u, 2u } veTable[86] */
/* ITEM {  302u,   113u, 2u } veTable[87] */
/* ITEM {  304u,   100u, 2u } veTable[88] */
/* ITEM {  306u,    90u, 2u } veTable[89] */
/* ITEM {  308u,    83u, 2u } veTable[90] */
/* ITEM {  310u,    76u, 2u } veTable[91] */
/* ITEM {  312u,    70u, 2u } veTable[92] */
/* ITEM {  314u,    65u, 2u } veTable[93] */
/* ITEM {  316u,    61u, 2u } veTable[94] */
/* ITEM {  318u,    57u, 2u } veTable[95] */
/* ITEM {  320u,   741u, 2u } veTable[96] */
/* ITEM {  322u,   559u, 2u } veTable[97] */
/* ITEM {  324u,   395u, 2u } veTable[98] */
/* ITEM {  326u,   296u, 2u } veTable[99] */
/* ITEM {  328u,   237u, 2u } veTable[100] */
/* ITEM {  330u,   198u, 2u } veTable[101] */
/* ITEM {  332u,   169u, 2u } veTable[102] */
/* ITEM {  334u,   146u, 2u } veTable[103] */
/* ITEM {  336u,   129u, 2u } veTable[104] */
/* ITEM {  338u,   117u, 2u } veTable[105] */
/* ITEM {  340u,   108u, 2u } veTable[106] */
/* ITEM {  342u,    99u, 2u } veTable[107] */
/* ITEM {  344u,    91u, 2u } veTable[108] */
/* ITEM {  346u,    85u, 2u } veTable[109] */
/* ITEM {  348u,    79u, 2u } veTable[110] */
/* ITEM {  350u,    74u, 2u } veTable[111] */
/* ITEM {  352u,   799u, 2u } veTable[112] */
/* ITEM {  354u,   695u, 2u } veTable[113] */
/* ITEM {  356u,   567u, 2u } veTable[114] */
/* ITEM {  358u,   444u, 2u } veTable[115] */
/* ITEM {  360u,   358u, 2u } veTable[116] */
/* ITEM {  362u,   302u, 2u } veTable[117] */
/* ITEM {  364u,   260u, 2u } veTable[118] */
/* ITEM {  366u,   228u, 2u } veTable[119] */
/* ITEM {  368u,   203u, 2u } veTable[120] */
/* ITEM {  370u,   181u, 2u } veTable[121] */
/* ITEM {  372u,   163u, 2u } veTable[122] */
/* ITEM {  374u,   148u, 2u } veTable[123] */
/* ITEM {  376u,   136u, 2u } veTable[124] */
/* ITEM {  378u,   126u, 2u } veTable[125] */
/* ITEM {  380u,   117u, 2u } veTable[126] */
/* ITEM {  382u,   110u, 2u } veTable[127] */
/* ITEM {  384u,   820u, 2u } veTable[128] */
/* ITEM {  386u,   758u, 2u } veTable[129] */
/* ITEM {  388u,   671u, 2u } veTable[130] */
/* ITEM {  390u,   578u, 2u } veTable[131] */
/* ITEM {  392u,   492u, 2u } veTable[132] */
/* ITEM {  394u,   423u, 2u } veTable[133] */
/* ITEM {  396u,   369u, 2u } veTable[134] */
/* ITEM {  398u,   325u, 2u } veTable[135] */
/* ITEM {  400u,   290u, 2u } veTable[136] */
/* ITEM {  402u,   260u, 2u } veTable[137] */
/* ITEM {  404u,   235u, 2u } veTable[138] */
/* ITEM {  406u,   212u, 2u } veTable[139] */
/* ITEM {  408u,   192u, 2u } veTable[140] */
/* ITEM {  410u,   178u, 2u } veTable[141] */
/* ITEM {  412u,   166u, 2u } veTable[142] */
/* ITEM {  414u,   156u, 2u } veTable[143] */
/* ITEM {  416u,   833u, 2u } veTable[144] */
/* ITEM {  418u,   799u, 2u } veTable[145] */
/* ITEM {  420u,   745u, 2u } veTable[146] */
/* ITEM {  422u,   684u, 2u } veTable[147] */
/* ITEM {  424u,   611u, 2u } veTable[148] */
/* ITEM {  426u,   541u, 2u } veTable[149] */
/* ITEM {  428u,   479u, 2u } veTable[150] */
/* ITEM {  430u,   428u, 2u } veTable[151] */
/* ITEM {  432u,   387u, 2u } veTable[152] */
/* ITEM {  434u,   351u, 2u } veTable[153] */
/* ITEM {  436u,   322u, 2u } veTable[154] */
/* ITEM {  438u,   291u, 2u } veTable[155] */
/* ITEM {  440u,   264u, 2u } veTable[156] */
/* ITEM {  442u,   244u, 2u } veTable[157] */
/* ITEM {  444u,   228u, 2u } veTable[158] */
/* ITEM {  446u,   214u, 2u } veTable[159] */
/* ITEM {  448u,   841u, 2u } veTable[160] */
/* ITEM {  450u,   826u, 2u } veTable[161] */
/* ITEM {  452u,   798u, 2u } veTable[162] */
/* ITEM {  454u,   767u, 2u } veTable[163] */
/* ITEM {  456u,   718u, 2u } veTable[164] */
/* ITEM {  458u,   665u, 2u } veTable[165] */
/* ITEM {  460u,   613u, 2u } veTable[166] */
/* ITEM {  462u,   561u, 2u } veTable[167] */
/* ITEM {  464u,   514u, 2u } veTable[168] */
/* ITEM {  466u,   473u, 2u } veTable[169] */
/* ITEM {  468u,   437u, 2u } veTable[170] */
/* ITEM {  470u,   397u, 2u } veTable[171] */
/* ITEM {  472u,   363u, 2u } veTable[172] */
/* ITEM {  474u,   337u, 2u } veTable[173] */
/* ITEM {  476u,   315u, 2u } veTable[174] */
/* ITEM {  478u,   295u, 2u } veTable[175] */
/* ITEM {  480u,   845u, 2u } veTable[176] */
/* ITEM {  482u,   841u, 2u } veTable[177] */
/* ITEM {  484u,   829u, 2u } veTable[178] */
/* ITEM {  486u,   819u, 2u } veTable[179] */
/* ITEM {  488u,   796u, 2u } veTable[180] */
/* ITEM {  490u,   773u, 2u } veTable[181] */
/* ITEM {  492u,   750u, 2u } veTable[182] */
/* ITEM {  494u,   715u, 2u } veTable[183] */
/* ITEM {  496u,   678u, 2u } veTable[184] */
/* ITEM {  498u,   640u, 2u } veTable[185] */
/* ITEM {  500u,   596u, 2u } veTable[186] */
/* ITEM {  502u,   551u, 2u } veTable[187] */
/* ITEM {  504u,   509u, 2u } veTable[188] */
/* ITEM {  506u,   474u, 2u } veTable[189] */
/* ITEM {  508u,   443u, 2u } veTable[190] */
/* ITEM {  510u,   416u, 2u } veTable[191] */
/* ITEM {  512u,   847u, 2u } veTable[192] */
/* ITEM {  514u,   846u, 2u } veTable[193] */
/* ITEM {  516u,   840u, 2u } veTable[194] */
/* ITEM {  518u,   838u, 2u } veTable[195] */
/* ITEM {  520u,   825u, 2u } veTable[196] */
/* ITEM {  522u,   814u, 2u } veTable[197] */
/* ITEM {  524u,   804u, 2u } veTable[198] */
/* ITEM {  526u,   778u, 2u } veTable[199] */
/* ITEM {  528u,   752u, 2u } veTable[200] */
/* ITEM {  530u,   732u, 2u } veTable[201] */
/* ITEM {  532u,   708u, 2u } veTable[202] */
/* ITEM {  534u,   669u, 2u } veTable[203] */
/* ITEM {  536u,   632u, 2u } veTable[204] */
/* ITEM {  538u,   599u, 2u } veTable[205] */
/* ITEM {  540u,   569u, 2u } veTable[206] */
/* ITEM {  542u,   540u, 2u } veTable[207] */
/* ITEM {  544u,   848u, 2u } veTable[208] */
/* ITEM {  546u,   852u, 2u } veTable[209] */
/* ITEM {  548u,   851u, 2u } veTable[210] */
/* ITEM {  550u,   857u, 2u } veTable[211] */
/* ITEM {  552u,   856u, 2u } veTable[212] */
/* ITEM {  554u,   860u, 2u } veTable[213] */
/* ITEM {  556u,   868u, 2u } veTable[214] */
/* ITEM {  558u,   859u, 2u } veTable[215] */
/* ITEM {  560u,   851u, 2u } veTable[216] */
/* ITEM {  562u,   854u, 2u } veTable[217] */
/* ITEM {  564u,   854u, 2u } veTable[218] */
/* ITEM {  566u,   826u, 2u } veTable[219] */
/* ITEM {  568u,   798u, 2u } veTable[220] */
/* ITEM {  570u,   776u, 2u } veTable[221] */
/* ITEM {  572u,   755u, 2u } veTable[222] */
/* ITEM {  574u,   734u, 2u } veTable[223] */
/* ITEM {  576u,   849u, 2u } veTable[224] */
/* ITEM {  578u,   853u, 2u } veTable[225] */
/* ITEM {  580u,   854u, 2u } veTable[226] */
/* ITEM {  582u,   863u, 2u } veTable[227] */
/* ITEM {  584u,   864u, 2u } veTable[228] */
/* ITEM {  586u,   872u, 2u } veTable[229] */
/* ITEM {  588u,   885u, 2u } veTable[230] */
/* ITEM {  590u,   881u, 2u } veTable[231] */
/* ITEM {  592u,   879u, 2u } veTable[232] */
/* ITEM {  594u,   891u, 2u } veTable[233] */
/* ITEM {  596u,   899u, 2u } veTable[234] */
/* ITEM {  598u,   876u, 2u } veTable[235] */
/* ITEM {  600u,   853u, 2u } veTable[236] */
/* ITEM {  602u,   836u, 2u } veTable[237] */
/* ITEM {  604u,   822u, 2u } veTable[238] */
/* ITEM {  606u,   806u, 2u } veTable[239] */
/* ITEM {  608u,   850u, 2u } veTable[240] */
/* ITEM {  610u,   856u, 2u } veTable[241] */
/* ITEM {  612u,   858u, 2u } veTable[242] */
/* ITEM {  614u,   869u, 2u } veTable[243] */
/* ITEM {  616u,   874u, 2u } veTable[244] */
/* ITEM {  618u,   888u, 2u } veTable[245] */
/* ITEM {  620u,   909u, 2u } veTable[246] */
/* ITEM {  622u,   912u, 2u } veTable[247] */
/* ITEM {  624u,   919u, 2u } veTable[248] */
/* ITEM {  626u,   943u, 2u } veTable[249] */
/* ITEM {  628u,   967u, 2u } veTable[250] */
/* ITEM {  630u,   952u, 2u } veTable[251] */
/* ITEM {  632u,   938u, 2u } veTable[252] */
/* ITEM {  634u,   932u, 2u } veTable[253] */
/* ITEM {  636u,   929u, 2u } veTable[254] */
/* ITEM {  638u,   926u, 2u } veTable[255] */
/* ITEM { 1240u,     0u, 1u } dbwEnable */
/* ITEM { 2636u,  1470u, 2u } stoichAfrX100 */
/* ITEM { 1242u,  5120u, 2u } dbwKp */
/* ITEM { 1244u, 47000u, 2u } dbwKi */
/* ITEM { 1322u, 17600u, 2u } dbwKd */
/* ITEM { 1332u,     0u, 2u } dbwBiasAx[0] */
/* ITEM { 1334u,    10u, 2u } dbwBiasAx[1] */
/* ITEM { 1336u,    50u, 2u } dbwBiasAx[2] */
/* ITEM { 1338u,    70u, 2u } dbwBiasAx[3] */
/* ITEM { 1340u,   140u, 2u } dbwBiasAx[4] */
/* ITEM { 1342u,   650u, 2u } dbwBiasAx[5] */
/* ITEM { 1344u,   660u, 2u } dbwBiasAx[6] */
/* ITEM { 1346u,  1000u, 2u } dbwBiasAx[7] */
/* ITEM { 1348u,   850u, 2u } dbwBiasVal[0] */
/* ITEM { 1350u,   850u, 2u } dbwBiasVal[1] */
/* ITEM { 1352u,   900u, 2u } dbwBiasVal[2] */
/* ITEM { 1354u,  1000u, 2u } dbwBiasVal[3] */
/* ITEM { 1356u,  1190u, 2u } dbwBiasVal[4] */
/* ITEM { 1358u,  1200u, 2u } dbwBiasVal[5] */
/* ITEM { 1360u,  1260u, 2u } dbwBiasVal[6] */
/* ITEM { 1362u,  1280u, 2u } dbwBiasVal[7] */
/* ITEM { 2620u,     1u, 1u } tpsCorrelation */
/* ITEM { 2621u,     1u, 1u } appCorrelation */
/* ITEM {   72u,     1u, 1u } trigSource */
/* ITEM { 2680u,     1u, 1u } fuelPumpMode */
/* ITEM { 2540u, 64756u, 2u } trigAngleX10 = -780 */
/* ITEM { 1228u,   150u, 2u } pedal1Min */
/* ITEM { 1230u,   849u, 2u } pedal1Max */
/* ITEM { 1232u,    75u, 2u } pedal2Min */
/* ITEM { 1234u,   424u, 2u } pedal2Max */
/* ITEM { 1220u,   102u, 2u } tps1Min */
/* ITEM { 1222u,   954u, 2u } tps1Max */
/* ITEM { 1224u,   919u, 2u } tps2Min */
/* ITEM { 1226u,    71u, 2u } tps2Max */
/* ITEM {  704u,   500u, 2u } ignRpmAx[0] */
/* ITEM {  706u,   800u, 2u } ignRpmAx[1] */
/* ITEM {  708u,  1000u, 2u } ignRpmAx[2] */
/* ITEM {  710u,  1250u, 2u } ignRpmAx[3] */
/* ITEM {  712u,  1500u, 2u } ignRpmAx[4] */
/* ITEM {  714u,  1750u, 2u } ignRpmAx[5] */
/* ITEM {  716u,  2000u, 2u } ignRpmAx[6] */
/* ITEM {  718u,  2500u, 2u } ignRpmAx[7] */
/* ITEM {  720u,  3000u, 2u } ignRpmAx[8] */
/* ITEM {  722u,  3500u, 2u } ignRpmAx[9] */
/* ITEM {  724u,  4000u, 2u } ignRpmAx[10] */
/* ITEM {  726u,  4500u, 2u } ignRpmAx[11] */
/* ITEM {  728u,  5000u, 2u } ignRpmAx[12] */
/* ITEM {  730u,  5500u, 2u } ignRpmAx[13] */
/* ITEM {  732u,  6000u, 2u } ignRpmAx[14] */
/* ITEM {  734u,  6800u, 2u } ignRpmAx[15] */
/* ITEM { 3308u,     3u, 1u } ignLoadMode */
/* ITEM {  736u,   100u, 2u } ignLoadAx[0] */
/* ITEM {  738u,   150u, 2u } ignLoadAx[1] */
/* ITEM {  740u,   200u, 2u } ignLoadAx[2] */
/* ITEM {  742u,   270u, 2u } ignLoadAx[3] */
/* ITEM {  744u,   350u, 2u } ignLoadAx[4] */
/* ITEM {  746u,   450u, 2u } ignLoadAx[5] */
/* ITEM {  748u,   550u, 2u } ignLoadAx[6] */
/* ITEM {  750u,   650u, 2u } ignLoadAx[7] */
/* ITEM {  752u,   800u, 2u } ignLoadAx[8] */
/* ITEM {  754u,   900u, 2u } ignLoadAx[9] */
/* ITEM {  756u,  1000u, 2u } ignLoadAx[10] */
/* ITEM {  758u,  1100u, 2u } ignLoadAx[11] */
/* ITEM {  760u,  1200u, 2u } ignLoadAx[12] */
/* ITEM {  762u,  1300u, 2u } ignLoadAx[13] */
/* ITEM {  764u,  1400u, 2u } ignLoadAx[14] */
/* ITEM {  766u,  1600u, 2u } ignLoadAx[15] */
/* ITEM { 3310u,   500u, 2u } lambdaRpmAx[0] */
/* ITEM { 3312u,   950u, 2u } lambdaRpmAx[1] */
/* ITEM { 3314u,  1400u, 2u } lambdaRpmAx[2] */
/* ITEM { 3316u,  1850u, 2u } lambdaRpmAx[3] */
/* ITEM { 3318u,  2300u, 2u } lambdaRpmAx[4] */
/* ITEM { 3320u,  2750u, 2u } lambdaRpmAx[5] */
/* ITEM { 3322u,  3200u, 2u } lambdaRpmAx[6] */
/* ITEM { 3324u,  3650u, 2u } lambdaRpmAx[7] */
/* ITEM { 3326u,  4100u, 2u } lambdaRpmAx[8] */
/* ITEM { 3328u,  4550u, 2u } lambdaRpmAx[9] */
/* ITEM { 3330u,  5000u, 2u } lambdaRpmAx[10] */
/* ITEM { 3332u,  5450u, 2u } lambdaRpmAx[11] */
/* ITEM { 3334u,  5900u, 2u } lambdaRpmAx[12] */
/* ITEM { 3336u,  6350u, 2u } lambdaRpmAx[13] */
/* ITEM { 3338u,  6800u, 2u } lambdaRpmAx[14] */
/* ITEM { 3340u,  7250u, 2u } lambdaRpmAx[15] */
/* ITEM { 3342u,     0u, 2u } lambdaLoadAx[0] */
/* ITEM { 3344u,    10u, 2u } lambdaLoadAx[1] */
/* ITEM { 3346u,    20u, 2u } lambdaLoadAx[2] */
/* ITEM { 3348u,    30u, 2u } lambdaLoadAx[3] */
/* ITEM { 3350u,    40u, 2u } lambdaLoadAx[4] */
/* ITEM { 3352u,    55u, 2u } lambdaLoadAx[5] */
/* ITEM { 3354u,    70u, 2u } lambdaLoadAx[6] */
/* ITEM { 3356u,   100u, 2u } lambdaLoadAx[7] */
/* ITEM { 3358u,   130u, 2u } lambdaLoadAx[8] */
/* ITEM { 3360u,   160u, 2u } lambdaLoadAx[9] */
/* ITEM { 3362u,   200u, 2u } lambdaLoadAx[10] */
/* ITEM { 3364u,   250u, 2u } lambdaLoadAx[11] */
/* ITEM { 3366u,   300u, 2u } lambdaLoadAx[12] */
/* ITEM { 3368u,   400u, 2u } lambdaLoadAx[13] */
/* ITEM { 3370u,   500u, 2u } lambdaLoadAx[14] */
/* ITEM { 3372u,  1000u, 2u } lambdaLoadAx[15] */
/* ITEM { 3390u,     0u, 2u } mapEstTpsAx[0] */
/* ITEM { 3392u,    50u, 2u } mapEstTpsAx[1] */
/* ITEM { 3394u,   100u, 2u } mapEstTpsAx[2] */
/* ITEM { 3396u,   200u, 2u } mapEstTpsAx[3] */
/* ITEM { 3398u,   400u, 2u } mapEstTpsAx[4] */
/* ITEM { 3400u,   600u, 2u } mapEstTpsAx[5] */
/* ITEM { 3402u,   800u, 2u } mapEstTpsAx[6] */
/* ITEM { 3404u,  1000u, 2u } mapEstTpsAx[7] */
/* ITEM { 3374u,   800u, 2u } mapEstRpmAx[0] */
/* ITEM { 3376u,  1500u, 2u } mapEstRpmAx[1] */
/* ITEM { 3378u,  2000u, 2u } mapEstRpmAx[2] */
/* ITEM { 3380u,  2500u, 2u } mapEstRpmAx[3] */
/* ITEM { 3382u,  3000u, 2u } mapEstRpmAx[4] */
/* ITEM { 3384u,  4000u, 2u } mapEstRpmAx[5] */
/* ITEM { 3386u,  5000u, 2u } mapEstRpmAx[6] */
/* ITEM { 3388u,  6500u, 2u } mapEstRpmAx[7] */
/* ITEM { 3406u,   100u, 1u } mapEstimate[0] */
/* ITEM { 3407u,   100u, 1u } mapEstimate[1] */
/* ITEM { 3408u,   100u, 1u } mapEstimate[2] */
/* ITEM { 3409u,   100u, 1u } mapEstimate[3] */
/* ITEM { 3410u,   100u, 1u } mapEstimate[4] */
/* ITEM { 3411u,   100u, 1u } mapEstimate[5] */
/* ITEM { 3412u,   100u, 1u } mapEstimate[6] */
/* ITEM { 3413u,   100u, 1u } mapEstimate[7] */
/* ITEM { 3414u,   100u, 1u } mapEstimate[8] */
/* ITEM { 3415u,   100u, 1u } mapEstimate[9] */
/* ITEM { 3416u,   100u, 1u } mapEstimate[10] */
/* ITEM { 3417u,   100u, 1u } mapEstimate[11] */
/* ITEM { 3418u,   100u, 1u } mapEstimate[12] */
/* ITEM { 3419u,   100u, 1u } mapEstimate[13] */
/* ITEM { 3420u,   100u, 1u } mapEstimate[14] */
/* ITEM { 3421u,   100u, 1u } mapEstimate[15] */
/* ITEM { 3422u,   100u, 1u } mapEstimate[16] */
/* ITEM { 3423u,   100u, 1u } mapEstimate[17] */
/* ITEM { 3424u,   100u, 1u } mapEstimate[18] */
/* ITEM { 3425u,   100u, 1u } mapEstimate[19] */
/* ITEM { 3426u,   100u, 1u } mapEstimate[20] */
/* ITEM { 3427u,   100u, 1u } mapEstimate[21] */
/* ITEM { 3428u,   100u, 1u } mapEstimate[22] */
/* ITEM { 3429u,   100u, 1u } mapEstimate[23] */
/* ITEM { 3430u,   100u, 1u } mapEstimate[24] */
/* ITEM { 3431u,   100u, 1u } mapEstimate[25] */
/* ITEM { 3432u,   100u, 1u } mapEstimate[26] */
/* ITEM { 3433u,   100u, 1u } mapEstimate[27] */
/* ITEM { 3434u,   100u, 1u } mapEstimate[28] */
/* ITEM { 3435u,   100u, 1u } mapEstimate[29] */
/* ITEM { 3436u,   100u, 1u } mapEstimate[30] */
/* ITEM { 3437u,   100u, 1u } mapEstimate[31] */
/* ITEM { 3438u,   100u, 1u } mapEstimate[32] */
/* ITEM { 3439u,   100u, 1u } mapEstimate[33] */
/* ITEM { 3440u,   100u, 1u } mapEstimate[34] */
/* ITEM { 3441u,   100u, 1u } mapEstimate[35] */
/* ITEM { 3442u,   100u, 1u } mapEstimate[36] */
/* ITEM { 3443u,   100u, 1u } mapEstimate[37] */
/* ITEM { 3444u,   100u, 1u } mapEstimate[38] */
/* ITEM { 3445u,   100u, 1u } mapEstimate[39] */
/* ITEM { 3446u,   100u, 1u } mapEstimate[40] */
/* ITEM { 3447u,   100u, 1u } mapEstimate[41] */
/* ITEM { 3448u,   105u, 1u } mapEstimate[42] */
/* ITEM { 3449u,   115u, 1u } mapEstimate[43] */
/* ITEM { 3450u,   125u, 1u } mapEstimate[44] */
/* ITEM { 3451u,   125u, 1u } mapEstimate[45] */
/* ITEM { 3452u,   120u, 1u } mapEstimate[46] */
/* ITEM { 3453u,   115u, 1u } mapEstimate[47] */
/* ITEM { 3454u,   100u, 1u } mapEstimate[48] */
/* ITEM { 3455u,   100u, 1u } mapEstimate[49] */
/* ITEM { 3456u,   110u, 1u } mapEstimate[50] */
/* ITEM { 3457u,   125u, 1u } mapEstimate[51] */
/* ITEM { 3458u,   140u, 1u } mapEstimate[52] */
/* ITEM { 3459u,   140u, 1u } mapEstimate[53] */
/* ITEM { 3460u,   135u, 1u } mapEstimate[54] */
/* ITEM { 3461u,   125u, 1u } mapEstimate[55] */
/* ITEM { 3462u,   100u, 1u } mapEstimate[56] */
/* ITEM { 3463u,   105u, 1u } mapEstimate[57] */
/* ITEM { 3464u,   115u, 1u } mapEstimate[58] */
/* ITEM { 3465u,   135u, 1u } mapEstimate[59] */
/* ITEM { 3466u,   150u, 1u } mapEstimate[60] */
/* ITEM { 3467u,   150u, 1u } mapEstimate[61] */
/* ITEM { 3468u,   145u, 1u } mapEstimate[62] */
/* ITEM { 3469u,   135u, 1u } mapEstimate[63] */
/* ITEM { 3493u,     1u, 1u } stftEnable */
/* ITEM { 3506u,    10u, 1u } stftMaxAdd[0] */
/* ITEM { 3507u,     0u, 1u } stftMaxAdd[1] */
/* ITEM { 3508u,     5u, 1u } stftMaxAdd[2] */
/* ITEM { 3509u,    10u, 1u } stftMaxAdd[3] */
/* ITEM { 3510u,    10u, 1u } stftMaxRemove[0] */
/* ITEM { 3511u,     0u, 1u } stftMaxRemove[1] */
/* ITEM { 3512u,     0u, 1u } stftMaxRemove[2] */
/* ITEM { 3513u,    10u, 1u } stftMaxRemove[3] */
/* ITEM { 3500u,     2u, 1u } stftOverrunLoad */
/* ITEM { 3501u,    40u, 1u } stftPowerLoad */
/* ITEM { 2418u,  2000u, 2u } overrunRpm */
/* ITEM { 2422u,  1600u, 2u } overrunResume */
/* ITEM { 2420u,    20u, 2u } overrunTpsX10 */
/* ITEM { 2670u, 11150u, 2u } cltMaxDegX10 */
/* ITEM { 2426u,     1u, 1u } idleEnable */
/* ITEM { 2476u,    75u, 2u } idleBaseVal[0] */
/* ITEM { 2478u,    68u, 2u } idleBaseVal[1] */
/* ITEM { 2480u,    52u, 2u } idleBaseVal[2] */
/* ITEM { 2482u,    37u, 2u } idleBaseVal[3] */
/* ITEM { 2484u,    30u, 2u } idleBaseVal[4] */
/* ITEM { 2486u,    26u, 2u } idleBaseVal[5] */
/* ITEM { 2488u,    26u, 2u } idleBaseVal[6] */
/* ITEM { 2490u,    26u, 2u } idleBaseVal[7] */
/* ITEM { 2498u,   300u, 2u } idleRpmBand */
/* ITEM { 2496u,    20u, 2u } idleRangeX10 */
/* ITEM { 2492u,     3u, 2u } idleKp */
/* ITEM { 2494u,     2u, 2u } idleKi */
/* ITEM { 2710u,    20u, 2u } idlePedalX10 */
/* ITEM { 2712u,  1000u, 2u } idleStartMs */
/* ITEM { 3838u,    64u, 1u } ignMap[0] */
/* ITEM { 3839u,    64u, 1u } ignMap[1] */
/* ITEM { 3840u,    64u, 1u } ignMap[2] */
/* ITEM { 3841u,    64u, 1u } ignMap[3] */
/* ITEM { 3842u,    66u, 1u } ignMap[4] */
/* ITEM { 3843u,    72u, 1u } ignMap[5] */
/* ITEM { 3844u,    80u, 1u } ignMap[6] */
/* ITEM { 3845u,    95u, 1u } ignMap[7] */
/* ITEM { 3846u,    97u, 1u } ignMap[8] */
/* ITEM { 3847u,    97u, 1u } ignMap[9] */
/* ITEM { 3848u,    96u, 1u } ignMap[10] */
/* ITEM { 3849u,    96u, 1u } ignMap[11] */
/* ITEM { 3850u,   100u, 1u } ignMap[12] */
/* ITEM { 3851u,   107u, 1u } ignMap[13] */
/* ITEM { 3852u,   114u, 1u } ignMap[14] */
/* ITEM { 3853u,   120u, 1u } ignMap[15] */
/* ITEM { 3854u,    64u, 1u } ignMap[16] */
/* ITEM { 3855u,    64u, 1u } ignMap[17] */
/* ITEM { 3856u,    64u, 1u } ignMap[18] */
/* ITEM { 3857u,    64u, 1u } ignMap[19] */
/* ITEM { 3858u,    66u, 1u } ignMap[20] */
/* ITEM { 3859u,    72u, 1u } ignMap[21] */
/* ITEM { 3860u,    80u, 1u } ignMap[22] */
/* ITEM { 3861u,    95u, 1u } ignMap[23] */
/* ITEM { 3862u,    97u, 1u } ignMap[24] */
/* ITEM { 3863u,    97u, 1u } ignMap[25] */
/* ITEM { 3864u,    96u, 1u } ignMap[26] */
/* ITEM { 3865u,    96u, 1u } ignMap[27] */
/* ITEM { 3866u,   100u, 1u } ignMap[28] */
/* ITEM { 3867u,   107u, 1u } ignMap[29] */
/* ITEM { 3868u,   114u, 1u } ignMap[30] */
/* ITEM { 3869u,   120u, 1u } ignMap[31] */
/* ITEM { 3870u,    64u, 1u } ignMap[32] */
/* ITEM { 3871u,    64u, 1u } ignMap[33] */
/* ITEM { 3872u,    64u, 1u } ignMap[34] */
/* ITEM { 3873u,    64u, 1u } ignMap[35] */
/* ITEM { 3874u,    66u, 1u } ignMap[36] */
/* ITEM { 3875u,    72u, 1u } ignMap[37] */
/* ITEM { 3876u,    80u, 1u } ignMap[38] */
/* ITEM { 3877u,   115u, 1u } ignMap[39] */
/* ITEM { 3878u,   123u, 1u } ignMap[40] */
/* ITEM { 3879u,   124u, 1u } ignMap[41] */
/* ITEM { 3880u,   126u, 1u } ignMap[42] */
/* ITEM { 3881u,   119u, 1u } ignMap[43] */
/* ITEM { 3882u,   117u, 1u } ignMap[44] */
/* ITEM { 3883u,   116u, 1u } ignMap[45] */
/* ITEM { 3884u,   119u, 1u } ignMap[46] */
/* ITEM { 3885u,   122u, 1u } ignMap[47] */
/* ITEM { 3886u,    61u, 1u } ignMap[48] */
/* ITEM { 3887u,    64u, 1u } ignMap[49] */
/* ITEM { 3888u,    64u, 1u } ignMap[50] */
/* ITEM { 3889u,    64u, 1u } ignMap[51] */
/* ITEM { 3890u,    66u, 1u } ignMap[52] */
/* ITEM { 3891u,    72u, 1u } ignMap[53] */
/* ITEM { 3892u,    80u, 1u } ignMap[54] */
/* ITEM { 3893u,   112u, 1u } ignMap[55] */
/* ITEM { 3894u,   119u, 1u } ignMap[56] */
/* ITEM { 3895u,   121u, 1u } ignMap[57] */
/* ITEM { 3896u,   122u, 1u } ignMap[58] */
/* ITEM { 3897u,   118u, 1u } ignMap[59] */
/* ITEM { 3898u,   115u, 1u } ignMap[60] */
/* ITEM { 3899u,   114u, 1u } ignMap[61] */
/* ITEM { 3900u,   117u, 1u } ignMap[62] */
/* ITEM { 3901u,   121u, 1u } ignMap[63] */
/* ITEM { 3902u,    54u, 1u } ignMap[64] */
/* ITEM { 3903u,    64u, 1u } ignMap[65] */
/* ITEM { 3904u,    64u, 1u } ignMap[66] */
/* ITEM { 3905u,    64u, 1u } ignMap[67] */
/* ITEM { 3906u,    66u, 1u } ignMap[68] */
/* ITEM { 3907u,    72u, 1u } ignMap[69] */
/* ITEM { 3908u,    80u, 1u } ignMap[70] */
/* ITEM { 3909u,   107u, 1u } ignMap[71] */
/* ITEM { 3910u,   114u, 1u } ignMap[72] */
/* ITEM { 3911u,   115u, 1u } ignMap[73] */
/* ITEM { 3912u,   117u, 1u } ignMap[74] */
/* ITEM { 3913u,   115u, 1u } ignMap[75] */
/* ITEM { 3914u,   111u, 1u } ignMap[76] */
/* ITEM { 3915u,   111u, 1u } ignMap[77] */
/* ITEM { 3916u,   115u, 1u } ignMap[78] */
/* ITEM { 3917u,   120u, 1u } ignMap[79] */
/* ITEM { 3918u,    49u, 1u } ignMap[80] */
/* ITEM { 3919u,    70u, 1u } ignMap[81] */
/* ITEM { 3920u,    79u, 1u } ignMap[82] */
/* ITEM { 3921u,    85u, 1u } ignMap[83] */
/* ITEM { 3922u,    87u, 1u } ignMap[84] */
/* ITEM { 3923u,    92u, 1u } ignMap[85] */
/* ITEM { 3924u,    94u, 1u } ignMap[86] */
/* ITEM { 3925u,   102u, 1u } ignMap[87] */
/* ITEM { 3926u,   108u, 1u } ignMap[88] */
/* ITEM { 3927u,   109u, 1u } ignMap[89] */
/* ITEM { 3928u,   111u, 1u } ignMap[90] */
/* ITEM { 3929u,   109u, 1u } ignMap[91] */
/* ITEM { 3930u,   106u, 1u } ignMap[92] */
/* ITEM { 3931u,   106u, 1u } ignMap[93] */
/* ITEM { 3932u,   110u, 1u } ignMap[94] */
/* ITEM { 3933u,   115u, 1u } ignMap[95] */
/* ITEM { 3934u,    44u, 1u } ignMap[96] */
/* ITEM { 3935u,    62u, 1u } ignMap[97] */
/* ITEM { 3936u,    71u, 1u } ignMap[98] */
/* ITEM { 3937u,    77u, 1u } ignMap[99] */
/* ITEM { 3938u,    80u, 1u } ignMap[100] */
/* ITEM { 3939u,    84u, 1u } ignMap[101] */
/* ITEM { 3940u,    88u, 1u } ignMap[102] */
/* ITEM { 3941u,    97u, 1u } ignMap[103] */
/* ITEM { 3942u,   102u, 1u } ignMap[104] */
/* ITEM { 3943u,   104u, 1u } ignMap[105] */
/* ITEM { 3944u,   106u, 1u } ignMap[106] */
/* ITEM { 3945u,   104u, 1u } ignMap[107] */
/* ITEM { 3946u,   102u, 1u } ignMap[108] */
/* ITEM { 3947u,   102u, 1u } ignMap[109] */
/* ITEM { 3948u,   106u, 1u } ignMap[110] */
/* ITEM { 3949u,   110u, 1u } ignMap[111] */
/* ITEM { 3950u,    40u, 1u } ignMap[112] */
/* ITEM { 3951u,    53u, 1u } ignMap[113] */
/* ITEM { 3952u,    60u, 1u } ignMap[114] */
/* ITEM { 3953u,    69u, 1u } ignMap[115] */
/* ITEM { 3954u,    73u, 1u } ignMap[116] */
/* ITEM { 3955u,    77u, 1u } ignMap[117] */
/* ITEM { 3956u,    81u, 1u } ignMap[118] */
/* ITEM { 3957u,    92u, 1u } ignMap[119] */
/* ITEM { 3958u,    97u, 1u } ignMap[120] */
/* ITEM { 3959u,   100u, 1u } ignMap[121] */
/* ITEM { 3960u,   102u, 1u } ignMap[122] */
/* ITEM { 3961u,   100u, 1u } ignMap[123] */
/* ITEM { 3962u,    99u, 1u } ignMap[124] */
/* ITEM { 3963u,    99u, 1u } ignMap[125] */
/* ITEM { 3964u,   103u, 1u } ignMap[126] */
/* ITEM { 3965u,   106u, 1u } ignMap[127] */
/* ITEM { 3966u,    40u, 1u } ignMap[128] */
/* ITEM { 3967u,    45u, 1u } ignMap[129] */
/* ITEM { 3968u,    49u, 1u } ignMap[130] */
/* ITEM { 3969u,    57u, 1u } ignMap[131] */
/* ITEM { 3970u,    61u, 1u } ignMap[132] */
/* ITEM { 3971u,    66u, 1u } ignMap[133] */
/* ITEM { 3972u,    69u, 1u } ignMap[134] */
/* ITEM { 3973u,    83u, 1u } ignMap[135] */
/* ITEM { 3974u,    88u, 1u } ignMap[136] */
/* ITEM { 3975u,    92u, 1u } ignMap[137] */
/* ITEM { 3976u,    94u, 1u } ignMap[138] */
/* ITEM { 3977u,    94u, 1u } ignMap[139] */
/* ITEM { 3978u,    91u, 1u } ignMap[140] */
/* ITEM { 3979u,    93u, 1u } ignMap[141] */
/* ITEM { 3980u,    99u, 1u } ignMap[142] */
/* ITEM { 3981u,   102u, 1u } ignMap[143] */
/* ITEM { 3982u,    40u, 1u } ignMap[144] */
/* ITEM { 3983u,    41u, 1u } ignMap[145] */
/* ITEM { 3984u,    44u, 1u } ignMap[146] */
/* ITEM { 3985u,    49u, 1u } ignMap[147] */
/* ITEM { 3986u,    55u, 1u } ignMap[148] */
/* ITEM { 3987u,    59u, 1u } ignMap[149] */
/* ITEM { 3988u,    62u, 1u } ignMap[150] */
/* ITEM { 3989u,    74u, 1u } ignMap[151] */
/* ITEM { 3990u,    82u, 1u } ignMap[152] */
/* ITEM { 3991u,    88u, 1u } ignMap[153] */
/* ITEM { 3992u,    88u, 1u } ignMap[154] */
/* ITEM { 3993u,    88u, 1u } ignMap[155] */
/* ITEM { 3994u,    86u, 1u } ignMap[156] */
/* ITEM { 3995u,    90u, 1u } ignMap[157] */
/* ITEM { 3996u,    96u, 1u } ignMap[158] */
/* ITEM { 3997u,    98u, 1u } ignMap[159] */
/* ITEM { 3998u,    40u, 1u } ignMap[160] */
/* ITEM { 3999u,    40u, 1u } ignMap[161] */
/* ITEM { 4000u,    42u, 1u } ignMap[162] */
/* ITEM { 4001u,    46u, 1u } ignMap[163] */
/* ITEM { 4002u,    50u, 1u } ignMap[164] */
/* ITEM { 4003u,    54u, 1u } ignMap[165] */
/* ITEM { 4004u,    57u, 1u } ignMap[166] */
/* ITEM { 4005u,    68u, 1u } ignMap[167] */
/* ITEM { 4006u,    76u, 1u } ignMap[168] */
/* ITEM { 4007u,    81u, 1u } ignMap[169] */
/* ITEM { 4008u,    79u, 1u } ignMap[170] */
/* ITEM { 4009u,    81u, 1u } ignMap[171] */
/* ITEM { 4010u,    82u, 1u } ignMap[172] */
/* ITEM { 4011u,    85u, 1u } ignMap[173] */
/* ITEM { 4012u,    90u, 1u } ignMap[174] */
/* ITEM { 4013u,    93u, 1u } ignMap[175] */
/* ITEM { 4014u,    40u, 1u } ignMap[176] */
/* ITEM { 4015u,    40u, 1u } ignMap[177] */
/* ITEM { 4016u,    40u, 1u } ignMap[178] */
/* ITEM { 4017u,    40u, 1u } ignMap[179] */
/* ITEM { 4018u,    43u, 1u } ignMap[180] */
/* ITEM { 4019u,    45u, 1u } ignMap[181] */
/* ITEM { 4020u,    48u, 1u } ignMap[182] */
/* ITEM { 4021u,    61u, 1u } ignMap[183] */
/* ITEM { 4022u,    66u, 1u } ignMap[184] */
/* ITEM { 4023u,    70u, 1u } ignMap[185] */
/* ITEM { 4024u,    69u, 1u } ignMap[186] */
/* ITEM { 4025u,    71u, 1u } ignMap[187] */
/* ITEM { 4026u,    72u, 1u } ignMap[188] */
/* ITEM { 4027u,    76u, 1u } ignMap[189] */
/* ITEM { 4028u,    81u, 1u } ignMap[190] */
/* ITEM { 4029u,    83u, 1u } ignMap[191] */
/* ITEM { 4030u,    40u, 1u } ignMap[192] */
/* ITEM { 4031u,    40u, 1u } ignMap[193] */
/* ITEM { 4032u,    40u, 1u } ignMap[194] */
/* ITEM { 4033u,    40u, 1u } ignMap[195] */
/* ITEM { 4034u,    40u, 1u } ignMap[196] */
/* ITEM { 4035u,    42u, 1u } ignMap[197] */
/* ITEM { 4036u,    44u, 1u } ignMap[198] */
/* ITEM { 4037u,    56u, 1u } ignMap[199] */
/* ITEM { 4038u,    60u, 1u } ignMap[200] */
/* ITEM { 4039u,    64u, 1u } ignMap[201] */
/* ITEM { 4040u,    64u, 1u } ignMap[202] */
/* ITEM { 4041u,    66u, 1u } ignMap[203] */
/* ITEM { 4042u,    68u, 1u } ignMap[204] */
/* ITEM { 4043u,    72u, 1u } ignMap[205] */
/* ITEM { 4044u,    76u, 1u } ignMap[206] */
/* ITEM { 4045u,    78u, 1u } ignMap[207] */
/* ITEM { 4046u,    40u, 1u } ignMap[208] */
/* ITEM { 4047u,    40u, 1u } ignMap[209] */
/* ITEM { 4048u,    40u, 1u } ignMap[210] */
/* ITEM { 4049u,    40u, 1u } ignMap[211] */
/* ITEM { 4050u,    40u, 1u } ignMap[212] */
/* ITEM { 4051u,    40u, 1u } ignMap[213] */
/* ITEM { 4052u,    40u, 1u } ignMap[214] */
/* ITEM { 4053u,    51u, 1u } ignMap[215] */
/* ITEM { 4054u,    54u, 1u } ignMap[216] */
/* ITEM { 4055u,    59u, 1u } ignMap[217] */
/* ITEM { 4056u,    60u, 1u } ignMap[218] */
/* ITEM { 4057u,    62u, 1u } ignMap[219] */
/* ITEM { 4058u,    65u, 1u } ignMap[220] */
/* ITEM { 4059u,    68u, 1u } ignMap[221] */
/* ITEM { 4060u,    72u, 1u } ignMap[222] */
/* ITEM { 4061u,    74u, 1u } ignMap[223] */
/* ITEM { 4062u,    40u, 1u } ignMap[224] */
/* ITEM { 4063u,    40u, 1u } ignMap[225] */
/* ITEM { 4064u,    40u, 1u } ignMap[226] */
/* ITEM { 4065u,    40u, 1u } ignMap[227] */
/* ITEM { 4066u,    40u, 1u } ignMap[228] */
/* ITEM { 4067u,    40u, 1u } ignMap[229] */
/* ITEM { 4068u,    40u, 1u } ignMap[230] */
/* ITEM { 4069u,    45u, 1u } ignMap[231] */
/* ITEM { 4070u,    48u, 1u } ignMap[232] */
/* ITEM { 4071u,    54u, 1u } ignMap[233] */
/* ITEM { 4072u,    57u, 1u } ignMap[234] */
/* ITEM { 4073u,    59u, 1u } ignMap[235] */
/* ITEM { 4074u,    60u, 1u } ignMap[236] */
/* ITEM { 4075u,    64u, 1u } ignMap[237] */
/* ITEM { 4076u,    68u, 1u } ignMap[238] */
/* ITEM { 4077u,    71u, 1u } ignMap[239] */
/* ITEM { 4078u,    40u, 1u } ignMap[240] */
/* ITEM { 4079u,    40u, 1u } ignMap[241] */
/* ITEM { 4080u,    40u, 1u } ignMap[242] */
/* ITEM { 4081u,    40u, 1u } ignMap[243] */
/* ITEM { 4082u,    40u, 1u } ignMap[244] */
/* ITEM { 4083u,    40u, 1u } ignMap[245] */
/* ITEM { 4084u,    40u, 1u } ignMap[246] */
/* ITEM { 4085u,    40u, 1u } ignMap[247] */
/* ITEM { 4086u,    42u, 1u } ignMap[248] */
/* ITEM { 4087u,    48u, 1u } ignMap[249] */
/* ITEM { 4088u,    51u, 1u } ignMap[250] */
/* ITEM { 4089u,    52u, 1u } ignMap[251] */
/* ITEM { 4090u,    54u, 1u } ignMap[252] */
/* ITEM { 4091u,    58u, 1u } ignMap[253] */
/* ITEM { 4092u,    62u, 1u } ignMap[254] */
/* ITEM { 4093u,    64u, 1u } ignMap[255] */
/* ITEM {  768u,   147u, 1u } afrMap[0] */
/* ITEM {  769u,   147u, 1u } afrMap[1] */
/* ITEM {  770u,   147u, 1u } afrMap[2] */
/* ITEM {  771u,   147u, 1u } afrMap[3] */
/* ITEM {  772u,   147u, 1u } afrMap[4] */
/* ITEM {  773u,   147u, 1u } afrMap[5] */
/* ITEM {  774u,   147u, 1u } afrMap[6] */
/* ITEM {  775u,   147u, 1u } afrMap[7] */
/* ITEM {  776u,   147u, 1u } afrMap[8] */
/* ITEM {  777u,   147u, 1u } afrMap[9] */
/* ITEM {  778u,   147u, 1u } afrMap[10] */
/* ITEM {  779u,   147u, 1u } afrMap[11] */
/* ITEM {  780u,   147u, 1u } afrMap[12] */
/* ITEM {  781u,   147u, 1u } afrMap[13] */
/* ITEM {  782u,   147u, 1u } afrMap[14] */
/* ITEM {  783u,   147u, 1u } afrMap[15] */
/* ITEM {  784u,   147u, 1u } afrMap[16] */
/* ITEM {  785u,   147u, 1u } afrMap[17] */
/* ITEM {  786u,   147u, 1u } afrMap[18] */
/* ITEM {  787u,   147u, 1u } afrMap[19] */
/* ITEM {  788u,   147u, 1u } afrMap[20] */
/* ITEM {  789u,   147u, 1u } afrMap[21] */
/* ITEM {  790u,   147u, 1u } afrMap[22] */
/* ITEM {  791u,   147u, 1u } afrMap[23] */
/* ITEM {  792u,   147u, 1u } afrMap[24] */
/* ITEM {  793u,   147u, 1u } afrMap[25] */
/* ITEM {  794u,   147u, 1u } afrMap[26] */
/* ITEM {  795u,   147u, 1u } afrMap[27] */
/* ITEM {  796u,   147u, 1u } afrMap[28] */
/* ITEM {  797u,   147u, 1u } afrMap[29] */
/* ITEM {  798u,   147u, 1u } afrMap[30] */
/* ITEM {  799u,   147u, 1u } afrMap[31] */
/* ITEM {  800u,   147u, 1u } afrMap[32] */
/* ITEM {  801u,   147u, 1u } afrMap[33] */
/* ITEM {  802u,   147u, 1u } afrMap[34] */
/* ITEM {  803u,   147u, 1u } afrMap[35] */
/* ITEM {  804u,   147u, 1u } afrMap[36] */
/* ITEM {  805u,   147u, 1u } afrMap[37] */
/* ITEM {  806u,   147u, 1u } afrMap[38] */
/* ITEM {  807u,   147u, 1u } afrMap[39] */
/* ITEM {  808u,   147u, 1u } afrMap[40] */
/* ITEM {  809u,   147u, 1u } afrMap[41] */
/* ITEM {  810u,   147u, 1u } afrMap[42] */
/* ITEM {  811u,   147u, 1u } afrMap[43] */
/* ITEM {  812u,   147u, 1u } afrMap[44] */
/* ITEM {  813u,   147u, 1u } afrMap[45] */
/* ITEM {  814u,   147u, 1u } afrMap[46] */
/* ITEM {  815u,   147u, 1u } afrMap[47] */
/* ITEM {  816u,   147u, 1u } afrMap[48] */
/* ITEM {  817u,   147u, 1u } afrMap[49] */
/* ITEM {  818u,   147u, 1u } afrMap[50] */
/* ITEM {  819u,   147u, 1u } afrMap[51] */
/* ITEM {  820u,   147u, 1u } afrMap[52] */
/* ITEM {  821u,   147u, 1u } afrMap[53] */
/* ITEM {  822u,   147u, 1u } afrMap[54] */
/* ITEM {  823u,   147u, 1u } afrMap[55] */
/* ITEM {  824u,   147u, 1u } afrMap[56] */
/* ITEM {  825u,   147u, 1u } afrMap[57] */
/* ITEM {  826u,   147u, 1u } afrMap[58] */
/* ITEM {  827u,   147u, 1u } afrMap[59] */
/* ITEM {  828u,   147u, 1u } afrMap[60] */
/* ITEM {  829u,   147u, 1u } afrMap[61] */
/* ITEM {  830u,   147u, 1u } afrMap[62] */
/* ITEM {  831u,   147u, 1u } afrMap[63] */
/* ITEM {  832u,   147u, 1u } afrMap[64] */
/* ITEM {  833u,   147u, 1u } afrMap[65] */
/* ITEM {  834u,   147u, 1u } afrMap[66] */
/* ITEM {  835u,   147u, 1u } afrMap[67] */
/* ITEM {  836u,   147u, 1u } afrMap[68] */
/* ITEM {  837u,   147u, 1u } afrMap[69] */
/* ITEM {  838u,   147u, 1u } afrMap[70] */
/* ITEM {  839u,   147u, 1u } afrMap[71] */
/* ITEM {  840u,   147u, 1u } afrMap[72] */
/* ITEM {  841u,   147u, 1u } afrMap[73] */
/* ITEM {  842u,   147u, 1u } afrMap[74] */
/* ITEM {  843u,   147u, 1u } afrMap[75] */
/* ITEM {  844u,   147u, 1u } afrMap[76] */
/* ITEM {  845u,   147u, 1u } afrMap[77] */
/* ITEM {  846u,   147u, 1u } afrMap[78] */
/* ITEM {  847u,   147u, 1u } afrMap[79] */
/* ITEM {  848u,   147u, 1u } afrMap[80] */
/* ITEM {  849u,   147u, 1u } afrMap[81] */
/* ITEM {  850u,   147u, 1u } afrMap[82] */
/* ITEM {  851u,   147u, 1u } afrMap[83] */
/* ITEM {  852u,   147u, 1u } afrMap[84] */
/* ITEM {  853u,   147u, 1u } afrMap[85] */
/* ITEM {  854u,   147u, 1u } afrMap[86] */
/* ITEM {  855u,   147u, 1u } afrMap[87] */
/* ITEM {  856u,   147u, 1u } afrMap[88] */
/* ITEM {  857u,   147u, 1u } afrMap[89] */
/* ITEM {  858u,   147u, 1u } afrMap[90] */
/* ITEM {  859u,   147u, 1u } afrMap[91] */
/* ITEM {  860u,   147u, 1u } afrMap[92] */
/* ITEM {  861u,   147u, 1u } afrMap[93] */
/* ITEM {  862u,   147u, 1u } afrMap[94] */
/* ITEM {  863u,   147u, 1u } afrMap[95] */
/* ITEM {  864u,   147u, 1u } afrMap[96] */
/* ITEM {  865u,   147u, 1u } afrMap[97] */
/* ITEM {  866u,   147u, 1u } afrMap[98] */
/* ITEM {  867u,   147u, 1u } afrMap[99] */
/* ITEM {  868u,   147u, 1u } afrMap[100] */
/* ITEM {  869u,   147u, 1u } afrMap[101] */
/* ITEM {  870u,   147u, 1u } afrMap[102] */
/* ITEM {  871u,   147u, 1u } afrMap[103] */
/* ITEM {  872u,   147u, 1u } afrMap[104] */
/* ITEM {  873u,   147u, 1u } afrMap[105] */
/* ITEM {  874u,   147u, 1u } afrMap[106] */
/* ITEM {  875u,   147u, 1u } afrMap[107] */
/* ITEM {  876u,   147u, 1u } afrMap[108] */
/* ITEM {  877u,   147u, 1u } afrMap[109] */
/* ITEM {  878u,   147u, 1u } afrMap[110] */
/* ITEM {  879u,   147u, 1u } afrMap[111] */
/* ITEM {  880u,   147u, 1u } afrMap[112] */
/* ITEM {  881u,   147u, 1u } afrMap[113] */
/* ITEM {  882u,   147u, 1u } afrMap[114] */
/* ITEM {  883u,   147u, 1u } afrMap[115] */
/* ITEM {  884u,   147u, 1u } afrMap[116] */
/* ITEM {  885u,   147u, 1u } afrMap[117] */
/* ITEM {  886u,   147u, 1u } afrMap[118] */
/* ITEM {  887u,   147u, 1u } afrMap[119] */
/* ITEM {  888u,   147u, 1u } afrMap[120] */
/* ITEM {  889u,   147u, 1u } afrMap[121] */
/* ITEM {  890u,   147u, 1u } afrMap[122] */
/* ITEM {  891u,   147u, 1u } afrMap[123] */
/* ITEM {  892u,   147u, 1u } afrMap[124] */
/* ITEM {  893u,   147u, 1u } afrMap[125] */
/* ITEM {  894u,   147u, 1u } afrMap[126] */
/* ITEM {  895u,   147u, 1u } afrMap[127] */
/* ITEM {  896u,   147u, 1u } afrMap[128] */
/* ITEM {  897u,   147u, 1u } afrMap[129] */
/* ITEM {  898u,   147u, 1u } afrMap[130] */
/* ITEM {  899u,   147u, 1u } afrMap[131] */
/* ITEM {  900u,   147u, 1u } afrMap[132] */
/* ITEM {  901u,   147u, 1u } afrMap[133] */
/* ITEM {  902u,   147u, 1u } afrMap[134] */
/* ITEM {  903u,   147u, 1u } afrMap[135] */
/* ITEM {  904u,   147u, 1u } afrMap[136] */
/* ITEM {  905u,   147u, 1u } afrMap[137] */
/* ITEM {  906u,   147u, 1u } afrMap[138] */
/* ITEM {  907u,   147u, 1u } afrMap[139] */
/* ITEM {  908u,   147u, 1u } afrMap[140] */
/* ITEM {  909u,   147u, 1u } afrMap[141] */
/* ITEM {  910u,   147u, 1u } afrMap[142] */
/* ITEM {  911u,   147u, 1u } afrMap[143] */
/* ITEM {  912u,   147u, 1u } afrMap[144] */
/* ITEM {  913u,   147u, 1u } afrMap[145] */
/* ITEM {  914u,   147u, 1u } afrMap[146] */
/* ITEM {  915u,   147u, 1u } afrMap[147] */
/* ITEM {  916u,   147u, 1u } afrMap[148] */
/* ITEM {  917u,   147u, 1u } afrMap[149] */
/* ITEM {  918u,   147u, 1u } afrMap[150] */
/* ITEM {  919u,   147u, 1u } afrMap[151] */
/* ITEM {  920u,   147u, 1u } afrMap[152] */
/* ITEM {  921u,   147u, 1u } afrMap[153] */
/* ITEM {  922u,   147u, 1u } afrMap[154] */
/* ITEM {  923u,   147u, 1u } afrMap[155] */
/* ITEM {  924u,   147u, 1u } afrMap[156] */
/* ITEM {  925u,   147u, 1u } afrMap[157] */
/* ITEM {  926u,   147u, 1u } afrMap[158] */
/* ITEM {  927u,   147u, 1u } afrMap[159] */
/* ITEM {  928u,   147u, 1u } afrMap[160] */
/* ITEM {  929u,   147u, 1u } afrMap[161] */
/* ITEM {  930u,   147u, 1u } afrMap[162] */
/* ITEM {  931u,   147u, 1u } afrMap[163] */
/* ITEM {  932u,   147u, 1u } afrMap[164] */
/* ITEM {  933u,   147u, 1u } afrMap[165] */
/* ITEM {  934u,   147u, 1u } afrMap[166] */
/* ITEM {  935u,   147u, 1u } afrMap[167] */
/* ITEM {  936u,   147u, 1u } afrMap[168] */
/* ITEM {  937u,   147u, 1u } afrMap[169] */
/* ITEM {  938u,   147u, 1u } afrMap[170] */
/* ITEM {  939u,   147u, 1u } afrMap[171] */
/* ITEM {  940u,   147u, 1u } afrMap[172] */
/* ITEM {  941u,   147u, 1u } afrMap[173] */
/* ITEM {  942u,   147u, 1u } afrMap[174] */
/* ITEM {  943u,   147u, 1u } afrMap[175] */
/* ITEM {  944u,   147u, 1u } afrMap[176] */
/* ITEM {  945u,   147u, 1u } afrMap[177] */
/* ITEM {  946u,   147u, 1u } afrMap[178] */
/* ITEM {  947u,   147u, 1u } afrMap[179] */
/* ITEM {  948u,   147u, 1u } afrMap[180] */
/* ITEM {  949u,   147u, 1u } afrMap[181] */
/* ITEM {  950u,   147u, 1u } afrMap[182] */
/* ITEM {  951u,   147u, 1u } afrMap[183] */
/* ITEM {  952u,   147u, 1u } afrMap[184] */
/* ITEM {  953u,   147u, 1u } afrMap[185] */
/* ITEM {  954u,   147u, 1u } afrMap[186] */
/* ITEM {  955u,   147u, 1u } afrMap[187] */
/* ITEM {  956u,   147u, 1u } afrMap[188] */
/* ITEM {  957u,   147u, 1u } afrMap[189] */
/* ITEM {  958u,   147u, 1u } afrMap[190] */
/* ITEM {  959u,   147u, 1u } afrMap[191] */
/* ITEM {  960u,   147u, 1u } afrMap[192] */
/* ITEM {  961u,   147u, 1u } afrMap[193] */
/* ITEM {  962u,   147u, 1u } afrMap[194] */
/* ITEM {  963u,   147u, 1u } afrMap[195] */
/* ITEM {  964u,   147u, 1u } afrMap[196] */
/* ITEM {  965u,   147u, 1u } afrMap[197] */
/* ITEM {  966u,   147u, 1u } afrMap[198] */
/* ITEM {  967u,   147u, 1u } afrMap[199] */
/* ITEM {  968u,   147u, 1u } afrMap[200] */
/* ITEM {  969u,   147u, 1u } afrMap[201] */
/* ITEM {  970u,   147u, 1u } afrMap[202] */
/* ITEM {  971u,   147u, 1u } afrMap[203] */
/* ITEM {  972u,   147u, 1u } afrMap[204] */
/* ITEM {  973u,   147u, 1u } afrMap[205] */
/* ITEM {  974u,   147u, 1u } afrMap[206] */
/* ITEM {  975u,   147u, 1u } afrMap[207] */
/* ITEM {  976u,   140u, 1u } afrMap[208] */
/* ITEM {  977u,   140u, 1u } afrMap[209] */
/* ITEM {  978u,   140u, 1u } afrMap[210] */
/* ITEM {  979u,   140u, 1u } afrMap[211] */
/* ITEM {  980u,   129u, 1u } afrMap[212] */
/* ITEM {  981u,   129u, 1u } afrMap[213] */
/* ITEM {  982u,   121u, 1u } afrMap[214] */
/* ITEM {  983u,   121u, 1u } afrMap[215] */
/* ITEM {  984u,   121u, 1u } afrMap[216] */
/* ITEM {  985u,   121u, 1u } afrMap[217] */
/* ITEM {  986u,   121u, 1u } afrMap[218] */
/* ITEM {  987u,   121u, 1u } afrMap[219] */
/* ITEM {  988u,   121u, 1u } afrMap[220] */
/* ITEM {  989u,   121u, 1u } afrMap[221] */
/* ITEM {  990u,   121u, 1u } afrMap[222] */
/* ITEM {  991u,   121u, 1u } afrMap[223] */
/* ITEM {  992u,   140u, 1u } afrMap[224] */
/* ITEM {  993u,   140u, 1u } afrMap[225] */
/* ITEM {  994u,   140u, 1u } afrMap[226] */
/* ITEM {  995u,   140u, 1u } afrMap[227] */
/* ITEM {  996u,   129u, 1u } afrMap[228] */
/* ITEM {  997u,   129u, 1u } afrMap[229] */
/* ITEM {  998u,   121u, 1u } afrMap[230] */
/* ITEM {  999u,   121u, 1u } afrMap[231] */
/* ITEM { 1000u,   121u, 1u } afrMap[232] */
/* ITEM { 1001u,   121u, 1u } afrMap[233] */
/* ITEM { 1002u,   121u, 1u } afrMap[234] */
/* ITEM { 1003u,   121u, 1u } afrMap[235] */
/* ITEM { 1004u,   121u, 1u } afrMap[236] */
/* ITEM { 1005u,   121u, 1u } afrMap[237] */
/* ITEM { 1006u,   121u, 1u } afrMap[238] */
/* ITEM { 1007u,   121u, 1u } afrMap[239] */
/* ITEM { 1008u,   140u, 1u } afrMap[240] */
/* ITEM { 1009u,   140u, 1u } afrMap[241] */
/* ITEM { 1010u,   140u, 1u } afrMap[242] */
/* ITEM { 1011u,   140u, 1u } afrMap[243] */
/* ITEM { 1012u,   129u, 1u } afrMap[244] */
/* ITEM { 1013u,   129u, 1u } afrMap[245] */
/* ITEM { 1014u,   121u, 1u } afrMap[246] */
/* ITEM { 1015u,   121u, 1u } afrMap[247] */
/* ITEM { 1016u,   121u, 1u } afrMap[248] */
/* ITEM { 1017u,   121u, 1u } afrMap[249] */
/* ITEM { 1018u,   121u, 1u } afrMap[250] */
/* ITEM { 1019u,   121u, 1u } afrMap[251] */
/* ITEM { 1020u,   121u, 1u } afrMap[252] */
/* ITEM { 1021u,   121u, 1u } afrMap[253] */
/* ITEM { 1022u,   121u, 1u } afrMap[254] */
/* ITEM { 1023u,   121u, 1u } afrMap[255] */
/* ITEM { 1024u,  9700u, 2u } cltEnrAx[0] */
/* ITEM { 1026u,  9800u, 2u } cltEnrAx[1] */
/* ITEM { 1028u,  9900u, 2u } cltEnrAx[2] */
/* ITEM { 1030u, 10000u, 2u } cltEnrAx[3] */
/* ITEM { 1032u, 10100u, 2u } cltEnrAx[4] */
/* ITEM { 1034u, 10200u, 2u } cltEnrAx[5] */
/* ITEM { 1036u, 10300u, 2u } cltEnrAx[6] */
/* ITEM { 1038u, 10400u, 2u } cltEnrAx[7] */
/* ITEM { 1040u, 10500u, 2u } cltEnrAx[8] */
/* ITEM { 1042u, 10600u, 2u } cltEnrAx[9] */
/* ITEM { 1044u, 10700u, 2u } cltEnrAx[10] */
/* ITEM { 1046u, 10800u, 2u } cltEnrAx[11] */
/* ITEM { 1048u, 10900u, 2u } cltEnrAx[12] */
/* ITEM { 1050u, 11000u, 2u } cltEnrAx[13] */
/* ITEM { 1052u, 11100u, 2u } cltEnrAx[14] */
/* ITEM { 1054u, 11200u, 2u } cltEnrAx[15] */
/* ITEM { 1056u,   150u, 1u } cltEnrVal[0] */
/* ITEM { 1057u,   143u, 1u } cltEnrVal[1] */
/* ITEM { 1058u,   136u, 1u } cltEnrVal[2] */
/* ITEM { 1059u,   130u, 1u } cltEnrVal[3] */
/* ITEM { 1060u,   125u, 1u } cltEnrVal[4] */
/* ITEM { 1061u,   120u, 1u } cltEnrVal[5] */
/* ITEM { 1062u,   115u, 1u } cltEnrVal[6] */
/* ITEM { 1063u,   110u, 1u } cltEnrVal[7] */
/* ITEM { 1064u,   106u, 1u } cltEnrVal[8] */
/* ITEM { 1065u,   103u, 1u } cltEnrVal[9] */
/* ITEM { 1066u,   101u, 1u } cltEnrVal[10] */
/* ITEM { 1067u,   100u, 1u } cltEnrVal[11] */
/* ITEM { 1068u,   100u, 1u } cltEnrVal[12] */
/* ITEM { 1069u,   100u, 1u } cltEnrVal[13] */
/* ITEM { 1070u,   100u, 1u } cltEnrVal[14] */
/* ITEM { 1071u,   100u, 1u } cltEnrVal[15] */
/* ITEM { 2732u,     1u, 1u } transEnable */
/* ITEM { 2736u,    70u, 1u } wwXPct[0] */
/* ITEM { 2737u,    70u, 1u } wwXPct[1] */
/* ITEM { 2738u,    70u, 1u } wwXPct[2] */
/* ITEM { 2739u,    69u, 1u } wwXPct[3] */
/* ITEM { 2740u,    68u, 1u } wwXPct[4] */
/* ITEM { 2741u,    67u, 1u } wwXPct[5] */
/* ITEM { 2742u,    66u, 1u } wwXPct[6] */
/* ITEM { 2743u,    65u, 1u } wwXPct[7] */
/* ITEM { 2744u,    64u, 1u } wwXPct[8] */
/* ITEM { 2745u,    63u, 1u } wwXPct[9] */
/* ITEM { 2746u,    62u, 1u } wwXPct[10] */
/* ITEM { 2747u,    60u, 1u } wwXPct[11] */
/* ITEM { 2748u,    60u, 1u } wwXPct[12] */
/* ITEM { 2749u,    60u, 1u } wwXPct[13] */
/* ITEM { 2750u,    60u, 1u } wwXPct[14] */
/* ITEM { 2751u,    60u, 1u } wwXPct[15] */
/* ITEM { 2752u,   100u, 1u } wwTau[0] */
/* ITEM { 2753u,    85u, 1u } wwTau[1] */
/* ITEM { 2754u,    70u, 1u } wwTau[2] */
/* ITEM { 2755u,    60u, 1u } wwTau[3] */
/* ITEM { 2756u,    50u, 1u } wwTau[4] */
/* ITEM { 2757u,    40u, 1u } wwTau[5] */
/* ITEM { 2758u,    32u, 1u } wwTau[6] */
/* ITEM { 2759u,    26u, 1u } wwTau[7] */
/* ITEM { 2760u,    22u, 1u } wwTau[8] */
/* ITEM { 2761u,    19u, 1u } wwTau[9] */
/* ITEM { 2762u,    17u, 1u } wwTau[10] */
/* ITEM { 2763u,    15u, 1u } wwTau[11] */
/* ITEM { 2764u,    15u, 1u } wwTau[12] */
/* ITEM { 2765u,    15u, 1u } wwTau[13] */
/* ITEM { 2766u,    15u, 1u } wwTau[14] */
/* ITEM { 2767u,    15u, 1u } wwTau[15] */
/* ITEM { 2768u,   100u, 1u } asPct[0] */
/* ITEM { 2769u,    90u, 1u } asPct[1] */
/* ITEM { 2770u,    75u, 1u } asPct[2] */
/* ITEM { 2771u,    55u, 1u } asPct[3] */
/* ITEM { 2772u,    38u, 1u } asPct[4] */
/* ITEM { 2773u,    25u, 1u } asPct[5] */
/* ITEM { 2774u,    17u, 1u } asPct[6] */
/* ITEM { 2775u,    12u, 1u } asPct[7] */
/* ITEM { 2776u,     9u, 1u } asPct[8] */
/* ITEM { 2777u,     6u, 1u } asPct[9] */
/* ITEM { 2778u,     4u, 1u } asPct[10] */
/* ITEM { 2779u,     3u, 1u } asPct[11] */
/* ITEM { 2780u,     3u, 1u } asPct[12] */
/* ITEM { 2781u,     3u, 1u } asPct[13] */
/* ITEM { 2782u,     3u, 1u } asPct[14] */
/* ITEM { 2783u,     3u, 1u } asPct[15] */
/* ITEM { 2734u, 15000u, 2u } asDecayMs */
/* ITEM { 2784u,     0u, 2u } ignCltCorr[0] */
/* ITEM { 2786u,     0u, 2u } ignCltCorr[1] */
/* ITEM { 2788u,     0u, 2u } ignCltCorr[2] */
/* ITEM { 2790u,     0u, 2u } ignCltCorr[3] */
/* ITEM { 2792u,     0u, 2u } ignCltCorr[4] */
/* ITEM { 2794u,     0u, 2u } ignCltCorr[5] */
/* ITEM { 2796u,     0u, 2u } ignCltCorr[6] */
/* ITEM { 2798u,     0u, 2u } ignCltCorr[7] */
/* ITEM { 2800u,     0u, 2u } ignCltCorr[8] */
/* ITEM { 2802u,     0u, 2u } ignCltCorr[9] */
/* ITEM { 2804u,     0u, 2u } ignCltCorr[10] */
/* ITEM { 2806u,     0u, 2u } ignCltCorr[11] */
/* ITEM { 2808u,     0u, 2u } ignCltCorr[12] */
/* ITEM { 2810u,     0u, 2u } ignCltCorr[13] */
/* ITEM { 2812u, 65516u, 2u } ignCltCorr[14] = -20 */
/* ITEM { 2814u, 65486u, 2u } ignCltCorr[15] = -50 */
/* ITEM { 2816u,  9800u, 2u } ignIatAx[0] */
/* ITEM { 2818u, 10000u, 2u } ignIatAx[1] */
/* ITEM { 2820u, 10200u, 2u } ignIatAx[2] */
/* ITEM { 2822u, 10400u, 2u } ignIatAx[3] */
/* ITEM { 2824u, 10600u, 2u } ignIatAx[4] */
/* ITEM { 2826u, 10800u, 2u } ignIatAx[5] */
/* ITEM { 2828u, 11000u, 2u } ignIatAx[6] */
/* ITEM { 2830u, 11200u, 2u } ignIatAx[7] */
/* ITEM { 2832u,     0u, 2u } ignIatCorr[0] */
/* ITEM { 2834u,     0u, 2u } ignIatCorr[1] */
/* ITEM { 2836u,     0u, 2u } ignIatCorr[2] */
/* ITEM { 2838u,     0u, 2u } ignIatCorr[3] */
/* ITEM { 2840u, 65526u, 2u } ignIatCorr[4] = -10 */
/* ITEM { 2842u, 65506u, 2u } ignIatCorr[5] = -30 */
/* ITEM { 2844u, 65486u, 2u } ignIatCorr[6] = -50 */
/* ITEM { 2846u, 65466u, 2u } ignIatCorr[7] = -70 */
/* ITEM { 2848u,     1u, 1u } idleTimingEnable */
/* ITEM { 2850u,   100u, 2u } idleTimingKp */
/* ITEM { 2852u, 65436u, 2u } idleTimingMinX10 = -100 */
/* ITEM { 2854u,   100u, 2u } idleTimingMaxX10 */
/* ITEM { 2856u,  1000u, 2u } idleTimingSoftMs */
/* ITEM { 2858u,    15u, 2u } idleDashX10 */
/* ITEM { 2860u,  1000u, 2u } idleDashHoldMs */
/* ITEM { 2862u,  1500u, 2u } idleDashDecayMs */
/* ITEM { 2716u,  3000u, 2u } etbLimpRpm */
/* ITEM { 2592u,    37u, 1u } pinTacho */
/* ITEM { 2865u,    47u, 1u } pinMil */
/* ITEM { 2864u,     1u, 1u } celEnable */
/* ITEM { 2866u,     1u, 1u } celTestEnable */
/* ITEM { 2868u,  3000u, 2u } celTestOnMs */
/* ITEM { 2870u,  1000u, 2u } celTestGapMs */
/* ITEM { 2976u,     0u, 1u } vvtMode[0] */
/* ITEM { 2977u,     0u, 1u } vvtMode[1] */
/* ITEM { 2594u,   115u, 1u } pinCam1Sol */
/* ITEM { 2980u,   250u, 2u } vvtFreqHz */
/* ITEM { 2872u,     1u, 1u } knockMode */
/* ITEM { 2975u,   100u, 1u } knockDiagN */
/* ITEM { 2974u,    48u, 1u } knockSafeQ */
/* ITEM { 2973u,    51u, 1u } knockMaxQ */
/* ITEM { 2972u,    12u, 1u } knockStepQ */
/* ITEM { 2971u,     0u, 1u } knockStopN */
/* ITEM { 2970u,    20u, 1u } knockLearn */
/* ITEM { 2968u,  1000u, 2u } knockRefMax */
/* ITEM { 2966u,     5u, 2u } knockRefMin */
/* ITEM { 2964u,  1500u, 2u } knockDiagRpm */
/* ITEM { 2962u,  1000u, 2u } knockReapplyMs */
/* ITEM { 2960u,   204u, 2u } knockRefInit */
/* ITEM { 2958u, 10390u, 2u } knockCltMin */
/* ITEM { 2956u,   400u, 2u } knockRpmMin */
/* ITEM { 2955u,    31u, 1u } knockLoadMin */
/* ITEM { 2954u,     4u, 1u } knockTpDyn */
/* ITEM { 2953u,    16u, 1u } knockTp */
/* ITEM { 2952u,    18u, 1u } knockKefDyn */
/* ITEM { 2946u,    50u, 1u } knockKef[0] */
/* ITEM { 2947u,    50u, 1u } knockKef[1] */
/* ITEM { 2948u,    46u, 1u } knockKef[2] */
/* ITEM { 2949u,    40u, 1u } knockKef[3] */
/* ITEM { 2950u,    36u, 1u } knockKef[4] */
/* ITEM { 2951u,    34u, 1u } knockKef[5] */
/* ITEM { 2938u,    20u, 1u } knockKefRpm[0] */
/* ITEM { 2939u,    40u, 1u } knockKefRpm[1] */
/* ITEM { 2940u,    60u, 1u } knockKefRpm[2] */
/* ITEM { 2941u,    80u, 1u } knockKefRpm[3] */
/* ITEM { 2942u,   100u, 1u } knockKefRpm[4] */
/* ITEM { 2943u,   120u, 1u } knockKefRpm[5] */
/* ITEM { 2926u,    36u, 1u } knockWinLen[0] */
/* ITEM { 2927u,    36u, 1u } knockWinLen[1] */
/* ITEM { 2928u,    37u, 1u } knockWinLen[2] */
/* ITEM { 2929u,    44u, 1u } knockWinLen[3] */
/* ITEM { 2930u,    48u, 1u } knockWinLen[4] */
/* ITEM { 2931u,    53u, 1u } knockWinLen[5] */
/* ITEM { 2932u,    55u, 1u } knockWinLen[6] */
/* ITEM { 2933u,    55u, 1u } knockWinLen[7] */
/* ITEM { 2894u,    16u, 1u } knockWinStart[0] */
/* ITEM { 2895u,    26u, 1u } knockWinStart[1] */
/* ITEM { 2896u,    22u, 1u } knockWinStart[2] */
/* ITEM { 2897u,    23u, 1u } knockWinStart[3] */
/* ITEM { 2898u,    26u, 1u } knockWinStart[4] */
/* ITEM { 2899u,    27u, 1u } knockWinStart[5] */
/* ITEM { 2900u,    24u, 1u } knockWinStart[6] */
/* ITEM { 2901u,    24u, 1u } knockWinStart[7] */
/* ITEM { 2902u,    16u, 1u } knockWinStart[8] */
/* ITEM { 2903u,    26u, 1u } knockWinStart[9] */
/* ITEM { 2904u,    22u, 1u } knockWinStart[10] */
/* ITEM { 2905u,    23u, 1u } knockWinStart[11] */
/* ITEM { 2906u,    26u, 1u } knockWinStart[12] */
/* ITEM { 2907u,    27u, 1u } knockWinStart[13] */
/* ITEM { 2908u,    24u, 1u } knockWinStart[14] */
/* ITEM { 2909u,    24u, 1u } knockWinStart[15] */
/* ITEM { 2910u,    16u, 1u } knockWinStart[16] */
/* ITEM { 2911u,    26u, 1u } knockWinStart[17] */
/* ITEM { 2912u,    22u, 1u } knockWinStart[18] */
/* ITEM { 2913u,    23u, 1u } knockWinStart[19] */
/* ITEM { 2914u,    26u, 1u } knockWinStart[20] */
/* ITEM { 2915u,    27u, 1u } knockWinStart[21] */
/* ITEM { 2916u,    24u, 1u } knockWinStart[22] */
/* ITEM { 2917u,    24u, 1u } knockWinStart[23] */
/* ITEM { 2918u,    16u, 1u } knockWinStart[24] */
/* ITEM { 2919u,    26u, 1u } knockWinStart[25] */
/* ITEM { 2920u,    22u, 1u } knockWinStart[26] */
/* ITEM { 2921u,    23u, 1u } knockWinStart[27] */
/* ITEM { 2922u,    26u, 1u } knockWinStart[28] */
/* ITEM { 2923u,    27u, 1u } knockWinStart[29] */
/* ITEM { 2924u,    24u, 1u } knockWinStart[30] */
/* ITEM { 2925u,    24u, 1u } knockWinStart[31] */
/* ITEM { 2934u,    25u, 1u } knockWinLoadAx[0] */
/* ITEM { 2935u,    38u, 1u } knockWinLoadAx[1] */
/* ITEM { 2936u,    50u, 1u } knockWinLoadAx[2] */
/* ITEM { 2937u,    65u, 1u } knockWinLoadAx[3] */
/* ITEM { 2886u,    16u, 1u } knockRpmAx[0] */
/* ITEM { 2887u,    32u, 1u } knockRpmAx[1] */
/* ITEM { 2888u,    48u, 1u } knockRpmAx[2] */
/* ITEM { 2889u,    64u, 1u } knockRpmAx[3] */
/* ITEM { 2890u,    80u, 1u } knockRpmAx[4] */
/* ITEM { 2891u,    96u, 1u } knockRpmAx[5] */
/* ITEM { 2892u,   112u, 1u } knockRpmAx[6] */
/* ITEM { 2893u,   128u, 1u } knockRpmAx[7] */
/* ITEM { 2878u,     1u, 1u } knockSensor[0] */
/* ITEM { 2879u,     1u, 1u } knockSensor[1] */
/* ITEM { 2880u,     0u, 1u } knockSensor[2] */
/* ITEM { 2881u,     0u, 1u } knockSensor[3] */
/* ITEM { 2882u,     0u, 1u } knockSensor[4] */
/* ITEM { 2883u,     0u, 1u } knockSensor[5] */
/* ITEM { 2884u,     0u, 1u } knockSensor[6] */
/* ITEM { 2885u,     0u, 1u } knockSensor[7] */
/* ITEM { 2874u,     2u, 1u } knockGain[0] */
/* ITEM { 2875u,     2u, 1u } knockGain[1] */
/* ITEM { 2876u,     2u, 1u } knockGain[2] */
/* ITEM { 2877u,     2u, 1u } knockGain[3] */
/* ITEM { 2873u,     7u, 1u } knockBand */
/* ITEM { 1626u,   500u, 2u } pedalRpmAx[0] */
/* ITEM { 1628u,   950u, 2u } pedalRpmAx[1] */
/* ITEM { 1630u,  1400u, 2u } pedalRpmAx[2] */
/* ITEM { 1632u,  1850u, 2u } pedalRpmAx[3] */
/* ITEM { 1634u,  2300u, 2u } pedalRpmAx[4] */
/* ITEM { 1636u,  2750u, 2u } pedalRpmAx[5] */
/* ITEM { 1638u,  3200u, 2u } pedalRpmAx[6] */
/* ITEM { 1640u,  3650u, 2u } pedalRpmAx[7] */
/* ITEM { 1642u,  4100u, 2u } pedalRpmAx[8] */
/* ITEM { 1644u,  4550u, 2u } pedalRpmAx[9] */
/* ITEM { 1646u,  5000u, 2u } pedalRpmAx[10] */
/* ITEM { 1648u,  5450u, 2u } pedalRpmAx[11] */
/* ITEM { 1650u,  5900u, 2u } pedalRpmAx[12] */
/* ITEM { 1652u,  6350u, 2u } pedalRpmAx[13] */
/* ITEM { 1654u,  6800u, 2u } pedalRpmAx[14] */
/* ITEM { 1656u,  7250u, 2u } pedalRpmAx[15] */
/* ITEM { 1658u,     0u, 2u } pedalAx[0] */
/* ITEM { 1660u,    50u, 2u } pedalAx[1] */
/* ITEM { 1662u,   100u, 2u } pedalAx[2] */
/* ITEM { 1664u,   150u, 2u } pedalAx[3] */
/* ITEM { 1666u,   200u, 2u } pedalAx[4] */
/* ITEM { 1668u,   250u, 2u } pedalAx[5] */
/* ITEM { 1670u,   300u, 2u } pedalAx[6] */
/* ITEM { 1672u,   400u, 2u } pedalAx[7] */
/* ITEM { 1674u,   500u, 2u } pedalAx[8] */
/* ITEM { 1676u,   600u, 2u } pedalAx[9] */
/* ITEM { 1678u,   700u, 2u } pedalAx[10] */
/* ITEM { 1680u,   800u, 2u } pedalAx[11] */
/* ITEM { 1682u,   850u, 2u } pedalAx[12] */
/* ITEM { 1684u,   900u, 2u } pedalAx[13] */
/* ITEM { 1686u,   950u, 2u } pedalAx[14] */
/* ITEM { 1688u,  1000u, 2u } pedalAx[15] */
/* ITEM { 1370u,     0u, 1u } pedalMap[0] */
/* ITEM { 1371u,     0u, 1u } pedalMap[1] */
/* ITEM { 1372u,     0u, 1u } pedalMap[2] */
/* ITEM { 1373u,     0u, 1u } pedalMap[3] */
/* ITEM { 1374u,     0u, 1u } pedalMap[4] */
/* ITEM { 1375u,     0u, 1u } pedalMap[5] */
/* ITEM { 1376u,     0u, 1u } pedalMap[6] */
/* ITEM { 1377u,     0u, 1u } pedalMap[7] */
/* ITEM { 1378u,     0u, 1u } pedalMap[8] */
/* ITEM { 1379u,     0u, 1u } pedalMap[9] */
/* ITEM { 1380u,     0u, 1u } pedalMap[10] */
/* ITEM { 1381u,     0u, 1u } pedalMap[11] */
/* ITEM { 1382u,     0u, 1u } pedalMap[12] */
/* ITEM { 1383u,     0u, 1u } pedalMap[13] */
/* ITEM { 1384u,     0u, 1u } pedalMap[14] */
/* ITEM { 1385u,     0u, 1u } pedalMap[15] */
/* ITEM { 1386u,    12u, 1u } pedalMap[16] */
/* ITEM { 1387u,    12u, 1u } pedalMap[17] */
/* ITEM { 1388u,    12u, 1u } pedalMap[18] */
/* ITEM { 1389u,    12u, 1u } pedalMap[19] */
/* ITEM { 1390u,    12u, 1u } pedalMap[20] */
/* ITEM { 1391u,    12u, 1u } pedalMap[21] */
/* ITEM { 1392u,    12u, 1u } pedalMap[22] */
/* ITEM { 1393u,    12u, 1u } pedalMap[23] */
/* ITEM { 1394u,    12u, 1u } pedalMap[24] */
/* ITEM { 1395u,    12u, 1u } pedalMap[25] */
/* ITEM { 1396u,    12u, 1u } pedalMap[26] */
/* ITEM { 1397u,    12u, 1u } pedalMap[27] */
/* ITEM { 1398u,    12u, 1u } pedalMap[28] */
/* ITEM { 1399u,    12u, 1u } pedalMap[29] */
/* ITEM { 1400u,    12u, 1u } pedalMap[30] */
/* ITEM { 1401u,    12u, 1u } pedalMap[31] */
/* ITEM { 1402u,    16u, 1u } pedalMap[32] */
/* ITEM { 1403u,    16u, 1u } pedalMap[33] */
/* ITEM { 1404u,    16u, 1u } pedalMap[34] */
/* ITEM { 1405u,    16u, 1u } pedalMap[35] */
/* ITEM { 1406u,    16u, 1u } pedalMap[36] */
/* ITEM { 1407u,    16u, 1u } pedalMap[37] */
/* ITEM { 1408u,    16u, 1u } pedalMap[38] */
/* ITEM { 1409u,    16u, 1u } pedalMap[39] */
/* ITEM { 1410u,    16u, 1u } pedalMap[40] */
/* ITEM { 1411u,    16u, 1u } pedalMap[41] */
/* ITEM { 1412u,    16u, 1u } pedalMap[42] */
/* ITEM { 1413u,    16u, 1u } pedalMap[43] */
/* ITEM { 1414u,    16u, 1u } pedalMap[44] */
/* ITEM { 1415u,    16u, 1u } pedalMap[45] */
/* ITEM { 1416u,    16u, 1u } pedalMap[46] */
/* ITEM { 1417u,    16u, 1u } pedalMap[47] */
/* ITEM { 1418u,    21u, 1u } pedalMap[48] */
/* ITEM { 1419u,    21u, 1u } pedalMap[49] */
/* ITEM { 1420u,    21u, 1u } pedalMap[50] */
/* ITEM { 1421u,    21u, 1u } pedalMap[51] */
/* ITEM { 1422u,    21u, 1u } pedalMap[52] */
/* ITEM { 1423u,    21u, 1u } pedalMap[53] */
/* ITEM { 1424u,    21u, 1u } pedalMap[54] */
/* ITEM { 1425u,    21u, 1u } pedalMap[55] */
/* ITEM { 1426u,    21u, 1u } pedalMap[56] */
/* ITEM { 1427u,    21u, 1u } pedalMap[57] */
/* ITEM { 1428u,    21u, 1u } pedalMap[58] */
/* ITEM { 1429u,    21u, 1u } pedalMap[59] */
/* ITEM { 1430u,    21u, 1u } pedalMap[60] */
/* ITEM { 1431u,    21u, 1u } pedalMap[61] */
/* ITEM { 1432u,    21u, 1u } pedalMap[62] */
/* ITEM { 1433u,    21u, 1u } pedalMap[63] */
/* ITEM { 1434u,    27u, 1u } pedalMap[64] */
/* ITEM { 1435u,    27u, 1u } pedalMap[65] */
/* ITEM { 1436u,    27u, 1u } pedalMap[66] */
/* ITEM { 1437u,    27u, 1u } pedalMap[67] */
/* ITEM { 1438u,    27u, 1u } pedalMap[68] */
/* ITEM { 1439u,    27u, 1u } pedalMap[69] */
/* ITEM { 1440u,    27u, 1u } pedalMap[70] */
/* ITEM { 1441u,    27u, 1u } pedalMap[71] */
/* ITEM { 1442u,    27u, 1u } pedalMap[72] */
/* ITEM { 1443u,    27u, 1u } pedalMap[73] */
/* ITEM { 1444u,    27u, 1u } pedalMap[74] */
/* ITEM { 1445u,    27u, 1u } pedalMap[75] */
/* ITEM { 1446u,    27u, 1u } pedalMap[76] */
/* ITEM { 1447u,    27u, 1u } pedalMap[77] */
/* ITEM { 1448u,    27u, 1u } pedalMap[78] */
/* ITEM { 1449u,    27u, 1u } pedalMap[79] */
/* ITEM { 1450u,    33u, 1u } pedalMap[80] */
/* ITEM { 1451u,    33u, 1u } pedalMap[81] */
/* ITEM { 1452u,    33u, 1u } pedalMap[82] */
/* ITEM { 1453u,    33u, 1u } pedalMap[83] */
/* ITEM { 1454u,    33u, 1u } pedalMap[84] */
/* ITEM { 1455u,    33u, 1u } pedalMap[85] */
/* ITEM { 1456u,    33u, 1u } pedalMap[86] */
/* ITEM { 1457u,    33u, 1u } pedalMap[87] */
/* ITEM { 1458u,    33u, 1u } pedalMap[88] */
/* ITEM { 1459u,    33u, 1u } pedalMap[89] */
/* ITEM { 1460u,    33u, 1u } pedalMap[90] */
/* ITEM { 1461u,    33u, 1u } pedalMap[91] */
/* ITEM { 1462u,    33u, 1u } pedalMap[92] */
/* ITEM { 1463u,    33u, 1u } pedalMap[93] */
/* ITEM { 1464u,    33u, 1u } pedalMap[94] */
/* ITEM { 1465u,    33u, 1u } pedalMap[95] */
/* ITEM { 1466u,    40u, 1u } pedalMap[96] */
/* ITEM { 1467u,    40u, 1u } pedalMap[97] */
/* ITEM { 1468u,    40u, 1u } pedalMap[98] */
/* ITEM { 1469u,    40u, 1u } pedalMap[99] */
/* ITEM { 1470u,    40u, 1u } pedalMap[100] */
/* ITEM { 1471u,    40u, 1u } pedalMap[101] */
/* ITEM { 1472u,    40u, 1u } pedalMap[102] */
/* ITEM { 1473u,    40u, 1u } pedalMap[103] */
/* ITEM { 1474u,    40u, 1u } pedalMap[104] */
/* ITEM { 1475u,    40u, 1u } pedalMap[105] */
/* ITEM { 1476u,    40u, 1u } pedalMap[106] */
/* ITEM { 1477u,    40u, 1u } pedalMap[107] */
/* ITEM { 1478u,    40u, 1u } pedalMap[108] */
/* ITEM { 1479u,    40u, 1u } pedalMap[109] */
/* ITEM { 1480u,    40u, 1u } pedalMap[110] */
/* ITEM { 1481u,    40u, 1u } pedalMap[111] */
/* ITEM { 1482u,    56u, 1u } pedalMap[112] */
/* ITEM { 1483u,    56u, 1u } pedalMap[113] */
/* ITEM { 1484u,    56u, 1u } pedalMap[114] */
/* ITEM { 1485u,    56u, 1u } pedalMap[115] */
/* ITEM { 1486u,    56u, 1u } pedalMap[116] */
/* ITEM { 1487u,    56u, 1u } pedalMap[117] */
/* ITEM { 1488u,    56u, 1u } pedalMap[118] */
/* ITEM { 1489u,    56u, 1u } pedalMap[119] */
/* ITEM { 1490u,    56u, 1u } pedalMap[120] */
/* ITEM { 1491u,    56u, 1u } pedalMap[121] */
/* ITEM { 1492u,    56u, 1u } pedalMap[122] */
/* ITEM { 1493u,    56u, 1u } pedalMap[123] */
/* ITEM { 1494u,    56u, 1u } pedalMap[124] */
/* ITEM { 1495u,    56u, 1u } pedalMap[125] */
/* ITEM { 1496u,    56u, 1u } pedalMap[126] */
/* ITEM { 1497u,    56u, 1u } pedalMap[127] */
/* ITEM { 1498u,    74u, 1u } pedalMap[128] */
/* ITEM { 1499u,    74u, 1u } pedalMap[129] */
/* ITEM { 1500u,    74u, 1u } pedalMap[130] */
/* ITEM { 1501u,    74u, 1u } pedalMap[131] */
/* ITEM { 1502u,    74u, 1u } pedalMap[132] */
/* ITEM { 1503u,    74u, 1u } pedalMap[133] */
/* ITEM { 1504u,    74u, 1u } pedalMap[134] */
/* ITEM { 1505u,    74u, 1u } pedalMap[135] */
/* ITEM { 1506u,    74u, 1u } pedalMap[136] */
/* ITEM { 1507u,    74u, 1u } pedalMap[137] */
/* ITEM { 1508u,    74u, 1u } pedalMap[138] */
/* ITEM { 1509u,    74u, 1u } pedalMap[139] */
/* ITEM { 1510u,    74u, 1u } pedalMap[140] */
/* ITEM { 1511u,    74u, 1u } pedalMap[141] */
/* ITEM { 1512u,    74u, 1u } pedalMap[142] */
/* ITEM { 1513u,    74u, 1u } pedalMap[143] */
/* ITEM { 1514u,    94u, 1u } pedalMap[144] */
/* ITEM { 1515u,    94u, 1u } pedalMap[145] */
/* ITEM { 1516u,    94u, 1u } pedalMap[146] */
/* ITEM { 1517u,    94u, 1u } pedalMap[147] */
/* ITEM { 1518u,    94u, 1u } pedalMap[148] */
/* ITEM { 1519u,    94u, 1u } pedalMap[149] */
/* ITEM { 1520u,    94u, 1u } pedalMap[150] */
/* ITEM { 1521u,    94u, 1u } pedalMap[151] */
/* ITEM { 1522u,    94u, 1u } pedalMap[152] */
/* ITEM { 1523u,    94u, 1u } pedalMap[153] */
/* ITEM { 1524u,    94u, 1u } pedalMap[154] */
/* ITEM { 1525u,    94u, 1u } pedalMap[155] */
/* ITEM { 1526u,    94u, 1u } pedalMap[156] */
/* ITEM { 1527u,    94u, 1u } pedalMap[157] */
/* ITEM { 1528u,    94u, 1u } pedalMap[158] */
/* ITEM { 1529u,    94u, 1u } pedalMap[159] */
/* ITEM { 1530u,   116u, 1u } pedalMap[160] */
/* ITEM { 1531u,   116u, 1u } pedalMap[161] */
/* ITEM { 1532u,   116u, 1u } pedalMap[162] */
/* ITEM { 1533u,   116u, 1u } pedalMap[163] */
/* ITEM { 1534u,   116u, 1u } pedalMap[164] */
/* ITEM { 1535u,   116u, 1u } pedalMap[165] */
/* ITEM { 1536u,   116u, 1u } pedalMap[166] */
/* ITEM { 1537u,   116u, 1u } pedalMap[167] */
/* ITEM { 1538u,   116u, 1u } pedalMap[168] */
/* ITEM { 1539u,   116u, 1u } pedalMap[169] */
/* ITEM { 1540u,   116u, 1u } pedalMap[170] */
/* ITEM { 1541u,   116u, 1u } pedalMap[171] */
/* ITEM { 1542u,   116u, 1u } pedalMap[172] */
/* ITEM { 1543u,   116u, 1u } pedalMap[173] */
/* ITEM { 1544u,   116u, 1u } pedalMap[174] */
/* ITEM { 1545u,   116u, 1u } pedalMap[175] */
/* ITEM { 1546u,   140u, 1u } pedalMap[176] */
/* ITEM { 1547u,   140u, 1u } pedalMap[177] */
/* ITEM { 1548u,   140u, 1u } pedalMap[178] */
/* ITEM { 1549u,   140u, 1u } pedalMap[179] */
/* ITEM { 1550u,   140u, 1u } pedalMap[180] */
/* ITEM { 1551u,   140u, 1u } pedalMap[181] */
/* ITEM { 1552u,   140u, 1u } pedalMap[182] */
/* ITEM { 1553u,   140u, 1u } pedalMap[183] */
/* ITEM { 1554u,   140u, 1u } pedalMap[184] */
/* ITEM { 1555u,   140u, 1u } pedalMap[185] */
/* ITEM { 1556u,   140u, 1u } pedalMap[186] */
/* ITEM { 1557u,   140u, 1u } pedalMap[187] */
/* ITEM { 1558u,   140u, 1u } pedalMap[188] */
/* ITEM { 1559u,   140u, 1u } pedalMap[189] */
/* ITEM { 1560u,   140u, 1u } pedalMap[190] */
/* ITEM { 1561u,   140u, 1u } pedalMap[191] */
/* ITEM { 1562u,   153u, 1u } pedalMap[192] */
/* ITEM { 1563u,   153u, 1u } pedalMap[193] */
/* ITEM { 1564u,   153u, 1u } pedalMap[194] */
/* ITEM { 1565u,   153u, 1u } pedalMap[195] */
/* ITEM { 1566u,   153u, 1u } pedalMap[196] */
/* ITEM { 1567u,   153u, 1u } pedalMap[197] */
/* ITEM { 1568u,   153u, 1u } pedalMap[198] */
/* ITEM { 1569u,   153u, 1u } pedalMap[199] */
/* ITEM { 1570u,   153u, 1u } pedalMap[200] */
/* ITEM { 1571u,   153u, 1u } pedalMap[201] */
/* ITEM { 1572u,   153u, 1u } pedalMap[202] */
/* ITEM { 1573u,   153u, 1u } pedalMap[203] */
/* ITEM { 1574u,   153u, 1u } pedalMap[204] */
/* ITEM { 1575u,   153u, 1u } pedalMap[205] */
/* ITEM { 1576u,   153u, 1u } pedalMap[206] */
/* ITEM { 1577u,   153u, 1u } pedalMap[207] */
/* ITEM { 1578u,   167u, 1u } pedalMap[208] */
/* ITEM { 1579u,   167u, 1u } pedalMap[209] */
/* ITEM { 1580u,   167u, 1u } pedalMap[210] */
/* ITEM { 1581u,   167u, 1u } pedalMap[211] */
/* ITEM { 1582u,   167u, 1u } pedalMap[212] */
/* ITEM { 1583u,   167u, 1u } pedalMap[213] */
/* ITEM { 1584u,   167u, 1u } pedalMap[214] */
/* ITEM { 1585u,   167u, 1u } pedalMap[215] */
/* ITEM { 1586u,   167u, 1u } pedalMap[216] */
/* ITEM { 1587u,   167u, 1u } pedalMap[217] */
/* ITEM { 1588u,   167u, 1u } pedalMap[218] */
/* ITEM { 1589u,   167u, 1u } pedalMap[219] */
/* ITEM { 1590u,   167u, 1u } pedalMap[220] */
/* ITEM { 1591u,   167u, 1u } pedalMap[221] */
/* ITEM { 1592u,   167u, 1u } pedalMap[222] */
/* ITEM { 1593u,   167u, 1u } pedalMap[223] */
/* ITEM { 1594u,   183u, 1u } pedalMap[224] */
/* ITEM { 1595u,   183u, 1u } pedalMap[225] */
/* ITEM { 1596u,   183u, 1u } pedalMap[226] */
/* ITEM { 1597u,   183u, 1u } pedalMap[227] */
/* ITEM { 1598u,   183u, 1u } pedalMap[228] */
/* ITEM { 1599u,   183u, 1u } pedalMap[229] */
/* ITEM { 1600u,   183u, 1u } pedalMap[230] */
/* ITEM { 1601u,   183u, 1u } pedalMap[231] */
/* ITEM { 1602u,   183u, 1u } pedalMap[232] */
/* ITEM { 1603u,   183u, 1u } pedalMap[233] */
/* ITEM { 1604u,   183u, 1u } pedalMap[234] */
/* ITEM { 1605u,   183u, 1u } pedalMap[235] */
/* ITEM { 1606u,   183u, 1u } pedalMap[236] */
/* ITEM { 1607u,   183u, 1u } pedalMap[237] */
/* ITEM { 1608u,   183u, 1u } pedalMap[238] */
/* ITEM { 1609u,   183u, 1u } pedalMap[239] */
/* ITEM { 1610u,   200u, 1u } pedalMap[240] */
/* ITEM { 1611u,   200u, 1u } pedalMap[241] */
/* ITEM { 1612u,   200u, 1u } pedalMap[242] */
/* ITEM { 1613u,   200u, 1u } pedalMap[243] */
/* ITEM { 1614u,   200u, 1u } pedalMap[244] */
/* ITEM { 1615u,   200u, 1u } pedalMap[245] */
/* ITEM { 1616u,   200u, 1u } pedalMap[246] */
/* ITEM { 1617u,   200u, 1u } pedalMap[247] */
/* ITEM { 1618u,   200u, 1u } pedalMap[248] */
/* ITEM { 1619u,   200u, 1u } pedalMap[249] */
/* ITEM { 1620u,   200u, 1u } pedalMap[250] */
/* ITEM { 1621u,   200u, 1u } pedalMap[251] */
/* ITEM { 1622u,   200u, 1u } pedalMap[252] */
/* ITEM { 1623u,   200u, 1u } pedalMap[253] */
/* ITEM { 1624u,   200u, 1u } pedalMap[254] */
/* ITEM { 1625u,   200u, 1u } pedalMap[255] */
/* ITEM { 3548u,   100u, 1u } etbIdleRange */
/* ITEM { 2694u,     1u, 1u } camPhaseMode */
/* ITEM { 2695u,     1u, 1u } camPhaseLevel */
/* ITEM { 2696u,  1260u, 2u } camPhaseAngleX10 */
/* ITEM { 2698u,     2u, 1u } camPhaseConfirm */
/* ITEM { 2704u,    10u, 1u } camToothTol */
/* ITEM { 2700u,     3u, 1u } cam1Pattern */
/* ITEM { 2701u,     0u, 1u } cam2Pattern */
/* ITEM { 2684u,   800u, 2u } dbwMaxDutyX10 */
/* ITEM { 2726u,   140u, 2u } dbwFaultDebounceMs */
/* ITEM { 3746u,  2000u, 2u } dbwPwmHz */
/* ITEM { 3748u,    80u, 2u } dbwFrictionX10 */
/* ITEM { 2688u,     2u, 2u } dbwDeadbandX10 */
/* ITEM { 1320u,     1u, 2u } dbwSfMode */
/* ITEM { 4429u,     1u, 1u } wallFilmModel */
/* ITEM { 4430u,     0u, 1u } wfLoadAx[0] */
/* ITEM { 4431u,     8u, 1u } wfLoadAx[1] */
/* ITEM { 4432u,    16u, 1u } wfLoadAx[2] */
/* ITEM { 4433u,    24u, 1u } wfLoadAx[3] */
/* ITEM { 4434u,    32u, 1u } wfLoadAx[4] */
/* ITEM { 4435u,    40u, 1u } wfLoadAx[5] */
/* ITEM { 4436u,    56u, 1u } wfLoadAx[6] */
/* ITEM { 4437u,    72u, 1u } wfLoadAx[7] */
/* ITEM { 4438u,    96u, 1u } wfLoadAx[8] */
/* ITEM { 4439u,   128u, 1u } wfLoadAx[9] */
/* ITEM { 4440u,   176u, 1u } wfLoadAx[10] */
/* ITEM { 4441u,   240u, 1u } wfLoadAx[11] */
/* ITEM { 4442u,    21u, 1u } wfFuel[0] */
/* ITEM { 4443u,    22u, 1u } wfFuel[1] */
/* ITEM { 4444u,    24u, 1u } wfFuel[2] */
/* ITEM { 4445u,    29u, 1u } wfFuel[3] */
/* ITEM { 4446u,    38u, 1u } wfFuel[4] */
/* ITEM { 4447u,    47u, 1u } wfFuel[5] */
/* ITEM { 4448u,    66u, 1u } wfFuel[6] */
/* ITEM { 4449u,    82u, 1u } wfFuel[7] */
/* ITEM { 4450u,   103u, 1u } wfFuel[8] */
/* ITEM { 4451u,   127u, 1u } wfFuel[9] */
/* ITEM { 4452u,   153u, 1u } wfFuel[10] */
/* ITEM { 4453u,   180u, 1u } wfFuel[11] */
/* ITEM { 4454u,    97u, 1u } wfAccFactor[0] */
/* ITEM { 4455u,    93u, 1u } wfAccFactor[1] */
/* ITEM { 4456u,    88u, 1u } wfAccFactor[2] */
/* ITEM { 4457u,    83u, 1u } wfAccFactor[3] */
/* ITEM { 4458u,    77u, 1u } wfAccFactor[4] */
/* ITEM { 4459u,    70u, 1u } wfAccFactor[5] */
/* ITEM { 4460u,    63u, 1u } wfAccFactor[6] */
/* ITEM { 4461u,    56u, 1u } wfAccFactor[7] */
/* ITEM { 4462u,    50u, 1u } wfAccFactor[8] */
/* ITEM { 4463u,    43u, 1u } wfAccFactor[9] */
/* ITEM { 4464u,    36u, 1u } wfAccFactor[10] */
/* ITEM { 4465u,    29u, 1u } wfAccFactor[11] */
/* ITEM { 4466u,    23u, 1u } wfAccFactor[12] */
/* ITEM { 4467u,    21u, 1u } wfAccFactor[13] */
/* ITEM { 4468u,    19u, 1u } wfAccFactor[14] */
/* ITEM { 4469u,    19u, 1u } wfAccFactor[15] */
/* ITEM { 4470u,    75u, 1u } wfDecPct */
/* ITEM { 4471u,    44u, 1u } wfFastAcc */
/* ITEM { 4472u,    36u, 1u } wfFastDec */
/* ITEM { 4473u,    25u, 1u } wfFastRelease */
/* ITEM { 4474u,    34u, 1u } wfSlowRelease */
/* ITEM { 4475u,     4u, 1u } wfFastMin */
/* ITEM { 4421u,   100u, 1u } lateShotPct */
/* ITEM { 4422u,    20u, 1u } lateShotMinUs */
/* ITEM { 4476u,    15u, 1u } coastRpm */
/* ITEM { 4477u,     8u, 1u } idleDAirX10 */
/* ITEM { 4478u,    44u, 1u } dfcoResumeLift */
/* ITEM { 4347u,     0u, 1u } canEnable */
/* ITEM { 4348u,     1u, 1u } canVag */
/* ITEM { 4349u,    10u, 1u } canVers */
/* ITEM { 4350u,    34u, 1u } canEngineCode */
/* ITEM { 4351u,    15u, 1u } canGearboxCode */
/* ITEM { 4352u,     4u, 1u } canEngineType */
/* ITEM { 4128u,   400u, 2u } canTorqueNorm */
/* ITEM { 4130u,   230u, 2u } canTorqueMax */
/* ITEM { 4132u,  2000u, 2u } canTorqueMaxRpm */
/* ITEM { 4134u,   780u, 2u } canConsumptionNorm */
/* ITEM { 4354u,     3u, 1u } canEpcSource */
/* ITEM { 4136u, 11200u, 2u } canHotClt */
/* ITEM { 4407u,     0u, 1u } purgeEnable */
/* ITEM { 4176u, 10700u, 2u } purgeCltMin */
/* ITEM { 4409u,    60u, 1u } purgeDelayS */
/* ITEM { 4410u,     5u, 1u } purgeRampS */
/* ITEM { 4408u,    15u, 1u } purgeFreqHz */
/* ITEM { 4411u,    20u, 1u } purgeLoadAx[0] */
/* ITEM { 4412u,    40u, 1u } purgeLoadAx[1] */
/* ITEM { 4413u,    60u, 1u } purgeLoadAx[2] */
/* ITEM { 4414u,    90u, 1u } purgeLoadAx[3] */
/* ITEM { 4415u,    30u, 1u } purgeDuty[0] */
/* ITEM { 4416u,    20u, 1u } purgeDuty[1] */
/* ITEM { 4417u,     8u, 1u } purgeDuty[2] */
/* ITEM { 4418u,     0u, 1u } purgeDuty[3] */
/* ITEM { 4158u,  4131u, 2u } vssPulsesPerKm */
/* ITEM { 4479u,    10u, 1u } knockBoostKpa */
/* ITEM { 4178u,    20u, 1u } etbDevCutPct */
/* ITEM { 4179u,    50u, 1u } etbDevCutTime */
/* ITEM { 4180u,     1u, 1u } etbPairAction */
/* ITEM { 4186u,    10u, 1u } idleIgnKi */
/* ITEM { 4187u,    30u, 1u } idleIgnFade */
/* ITEM { 4188u,    70u, 1u } idleCorrThr */
/* ITEM { 4189u,    20u, 1u } idleCorrPeriod */
/* ITEM { 4190u,     5u, 1u } idleCorrStep */
/* ITEM { 4191u,    30u, 1u } idleCorrMax */
/* ITEM { 4192u,     6u, 1u } idleKickDrop[0] */
/* ITEM { 4193u,    12u, 1u } idleKickDrop[1] */
/* ITEM { 4194u,    20u, 1u } idleKickDrop[2] */
/* ITEM { 4195u,     3u, 1u } idleKickStep[0] */
/* ITEM { 4196u,     6u, 1u } idleKickStep[1] */
/* ITEM { 4197u,    10u, 1u } idleKickStep[2] */
/* ITEM { 4198u,     5u, 1u } idleKickReset */
/* ITEM { 4199u,     1u, 1u } idleAdaptRate */
/* ITEM { 4200u,    20u, 1u } idleAdaptMax */
/* ITEM { 4096u, 10750u, 2u } idleAdaptClt */
/* ITEM { 4201u,    15u, 1u } stallRpm */
/* ITEM { 4202u,    20u, 1u } stallGain */
/* ITEM { 4203u,    50u, 1u } stallMax */
/* ITEM { 4212u,    30u, 1u } crankFuelHold */
/* ITEM { 4213u,    50u, 1u } crankFuelDecay */
/* ITEM { 4214u,    60u, 1u } crankFuelFloor */
/* ITEM { 4215u,    25u, 1u } firstRevsAdd */
/* ITEM { 4216u,     3u, 1u } firstRevsN */
/* ITEM { 4217u,    20u, 1u } aseHold */
/* ITEM { 4218u,     0u, 1u } wuLambdaEnable */
/* ITEM { 4098u,  9800u, 2u } wuLambdaClt[0] */
/* ITEM { 4100u, 10000u, 2u } wuLambdaClt[1] */
/* ITEM { 4102u, 10200u, 2u } wuLambdaClt[2] */
/* ITEM { 4104u, 10400u, 2u } wuLambdaClt[3] */
/* ITEM { 4106u, 10600u, 2u } wuLambdaClt[4] */
/* ITEM { 4108u, 10700u, 2u } wuLambdaClt[5] */
/* ITEM { 4219u,    30u, 1u } wuLambdaVal[0] */
/* ITEM { 4220u,    34u, 1u } wuLambdaVal[1] */
/* ITEM { 4221u,    40u, 1u } wuLambdaVal[2] */
/* ITEM { 4222u,    48u, 1u } wuLambdaVal[3] */
/* ITEM { 4223u,    56u, 1u } wuLambdaVal[4] */
/* ITEM { 4224u,    60u, 1u } wuLambdaVal[5] */
/* ITEM { 4227u,    20u, 1u } dfcoCutTime */
/* ITEM { 4228u,    20u, 1u } dfcoRestoreTime */
/* ITEM { 4229u,    10u, 1u } dfcoRestoreAdd */
/* ITEM { 4230u,    30u, 1u } o2SatLambda */
/* ITEM { 4231u,    10u, 1u } o2SatRecLambda */
/* ITEM { 4232u,    15u, 1u } o2SatRecTime */
/* ITEM { 4233u,    15u, 1u } o2SatTps */
/* ITEM { 4234u,    15u, 1u } stftLeanLock */
/* ITEM { 4235u,     0u, 1u } stftKp[0] */
/* ITEM { 4236u,     0u, 1u } stftKp[1] */
/* ITEM { 4237u,    10u, 1u } stftKp[2] */
/* ITEM { 4238u,    10u, 1u } stftKp[3] */
/* ITEM { 4239u,     0u, 1u } knockAmpEnable */
/* ITEM { 4240u,    20u, 1u } knockAmpRpmAx[0] */
/* ITEM { 4241u,    35u, 1u } knockAmpRpmAx[1] */
/* ITEM { 4242u,    50u, 1u } knockAmpRpmAx[2] */
/* ITEM { 4243u,    65u, 1u } knockAmpRpmAx[3] */
/* ITEM { 4244u,    15u, 1u } knockAmpAx[0] */
/* ITEM { 4245u,    20u, 1u } knockAmpAx[1] */
/* ITEM { 4246u,    30u, 1u } knockAmpAx[2] */
/* ITEM { 4247u,    40u, 1u } knockAmpAx[3] */
/* ITEM { 4248u,     6u, 1u } knockAmpMap[0] */
/* ITEM { 4249u,     6u, 1u } knockAmpMap[1] */
/* ITEM { 4250u,     6u, 1u } knockAmpMap[2] */
/* ITEM { 4251u,     6u, 1u } knockAmpMap[3] */
/* ITEM { 4252u,     8u, 1u } knockAmpMap[4] */
/* ITEM { 4253u,     8u, 1u } knockAmpMap[5] */
/* ITEM { 4254u,     8u, 1u } knockAmpMap[6] */
/* ITEM { 4255u,     8u, 1u } knockAmpMap[7] */
/* ITEM { 4256u,    10u, 1u } knockAmpMap[8] */
/* ITEM { 4257u,    10u, 1u } knockAmpMap[9] */
/* ITEM { 4258u,    10u, 1u } knockAmpMap[10] */
/* ITEM { 4259u,    10u, 1u } knockAmpMap[11] */
/* ITEM { 4260u,    14u, 1u } knockAmpMap[12] */
/* ITEM { 4261u,    14u, 1u } knockAmpMap[13] */
/* ITEM { 4262u,    12u, 1u } knockAmpMap[14] */
/* ITEM { 4263u,    12u, 1u } knockAmpMap[15] */
/* ITEM { 4264u,     0u, 1u } knockAdaptMode */
/* ITEM { 4265u,     2u, 1u } knockAdaptCyl */
/* ITEM { 4266u,    50u, 1u } knockAdaptAttack */
/* ITEM { 4267u,     5u, 1u } knockAdaptDecay */
/* ITEM { 4268u,    24u, 1u } knockAdaptMax */
/* ITEM { 4269u,    20u, 1u } knockAdaptLoadAx[0] */
/* ITEM { 4270u,    40u, 1u } knockAdaptLoadAx[1] */
/* ITEM { 4271u,    60u, 1u } knockAdaptLoadAx[2] */
/* ITEM { 4272u,    80u, 1u } knockAdaptLoadAx[3] */
/* ITEM { 4273u,    20u, 1u } boostIRpmAx[0] */
/* ITEM { 4274u,    30u, 1u } boostIRpmAx[1] */
/* ITEM { 4275u,    40u, 1u } boostIRpmAx[2] */
/* ITEM { 4276u,    50u, 1u } boostIRpmAx[3] */
/* ITEM { 4277u,    60u, 1u } boostIRpmAx[4] */
/* ITEM { 4278u,    70u, 1u } boostIRpmAx[5] */
/* ITEM { 4279u,    20u, 1u } boostIMin[0] */
/* ITEM { 4280u,    20u, 1u } boostIMin[1] */
/* ITEM { 4281u,    20u, 1u } boostIMin[2] */
/* ITEM { 4282u,    20u, 1u } boostIMin[3] */
/* ITEM { 4283u,    20u, 1u } boostIMin[4] */
/* ITEM { 4284u,    20u, 1u } boostIMin[5] */
/* ITEM { 4285u,    30u, 1u } boostIMax[0] */
/* ITEM { 4286u,    30u, 1u } boostIMax[1] */
/* ITEM { 4287u,    30u, 1u } boostIMax[2] */
/* ITEM { 4288u,    25u, 1u } boostIMax[3] */
/* ITEM { 4289u,    25u, 1u } boostIMax[4] */
/* ITEM { 4290u,    25u, 1u } boostIMax[5] */
/* ITEM { 4110u, 10400u, 2u } boostLimIatAx[0] */
/* ITEM { 4112u, 10600u, 2u } boostLimIatAx[1] */
/* ITEM { 4114u, 10800u, 2u } boostLimIatAx[2] */
/* ITEM { 4116u, 11000u, 2u } boostLimIatAx[3] */
/* ITEM { 4291u,   125u, 1u } boostLimIat[0] */
/* ITEM { 4292u,   120u, 1u } boostLimIat[1] */
/* ITEM { 4293u,   100u, 1u } boostLimIat[2] */
/* ITEM { 4294u,    80u, 1u } boostLimIat[3] */
/* ITEM { 4118u, 10000u, 2u } boostLimCltAx[0] */
/* ITEM { 4120u, 10600u, 2u } boostLimCltAx[1] */
/* ITEM { 4122u, 11050u, 2u } boostLimCltAx[2] */
/* ITEM { 4124u, 11150u, 2u } boostLimCltAx[3] */
/* ITEM { 4295u,    85u, 1u } boostLimClt[0] */
/* ITEM { 4296u,   125u, 1u } boostLimClt[1] */
/* ITEM { 4297u,   125u, 1u } boostLimClt[2] */
/* ITEM { 4298u,    80u, 1u } boostLimClt[3] */
/* ITEM { 4299u,     6u, 1u } limpEnable */
/* ITEM { 4300u,    30u, 1u } limpThrottle */
/* ITEM { 4301u,    15u, 1u } limpLean */
/* ITEM { 4302u,    50u, 1u } limpLeanTps */
/* ITEM { 4303u,    20u, 1u } limpLeanTime */
/* ITEM { 4304u,   130u, 1u } limpMap */
/* ITEM { 4305u,    10u, 1u } limpMapTime */
/* ITEM { 4126u, 11150u, 2u } limpClt */
/* ITEM { 4306u,    24u, 1u } limpKnock */
/* ITEM { 4307u,     3u, 1u } limpKnockCyl */
/* ITEM { 4324u,     3u, 1u } dbwSpeedAx[0] */
/* ITEM { 4325u,    10u, 1u } dbwSpeedAx[1] */
/* ITEM { 4326u,    50u, 1u } dbwSpeedAx[2] */
/* ITEM { 4327u,   100u, 1u } dbwSpeedAx[3] */
/* ITEM { 4332u,    10u, 1u } dbwSpeedClose[0] */
/* ITEM { 4333u,    30u, 1u } dbwSpeedClose[1] */
/* ITEM { 4334u,    60u, 1u } dbwSpeedClose[2] */
/* ITEM { 4335u,    60u, 1u } dbwSpeedClose[3] */
/* ITEM { 4336u,     8u, 1u } dbwOverrunRpmAx[0] */
/* ITEM { 4337u,    15u, 1u } dbwOverrunRpmAx[1] */
/* ITEM { 4338u,    25u, 1u } dbwOverrunRpmAx[2] */
/* ITEM { 4339u,    40u, 1u } dbwOverrunRpmAx[3] */
/* ITEM { 4340u,    70u, 1u } dbwOverrunMax[0] */
/* ITEM { 4341u,    45u, 1u } dbwOverrunMax[1] */
/* ITEM { 4342u,    30u, 1u } dbwOverrunMax[2] */
/* ITEM { 4343u,    30u, 1u } dbwOverrunMax[3] */
/* ITEM { 4345u,     5u, 1u } tcRetard */
/* ITEM { 4346u,    30u, 1u } tcCut */
/* ITEM { 4181u,    25u, 1u } tpsExpected[0] */
/* ITEM { 4182u,   233u, 1u } tpsExpected[1] */
/* ITEM { 4183u,   225u, 1u } tpsExpected[2] */
/* ITEM { 4184u,    17u, 1u } tpsExpected[3] */
/* ITEM { 4185u,    25u, 1u } tpsExpTol */
/* ITEM { 1072u,  9700u, 2u } crankPwAx[0] */
/* ITEM { 1074u,  9900u, 2u } crankPwAx[1] */
/* ITEM { 1076u, 10100u, 2u } crankPwAx[2] */
/* ITEM { 1078u, 10300u, 2u } crankPwAx[3] */
/* ITEM { 1080u, 10500u, 2u } crankPwAx[4] */
/* ITEM { 1082u, 10700u, 2u } crankPwAx[5] */
/* ITEM { 1084u, 10900u, 2u } crankPwAx[6] */
/* ITEM { 1086u, 11100u, 2u } crankPwAx[7] */
/* ITEM { 1088u,  1287u, 2u } crankPwVal[0] */
/* ITEM { 1090u,  1033u, 2u } crankPwVal[1] */
/* ITEM { 1092u,   536u, 2u } crankPwVal[2] */
/* ITEM { 1094u,   344u, 2u } crankPwVal[3] */
/* ITEM { 1096u,   264u, 2u } crankPwVal[4] */
/* ITEM { 1098u,   241u, 2u } crankPwVal[5] */
/* ITEM { 1100u,   232u, 2u } crankPwVal[6] */
/* ITEM { 1102u,   228u, 2u } crankPwVal[7] */
/* ITEM {   50u,  7000u, 2u } revLimit */
/* ITEM {   52u,   550u, 2u } crankRpmMax */
/* ITEM { 2428u,  9800u, 2u } idleTargetAx[0] */
/* ITEM { 2430u, 10000u, 2u } idleTargetAx[1] */
/* ITEM { 2432u, 10200u, 2u } idleTargetAx[2] */
/* ITEM { 2434u, 10400u, 2u } idleTargetAx[3] */
/* ITEM { 2436u, 10600u, 2u } idleTargetAx[4] */
/* ITEM { 2438u, 10800u, 2u } idleTargetAx[5] */
/* ITEM { 2440u, 11000u, 2u } idleTargetAx[6] */
/* ITEM { 2442u, 11200u, 2u } idleTargetAx[7] */
/* ITEM { 2444u,  1250u, 2u } idleTargetVal[0] */
/* ITEM { 2446u,  1200u, 2u } idleTargetVal[1] */
/* ITEM { 2448u,  1150u, 2u } idleTargetVal[2] */
/* ITEM { 2450u,  1050u, 2u } idleTargetVal[3] */
/* ITEM { 2452u,   900u, 2u } idleTargetVal[4] */
/* ITEM { 2454u,   850u, 2u } idleTargetVal[5] */
/* ITEM { 2456u,   850u, 2u } idleTargetVal[6] */
/* ITEM { 2458u,   850u, 2u } idleTargetVal[7] */
static const unsigned char HC_PRESET_MEM runs_vag_18t_me711[] = {
    0x00u, 0x02u, 10u, /* offset 2 */
        0x04u, 0x04u, 0x00u, 0x00u, 0x15u, 0x18u, 0x07u, 0x08u, 0x0Eu, 0x10u,
    0x0Cu, 0xEAu, 1u, /* offset 3306 */
        0x01u,
    0x09u, 0xD4u, 4u, /* offset 2516 */
        0x01u, 0x01u, 0x01u, 0x01u,
    0x00u, 0x14u, 8u, /* offset 20 */
        0x00u, 0x3Cu, 0x02u, 0x00u, 0x00u, 0x19u, 0x02u, 0xC8u,
    0x09u, 0xEBu, 1u, /* offset 2539 */
        0x01u,
    0x00u, 0x20u, 1u, /* offset 32 */
        0x01u,
    0x09u, 0xEAu, 1u, /* offset 2538 */
        0x02u,
    0x00u, 0x1Cu, 4u, /* offset 28 */
        0x1Du, 0x4Cu, 0x00u, 0x50u,
    0x09u, 0xF7u, 24u, /* offset 2551 */
        0x60u, 0x59u, 0x61u, 0x58u, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu,
        0x66u, 0x5Fu, 0x67u, 0x5Eu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu,
    0x00u, 0x22u, 4u, /* offset 34 */
        0x00u, 0x03u, 0x01u, 0x02u,
    0x00u, 0x2Au, 4u, /* offset 42 */
        0x00u, 0x03u, 0x01u, 0x02u,
    0x09u, 0xF4u, 3u, /* offset 2548 */
        0x52u, 0x56u, 0xFFu,
    0x0Au, 0x13u, 4u, /* offset 2579 */
        0x5Cu, 0x54u, 0x23u, 0x22u,
    0x0Au, 0x0Fu, 1u, /* offset 2575 */
        0x65u,
    0x0Au, 0x11u, 2u, /* offset 2577 */
        0x5Du, 0x1Au,
    0x09u, 0xE8u, 2u, /* offset 2536 */
        0x02u, 0x02u,
    0x0Au, 0xAAu, 1u, /* offset 2730 */
        0x01u,
    0x00u, 0x3Au, 2u, /* offset 58 */
        0x11u, 0x30u,
    0x0Au, 0x46u, 1u, /* offset 2630 */
        0x01u,
    0x0Au, 0x79u, 1u, /* offset 2681 */
        0x01u,
    0x0Au, 0x47u, 1u, /* offset 2631 */
        0x01u,
    0x0Au, 0x42u, 2u, /* offset 2626 */
        0x00u, 0x0Fu,
    0x0Au, 0x49u, 1u, /* offset 2633 */
        0x00u,
    0x0Au, 0x1Fu, 1u, /* offset 2591 */
        0x41u,
    0x04u, 0x80u, 64u, /* offset 1152 */
        0x00u, 0xB6u, 0x00u, 0xEEu, 0x01u, 0x1Cu, 0x01u, 0x51u, 0x01u, 0xACu, 0x02u, 0x15u,
        0x02u, 0xA8u, 0x02u, 0xEFu, 0x03u, 0x0Fu, 0x03u, 0x2Cu, 0x03u, 0x62u, 0x03u, 0x8Cu,
        0x03u, 0xAEu, 0x03u, 0xC7u, 0x03u, 0xE4u, 0x03u, 0xF0u, 0x2Cu, 0xA8u, 0x2Cu, 0x24u,
        0x2Bu, 0xC0u, 0x2Bu, 0x5Cu, 0x2Au, 0xC6u, 0x2Au, 0x30u, 0x29u, 0x68u, 0x29u, 0x04u,
        0x28u, 0xD2u, 0x28u, 0xA0u, 0x28u, 0x3Cu, 0x27u, 0xD8u, 0x27u, 0x74u, 0x27u, 0x10u,
        0x26u, 0x48u, 0x25u, 0x80u,
    0x04u, 0xE6u, 64u, /* offset 1254 */
        0x00u, 0x1Cu, 0x00u, 0x30u, 0x00u, 0x40u, 0x00u, 0x5Cu, 0x00u, 0x74u, 0x00u, 0x94u,
        0x00u, 0xC0u, 0x00u, 0xF4u, 0x01u, 0x34u, 0x01u, 0x74u, 0x01u, 0xB0u, 0x02u, 0x3Cu,
        0x02u, 0x98u, 0x02u, 0xE8u, 0x03u, 0x60u, 0x03u, 0x84u, 0x2Cu, 0x8Bu, 0x2Bu, 0xC0u,
        0x2Bu, 0x2Au, 0x2Au, 0x94u, 0x2Au, 0x33u, 0x29u, 0xCAu, 0x29u, 0x68u, 0x29u, 0x07u,
        0x28u, 0x9Eu, 0x28u, 0x53u, 0x28u, 0x08u, 0x27u, 0x72u, 0x27u, 0x10u, 0x26u, 0xAEu,
        0x25u, 0xE4u, 0x25u, 0x82u,
    0x0Au, 0x21u, 1u, /* offset 2593 */
        0x68u,
    0x0Au, 0x1Eu, 1u, /* offset 2590 */
        0x17u,
    0x00u, 0x49u, 1u, /* offset 73 */
        0x02u,
    0x09u, 0xCEu, 2u, /* offset 2510 */
        0x06u, 0xF5u,
    0x0Au, 0x4Eu, 4u, /* offset 2638 */
        0x01u, 0x2Du, 0x01u, 0x2Cu,
    0x0Eu, 0xF9u, 3u, /* offset 3833 */
        0x01u, 0x01u, 0x2Cu,
    0x04u, 0x70u, 16u, /* offset 1136 */
        0x07u, 0x55u, 0x07u, 0x3Au, 0x04u, 0x3Du, 0x02u, 0xADu, 0x02u, 0x2Du, 0x01u, 0xB5u,
        0x01u, 0x0Bu, 0x01u, 0x0Bu,
    0x04u, 0x60u, 16u, /* offset 1120 */
        0x03u, 0xE8u, 0x03u, 0x20u, 0x01u, 0xA4u, 0x01u, 0x40u, 0x01u, 0x22u, 0x01u, 0x0Eu,
        0x00u, 0xF0u, 0x00u, 0xC8u,
    0x04u, 0x50u, 16u, /* offset 1104 */
        0x02u, 0x56u, 0x03u, 0x23u, 0x03u, 0xE8u, 0x04u, 0xADu, 0x05u, 0x16u, 0x05u, 0x79u,
        0x06u, 0x3Eu, 0x07u, 0x03u,
    0x0Au, 0x52u, 2u, /* offset 2642 */
        0x00u, 0x00u,
    0x04u, 0xC0u, 4u, /* offset 1216 */
        0x00u, 0x00u, 0x0Au, 0x52u,
    0x04u, 0xD4u, 1u, /* offset 1236 */
        0x01u,
    0x0Eu, 0x7Eu, 2u, /* offset 3710 */
        0x00u, 0x02u,
    0x0Eu, 0x81u, 1u, /* offset 3713 */
        0x02u,
    0x02u, 0x80u, 64u, /* offset 640 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x0Au,
        0x00u, 0x14u, 0x00u, 0x1Eu, 0x00u, 0x28u, 0x00u, 0x37u, 0x00u, 0x46u, 0x00u, 0x64u,
        0x00u, 0x82u, 0x00u, 0xA0u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x03u, 0xE8u,
    0x00u, 0x80u, 254u, /* offset 128 */
        0x00u, 0x5Au, 0x00u, 0x30u, 0x00u, 0x20u, 0x00u, 0x18u, 0x00u, 0x14u, 0x00u, 0x10u,
        0x00u, 0x0Eu, 0x00u, 0x0Cu, 0x00u, 0x0Bu, 0x00u, 0x0Au, 0x00u, 0x09u, 0x00u, 0x08u,
        0x00u, 0x08u, 0x00u, 0x07u, 0x00u, 0x07u, 0x00u, 0x06u, 0x00u, 0xB5u, 0x00u, 0x5Fu,
        0x00u, 0x40u, 0x00u, 0x30u, 0x00u, 0x27u, 0x00u, 0x20u, 0x00u, 0x1Cu, 0x00u, 0x18u,
        0x00u, 0x16u, 0x00u, 0x14u, 0x00u, 0x12u, 0x00u, 0x10u, 0x00u, 0x0Fu, 0x00u, 0x0Eu,
        0x00u, 0x0Du, 0x00u, 0x0Cu, 0x01u, 0x2Du, 0x00u, 0x9Fu, 0x00u, 0x6Au, 0x00u, 0x4Fu,
        0x00u, 0x40u, 0x00u, 0x35u, 0x00u, 0x2Eu, 0x00u, 0x28u, 0x00u, 0x24u, 0x00u, 0x20u,
        0x00u, 0x1Du, 0x00u, 0x1Bu, 0x00u, 0x19u, 0x00u, 0x17u, 0x00u, 0x15u, 0x00u, 0x14u,
        0x01u, 0xBCu, 0x00u, 0xEAu, 0x00u, 0x9Du, 0x00u, 0x76u, 0x00u, 0x5Fu, 0x00u, 0x4Fu,
        0x00u, 0x44u, 0x00u, 0x3Cu, 0x00u, 0x35u, 0x00u, 0x30u, 0x00u, 0x2Cu, 0x00u, 0x28u,
        0x00u, 0x25u, 0x00u, 0x22u, 0x00u, 0x20u, 0x00u, 0x1Eu, 0x02u, 0x2Du, 0x01u, 0x35u,
        0x00u, 0xD1u, 0x00u, 0x9Du, 0x00u, 0x7Eu, 0x00u, 0x69u, 0x00u, 0x5Au, 0x00u, 0x4Fu,
        0x00u, 0x47u, 0x00u, 0x40u, 0x00u, 0x3Au, 0x00u, 0x35u, 0x00u, 0x31u, 0x00u, 0x2Eu,
        0x00u, 0x2Bu, 0x00u, 0x28u, 0x02u, 0xA8u, 0x01u, 0xC0u, 0x01u, 0x2Eu, 0x00u, 0xE2u,
        0x00u, 0xB5u, 0x00u, 0x98u, 0x00u, 0x82u, 0x00u, 0x71u, 0x00u, 0x64u, 0x00u, 0x5Au,
        0x00u, 0x53u, 0x00u, 0x4Cu, 0x00u, 0x46u, 0x00u, 0x41u, 0x00u, 0x3Du, 0x00u, 0x39u,
        0x02u, 0xE5u, 0x02u, 0x2Fu, 0x01u, 0x8Bu, 0x01u, 0x28u, 0x00u, 0xEDu, 0x00u, 0xC6u,
        0x00u, 0xA9u, 0x00u, 0x92u, 0x00u, 0x81u, 0x00u, 0x75u, 0x00u, 0x6Cu, 0x00u, 0x63u,
        0x00u, 0x5Bu, 0x00u, 0x55u, 0x00u, 0x4Fu, 0x00u, 0x4Au, 0x03u, 0x1Fu, 0x02u, 0xB7u,
        0x02u, 0x37u, 0x01u, 0xBCu, 0x01u, 0x66u, 0x01u, 0x2Eu, 0x01u, 0x04u, 0x00u, 0xE4u,
        0x00u, 0xCBu, 0x00u, 0xB5u, 0x00u, 0xA3u, 0x00u, 0x94u, 0x00u, 0x88u, 0x00u, 0x7Eu,
        0x00u, 0x75u,
    0x01u, 0x7Eu, 254u, /* offset 382 */
        0x00u, 0x6Eu, 0x03u, 0x34u, 0x02u, 0xF6u, 0x02u, 0x9Fu, 0x02u, 0x42u, 0x01u, 0xECu,
        0x01u, 0xA7u, 0x01u, 0x71u, 0x01u, 0x45u, 0x01u, 0x22u, 0x01u, 0x04u, 0x00u, 0xEBu,
        0x00u, 0xD4u, 0x00u, 0xC0u, 0x00u, 0xB2u, 0x00u, 0xA6u, 0x00u, 0x9Cu, 0x03u, 0x41u,
        0x03u, 0x1Fu, 0x02u, 0xE9u, 0x02u, 0xACu, 0x02u, 0x63u, 0x02u, 0x1Du, 0x01u, 0xDFu,
        0x01u, 0xACu, 0x01u, 0x83u, 0x01u, 0x5Fu, 0x01u, 0x42u, 0x01u, 0x23u, 0x01u, 0x08u,
        0x00u, 0xF4u, 0x00u, 0xE4u, 0x00u, 0xD6u, 0x03u, 0x49u, 0x03u, 0x3Au, 0x03u, 0x1Eu,
        0x02u, 0xFFu, 0x02u, 0xCEu, 0x02u, 0x99u, 0x02u, 0x65u, 0x02u, 0x31u, 0x02u, 0x02u,
        0x01u, 0xD9u, 0x01u, 0xB5u, 0x01u, 0x8Du, 0x01u, 0x6Bu, 0x01u, 0x51u, 0x01u, 0x3Bu,
        0x01u, 0x27u, 0x03u, 0x4Du, 0x03u, 0x49u, 0x03u, 0x3Du, 0x03u, 0x33u, 0x03u, 0x1Cu,
        0x03u, 0x05u, 0x02u, 0xEEu, 0x02u, 0xCBu, 0x02u, 0xA6u, 0x02u, 0x80u, 0x02u, 0x54u,
        0x02u, 0x27u, 0x01u, 0xFDu, 0x01u, 0xDAu, 0x01u, 0xBBu, 0x01u, 0xA0u, 0x03u, 0x4Fu,
        0x03u, 0x4Eu, 0x03u, 0x48u, 0x03u, 0x46u, 0x03u, 0x39u, 0x03u, 0x2Eu, 0x03u, 0x24u,
        0x03u, 0x0Au, 0x02u, 0xF0u, 0x02u, 0xDCu, 0x02u, 0xC4u, 0x02u, 0x9Du, 0x02u, 0x78u,
        0x02u, 0x57u, 0x02u, 0x39u, 0x02u, 0x1Cu, 0x03u, 0x50u, 0x03u, 0x54u, 0x03u, 0x53u,
        0x03u, 0x59u, 0x03u, 0x58u, 0x03u, 0x5Cu, 0x03u, 0x64u, 0x03u, 0x5Bu, 0x03u, 0x53u,
        0x03u, 0x56u, 0x03u, 0x56u, 0x03u, 0x3Au, 0x03u, 0x1Eu, 0x03u, 0x08u, 0x02u, 0xF3u,
        0x02u, 0xDEu, 0x03u, 0x51u, 0x03u, 0x55u, 0x03u, 0x56u, 0x03u, 0x5Fu, 0x03u, 0x60u,
        0x03u, 0x68u, 0x03u, 0x75u, 0x03u, 0x71u, 0x03u, 0x6Fu, 0x03u, 0x7Bu, 0x03u, 0x83u,
        0x03u, 0x6Cu, 0x03u, 0x55u, 0x03u, 0x44u, 0x03u, 0x36u, 0x03u, 0x26u, 0x03u, 0x52u,
        0x03u, 0x58u, 0x03u, 0x5Au, 0x03u, 0x65u, 0x03u, 0x6Au, 0x03u, 0x78u, 0x03u, 0x8Du,
        0x03u, 0x90u, 0x03u, 0x97u, 0x03u, 0xAFu, 0x03u, 0xC7u, 0x03u, 0xB8u, 0x03u, 0xAAu,
        0x03u, 0xA4u,
    0x02u, 0x7Cu, 4u, /* offset 636 */
        0x03u, 0xA1u, 0x03u, 0x9Eu,
    0x04u, 0xD8u, 1u, /* offset 1240 */
        0x00u,
    0x0Au, 0x4Cu, 2u, /* offset 2636 */
        0x05u, 0xBEu,
    0x04u, 0xDAu, 4u, /* offset 1242 */
        0x14u, 0x00u, 0xB7u, 0x98u,
    0x05u, 0x2Au, 2u, /* offset 1322 */
        0x44u, 0xC0u,
    0x05u, 0x34u, 32u, /* offset 1332 */
        0x00u, 0x00u, 0x00u, 0x0Au, 0x00u, 0x32u, 0x00u, 0x46u, 0x00u, 0x8Cu, 0x02u, 0x8Au,
        0x02u, 0x94u, 0x03u, 0xE8u, 0x03u, 0x52u, 0x03u, 0x52u, 0x03u, 0x84u, 0x03u, 0xE8u,
        0x04u, 0xA6u, 0x04u, 0xB0u, 0x04u, 0xECu, 0x05u, 0x00u,
    0x0Au, 0x3Cu, 2u, /* offset 2620 */
        0x01u, 0x01u,
    0x00u, 0x48u, 1u, /* offset 72 */
        0x01u,
    0x0Au, 0x78u, 1u, /* offset 2680 */
        0x01u,
    0x09u, 0xECu, 2u, /* offset 2540 */
        0xFCu, 0xF4u,
    0x04u, 0xCCu, 8u, /* offset 1228 */
        0x00u, 0x96u, 0x03u, 0x51u, 0x00u, 0x4Bu, 0x01u, 0xA8u,
    0x04u, 0xC4u, 8u, /* offset 1220 */
        0x00u, 0x66u, 0x03u, 0xBAu, 0x03u, 0x97u, 0x00u, 0x47u,
    0x02u, 0xC0u, 32u, /* offset 704 */
        0x01u, 0xF4u, 0x03u, 0x20u, 0x03u, 0xE8u, 0x04u, 0xE2u, 0x05u, 0xDCu, 0x06u, 0xD6u,
        0x07u, 0xD0u, 0x09u, 0xC4u, 0x0Bu, 0xB8u, 0x0Du, 0xACu, 0x0Fu, 0xA0u, 0x11u, 0x94u,
        0x13u, 0x88u, 0x15u, 0x7Cu, 0x17u, 0x70u, 0x1Au, 0x90u,
    0x0Cu, 0xECu, 1u, /* offset 3308 */
        0x03u,
    0x02u, 0xE0u, 32u, /* offset 736 */
        0x00u, 0x64u, 0x00u, 0x96u, 0x00u, 0xC8u, 0x01u, 0x0Eu, 0x01u, 0x5Eu, 0x01u, 0xC2u,
        0x02u, 0x26u, 0x02u, 0x8Au, 0x03u, 0x20u, 0x03u, 0x84u, 0x03u, 0xE8u, 0x04u, 0x4Cu,
        0x04u, 0xB0u, 0x05u, 0x14u, 0x05u, 0x78u, 0x06u, 0x40u,
    0x0Cu, 0xEEu, 64u, /* offset 3310 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x0Au,
        0x00u, 0x14u, 0x00u, 0x1Eu, 0x00u, 0x28u, 0x00u, 0x37u, 0x00u, 0x46u, 0x00u, 0x64u,
        0x00u, 0x82u, 0x00u, 0xA0u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x03u, 0xE8u,
    0x0Du, 0x3Eu, 16u, /* offset 3390 */
        0x00u, 0x00u, 0x00u, 0x32u, 0x00u, 0x64u, 0x00u, 0xC8u, 0x01u, 0x90u, 0x02u, 0x58u,
        0x03u, 0x20u, 0x03u, 0xE8u,
    0x0Du, 0x2Eu, 16u, /* offset 3374 */
        0x03u, 0x20u, 0x05u, 0xDCu, 0x07u, 0xD0u, 0x09u, 0xC4u, 0x0Bu, 0xB8u, 0x0Fu, 0xA0u,
        0x13u, 0x88u, 0x19u, 0x64u,
    0x0Du, 0x4Eu, 64u, /* offset 3406 */
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x69u, 0x73u, 0x7Du, 0x7Du, 0x78u, 0x73u,
        0x64u, 0x64u, 0x6Eu, 0x7Du, 0x8Cu, 0x8Cu, 0x87u, 0x7Du, 0x64u, 0x69u, 0x73u, 0x87u,
        0x96u, 0x96u, 0x91u, 0x87u,
    0x0Du, 0xA5u, 1u, /* offset 3493 */
        0x01u,
    0x0Du, 0xB2u, 8u, /* offset 3506 */
        0x0Au, 0x00u, 0x05u, 0x0Au, 0x0Au, 0x00u, 0x00u, 0x0Au,
    0x0Du, 0xACu, 2u, /* offset 3500 */
        0x02u, 0x28u,
    0x09u, 0x72u, 2u, /* offset 2418 */
        0x07u, 0xD0u,
    0x09u, 0x76u, 2u, /* offset 2422 */
        0x06u, 0x40u,
    0x09u, 0x74u, 2u, /* offset 2420 */
        0x00u, 0x14u,
    0x0Au, 0x6Eu, 2u, /* offset 2670 */
        0x2Bu, 0x8Eu,
    0x09u, 0x7Au, 1u, /* offset 2426 */
        0x01u,
    0x09u, 0xACu, 16u, /* offset 2476 */
        0x00u, 0x4Bu, 0x00u, 0x44u, 0x00u, 0x34u, 0x00u, 0x25u, 0x00u, 0x1Eu, 0x00u, 0x1Au,
        0x00u, 0x1Au, 0x00u, 0x1Au,
    0x09u, 0xC2u, 2u, /* offset 2498 */
        0x01u, 0x2Cu,
    0x09u, 0xC0u, 2u, /* offset 2496 */
        0x00u, 0x14u,
    0x09u, 0xBCu, 4u, /* offset 2492 */
        0x00u, 0x03u, 0x00u, 0x02u,
    0x0Au, 0x96u, 4u, /* offset 2710 */
        0x00u, 0x14u, 0x03u, 0xE8u,
    0x0Eu, 0xFEu, 255u, /* offset 3838 */
        0x40u, 0x40u, 0x40u, 0x40u, 0x42u, 0x48u, 0x50u, 0x5Fu, 0x61u, 0x61u, 0x60u, 0x60u,
        0x64u, 0x6Bu, 0x72u, 0x78u, 0x40u, 0x40u, 0x40u, 0x40u, 0x42u, 0x48u, 0x50u, 0x5Fu,
        0x61u, 0x61u, 0x60u, 0x60u, 0x64u, 0x6Bu, 0x72u, 0x78u, 0x40u, 0x40u, 0x40u, 0x40u,
        0x42u, 0x48u, 0x50u, 0x73u, 0x7Bu, 0x7Cu, 0x7Eu, 0x77u, 0x75u, 0x74u, 0x77u, 0x7Au,
        0x3Du, 0x40u, 0x40u, 0x40u, 0x42u, 0x48u, 0x50u, 0x70u, 0x77u, 0x79u, 0x7Au, 0x76u,
        0x73u, 0x72u, 0x75u, 0x79u, 0x36u, 0x40u, 0x40u, 0x40u, 0x42u, 0x48u, 0x50u, 0x6Bu,
        0x72u, 0x73u, 0x75u, 0x73u, 0x6Fu, 0x6Fu, 0x73u, 0x78u, 0x31u, 0x46u, 0x4Fu, 0x55u,
        0x57u, 0x5Cu, 0x5Eu, 0x66u, 0x6Cu, 0x6Du, 0x6Fu, 0x6Du, 0x6Au, 0x6Au, 0x6Eu, 0x73u,
        0x2Cu, 0x3Eu, 0x47u, 0x4Du, 0x50u, 0x54u, 0x58u, 0x61u, 0x66u, 0x68u, 0x6Au, 0x68u,
        0x66u, 0x66u, 0x6Au, 0x6Eu, 0x28u, 0x35u, 0x3Cu, 0x45u, 0x49u, 0x4Du, 0x51u, 0x5Cu,
        0x61u, 0x64u, 0x66u, 0x64u, 0x63u, 0x63u, 0x67u, 0x6Au, 0x28u, 0x2Du, 0x31u, 0x39u,
        0x3Du, 0x42u, 0x45u, 0x53u, 0x58u, 0x5Cu, 0x5Eu, 0x5Eu, 0x5Bu, 0x5Du, 0x63u, 0x66u,
        0x28u, 0x29u, 0x2Cu, 0x31u, 0x37u, 0x3Bu, 0x3Eu, 0x4Au, 0x52u, 0x58u, 0x58u, 0x58u,
        0x56u, 0x5Au, 0x60u, 0x62u, 0x28u, 0x28u, 0x2Au, 0x2Eu, 0x32u, 0x36u, 0x39u, 0x44u,
        0x4Cu, 0x51u, 0x4Fu, 0x51u, 0x52u, 0x55u, 0x5Au, 0x5Du, 0x28u, 0x28u, 0x28u, 0x28u,
        0x2Bu, 0x2Du, 0x30u, 0x3Du, 0x42u, 0x46u, 0x45u, 0x47u, 0x48u, 0x4Cu, 0x51u, 0x53u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x2Au, 0x2Cu, 0x38u, 0x3Cu, 0x40u, 0x40u, 0x42u,
        0x44u, 0x48u, 0x4Cu, 0x4Eu, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x33u,
        0x36u, 0x3Bu, 0x3Cu, 0x3Eu, 0x41u, 0x44u, 0x48u, 0x4Au, 0x28u, 0x28u, 0x28u, 0x28u,
        0x28u, 0x28u, 0x28u, 0x2Du, 0x30u, 0x36u, 0x39u, 0x3Bu, 0x3Cu, 0x40u, 0x44u, 0x47u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x2Au, 0x30u, 0x33u, 0x34u,
        0x36u, 0x3Au, 0x3Eu,
    0x0Fu, 0xFDu, 1u, /* offset 4093 */
        0x40u,
    0x03u, 0x00u, 255u, /* offset 768 */
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x81u, 0x81u, 0x79u, 0x79u,
        0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x81u, 0x81u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u,
        0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x81u, 0x81u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u,
        0x79u, 0x79u, 0x79u,
    0x03u, 0xFFu, 49u, /* offset 1023 */
        0x79u, 0x25u, 0xE4u, 0x26u, 0x48u, 0x26u, 0xACu, 0x27u, 0x10u, 0x27u, 0x74u, 0x27u,
        0xD8u, 0x28u, 0x3Cu, 0x28u, 0xA0u, 0x29u, 0x04u, 0x29u, 0x68u, 0x29u, 0xCCu, 0x2Au,
        0x30u, 0x2Au, 0x94u, 0x2Au, 0xF8u, 0x2Bu, 0x5Cu, 0x2Bu, 0xC0u, 0x96u, 0x8Fu, 0x88u,
        0x82u, 0x7Du, 0x78u, 0x73u, 0x6Eu, 0x6Au, 0x67u, 0x65u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u,
    0x0Au, 0xACu, 1u, /* offset 2732 */
        0x01u,
    0x0Au, 0xB0u, 48u, /* offset 2736 */
        0x46u, 0x46u, 0x46u, 0x45u, 0x44u, 0x43u, 0x42u, 0x41u, 0x40u, 0x3Fu, 0x3Eu, 0x3Cu,
        0x3Cu, 0x3Cu, 0x3Cu, 0x3Cu, 0x64u, 0x55u, 0x46u, 0x3Cu, 0x32u, 0x28u, 0x20u, 0x1Au,
        0x16u, 0x13u, 0x11u, 0x0Fu, 0x0Fu, 0x0Fu, 0x0Fu, 0x0Fu, 0x64u, 0x5Au, 0x4Bu, 0x37u,
        0x26u, 0x19u, 0x11u, 0x0Cu, 0x09u, 0x06u, 0x04u, 0x03u, 0x03u, 0x03u, 0x03u, 0x03u,
    0x0Au, 0xAEu, 2u, /* offset 2734 */
        0x3Au, 0x98u,
    0x0Au, 0xE0u, 65u, /* offset 2784 */
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0xFFu, 0xECu, 0xFFu, 0xCEu, 0x26u, 0x48u, 0x27u, 0x10u,
        0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u, 0x2Au, 0xF8u, 0x2Bu, 0xC0u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0xFFu, 0xF6u, 0xFFu, 0xE2u,
        0xFFu, 0xCEu, 0xFFu, 0xBAu, 0x01u,
    0x0Bu, 0x22u, 14u, /* offset 2850 */
        0x00u, 0x64u, 0xFFu, 0x9Cu, 0x00u, 0x64u, 0x03u, 0xE8u, 0x00u, 0x0Fu, 0x03u, 0xE8u,
        0x05u, 0xDCu,
    0x0Au, 0x9Cu, 2u, /* offset 2716 */
        0x0Bu, 0xB8u,
    0x0Au, 0x20u, 1u, /* offset 2592 */
        0x25u,
    0x0Bu, 0x31u, 1u, /* offset 2865 */
        0x2Fu,
    0x0Bu, 0x30u, 1u, /* offset 2864 */
        0x01u,
    0x0Bu, 0x32u, 1u, /* offset 2866 */
        0x01u,
    0x0Bu, 0x34u, 4u, /* offset 2868 */
        0x0Bu, 0xB8u, 0x03u, 0xE8u,
    0x0Bu, 0xA0u, 2u, /* offset 2976 */
        0x00u, 0x00u,
    0x0Au, 0x22u, 1u, /* offset 2594 */
        0x73u,
    0x0Bu, 0xA4u, 2u, /* offset 2980 */
        0x00u, 0xFAu,
    0x0Bu, 0x38u, 1u, /* offset 2872 */
        0x01u,
    0x0Bu, 0x9Fu, 1u, /* offset 2975 */
        0x64u,
    0x0Bu, 0x9Eu, 1u, /* offset 2974 */
        0x30u,
    0x0Bu, 0x9Du, 1u, /* offset 2973 */
        0x33u,
    0x0Bu, 0x9Cu, 1u, /* offset 2972 */
        0x0Cu,
    0x0Bu, 0x9Bu, 1u, /* offset 2971 */
        0x00u,
    0x0Bu, 0x9Au, 1u, /* offset 2970 */
        0x14u,
    0x0Bu, 0x98u, 2u, /* offset 2968 */
        0x03u, 0xE8u,
    0x0Bu, 0x96u, 2u, /* offset 2966 */
        0x00u, 0x05u,
    0x0Bu, 0x94u, 2u, /* offset 2964 */
        0x05u, 0xDCu,
    0x0Bu, 0x92u, 2u, /* offset 2962 */
        0x03u, 0xE8u,
    0x0Bu, 0x90u, 2u, /* offset 2960 */
        0x00u, 0xCCu,
    0x0Bu, 0x8Eu, 2u, /* offset 2958 */
        0x28u, 0x96u,
    0x0Bu, 0x8Cu, 2u, /* offset 2956 */
        0x01u, 0x90u,
    0x0Bu, 0x8Bu, 1u, /* offset 2955 */
        0x1Fu,
    0x0Bu, 0x8Au, 1u, /* offset 2954 */
        0x04u,
    0x0Bu, 0x89u, 1u, /* offset 2953 */
        0x10u,
    0x0Bu, 0x88u, 1u, /* offset 2952 */
        0x12u,
    0x0Bu, 0x82u, 6u, /* offset 2946 */
        0x32u, 0x32u, 0x2Eu, 0x28u, 0x24u, 0x22u,
    0x0Bu, 0x7Au, 6u, /* offset 2938 */
        0x14u, 0x28u, 0x3Cu, 0x50u, 0x64u, 0x78u,
    0x0Bu, 0x6Eu, 8u, /* offset 2926 */
        0x24u, 0x24u, 0x25u, 0x2Cu, 0x30u, 0x35u, 0x37u, 0x37u,
    0x0Bu, 0x4Eu, 32u, /* offset 2894 */
        0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u, 0x10u, 0x1Au, 0x16u, 0x17u,
        0x1Au, 0x1Bu, 0x18u, 0x18u, 0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u,
        0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u,
    0x0Bu, 0x76u, 4u, /* offset 2934 */
        0x19u, 0x26u, 0x32u, 0x41u,
    0x0Bu, 0x46u, 8u, /* offset 2886 */
        0x10u, 0x20u, 0x30u, 0x40u, 0x50u, 0x60u, 0x70u, 0x80u,
    0x0Bu, 0x3Eu, 8u, /* offset 2878 */
        0x01u, 0x01u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
    0x0Bu, 0x3Au, 4u, /* offset 2874 */
        0x02u, 0x02u, 0x02u, 0x02u,
    0x0Bu, 0x39u, 1u, /* offset 2873 */
        0x07u,
    0x06u, 0x5Au, 64u, /* offset 1626 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x32u,
        0x00u, 0x64u, 0x00u, 0x96u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x02u, 0x58u, 0x02u, 0xBCu, 0x03u, 0x20u, 0x03u, 0x52u, 0x03u, 0x84u,
        0x03u, 0xB6u, 0x03u, 0xE8u,
    0x05u, 0x5Au, 255u, /* offset 1370 */
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu,
        0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x10u, 0x10u, 0x10u, 0x10u,
        0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u,
        0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u,
        0x15u, 0x15u, 0x15u, 0x15u, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu,
        0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x21u, 0x21u, 0x21u, 0x21u,
        0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u,
        0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x4Au, 0x4Au, 0x4Au, 0x4Au,
        0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au,
        0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu,
        0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u,
        0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u,
        0x99u, 0x99u, 0x99u, 0x99u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u,
        0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u,
        0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u,
        0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u,
        0xC8u, 0xC8u, 0xC8u,
    0x06u, 0x59u, 1u, /* offset 1625 */
        0xC8u,
    0x0Du, 0xDCu, 1u, /* offset 3548 */
        0x64u,
    0x0Au, 0x86u, 5u, /* offset 2694 */
        0x01u, 0x01u, 0x04u, 0xECu, 0x02u,
    0x0Au, 0x90u, 1u, /* offset 2704 */
        0x0Au,
    0x0Au, 0x8Cu, 2u, /* offset 2700 */
        0x03u, 0x00u,
    0x0Au, 0x7Cu, 2u, /* offset 2684 */
        0x03u, 0x20u,
    0x0Au, 0xA6u, 2u, /* offset 2726 */
        0x00u, 0x8Cu,
    0x0Eu, 0xA2u, 4u, /* offset 3746 */
        0x07u, 0xD0u, 0x00u, 0x50u,
    0x0Au, 0x80u, 2u, /* offset 2688 */
        0x00u, 0x02u,
    0x05u, 0x28u, 2u, /* offset 1320 */
        0x00u, 0x01u,
    0x11u, 0x4Du, 47u, /* offset 4429 */
        0x01u, 0x00u, 0x08u, 0x10u, 0x18u, 0x20u, 0x28u, 0x38u, 0x48u, 0x60u, 0x80u, 0xB0u,
        0xF0u, 0x15u, 0x16u, 0x18u, 0x1Du, 0x26u, 0x2Fu, 0x42u, 0x52u, 0x67u, 0x7Fu, 0x99u,
        0xB4u, 0x61u, 0x5Du, 0x58u, 0x53u, 0x4Du, 0x46u, 0x3Fu, 0x38u, 0x32u, 0x2Bu, 0x24u,
        0x1Du, 0x17u, 0x15u, 0x13u, 0x13u, 0x4Bu, 0x2Cu, 0x24u, 0x19u, 0x22u, 0x04u,
    0x11u, 0x45u, 2u, /* offset 4421 */
        0x64u, 0x14u,
    0x11u, 0x7Cu, 3u, /* offset 4476 */
        0x0Fu, 0x08u, 0x2Cu,
    0x10u, 0xFBu, 6u, /* offset 4347 */
        0x00u, 0x01u, 0x0Au, 0x22u, 0x0Fu, 0x04u,
    0x10u, 0x20u, 8u, /* offset 4128 */
        0x01u, 0x90u, 0x00u, 0xE6u, 0x07u, 0xD0u, 0x03u, 0x0Cu,
    0x11u, 0x02u, 1u, /* offset 4354 */
        0x03u,
    0x10u, 0x28u, 2u, /* offset 4136 */
        0x2Bu, 0xC0u,
    0x11u, 0x37u, 1u, /* offset 4407 */
        0x00u,
    0x10u, 0x50u, 2u, /* offset 4176 */
        0x29u, 0xCCu,
    0x11u, 0x39u, 2u, /* offset 4409 */
        0x3Cu, 0x05u,
    0x11u, 0x38u, 1u, /* offset 4408 */
        0x0Fu,
    0x11u, 0x3Bu, 8u, /* offset 4411 */
        0x14u, 0x28u, 0x3Cu, 0x5Au, 0x1Eu, 0x14u, 0x08u, 0x00u,
    0x10u, 0x3Eu, 2u, /* offset 4158 */
        0x10u, 0x23u,
    0x11u, 0x7Fu, 1u, /* offset 4479 */
        0x0Au,
    0x10u, 0x52u, 3u, /* offset 4178 */
        0x14u, 0x32u, 0x01u,
    0x10u, 0x5Au, 15u, /* offset 4186 */
        0x0Au, 0x1Eu, 0x46u, 0x14u, 0x05u, 0x1Eu, 0x06u, 0x0Cu, 0x14u, 0x03u, 0x06u, 0x0Au,
        0x05u, 0x01u, 0x14u,
    0x10u, 0x00u, 2u, /* offset 4096 */
        0x29u, 0xFEu,
    0x10u, 0x69u, 3u, /* offset 4201 */
        0x0Fu, 0x14u, 0x32u,
    0x10u, 0x74u, 7u, /* offset 4212 */
        0x1Eu, 0x32u, 0x3Cu, 0x19u, 0x03u, 0x14u, 0x00u,
    0x10u, 0x02u, 12u, /* offset 4098 */
        0x26u, 0x48u, 0x27u, 0x10u, 0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x29u, 0xCCu,
    0x10u, 0x7Bu, 6u, /* offset 4219 */
        0x1Eu, 0x22u, 0x28u, 0x30u, 0x38u, 0x3Cu,
    0x10u, 0x83u, 64u, /* offset 4227 */
        0x14u, 0x14u, 0x0Au, 0x1Eu, 0x0Au, 0x0Fu, 0x0Fu, 0x0Fu, 0x00u, 0x00u, 0x0Au, 0x0Au,
        0x00u, 0x14u, 0x23u, 0x32u, 0x41u, 0x0Fu, 0x14u, 0x1Eu, 0x28u, 0x06u, 0x06u, 0x06u,
        0x06u, 0x08u, 0x08u, 0x08u, 0x08u, 0x0Au, 0x0Au, 0x0Au, 0x0Au, 0x0Eu, 0x0Eu, 0x0Cu,
        0x0Cu, 0x00u, 0x02u, 0x32u, 0x05u, 0x18u, 0x14u, 0x28u, 0x3Cu, 0x50u, 0x14u, 0x1Eu,
        0x28u, 0x32u, 0x3Cu, 0x46u, 0x14u, 0x14u, 0x14u, 0x14u, 0x14u, 0x14u, 0x1Eu, 0x1Eu,
        0x1Eu, 0x19u, 0x19u, 0x19u,
    0x10u, 0x0Eu, 8u, /* offset 4110 */
        0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u, 0x2Au, 0xF8u,
    0x10u, 0xC3u, 4u, /* offset 4291 */
        0x7Du, 0x78u, 0x64u, 0x50u,
    0x10u, 0x16u, 8u, /* offset 4118 */
        0x27u, 0x10u, 0x29u, 0x68u, 0x2Bu, 0x2Au, 0x2Bu, 0x8Eu,
    0x10u, 0xC7u, 11u, /* offset 4295 */
        0x55u, 0x7Du, 0x7Du, 0x50u, 0x06u, 0x1Eu, 0x0Fu, 0x32u, 0x14u, 0x82u, 0x0Au,
    0x10u, 0x1Eu, 2u, /* offset 4126 */
        0x2Bu, 0x8Eu,
    0x10u, 0xD2u, 2u, /* offset 4306 */
        0x18u, 0x03u,
    0x10u, 0xE4u, 4u, /* offset 4324 */
        0x03u, 0x0Au, 0x32u, 0x64u,
    0x10u, 0xECu, 12u, /* offset 4332 */
        0x0Au, 0x1Eu, 0x3Cu, 0x3Cu, 0x08u, 0x0Fu, 0x19u, 0x28u, 0x46u, 0x2Du, 0x1Eu, 0x1Eu,
    0x10u, 0xF9u, 2u, /* offset 4345 */
        0x05u, 0x1Eu,
    0x10u, 0x55u, 5u, /* offset 4181 */
        0x19u, 0xE9u, 0xE1u, 0x11u, 0x19u,
    0x04u, 0x30u, 32u, /* offset 1072 */
        0x25u, 0xE4u, 0x26u, 0xACu, 0x27u, 0x74u, 0x28u, 0x3Cu, 0x29u, 0x04u, 0x29u, 0xCCu,
        0x2Au, 0x94u, 0x2Bu, 0x5Cu, 0x05u, 0x07u, 0x04u, 0x09u, 0x02u, 0x18u, 0x01u, 0x58u,
        0x01u, 0x08u, 0x00u, 0xF1u, 0x00u, 0xE8u, 0x00u, 0xE4u,
    0x00u, 0x32u, 4u, /* offset 50 */
        0x1Bu, 0x58u, 0x02u, 0x26u,
    0x09u, 0x7Cu, 32u, /* offset 2428 */
        0x26u, 0x48u, 0x27u, 0x10u, 0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u,
        0x2Au, 0xF8u, 0x2Bu, 0xC0u, 0x04u, 0xE2u, 0x04u, 0xB0u, 0x04u, 0x7Eu, 0x04u, 0x1Au,
        0x03u, 0x84u, 0x03u, 0x52u, 0x03u, 0x52u, 0x03u, 0x52u,
};
#endif

/* Board defaults - routing only, no engine */
#if HC_PRESET_C4 && !HC_PRESET_DC
/* ITEM { 2548u,    82u, 1u } pinCrank */
/* ITEM { 2549u,    86u, 1u } pinCam1 */
/* ITEM { 2550u,    87u, 1u } pinCam2 */
/* ITEM { 2538u,     1u, 1u } syncMode */
/* ITEM { 2579u,    92u, 1u } pinTps1 */
/* ITEM { 2580u,    84u, 1u } pinTps2 */
/* ITEM { 2581u,    35u, 1u } pinApp1 */
/* ITEM { 2582u,    34u, 1u } pinApp2 */
/* ITEM { 2591u,    65u, 1u } pinFuelPump */
/* ITEM { 2577u,    93u, 1u } pinClt */
/* ITEM { 2578u,    85u, 1u } pinIat */
/* ITEM { 1152u,    28u, 2u } cltSensAx[0] */
/* ITEM { 1154u,    36u, 2u } cltSensAx[1] */
/* ITEM { 1156u,    52u, 2u } cltSensAx[2] */
/* ITEM { 1158u,    68u, 2u } cltSensAx[3] */
/* ITEM { 1160u,    88u, 2u } cltSensAx[4] */
/* ITEM { 1162u,   112u, 2u } cltSensAx[5] */
/* ITEM { 1164u,   148u, 2u } cltSensAx[6] */
/* ITEM { 1166u,   188u, 2u } cltSensAx[7] */
/* ITEM { 1168u,   312u, 2u } cltSensAx[8] */
/* ITEM { 1170u,   392u, 2u } cltSensAx[9] */
/* ITEM { 1172u,   676u, 2u } cltSensAx[10] */
/* ITEM { 1174u,   760u, 2u } cltSensAx[11] */
/* ITEM { 1176u,   828u, 2u } cltSensAx[12] */
/* ITEM { 1178u,   876u, 2u } cltSensAx[13] */
/* ITEM { 1180u,   904u, 2u } cltSensAx[14] */
/* ITEM { 1182u,   920u, 2u } cltSensAx[15] */
/* ITEM { 1184u, 11432u, 2u } cltSensVal[0] */
/* ITEM { 1186u, 11298u, 2u } cltSensVal[1] */
/* ITEM { 1188u, 11102u, 2u } cltSensVal[2] */
/* ITEM { 1190u, 10998u, 2u } cltSensVal[3] */
/* ITEM { 1192u, 10900u, 2u } cltSensVal[4] */
/* ITEM { 1194u, 10802u, 2u } cltSensVal[5] */
/* ITEM { 1196u, 10698u, 2u } cltSensVal[6] */
/* ITEM { 1198u, 10600u, 2u } cltSensVal[7] */
/* ITEM { 1200u, 10398u, 2u } cltSensVal[8] */
/* ITEM { 1202u, 10300u, 2u } cltSensVal[9] */
/* ITEM { 1204u, 10000u, 2u } cltSensVal[10] */
/* ITEM { 1206u,  9902u, 2u } cltSensVal[11] */
/* ITEM { 1208u,  9798u, 2u } cltSensVal[12] */
/* ITEM { 1210u,  9700u, 2u } cltSensVal[13] */
/* ITEM { 1212u,  9602u, 2u } cltSensVal[14] */
/* ITEM { 1214u,  9520u, 2u } cltSensVal[15] */
/* ITEM { 1254u,    32u, 2u } iatSensAx[0] */
/* ITEM { 1256u,    48u, 2u } iatSensAx[1] */
/* ITEM { 1258u,    72u, 2u } iatSensAx[2] */
/* ITEM { 1260u,    92u, 2u } iatSensAx[3] */
/* ITEM { 1262u,   116u, 2u } iatSensAx[4] */
/* ITEM { 1264u,   148u, 2u } iatSensAx[5] */
/* ITEM { 1266u,   192u, 2u } iatSensAx[6] */
/* ITEM { 1268u,   244u, 2u } iatSensAx[7] */
/* ITEM { 1270u,   308u, 2u } iatSensAx[8] */
/* ITEM { 1272u,   432u, 2u } iatSensAx[9] */
/* ITEM { 1274u,   572u, 2u } iatSensAx[10] */
/* ITEM { 1276u,   664u, 2u } iatSensAx[11] */
/* ITEM { 1278u,   744u, 2u } iatSensAx[12] */
/* ITEM { 1280u,   816u, 2u } iatSensAx[13] */
/* ITEM { 1282u,   864u, 2u } iatSensAx[14] */
/* ITEM { 1284u,   900u, 2u } iatSensAx[15] */
/* ITEM { 1286u, 11402u, 2u } iatSensVal[0] */
/* ITEM { 1288u, 11200u, 2u } iatSensVal[1] */
/* ITEM { 1290u, 10998u, 2u } iatSensVal[2] */
/* ITEM { 1292u, 10900u, 2u } iatSensVal[3] */
/* ITEM { 1294u, 10802u, 2u } iatSensVal[4] */
/* ITEM { 1296u, 10698u, 2u } iatSensVal[5] */
/* ITEM { 1298u, 10600u, 2u } iatSensVal[6] */
/* ITEM { 1300u, 10502u, 2u } iatSensVal[7] */
/* ITEM { 1302u, 10398u, 2u } iatSensVal[8] */
/* ITEM { 1304u, 10248u, 2u } iatSensVal[9] */
/* ITEM { 1306u, 10098u, 2u } iatSensVal[10] */
/* ITEM { 1308u, 10000u, 2u } iatSensVal[11] */
/* ITEM { 1310u,  9902u, 2u } iatSensVal[12] */
/* ITEM { 1312u,  9798u, 2u } iatSensVal[13] */
/* ITEM { 1314u,  9700u, 2u } iatSensVal[14] */
/* ITEM { 1316u,  9602u, 2u } iatSensVal[15] */
/* ITEM { 2678u,     4u, 1u } s5500WindowBase */
/* ITEM { 2865u,    47u, 1u } pinMil */
/* ITEM { 2864u,     0u, 1u } celEnable */
/* ITEM { 2866u,     1u, 1u } celTestEnable */
/* ITEM { 2868u,  3000u, 2u } celTestOnMs */
/* ITEM { 2870u,  1000u, 2u } celTestGapMs */
/* ITEM { 1240u,     0u, 1u } dbwEnable */
/* ITEM { 4479u,    10u, 1u } knockBoostKpa */
static const unsigned char HC_PRESET_MEM runs_vag_me71_c4_board[] = {
    0x09u, 0xF4u, 3u, /* offset 2548 */
        0x52u, 0x56u, 0x57u,
    0x09u, 0xEAu, 1u, /* offset 2538 */
        0x01u,
    0x0Au, 0x13u, 4u, /* offset 2579 */
        0x5Cu, 0x54u, 0x23u, 0x22u,
    0x0Au, 0x1Fu, 1u, /* offset 2591 */
        0x41u,
    0x0Au, 0x11u, 2u, /* offset 2577 */
        0x5Du, 0x55u,
    0x04u, 0x80u, 64u, /* offset 1152 */
        0x00u, 0x1Cu, 0x00u, 0x24u, 0x00u, 0x34u, 0x00u, 0x44u, 0x00u, 0x58u, 0x00u, 0x70u,
        0x00u, 0x94u, 0x00u, 0xBCu, 0x01u, 0x38u, 0x01u, 0x88u, 0x02u, 0xA4u, 0x02u, 0xF8u,
        0x03u, 0x3Cu, 0x03u, 0x6Cu, 0x03u, 0x88u, 0x03u, 0x98u, 0x2Cu, 0xA8u, 0x2Cu, 0x22u,
        0x2Bu, 0x5Eu, 0x2Au, 0xF6u, 0x2Au, 0x94u, 0x2Au, 0x32u, 0x29u, 0xCAu, 0x29u, 0x68u,
        0x28u, 0x9Eu, 0x28u, 0x3Cu, 0x27u, 0x10u, 0x26u, 0xAEu, 0x26u, 0x46u, 0x25u, 0xE4u,
        0x25u, 0x82u, 0x25u, 0x30u,
    0x04u, 0xE6u, 64u, /* offset 1254 */
        0x00u, 0x20u, 0x00u, 0x30u, 0x00u, 0x48u, 0x00u, 0x5Cu, 0x00u, 0x74u, 0x00u, 0x94u,
        0x00u, 0xC0u, 0x00u, 0xF4u, 0x01u, 0x34u, 0x01u, 0xB0u, 0x02u, 0x3Cu, 0x02u, 0x98u,
        0x02u, 0xE8u, 0x03u, 0x30u, 0x03u, 0x60u, 0x03u, 0x84u, 0x2Cu, 0x8Au, 0x2Bu, 0xC0u,
        0x2Au, 0xF6u, 0x2Au, 0x94u, 0x2Au, 0x32u, 0x29u, 0xCAu, 0x29u, 0x68u, 0x29u, 0x06u,
        0x28u, 0x9Eu, 0x28u, 0x08u, 0x27u, 0x72u, 0x27u, 0x10u, 0x26u, 0xAEu, 0x26u, 0x46u,
        0x25u, 0xE4u, 0x25u, 0x82u,
    0x0Au, 0x76u, 1u, /* offset 2678 */
        0x04u,
    0x0Bu, 0x31u, 1u, /* offset 2865 */
        0x2Fu,
    0x0Bu, 0x30u, 1u, /* offset 2864 */
        0x00u,
    0x0Bu, 0x32u, 1u, /* offset 2866 */
        0x01u,
    0x0Bu, 0x34u, 4u, /* offset 2868 */
        0x0Bu, 0xB8u, 0x03u, 0xE8u,
    0x04u, 0xD8u, 1u, /* offset 1240 */
        0x00u,
    0x11u, 0x7Fu, 1u, /* offset 4479 */
        0x0Au,
};
#endif

/* Audi 2.7T biturbo V6 */
#if 0 /* hanicore_presets.NOT_COMPILED */
/* ITEM {    2u,     6u, 1u } cylinders */
/* ITEM {    3u,     4u, 1u } strokes */
/* ITEM {    4u,     0u, 2u } tdcCylDegX10[0] */
/* ITEM {    6u,  4800u, 2u } tdcCylDegX10[1] */
/* ITEM {    8u,  2400u, 2u } tdcCylDegX10[2] */
/* ITEM {   10u,  1200u, 2u } tdcCylDegX10[3] */
/* ITEM {   12u,  6000u, 2u } tdcCylDegX10[4] */
/* ITEM {   14u,  3600u, 2u } tdcCylDegX10[5] */
/* ITEM { 3306u,    27u, 1u } firingOrder */
/* ITEM { 2516u,     1u, 1u } cylBank[0] */
/* ITEM { 2517u,     1u, 1u } cylBank[1] */
/* ITEM { 2518u,     1u, 1u } cylBank[2] */
/* ITEM { 2519u,     2u, 1u } cylBank[3] */
/* ITEM { 2520u,     2u, 1u } cylBank[4] */
/* ITEM { 2521u,     2u, 1u } cylBank[5] */
/* ITEM {   20u,    60u, 2u } syTeeth */
/* ITEM {   22u,     2u, 1u } syGap */
/* ITEM {   23u,     0u, 1u } trigEdge */
/* ITEM {   24u,    25u, 2u } trigGapRatioX10 */
/* ITEM {   26u,     6u, 1u } trigMinTeeth */
/* ITEM {   27u,   200u, 1u } trigTimeoutMs */
/* ITEM { 2539u,     1u, 1u } trigDecoder */
/* ITEM {   32u,     0u, 1u } camEnable */
/* ITEM { 2538u,     1u, 1u } syncMode */
/* ITEM {   28u,  7500u, 2u } revMax */
/* ITEM {   30u,    80u, 2u } revMin */
/* ITEM { 2551u,    96u, 1u } injPin[0] */
/* ITEM { 2552u,   112u, 1u } injPin[1] */
/* ITEM { 2553u,    88u, 1u } injPin[2] */
/* ITEM { 2554u,    97u, 1u } injPin[3] */
/* ITEM { 2555u,   113u, 1u } injPin[4] */
/* ITEM { 2556u,    89u, 1u } injPin[5] */
/* ITEM { 2563u,   102u, 1u } ignPin[0] */
/* ITEM { 2564u,   110u, 1u } ignPin[1] */
/* ITEM { 2565u,    94u, 1u } ignPin[2] */
/* ITEM { 2566u,   103u, 1u } ignPin[3] */
/* ITEM { 2567u,   111u, 1u } ignPin[4] */
/* ITEM { 2568u,    95u, 1u } ignPin[5] */
/* ITEM {   34u,     0u, 1u } injChannel[0] */
/* ITEM {   35u,     4u, 1u } injChannel[1] */
/* ITEM {   36u,     2u, 1u } injChannel[2] */
/* ITEM {   37u,     1u, 1u } injChannel[3] */
/* ITEM {   38u,     5u, 1u } injChannel[4] */
/* ITEM {   39u,     3u, 1u } injChannel[5] */
/* ITEM {   42u,     0u, 1u } ignChannel[0] */
/* ITEM {   43u,     4u, 1u } ignChannel[1] */
/* ITEM {   44u,     2u, 1u } ignChannel[2] */
/* ITEM {   45u,     1u, 1u } ignChannel[3] */
/* ITEM {   46u,     5u, 1u } ignChannel[4] */
/* ITEM {   47u,     3u, 1u } ignChannel[5] */
/* ITEM { 2548u,    82u, 1u } pinCrank */
/* ITEM { 2549u,    86u, 1u } pinCam1 */
/* ITEM { 2550u,    87u, 1u } pinCam2 */
/* ITEM { 2579u,    92u, 1u } pinTps1 */
/* ITEM { 2580u,    84u, 1u } pinTps2 */
/* ITEM { 2581u,    35u, 1u } pinApp1 */
/* ITEM { 2582u,    34u, 1u } pinApp2 */
/* ITEM { 2575u,   101u, 1u } pinMap */
/* ITEM { 2577u,    93u, 1u } pinClt */
/* ITEM { 2578u,    85u, 1u } pinIat */
/* ITEM { 2536u,     0u, 1u } injStrategy */
/* ITEM { 2537u,     1u, 1u } ignStrategy */
/* ITEM { 2730u,     1u, 1u } injTimingMode */
/* ITEM {   58u,  4400u, 2u } injStartDegX10 */
/* ITEM { 2630u,     2u, 1u } lambda1Source */
/* ITEM { 2631u,     1u, 1u } lambda1Bank */
/* ITEM { 2626u,     7u, 2u } lambda1CylMask */
/* ITEM { 2633u,     0u, 1u } lambda2Source */
/* ITEM { 2591u,    65u, 1u } pinFuelPump */
/* ITEM { 1152u,    28u, 2u } cltSensAx[0] */
/* ITEM { 1154u,    36u, 2u } cltSensAx[1] */
/* ITEM { 1156u,    52u, 2u } cltSensAx[2] */
/* ITEM { 1158u,    68u, 2u } cltSensAx[3] */
/* ITEM { 1160u,    88u, 2u } cltSensAx[4] */
/* ITEM { 1162u,   112u, 2u } cltSensAx[5] */
/* ITEM { 1164u,   148u, 2u } cltSensAx[6] */
/* ITEM { 1166u,   188u, 2u } cltSensAx[7] */
/* ITEM { 1168u,   312u, 2u } cltSensAx[8] */
/* ITEM { 1170u,   392u, 2u } cltSensAx[9] */
/* ITEM { 1172u,   676u, 2u } cltSensAx[10] */
/* ITEM { 1174u,   760u, 2u } cltSensAx[11] */
/* ITEM { 1176u,   828u, 2u } cltSensAx[12] */
/* ITEM { 1178u,   876u, 2u } cltSensAx[13] */
/* ITEM { 1180u,   904u, 2u } cltSensAx[14] */
/* ITEM { 1182u,   920u, 2u } cltSensAx[15] */
/* ITEM { 1184u, 11432u, 2u } cltSensVal[0] */
/* ITEM { 1186u, 11298u, 2u } cltSensVal[1] */
/* ITEM { 1188u, 11102u, 2u } cltSensVal[2] */
/* ITEM { 1190u, 10998u, 2u } cltSensVal[3] */
/* ITEM { 1192u, 10900u, 2u } cltSensVal[4] */
/* ITEM { 1194u, 10802u, 2u } cltSensVal[5] */
/* ITEM { 1196u, 10698u, 2u } cltSensVal[6] */
/* ITEM { 1198u, 10600u, 2u } cltSensVal[7] */
/* ITEM { 1200u, 10398u, 2u } cltSensVal[8] */
/* ITEM { 1202u, 10300u, 2u } cltSensVal[9] */
/* ITEM { 1204u, 10000u, 2u } cltSensVal[10] */
/* ITEM { 1206u,  9902u, 2u } cltSensVal[11] */
/* ITEM { 1208u,  9798u, 2u } cltSensVal[12] */
/* ITEM { 1210u,  9700u, 2u } cltSensVal[13] */
/* ITEM { 1212u,  9602u, 2u } cltSensVal[14] */
/* ITEM { 1214u,  9520u, 2u } cltSensVal[15] */
/* ITEM { 1254u,    32u, 2u } iatSensAx[0] */
/* ITEM { 1256u,    48u, 2u } iatSensAx[1] */
/* ITEM { 1258u,    72u, 2u } iatSensAx[2] */
/* ITEM { 1260u,    92u, 2u } iatSensAx[3] */
/* ITEM { 1262u,   116u, 2u } iatSensAx[4] */
/* ITEM { 1264u,   148u, 2u } iatSensAx[5] */
/* ITEM { 1266u,   192u, 2u } iatSensAx[6] */
/* ITEM { 1268u,   244u, 2u } iatSensAx[7] */
/* ITEM { 1270u,   308u, 2u } iatSensAx[8] */
/* ITEM { 1272u,   432u, 2u } iatSensAx[9] */
/* ITEM { 1274u,   572u, 2u } iatSensAx[10] */
/* ITEM { 1276u,   664u, 2u } iatSensAx[11] */
/* ITEM { 1278u,   744u, 2u } iatSensAx[12] */
/* ITEM { 1280u,   816u, 2u } iatSensAx[13] */
/* ITEM { 1282u,   864u, 2u } iatSensAx[14] */
/* ITEM { 1284u,   900u, 2u } iatSensAx[15] */
/* ITEM { 1286u, 11402u, 2u } iatSensVal[0] */
/* ITEM { 1288u, 11200u, 2u } iatSensVal[1] */
/* ITEM { 1290u, 10998u, 2u } iatSensVal[2] */
/* ITEM { 1292u, 10900u, 2u } iatSensVal[3] */
/* ITEM { 1294u, 10802u, 2u } iatSensVal[4] */
/* ITEM { 1296u, 10698u, 2u } iatSensVal[5] */
/* ITEM { 1298u, 10600u, 2u } iatSensVal[6] */
/* ITEM { 1300u, 10502u, 2u } iatSensVal[7] */
/* ITEM { 1302u, 10398u, 2u } iatSensVal[8] */
/* ITEM { 1304u, 10248u, 2u } iatSensVal[9] */
/* ITEM { 1306u, 10098u, 2u } iatSensVal[10] */
/* ITEM { 1308u, 10000u, 2u } iatSensVal[11] */
/* ITEM { 1310u,  9902u, 2u } iatSensVal[12] */
/* ITEM { 1312u,  9798u, 2u } iatSensVal[13] */
/* ITEM { 1314u,  9700u, 2u } iatSensVal[14] */
/* ITEM { 1316u,  9602u, 2u } iatSensVal[15] */
/* ITEM { 2593u,   104u, 1u } pinBoost */
/* ITEM { 2510u,  2671u, 2u } displacementCc */
/* ITEM { 2638u,   308u, 2u } injFlowCcMin */
/* ITEM { 2640u,   300u, 2u } injRefPressureKpa */
/* ITEM { 3833u,     1u, 1u } injPressMode */
/* ITEM { 3834u,   300u, 2u } fuelRegKpa */
/* ITEM { 1136u,  2000u, 2u } deadtimeVal[0] */
/* ITEM { 1138u,  1676u, 2u } deadtimeVal[1] */
/* ITEM { 1140u,  1030u, 2u } deadtimeVal[2] */
/* ITEM { 1142u,   807u, 2u } deadtimeVal[3] */
/* ITEM { 1144u,   754u, 2u } deadtimeVal[4] */
/* ITEM { 1146u,   707u, 2u } deadtimeVal[5] */
/* ITEM { 1148u,   656u, 2u } deadtimeVal[6] */
/* ITEM { 1150u,   608u, 2u } deadtimeVal[7] */
/* ITEM { 1120u,  1000u, 2u } dwellBattVal[0] */
/* ITEM { 1122u,   770u, 2u } dwellBattVal[1] */
/* ITEM { 1124u,   370u, 2u } dwellBattVal[2] */
/* ITEM { 1126u,   230u, 2u } dwellBattVal[3] */
/* ITEM { 1128u,   200u, 2u } dwellBattVal[4] */
/* ITEM { 1130u,   180u, 2u } dwellBattVal[5] */
/* ITEM { 1132u,   150u, 2u } dwellBattVal[6] */
/* ITEM { 1134u,   130u, 2u } dwellBattVal[7] */
/* ITEM { 1104u,   598u, 2u } dwellBattAx[0] */
/* ITEM { 1106u,   803u, 2u } dwellBattAx[1] */
/* ITEM { 1108u,  1000u, 2u } dwellBattAx[2] */
/* ITEM { 1110u,  1197u, 2u } dwellBattAx[3] */
/* ITEM { 1112u,  1302u, 2u } dwellBattAx[4] */
/* ITEM { 1114u,  1401u, 2u } dwellBattAx[5] */
/* ITEM { 1116u,  1598u, 2u } dwellBattAx[6] */
/* ITEM { 1118u,  1795u, 2u } dwellBattAx[7] */
/* ITEM { 2642u,     0u, 2u } crankingDwellMsX100 */
/* ITEM { 1216u,     0u, 2u } mapSensOff */
/* ITEM { 1218u,  2642u, 2u } mapSensGrd */
/* ITEM { 1236u,     1u, 1u } loadSource */
/* ITEM { 3710u,     0u, 1u } fuelModel */
/* ITEM { 3711u,     2u, 1u } pressureRole */
/* ITEM { 3713u,     2u, 1u } ambientSource */
/* ITEM {  640u,   500u, 2u } fuelRpmAx[0] */
/* ITEM {  642u,   950u, 2u } fuelRpmAx[1] */
/* ITEM {  644u,  1400u, 2u } fuelRpmAx[2] */
/* ITEM {  646u,  1850u, 2u } fuelRpmAx[3] */
/* ITEM {  648u,  2300u, 2u } fuelRpmAx[4] */
/* ITEM {  650u,  2750u, 2u } fuelRpmAx[5] */
/* ITEM {  652u,  3200u, 2u } fuelRpmAx[6] */
/* ITEM {  654u,  3650u, 2u } fuelRpmAx[7] */
/* ITEM {  656u,  4100u, 2u } fuelRpmAx[8] */
/* ITEM {  658u,  4550u, 2u } fuelRpmAx[9] */
/* ITEM {  660u,  5000u, 2u } fuelRpmAx[10] */
/* ITEM {  662u,  5450u, 2u } fuelRpmAx[11] */
/* ITEM {  664u,  5900u, 2u } fuelRpmAx[12] */
/* ITEM {  666u,  6350u, 2u } fuelRpmAx[13] */
/* ITEM {  668u,  6800u, 2u } fuelRpmAx[14] */
/* ITEM {  670u,  7250u, 2u } fuelRpmAx[15] */
/* ITEM {  672u,     0u, 2u } fuelLoadAx[0] */
/* ITEM {  674u,    10u, 2u } fuelLoadAx[1] */
/* ITEM {  676u,    20u, 2u } fuelLoadAx[2] */
/* ITEM {  678u,    30u, 2u } fuelLoadAx[3] */
/* ITEM {  680u,    40u, 2u } fuelLoadAx[4] */
/* ITEM {  682u,    55u, 2u } fuelLoadAx[5] */
/* ITEM {  684u,    70u, 2u } fuelLoadAx[6] */
/* ITEM {  686u,   100u, 2u } fuelLoadAx[7] */
/* ITEM {  688u,   130u, 2u } fuelLoadAx[8] */
/* ITEM {  690u,   160u, 2u } fuelLoadAx[9] */
/* ITEM {  692u,   200u, 2u } fuelLoadAx[10] */
/* ITEM {  694u,   250u, 2u } fuelLoadAx[11] */
/* ITEM {  696u,   300u, 2u } fuelLoadAx[12] */
/* ITEM {  698u,   400u, 2u } fuelLoadAx[13] */
/* ITEM {  700u,   500u, 2u } fuelLoadAx[14] */
/* ITEM {  702u,  1000u, 2u } fuelLoadAx[15] */
/* ITEM {  128u,    59u, 2u } veTable[0] */
/* ITEM {  130u,    31u, 2u } veTable[1] */
/* ITEM {  132u,    21u, 2u } veTable[2] */
/* ITEM {  134u,    16u, 2u } veTable[3] */
/* ITEM {  136u,    13u, 2u } veTable[4] */
/* ITEM {  138u,    11u, 2u } veTable[5] */
/* ITEM {  140u,     9u, 2u } veTable[6] */
/* ITEM {  142u,     8u, 2u } veTable[7] */
/* ITEM {  144u,     7u, 2u } veTable[8] */
/* ITEM {  146u,     7u, 2u } veTable[9] */
/* ITEM {  148u,     6u, 2u } veTable[10] */
/* ITEM {  150u,     5u, 2u } veTable[11] */
/* ITEM {  152u,     5u, 2u } veTable[12] */
/* ITEM {  154u,     5u, 2u } veTable[13] */
/* ITEM {  156u,     4u, 2u } veTable[14] */
/* ITEM {  158u,     4u, 2u } veTable[15] */
/* ITEM {  160u,   169u, 2u } veTable[16] */
/* ITEM {  162u,    89u, 2u } veTable[17] */
/* ITEM {  164u,    61u, 2u } veTable[18] */
/* ITEM {  166u,    46u, 2u } veTable[19] */
/* ITEM {  168u,    38u, 2u } veTable[20] */
/* ITEM {  170u,    32u, 2u } veTable[21] */
/* ITEM {  172u,    28u, 2u } veTable[22] */
/* ITEM {  174u,    24u, 2u } veTable[23] */
/* ITEM {  176u,    22u, 2u } veTable[24] */
/* ITEM {  178u,    19u, 2u } veTable[25] */
/* ITEM {  180u,    17u, 2u } veTable[26] */
/* ITEM {  182u,    15u, 2u } veTable[27] */
/* ITEM {  184u,    14u, 2u } veTable[28] */
/* ITEM {  186u,    13u, 2u } veTable[29] */
/* ITEM {  188u,    12u, 2u } veTable[30] */
/* ITEM {  190u,    12u, 2u } veTable[31] */
/* ITEM {  192u,   281u, 2u } veTable[32] */
/* ITEM {  194u,   148u, 2u } veTable[33] */
/* ITEM {  196u,   101u, 2u } veTable[34] */
/* ITEM {  198u,    77u, 2u } veTable[35] */
/* ITEM {  200u,    63u, 2u } veTable[36] */
/* ITEM {  202u,    53u, 2u } veTable[37] */
/* ITEM {  204u,    46u, 2u } veTable[38] */
/* ITEM {  206u,    41u, 2u } veTable[39] */
/* ITEM {  208u,    36u, 2u } veTable[40] */
/* ITEM {  210u,    32u, 2u } veTable[41] */
/* ITEM {  212u,    28u, 2u } veTable[42] */
/* ITEM {  214u,    26u, 2u } veTable[43] */
/* ITEM {  216u,    24u, 2u } veTable[44] */
/* ITEM {  218u,    22u, 2u } veTable[45] */
/* ITEM {  220u,    20u, 2u } veTable[46] */
/* ITEM {  222u,    19u, 2u } veTable[47] */
/* ITEM {  224u,   402u, 2u } veTable[48] */
/* ITEM {  226u,   211u, 2u } veTable[49] */
/* ITEM {  228u,   144u, 2u } veTable[50] */
/* ITEM {  230u,   110u, 2u } veTable[51] */
/* ITEM {  232u,    89u, 2u } veTable[52] */
/* ITEM {  234u,    75u, 2u } veTable[53] */
/* ITEM {  236u,    65u, 2u } veTable[54] */
/* ITEM {  238u,    57u, 2u } veTable[55] */
/* ITEM {  240u,    51u, 2u } veTable[56] */
/* ITEM {  242u,    45u, 2u } veTable[57] */
/* ITEM {  244u,    40u, 2u } veTable[58] */
/* ITEM {  246u,    37u, 2u } veTable[59] */
/* ITEM {  248u,    34u, 2u } veTable[60] */
/* ITEM {  250u,    32u, 2u } veTable[61] */
/* ITEM {  252u,    30u, 2u } veTable[62] */
/* ITEM {  254u,    28u, 2u } veTable[63] */
/* ITEM {  256u,   529u, 2u } veTable[64] */
/* ITEM {  258u,   284u, 2u } veTable[65] */
/* ITEM {  260u,   194u, 2u } veTable[66] */
/* ITEM {  262u,   149u, 2u } veTable[67] */
/* ITEM {  264u,   120u, 2u } veTable[68] */
/* ITEM {  266u,   100u, 2u } veTable[69] */
/* ITEM {  268u,    86u, 2u } veTable[70] */
/* ITEM {  270u,    76u, 2u } veTable[71] */
/* ITEM {  272u,    68u, 2u } veTable[72] */
/* ITEM {  274u,    61u, 2u } veTable[73] */
/* ITEM {  276u,    55u, 2u } veTable[74] */
/* ITEM {  278u,    50u, 2u } veTable[75] */
/* ITEM {  280u,    47u, 2u } veTable[76] */
/* ITEM {  282u,    43u, 2u } veTable[77] */
/* ITEM {  284u,    40u, 2u } veTable[78] */
/* ITEM {  286u,    38u, 2u } veTable[79] */
/* ITEM {  288u,   663u, 2u } veTable[80] */
/* ITEM {  290u,   392u, 2u } veTable[81] */
/* ITEM {  292u,   269u, 2u } veTable[82] */
/* ITEM {  294u,   207u, 2u } veTable[83] */
/* ITEM {  296u,   167u, 2u } veTable[84] */
/* ITEM {  298u,   139u, 2u } veTable[85] */
/* ITEM {  300u,   119u, 2u } veTable[86] */
/* ITEM {  302u,   104u, 2u } veTable[87] */
/* ITEM {  304u,    93u, 2u } veTable[88] */
/* ITEM {  306u,    84u, 2u } veTable[89] */
/* ITEM {  308u,    77u, 2u } veTable[90] */
/* ITEM {  310u,    70u, 2u } veTable[91] */
/* ITEM {  312u,    65u, 2u } veTable[92] */
/* ITEM {  314u,    60u, 2u } veTable[93] */
/* ITEM {  316u,    56u, 2u } veTable[94] */
/* ITEM {  318u,    53u, 2u } veTable[95] */
/* ITEM {  320u,   752u, 2u } veTable[96] */
/* ITEM {  322u,   507u, 2u } veTable[97] */
/* ITEM {  324u,   354u, 2u } veTable[98] */
/* ITEM {  326u,   274u, 2u } veTable[99] */
/* ITEM {  328u,   222u, 2u } veTable[100] */
/* ITEM {  330u,   185u, 2u } veTable[101] */
/* ITEM {  332u,   159u, 2u } veTable[102] */
/* ITEM {  334u,   139u, 2u } veTable[103] */
/* ITEM {  336u,   124u, 2u } veTable[104] */
/* ITEM {  338u,   111u, 2u } veTable[105] */
/* ITEM {  340u,   101u, 2u } veTable[106] */
/* ITEM {  342u,    93u, 2u } veTable[107] */
/* ITEM {  344u,    86u, 2u } veTable[108] */
/* ITEM {  346u,    79u, 2u } veTable[109] */
/* ITEM {  348u,    74u, 2u } veTable[110] */
/* ITEM {  350u,    70u, 2u } veTable[111] */
/* ITEM {  352u,   847u, 2u } veTable[112] */
/* ITEM {  354u,   685u, 2u } veTable[113] */
/* ITEM {  356u,   534u, 2u } veTable[114] */
/* ITEM {  358u,   416u, 2u } veTable[115] */
/* ITEM {  360u,   340u, 2u } veTable[116] */
/* ITEM {  362u,   287u, 2u } veTable[117] */
/* ITEM {  364u,   248u, 2u } veTable[118] */
/* ITEM {  366u,   218u, 2u } veTable[119] */
/* ITEM {  368u,   194u, 2u } veTable[120] */
/* ITEM {  370u,   173u, 2u } veTable[121] */
/* ITEM {  372u,   156u, 2u } veTable[122] */
/* ITEM {  374u,   143u, 2u } veTable[123] */
/* ITEM {  376u,   132u, 2u } veTable[124] */
/* ITEM {  378u,   122u, 2u } veTable[125] */
/* ITEM {  380u,   114u, 2u } veTable[126] */
/* ITEM {  382u,   107u, 2u } veTable[127] */
/* ITEM {  384u,   893u, 2u } veTable[128] */
/* ITEM {  386u,   800u, 2u } veTable[129] */
/* ITEM {  388u,   687u, 2u } veTable[130] */
/* ITEM {  390u,   561u, 2u } veTable[131] */
/* ITEM {  392u,   462u, 2u } veTable[132] */
/* ITEM {  394u,   394u, 2u } veTable[133] */
/* ITEM {  396u,   345u, 2u } veTable[134] */
/* ITEM {  398u,   306u, 2u } veTable[135] */
/* ITEM {  400u,   275u, 2u } veTable[136] */
/* ITEM {  402u,   246u, 2u } veTable[137] */
/* ITEM {  404u,   223u, 2u } veTable[138] */
/* ITEM {  406u,   204u, 2u } veTable[139] */
/* ITEM {  408u,   187u, 2u } veTable[140] */
/* ITEM {  410u,   174u, 2u } veTable[141] */
/* ITEM {  412u,   162u, 2u } veTable[142] */
/* ITEM {  414u,   152u, 2u } veTable[143] */
/* ITEM {  416u,   914u, 2u } veTable[144] */
/* ITEM {  418u,   863u, 2u } veTable[145] */
/* ITEM {  420u,   791u, 2u } veTable[146] */
/* ITEM {  422u,   682u, 2u } veTable[147] */
/* ITEM {  424u,   584u, 2u } veTable[148] */
/* ITEM {  426u,   507u, 2u } veTable[149] */
/* ITEM {  428u,   445u, 2u } veTable[150] */
/* ITEM {  430u,   399u, 2u } veTable[151] */
/* ITEM {  432u,   362u, 2u } veTable[152] */
/* ITEM {  434u,   327u, 2u } veTable[153] */
/* ITEM {  436u,   299u, 2u } veTable[154] */
/* ITEM {  438u,   272u, 2u } veTable[155] */
/* ITEM {  440u,   249u, 2u } veTable[156] */
/* ITEM {  442u,   231u, 2u } veTable[157] */
/* ITEM {  444u,   215u, 2u } veTable[158] */
/* ITEM {  446u,   202u, 2u } veTable[159] */
/* ITEM {  448u,   923u, 2u } veTable[160] */
/* ITEM {  450u,   891u, 2u } veTable[161] */
/* ITEM {  452u,   855u, 2u } veTable[162] */
/* ITEM {  454u,   788u, 2u } veTable[163] */
/* ITEM {  456u,   718u, 2u } veTable[164] */
/* ITEM {  458u,   658u, 2u } veTable[165] */
/* ITEM {  460u,   600u, 2u } veTable[166] */
/* ITEM {  462u,   542u, 2u } veTable[167] */
/* ITEM {  464u,   492u, 2u } veTable[168] */
/* ITEM {  466u,   453u, 2u } veTable[169] */
/* ITEM {  468u,   422u, 2u } veTable[170] */
/* ITEM {  470u,   384u, 2u } veTable[171] */
/* ITEM {  472u,   353u, 2u } veTable[172] */
/* ITEM {  474u,   327u, 2u } veTable[173] */
/* ITEM {  476u,   306u, 2u } veTable[174] */
/* ITEM {  478u,   287u, 2u } veTable[175] */
/* ITEM {  480u,   930u, 2u } veTable[176] */
/* ITEM {  482u,   914u, 2u } veTable[177] */
/* ITEM {  484u,   911u, 2u } veTable[178] */
/* ITEM {  486u,   885u, 2u } veTable[179] */
/* ITEM {  488u,   845u, 2u } veTable[180] */
/* ITEM {  490u,   806u, 2u } veTable[181] */
/* ITEM {  492u,   765u, 2u } veTable[182] */
/* ITEM {  494u,   714u, 2u } veTable[183] */
/* ITEM {  496u,   668u, 2u } veTable[184] */
/* ITEM {  498u,   630u, 2u } veTable[185] */
/* ITEM {  500u,   593u, 2u } veTable[186] */
/* ITEM {  502u,   550u, 2u } veTable[187] */
/* ITEM {  504u,   513u, 2u } veTable[188] */
/* ITEM {  506u,   478u, 2u } veTable[189] */
/* ITEM {  508u,   447u, 2u } veTable[190] */
/* ITEM {  510u,   419u, 2u } veTable[191] */
/* ITEM {  512u,   935u, 2u } veTable[192] */
/* ITEM {  514u,   933u, 2u } veTable[193] */
/* ITEM {  516u,   945u, 2u } veTable[194] */
/* ITEM {  518u,   933u, 2u } veTable[195] */
/* ITEM {  520u,   905u, 2u } veTable[196] */
/* ITEM {  522u,   878u, 2u } veTable[197] */
/* ITEM {  524u,   851u, 2u } veTable[198] */
/* ITEM {  526u,   815u, 2u } veTable[199] */
/* ITEM {  528u,   782u, 2u } veTable[200] */
/* ITEM {  530u,   755u, 2u } veTable[201] */
/* ITEM {  532u,   726u, 2u } veTable[202] */
/* ITEM {  534u,   683u, 2u } veTable[203] */
/* ITEM {  536u,   645u, 2u } veTable[204] */
/* ITEM {  538u,   612u, 2u } veTable[205] */
/* ITEM {  540u,   581u, 2u } veTable[206] */
/* ITEM {  542u,   551u, 2u } veTable[207] */
/* ITEM {  544u,   939u, 2u } veTable[208] */
/* ITEM {  546u,   947u, 2u } veTable[209] */
/* ITEM {  548u,   973u, 2u } veTable[210] */
/* ITEM {  550u,   973u, 2u } veTable[211] */
/* ITEM {  552u,   959u, 2u } veTable[212] */
/* ITEM {  554u,   946u, 2u } veTable[213] */
/* ITEM {  556u,   937u, 2u } veTable[214] */
/* ITEM {  558u,   920u, 2u } veTable[215] */
/* ITEM {  560u,   908u, 2u } veTable[216] */
/* ITEM {  562u,   900u, 2u } veTable[217] */
/* ITEM {  564u,   890u, 2u } veTable[218] */
/* ITEM {  566u,   850u, 2u } veTable[219] */
/* ITEM {  568u,   812u, 2u } veTable[220] */
/* ITEM {  570u,   788u, 2u } veTable[221] */
/* ITEM {  572u,   767u, 2u } veTable[222] */
/* ITEM {  574u,   746u, 2u } veTable[223] */
/* ITEM {  576u,   942u, 2u } veTable[224] */
/* ITEM {  578u,   951u, 2u } veTable[225] */
/* ITEM {  580u,   981u, 2u } veTable[226] */
/* ITEM {  582u,   986u, 2u } veTable[227] */
/* ITEM {  584u,   977u, 2u } veTable[228] */
/* ITEM {  586u,   973u, 2u } veTable[229] */
/* ITEM {  588u,   973u, 2u } veTable[230] */
/* ITEM {  590u,   968u, 2u } veTable[231] */
/* ITEM {  592u,   970u, 2u } veTable[232] */
/* ITEM {  594u,   974u, 2u } veTable[233] */
/* ITEM {  596u,   976u, 2u } veTable[234] */
/* ITEM {  598u,   938u, 2u } veTable[235] */
/* ITEM {  600u,   900u, 2u } veTable[236] */
/* ITEM {  602u,   884u, 2u } veTable[237] */
/* ITEM {  604u,   872u, 2u } veTable[238] */
/* ITEM {  606u,   860u, 2u } veTable[239] */
/* ITEM {  608u,   942u, 2u } veTable[240] */
/* ITEM {  610u,   953u, 2u } veTable[241] */
/* ITEM {  612u,   984u, 2u } veTable[242] */
/* ITEM {  614u,   992u, 2u } veTable[243] */
/* ITEM {  616u,   986u, 2u } veTable[244] */
/* ITEM {  618u,   985u, 2u } veTable[245] */
/* ITEM {  620u,   990u, 2u } veTable[246] */
/* ITEM {  622u,   990u, 2u } veTable[247] */
/* ITEM {  624u,   998u, 2u } veTable[248] */
/* ITEM {  626u,  1009u, 2u } veTable[249] */
/* ITEM {  628u,  1020u, 2u } veTable[250] */
/* ITEM {  630u,   985u, 2u } veTable[251] */
/* ITEM {  632u,   950u, 2u } veTable[252] */
/* ITEM {  634u,   940u, 2u } veTable[253] */
/* ITEM {  636u,   935u, 2u } veTable[254] */
/* ITEM {  638u,   931u, 2u } veTable[255] */
/* ITEM { 1240u,     0u, 1u } dbwEnable */
/* ITEM { 2636u,  1470u, 2u } stoichAfrX100 */
/* ITEM { 1242u,  5120u, 2u } dbwKp */
/* ITEM { 1244u, 47000u, 2u } dbwKi */
/* ITEM { 1322u, 17600u, 2u } dbwKd */
/* ITEM { 1332u,     0u, 2u } dbwBiasAx[0] */
/* ITEM { 1334u,    10u, 2u } dbwBiasAx[1] */
/* ITEM { 1336u,    50u, 2u } dbwBiasAx[2] */
/* ITEM { 1338u,    70u, 2u } dbwBiasAx[3] */
/* ITEM { 1340u,   140u, 2u } dbwBiasAx[4] */
/* ITEM { 1342u,   650u, 2u } dbwBiasAx[5] */
/* ITEM { 1344u,   660u, 2u } dbwBiasAx[6] */
/* ITEM { 1346u,  1000u, 2u } dbwBiasAx[7] */
/* ITEM { 1348u,   850u, 2u } dbwBiasVal[0] */
/* ITEM { 1350u,   850u, 2u } dbwBiasVal[1] */
/* ITEM { 1352u,   900u, 2u } dbwBiasVal[2] */
/* ITEM { 1354u,  1000u, 2u } dbwBiasVal[3] */
/* ITEM { 1356u,  1190u, 2u } dbwBiasVal[4] */
/* ITEM { 1358u,  1200u, 2u } dbwBiasVal[5] */
/* ITEM { 1360u,  1260u, 2u } dbwBiasVal[6] */
/* ITEM { 1362u,  1280u, 2u } dbwBiasVal[7] */
/* ITEM { 2620u,     1u, 1u } tpsCorrelation */
/* ITEM { 2621u,     1u, 1u } appCorrelation */
/* ITEM {   72u,     1u, 1u } trigSource */
/* ITEM { 2680u,     1u, 1u } fuelPumpMode */
/* ITEM { 2540u, 64756u, 2u } trigAngleX10 = -780 */
/* ITEM {  704u,   500u, 2u } ignRpmAx[0] */
/* ITEM {  706u,   800u, 2u } ignRpmAx[1] */
/* ITEM {  708u,  1000u, 2u } ignRpmAx[2] */
/* ITEM {  710u,  1250u, 2u } ignRpmAx[3] */
/* ITEM {  712u,  1500u, 2u } ignRpmAx[4] */
/* ITEM {  714u,  1750u, 2u } ignRpmAx[5] */
/* ITEM {  716u,  2000u, 2u } ignRpmAx[6] */
/* ITEM {  718u,  2500u, 2u } ignRpmAx[7] */
/* ITEM {  720u,  3000u, 2u } ignRpmAx[8] */
/* ITEM {  722u,  3500u, 2u } ignRpmAx[9] */
/* ITEM {  724u,  4000u, 2u } ignRpmAx[10] */
/* ITEM {  726u,  4500u, 2u } ignRpmAx[11] */
/* ITEM {  728u,  5000u, 2u } ignRpmAx[12] */
/* ITEM {  730u,  5500u, 2u } ignRpmAx[13] */
/* ITEM {  732u,  6000u, 2u } ignRpmAx[14] */
/* ITEM {  734u,  6800u, 2u } ignRpmAx[15] */
/* ITEM { 3308u,     3u, 1u } ignLoadMode */
/* ITEM {  736u,   100u, 2u } ignLoadAx[0] */
/* ITEM {  738u,   150u, 2u } ignLoadAx[1] */
/* ITEM {  740u,   200u, 2u } ignLoadAx[2] */
/* ITEM {  742u,   270u, 2u } ignLoadAx[3] */
/* ITEM {  744u,   350u, 2u } ignLoadAx[4] */
/* ITEM {  746u,   450u, 2u } ignLoadAx[5] */
/* ITEM {  748u,   550u, 2u } ignLoadAx[6] */
/* ITEM {  750u,   650u, 2u } ignLoadAx[7] */
/* ITEM {  752u,   800u, 2u } ignLoadAx[8] */
/* ITEM {  754u,  1000u, 2u } ignLoadAx[9] */
/* ITEM {  756u,  1200u, 2u } ignLoadAx[10] */
/* ITEM {  758u,  1400u, 2u } ignLoadAx[11] */
/* ITEM {  760u,  1600u, 2u } ignLoadAx[12] */
/* ITEM {  762u,  1800u, 2u } ignLoadAx[13] */
/* ITEM {  764u,  2000u, 2u } ignLoadAx[14] */
/* ITEM {  766u,  2200u, 2u } ignLoadAx[15] */
/* ITEM { 3310u,   500u, 2u } lambdaRpmAx[0] */
/* ITEM { 3312u,   950u, 2u } lambdaRpmAx[1] */
/* ITEM { 3314u,  1400u, 2u } lambdaRpmAx[2] */
/* ITEM { 3316u,  1850u, 2u } lambdaRpmAx[3] */
/* ITEM { 3318u,  2300u, 2u } lambdaRpmAx[4] */
/* ITEM { 3320u,  2750u, 2u } lambdaRpmAx[5] */
/* ITEM { 3322u,  3200u, 2u } lambdaRpmAx[6] */
/* ITEM { 3324u,  3650u, 2u } lambdaRpmAx[7] */
/* ITEM { 3326u,  4100u, 2u } lambdaRpmAx[8] */
/* ITEM { 3328u,  4550u, 2u } lambdaRpmAx[9] */
/* ITEM { 3330u,  5000u, 2u } lambdaRpmAx[10] */
/* ITEM { 3332u,  5450u, 2u } lambdaRpmAx[11] */
/* ITEM { 3334u,  5900u, 2u } lambdaRpmAx[12] */
/* ITEM { 3336u,  6350u, 2u } lambdaRpmAx[13] */
/* ITEM { 3338u,  6800u, 2u } lambdaRpmAx[14] */
/* ITEM { 3340u,  7250u, 2u } lambdaRpmAx[15] */
/* ITEM { 3342u,     0u, 2u } lambdaLoadAx[0] */
/* ITEM { 3344u,    10u, 2u } lambdaLoadAx[1] */
/* ITEM { 3346u,    20u, 2u } lambdaLoadAx[2] */
/* ITEM { 3348u,    30u, 2u } lambdaLoadAx[3] */
/* ITEM { 3350u,    40u, 2u } lambdaLoadAx[4] */
/* ITEM { 3352u,    55u, 2u } lambdaLoadAx[5] */
/* ITEM { 3354u,    70u, 2u } lambdaLoadAx[6] */
/* ITEM { 3356u,   100u, 2u } lambdaLoadAx[7] */
/* ITEM { 3358u,   130u, 2u } lambdaLoadAx[8] */
/* ITEM { 3360u,   160u, 2u } lambdaLoadAx[9] */
/* ITEM { 3362u,   200u, 2u } lambdaLoadAx[10] */
/* ITEM { 3364u,   250u, 2u } lambdaLoadAx[11] */
/* ITEM { 3366u,   300u, 2u } lambdaLoadAx[12] */
/* ITEM { 3368u,   400u, 2u } lambdaLoadAx[13] */
/* ITEM { 3370u,   500u, 2u } lambdaLoadAx[14] */
/* ITEM { 3372u,  1000u, 2u } lambdaLoadAx[15] */
/* ITEM { 3390u,     0u, 2u } mapEstTpsAx[0] */
/* ITEM { 3392u,    50u, 2u } mapEstTpsAx[1] */
/* ITEM { 3394u,   100u, 2u } mapEstTpsAx[2] */
/* ITEM { 3396u,   200u, 2u } mapEstTpsAx[3] */
/* ITEM { 3398u,   400u, 2u } mapEstTpsAx[4] */
/* ITEM { 3400u,   600u, 2u } mapEstTpsAx[5] */
/* ITEM { 3402u,   800u, 2u } mapEstTpsAx[6] */
/* ITEM { 3404u,  1000u, 2u } mapEstTpsAx[7] */
/* ITEM { 3374u,   800u, 2u } mapEstRpmAx[0] */
/* ITEM { 3376u,  1500u, 2u } mapEstRpmAx[1] */
/* ITEM { 3378u,  2000u, 2u } mapEstRpmAx[2] */
/* ITEM { 3380u,  2500u, 2u } mapEstRpmAx[3] */
/* ITEM { 3382u,  3000u, 2u } mapEstRpmAx[4] */
/* ITEM { 3384u,  4000u, 2u } mapEstRpmAx[5] */
/* ITEM { 3386u,  5000u, 2u } mapEstRpmAx[6] */
/* ITEM { 3388u,  6500u, 2u } mapEstRpmAx[7] */
/* ITEM { 3406u,   100u, 1u } mapEstimate[0] */
/* ITEM { 3407u,   100u, 1u } mapEstimate[1] */
/* ITEM { 3408u,   100u, 1u } mapEstimate[2] */
/* ITEM { 3409u,   100u, 1u } mapEstimate[3] */
/* ITEM { 3410u,   100u, 1u } mapEstimate[4] */
/* ITEM { 3411u,   100u, 1u } mapEstimate[5] */
/* ITEM { 3412u,   100u, 1u } mapEstimate[6] */
/* ITEM { 3413u,   100u, 1u } mapEstimate[7] */
/* ITEM { 3414u,   100u, 1u } mapEstimate[8] */
/* ITEM { 3415u,   100u, 1u } mapEstimate[9] */
/* ITEM { 3416u,   100u, 1u } mapEstimate[10] */
/* ITEM { 3417u,   100u, 1u } mapEstimate[11] */
/* ITEM { 3418u,   100u, 1u } mapEstimate[12] */
/* ITEM { 3419u,   100u, 1u } mapEstimate[13] */
/* ITEM { 3420u,   100u, 1u } mapEstimate[14] */
/* ITEM { 3421u,   100u, 1u } mapEstimate[15] */
/* ITEM { 3422u,   100u, 1u } mapEstimate[16] */
/* ITEM { 3423u,   100u, 1u } mapEstimate[17] */
/* ITEM { 3424u,   100u, 1u } mapEstimate[18] */
/* ITEM { 3425u,   100u, 1u } mapEstimate[19] */
/* ITEM { 3426u,   100u, 1u } mapEstimate[20] */
/* ITEM { 3427u,   100u, 1u } mapEstimate[21] */
/* ITEM { 3428u,   100u, 1u } mapEstimate[22] */
/* ITEM { 3429u,   100u, 1u } mapEstimate[23] */
/* ITEM { 3430u,   100u, 1u } mapEstimate[24] */
/* ITEM { 3431u,   100u, 1u } mapEstimate[25] */
/* ITEM { 3432u,   100u, 1u } mapEstimate[26] */
/* ITEM { 3433u,   100u, 1u } mapEstimate[27] */
/* ITEM { 3434u,   100u, 1u } mapEstimate[28] */
/* ITEM { 3435u,   100u, 1u } mapEstimate[29] */
/* ITEM { 3436u,   100u, 1u } mapEstimate[30] */
/* ITEM { 3437u,   100u, 1u } mapEstimate[31] */
/* ITEM { 3438u,   100u, 1u } mapEstimate[32] */
/* ITEM { 3439u,   100u, 1u } mapEstimate[33] */
/* ITEM { 3440u,   100u, 1u } mapEstimate[34] */
/* ITEM { 3441u,   100u, 1u } mapEstimate[35] */
/* ITEM { 3442u,   100u, 1u } mapEstimate[36] */
/* ITEM { 3443u,   100u, 1u } mapEstimate[37] */
/* ITEM { 3444u,   100u, 1u } mapEstimate[38] */
/* ITEM { 3445u,   100u, 1u } mapEstimate[39] */
/* ITEM { 3446u,   100u, 1u } mapEstimate[40] */
/* ITEM { 3447u,   100u, 1u } mapEstimate[41] */
/* ITEM { 3448u,   105u, 1u } mapEstimate[42] */
/* ITEM { 3449u,   115u, 1u } mapEstimate[43] */
/* ITEM { 3450u,   125u, 1u } mapEstimate[44] */
/* ITEM { 3451u,   125u, 1u } mapEstimate[45] */
/* ITEM { 3452u,   120u, 1u } mapEstimate[46] */
/* ITEM { 3453u,   115u, 1u } mapEstimate[47] */
/* ITEM { 3454u,   100u, 1u } mapEstimate[48] */
/* ITEM { 3455u,   100u, 1u } mapEstimate[49] */
/* ITEM { 3456u,   110u, 1u } mapEstimate[50] */
/* ITEM { 3457u,   125u, 1u } mapEstimate[51] */
/* ITEM { 3458u,   140u, 1u } mapEstimate[52] */
/* ITEM { 3459u,   140u, 1u } mapEstimate[53] */
/* ITEM { 3460u,   135u, 1u } mapEstimate[54] */
/* ITEM { 3461u,   125u, 1u } mapEstimate[55] */
/* ITEM { 3462u,   100u, 1u } mapEstimate[56] */
/* ITEM { 3463u,   105u, 1u } mapEstimate[57] */
/* ITEM { 3464u,   115u, 1u } mapEstimate[58] */
/* ITEM { 3465u,   135u, 1u } mapEstimate[59] */
/* ITEM { 3466u,   150u, 1u } mapEstimate[60] */
/* ITEM { 3467u,   150u, 1u } mapEstimate[61] */
/* ITEM { 3468u,   145u, 1u } mapEstimate[62] */
/* ITEM { 3469u,   135u, 1u } mapEstimate[63] */
/* ITEM { 3493u,     0u, 1u } stftEnable */
/* ITEM { 3506u,    10u, 1u } stftMaxAdd[0] */
/* ITEM { 3507u,     0u, 1u } stftMaxAdd[1] */
/* ITEM { 3508u,     5u, 1u } stftMaxAdd[2] */
/* ITEM { 3509u,    10u, 1u } stftMaxAdd[3] */
/* ITEM { 3510u,    10u, 1u } stftMaxRemove[0] */
/* ITEM { 3511u,     0u, 1u } stftMaxRemove[1] */
/* ITEM { 3512u,     0u, 1u } stftMaxRemove[2] */
/* ITEM { 3513u,    10u, 1u } stftMaxRemove[3] */
/* ITEM { 3500u,     2u, 1u } stftOverrunLoad */
/* ITEM { 3501u,    40u, 1u } stftPowerLoad */
/* ITEM { 2418u,  2000u, 2u } overrunRpm */
/* ITEM { 2422u,  1600u, 2u } overrunResume */
/* ITEM { 2420u,    20u, 2u } overrunTpsX10 */
/* ITEM { 2670u, 11150u, 2u } cltMaxDegX10 */
/* ITEM { 2426u,     1u, 1u } idleEnable */
/* ITEM { 2498u,   300u, 2u } idleRpmBand */
/* ITEM { 2496u,    20u, 2u } idleRangeX10 */
/* ITEM { 2492u,     3u, 2u } idleKp */
/* ITEM { 2494u,     2u, 2u } idleKi */
/* ITEM { 2710u,    20u, 2u } idlePedalX10 */
/* ITEM { 2712u,  1000u, 2u } idleStartMs */
/* ITEM { 3838u,    92u, 1u } ignMap[0] */
/* ITEM { 3839u,    98u, 1u } ignMap[1] */
/* ITEM { 3840u,   100u, 1u } ignMap[2] */
/* ITEM { 3841u,    98u, 1u } ignMap[3] */
/* ITEM { 3842u,    98u, 1u } ignMap[4] */
/* ITEM { 3843u,   104u, 1u } ignMap[5] */
/* ITEM { 3844u,   104u, 1u } ignMap[6] */
/* ITEM { 3845u,   120u, 1u } ignMap[7] */
/* ITEM { 3846u,   125u, 1u } ignMap[8] */
/* ITEM { 3847u,   123u, 1u } ignMap[9] */
/* ITEM { 3848u,   122u, 1u } ignMap[10] */
/* ITEM { 3849u,   122u, 1u } ignMap[11] */
/* ITEM { 3850u,   122u, 1u } ignMap[12] */
/* ITEM { 3851u,   122u, 1u } ignMap[13] */
/* ITEM { 3852u,   122u, 1u } ignMap[14] */
/* ITEM { 3853u,   122u, 1u } ignMap[15] */
/* ITEM { 3854u,    92u, 1u } ignMap[16] */
/* ITEM { 3855u,    98u, 1u } ignMap[17] */
/* ITEM { 3856u,   100u, 1u } ignMap[18] */
/* ITEM { 3857u,    98u, 1u } ignMap[19] */
/* ITEM { 3858u,    98u, 1u } ignMap[20] */
/* ITEM { 3859u,   104u, 1u } ignMap[21] */
/* ITEM { 3860u,   104u, 1u } ignMap[22] */
/* ITEM { 3861u,   119u, 1u } ignMap[23] */
/* ITEM { 3862u,   124u, 1u } ignMap[24] */
/* ITEM { 3863u,   122u, 1u } ignMap[25] */
/* ITEM { 3864u,   122u, 1u } ignMap[26] */
/* ITEM { 3865u,   120u, 1u } ignMap[27] */
/* ITEM { 3866u,   122u, 1u } ignMap[28] */
/* ITEM { 3867u,   122u, 1u } ignMap[29] */
/* ITEM { 3868u,   122u, 1u } ignMap[30] */
/* ITEM { 3869u,   122u, 1u } ignMap[31] */
/* ITEM { 3870u,    90u, 1u } ignMap[32] */
/* ITEM { 3871u,    96u, 1u } ignMap[33] */
/* ITEM { 3872u,    99u, 1u } ignMap[34] */
/* ITEM { 3873u,    98u, 1u } ignMap[35] */
/* ITEM { 3874u,    98u, 1u } ignMap[36] */
/* ITEM { 3875u,   103u, 1u } ignMap[37] */
/* ITEM { 3876u,   103u, 1u } ignMap[38] */
/* ITEM { 3877u,   116u, 1u } ignMap[39] */
/* ITEM { 3878u,   120u, 1u } ignMap[40] */
/* ITEM { 3879u,   119u, 1u } ignMap[41] */
/* ITEM { 3880u,   118u, 1u } ignMap[42] */
/* ITEM { 3881u,   116u, 1u } ignMap[43] */
/* ITEM { 3882u,   121u, 1u } ignMap[44] */
/* ITEM { 3883u,   121u, 1u } ignMap[45] */
/* ITEM { 3884u,   122u, 1u } ignMap[46] */
/* ITEM { 3885u,   122u, 1u } ignMap[47] */
/* ITEM { 3886u,    81u, 1u } ignMap[48] */
/* ITEM { 3887u,    89u, 1u } ignMap[49] */
/* ITEM { 3888u,    94u, 1u } ignMap[50] */
/* ITEM { 3889u,    97u, 1u } ignMap[51] */
/* ITEM { 3890u,    97u, 1u } ignMap[52] */
/* ITEM { 3891u,    97u, 1u } ignMap[53] */
/* ITEM { 3892u,    97u, 1u } ignMap[54] */
/* ITEM { 3893u,   107u, 1u } ignMap[55] */
/* ITEM { 3894u,   114u, 1u } ignMap[56] */
/* ITEM { 3895u,   114u, 1u } ignMap[57] */
/* ITEM { 3896u,   109u, 1u } ignMap[58] */
/* ITEM { 3897u,   108u, 1u } ignMap[59] */
/* ITEM { 3898u,   116u, 1u } ignMap[60] */
/* ITEM { 3899u,   118u, 1u } ignMap[61] */
/* ITEM { 3900u,   118u, 1u } ignMap[62] */
/* ITEM { 3901u,   120u, 1u } ignMap[63] */
/* ITEM { 3902u,    74u, 1u } ignMap[64] */
/* ITEM { 3903u,    82u, 1u } ignMap[65] */
/* ITEM { 3904u,    87u, 1u } ignMap[66] */
/* ITEM { 3905u,    91u, 1u } ignMap[67] */
/* ITEM { 3906u,    93u, 1u } ignMap[68] */
/* ITEM { 3907u,    93u, 1u } ignMap[69] */
/* ITEM { 3908u,    95u, 1u } ignMap[70] */
/* ITEM { 3909u,   102u, 1u } ignMap[71] */
/* ITEM { 3910u,   108u, 1u } ignMap[72] */
/* ITEM { 3911u,   110u, 1u } ignMap[73] */
/* ITEM { 3912u,   105u, 1u } ignMap[74] */
/* ITEM { 3913u,   105u, 1u } ignMap[75] */
/* ITEM { 3914u,   112u, 1u } ignMap[76] */
/* ITEM { 3915u,   112u, 1u } ignMap[77] */
/* ITEM { 3916u,   115u, 1u } ignMap[78] */
/* ITEM { 3917u,   116u, 1u } ignMap[79] */
/* ITEM { 3918u,    69u, 1u } ignMap[80] */
/* ITEM { 3919u,    75u, 1u } ignMap[81] */
/* ITEM { 3920u,    80u, 1u } ignMap[82] */
/* ITEM { 3921u,    84u, 1u } ignMap[83] */
/* ITEM { 3922u,    87u, 1u } ignMap[84] */
/* ITEM { 3923u,    88u, 1u } ignMap[85] */
/* ITEM { 3924u,    92u, 1u } ignMap[86] */
/* ITEM { 3925u,    97u, 1u } ignMap[87] */
/* ITEM { 3926u,   102u, 1u } ignMap[88] */
/* ITEM { 3927u,   106u, 1u } ignMap[89] */
/* ITEM { 3928u,   101u, 1u } ignMap[90] */
/* ITEM { 3929u,   103u, 1u } ignMap[91] */
/* ITEM { 3930u,   106u, 1u } ignMap[92] */
/* ITEM { 3931u,   106u, 1u } ignMap[93] */
/* ITEM { 3932u,   109u, 1u } ignMap[94] */
/* ITEM { 3933u,   110u, 1u } ignMap[95] */
/* ITEM { 3934u,    61u, 1u } ignMap[96] */
/* ITEM { 3935u,    66u, 1u } ignMap[97] */
/* ITEM { 3936u,    70u, 1u } ignMap[98] */
/* ITEM { 3937u,    77u, 1u } ignMap[99] */
/* ITEM { 3938u,    81u, 1u } ignMap[100] */
/* ITEM { 3939u,    84u, 1u } ignMap[101] */
/* ITEM { 3940u,    88u, 1u } ignMap[102] */
/* ITEM { 3941u,    93u, 1u } ignMap[103] */
/* ITEM { 3942u,    96u, 1u } ignMap[104] */
/* ITEM { 3943u,    99u, 1u } ignMap[105] */
/* ITEM { 3944u,    98u, 1u } ignMap[106] */
/* ITEM { 3945u,    97u, 1u } ignMap[107] */
/* ITEM { 3946u,    97u, 1u } ignMap[108] */
/* ITEM { 3947u,    98u, 1u } ignMap[109] */
/* ITEM { 3948u,   102u, 1u } ignMap[110] */
/* ITEM { 3949u,   106u, 1u } ignMap[111] */
/* ITEM { 3950u,    48u, 1u } ignMap[112] */
/* ITEM { 3951u,    54u, 1u } ignMap[113] */
/* ITEM { 3952u,    60u, 1u } ignMap[114] */
/* ITEM { 3953u,    69u, 1u } ignMap[115] */
/* ITEM { 3954u,    76u, 1u } ignMap[116] */
/* ITEM { 3955u,    80u, 1u } ignMap[117] */
/* ITEM { 3956u,    83u, 1u } ignMap[118] */
/* ITEM { 3957u,    89u, 1u } ignMap[119] */
/* ITEM { 3958u,    91u, 1u } ignMap[120] */
/* ITEM { 3959u,    91u, 1u } ignMap[121] */
/* ITEM { 3960u,    92u, 1u } ignMap[122] */
/* ITEM { 3961u,    89u, 1u } ignMap[123] */
/* ITEM { 3962u,    86u, 1u } ignMap[124] */
/* ITEM { 3963u,    87u, 1u } ignMap[125] */
/* ITEM { 3964u,    96u, 1u } ignMap[126] */
/* ITEM { 3965u,   101u, 1u } ignMap[127] */
/* ITEM { 3966u,    33u, 1u } ignMap[128] */
/* ITEM { 3967u,    43u, 1u } ignMap[129] */
/* ITEM { 3968u,    53u, 1u } ignMap[130] */
/* ITEM { 3969u,    61u, 1u } ignMap[131] */
/* ITEM { 3970u,    67u, 1u } ignMap[132] */
/* ITEM { 3971u,    70u, 1u } ignMap[133] */
/* ITEM { 3972u,    72u, 1u } ignMap[134] */
/* ITEM { 3973u,    79u, 1u } ignMap[135] */
/* ITEM { 3974u,    81u, 1u } ignMap[136] */
/* ITEM { 3975u,    83u, 1u } ignMap[137] */
/* ITEM { 3976u,    82u, 1u } ignMap[138] */
/* ITEM { 3977u,    78u, 1u } ignMap[139] */
/* ITEM { 3978u,    78u, 1u } ignMap[140] */
/* ITEM { 3979u,    79u, 1u } ignMap[141] */
/* ITEM { 3980u,    85u, 1u } ignMap[142] */
/* ITEM { 3981u,    92u, 1u } ignMap[143] */
/* ITEM { 3982u,    25u, 1u } ignMap[144] */
/* ITEM { 3983u,    39u, 1u } ignMap[145] */
/* ITEM { 3984u,    46u, 1u } ignMap[146] */
/* ITEM { 3985u,    53u, 1u } ignMap[147] */
/* ITEM { 3986u,    58u, 1u } ignMap[148] */
/* ITEM { 3987u,    61u, 1u } ignMap[149] */
/* ITEM { 3988u,    64u, 1u } ignMap[150] */
/* ITEM { 3989u,    70u, 1u } ignMap[151] */
/* ITEM { 3990u,    69u, 1u } ignMap[152] */
/* ITEM { 3991u,    73u, 1u } ignMap[153] */
/* ITEM { 3992u,    71u, 1u } ignMap[154] */
/* ITEM { 3993u,    69u, 1u } ignMap[155] */
/* ITEM { 3994u,    69u, 1u } ignMap[156] */
/* ITEM { 3995u,    72u, 1u } ignMap[157] */
/* ITEM { 3996u,    77u, 1u } ignMap[158] */
/* ITEM { 3997u,    84u, 1u } ignMap[159] */
/* ITEM { 3998u,    12u, 1u } ignMap[160] */
/* ITEM { 3999u,    23u, 1u } ignMap[161] */
/* ITEM { 4000u,    28u, 1u } ignMap[162] */
/* ITEM { 4001u,    35u, 1u } ignMap[163] */
/* ITEM { 4002u,    43u, 1u } ignMap[164] */
/* ITEM { 4003u,    48u, 1u } ignMap[165] */
/* ITEM { 4004u,    51u, 1u } ignMap[166] */
/* ITEM { 4005u,    54u, 1u } ignMap[167] */
/* ITEM { 4006u,    56u, 1u } ignMap[168] */
/* ITEM { 4007u,    57u, 1u } ignMap[169] */
/* ITEM { 4008u,    60u, 1u } ignMap[170] */
/* ITEM { 4009u,    60u, 1u } ignMap[171] */
/* ITEM { 4010u,    59u, 1u } ignMap[172] */
/* ITEM { 4011u,    63u, 1u } ignMap[173] */
/* ITEM { 4012u,    69u, 1u } ignMap[174] */
/* ITEM { 4013u,    74u, 1u } ignMap[175] */
/* ITEM { 4014u,    10u, 1u } ignMap[176] */
/* ITEM { 4015u,    17u, 1u } ignMap[177] */
/* ITEM { 4016u,    20u, 1u } ignMap[178] */
/* ITEM { 4017u,    24u, 1u } ignMap[179] */
/* ITEM { 4018u,    28u, 1u } ignMap[180] */
/* ITEM { 4019u,    37u, 1u } ignMap[181] */
/* ITEM { 4020u,    45u, 1u } ignMap[182] */
/* ITEM { 4021u,    48u, 1u } ignMap[183] */
/* ITEM { 4022u,    52u, 1u } ignMap[184] */
/* ITEM { 4023u,    52u, 1u } ignMap[185] */
/* ITEM { 4024u,    54u, 1u } ignMap[186] */
/* ITEM { 4025u,    56u, 1u } ignMap[187] */
/* ITEM { 4026u,    56u, 1u } ignMap[188] */
/* ITEM { 4027u,    58u, 1u } ignMap[189] */
/* ITEM { 4028u,    58u, 1u } ignMap[190] */
/* ITEM { 4029u,    61u, 1u } ignMap[191] */
/* ITEM { 4030u,    10u, 1u } ignMap[192] */
/* ITEM { 4031u,    11u, 1u } ignMap[193] */
/* ITEM { 4032u,    14u, 1u } ignMap[194] */
/* ITEM { 4033u,    15u, 1u } ignMap[195] */
/* ITEM { 4034u,    19u, 1u } ignMap[196] */
/* ITEM { 4035u,    26u, 1u } ignMap[197] */
/* ITEM { 4036u,    36u, 1u } ignMap[198] */
/* ITEM { 4037u,    38u, 1u } ignMap[199] */
/* ITEM { 4038u,    41u, 1u } ignMap[200] */
/* ITEM { 4039u,    41u, 1u } ignMap[201] */
/* ITEM { 4040u,    43u, 1u } ignMap[202] */
/* ITEM { 4041u,    45u, 1u } ignMap[203] */
/* ITEM { 4042u,    44u, 1u } ignMap[204] */
/* ITEM { 4043u,    44u, 1u } ignMap[205] */
/* ITEM { 4044u,    45u, 1u } ignMap[206] */
/* ITEM { 4045u,    47u, 1u } ignMap[207] */
/* ITEM { 4046u,    10u, 1u } ignMap[208] */
/* ITEM { 4047u,    10u, 1u } ignMap[209] */
/* ITEM { 4048u,    11u, 1u } ignMap[210] */
/* ITEM { 4049u,    11u, 1u } ignMap[211] */
/* ITEM { 4050u,    12u, 1u } ignMap[212] */
/* ITEM { 4051u,    17u, 1u } ignMap[213] */
/* ITEM { 4052u,    25u, 1u } ignMap[214] */
/* ITEM { 4053u,    27u, 1u } ignMap[215] */
/* ITEM { 4054u,    30u, 1u } ignMap[216] */
/* ITEM { 4055u,    31u, 1u } ignMap[217] */
/* ITEM { 4056u,    31u, 1u } ignMap[218] */
/* ITEM { 4057u,    32u, 1u } ignMap[219] */
/* ITEM { 4058u,    31u, 1u } ignMap[220] */
/* ITEM { 4059u,    31u, 1u } ignMap[221] */
/* ITEM { 4060u,    32u, 1u } ignMap[222] */
/* ITEM { 4061u,    37u, 1u } ignMap[223] */
/* ITEM { 4062u,    10u, 1u } ignMap[224] */
/* ITEM { 4063u,    10u, 1u } ignMap[225] */
/* ITEM { 4064u,    10u, 1u } ignMap[226] */
/* ITEM { 4065u,    10u, 1u } ignMap[227] */
/* ITEM { 4066u,    10u, 1u } ignMap[228] */
/* ITEM { 4067u,    10u, 1u } ignMap[229] */
/* ITEM { 4068u,    18u, 1u } ignMap[230] */
/* ITEM { 4069u,    19u, 1u } ignMap[231] */
/* ITEM { 4070u,    22u, 1u } ignMap[232] */
/* ITEM { 4071u,    24u, 1u } ignMap[233] */
/* ITEM { 4072u,    24u, 1u } ignMap[234] */
/* ITEM { 4073u,    24u, 1u } ignMap[235] */
/* ITEM { 4074u,    22u, 1u } ignMap[236] */
/* ITEM { 4075u,    22u, 1u } ignMap[237] */
/* ITEM { 4076u,    24u, 1u } ignMap[238] */
/* ITEM { 4077u,    31u, 1u } ignMap[239] */
/* ITEM { 4078u,    10u, 1u } ignMap[240] */
/* ITEM { 4079u,    10u, 1u } ignMap[241] */
/* ITEM { 4080u,    10u, 1u } ignMap[242] */
/* ITEM { 4081u,    10u, 1u } ignMap[243] */
/* ITEM { 4082u,    10u, 1u } ignMap[244] */
/* ITEM { 4083u,    10u, 1u } ignMap[245] */
/* ITEM { 4084u,    14u, 1u } ignMap[246] */
/* ITEM { 4085u,    15u, 1u } ignMap[247] */
/* ITEM { 4086u,    18u, 1u } ignMap[248] */
/* ITEM { 4087u,    19u, 1u } ignMap[249] */
/* ITEM { 4088u,    20u, 1u } ignMap[250] */
/* ITEM { 4089u,    20u, 1u } ignMap[251] */
/* ITEM { 4090u,    18u, 1u } ignMap[252] */
/* ITEM { 4091u,    18u, 1u } ignMap[253] */
/* ITEM { 4092u,    20u, 1u } ignMap[254] */
/* ITEM { 4093u,    27u, 1u } ignMap[255] */
/* ITEM {  768u,   147u, 1u } afrMap[0] */
/* ITEM {  769u,   147u, 1u } afrMap[1] */
/* ITEM {  770u,   147u, 1u } afrMap[2] */
/* ITEM {  771u,   147u, 1u } afrMap[3] */
/* ITEM {  772u,   147u, 1u } afrMap[4] */
/* ITEM {  773u,   147u, 1u } afrMap[5] */
/* ITEM {  774u,   147u, 1u } afrMap[6] */
/* ITEM {  775u,   147u, 1u } afrMap[7] */
/* ITEM {  776u,   147u, 1u } afrMap[8] */
/* ITEM {  777u,   147u, 1u } afrMap[9] */
/* ITEM {  778u,   147u, 1u } afrMap[10] */
/* ITEM {  779u,   147u, 1u } afrMap[11] */
/* ITEM {  780u,   147u, 1u } afrMap[12] */
/* ITEM {  781u,   147u, 1u } afrMap[13] */
/* ITEM {  782u,   147u, 1u } afrMap[14] */
/* ITEM {  783u,   147u, 1u } afrMap[15] */
/* ITEM {  784u,   147u, 1u } afrMap[16] */
/* ITEM {  785u,   147u, 1u } afrMap[17] */
/* ITEM {  786u,   147u, 1u } afrMap[18] */
/* ITEM {  787u,   147u, 1u } afrMap[19] */
/* ITEM {  788u,   147u, 1u } afrMap[20] */
/* ITEM {  789u,   147u, 1u } afrMap[21] */
/* ITEM {  790u,   147u, 1u } afrMap[22] */
/* ITEM {  791u,   147u, 1u } afrMap[23] */
/* ITEM {  792u,   147u, 1u } afrMap[24] */
/* ITEM {  793u,   147u, 1u } afrMap[25] */
/* ITEM {  794u,   147u, 1u } afrMap[26] */
/* ITEM {  795u,   147u, 1u } afrMap[27] */
/* ITEM {  796u,   147u, 1u } afrMap[28] */
/* ITEM {  797u,   147u, 1u } afrMap[29] */
/* ITEM {  798u,   147u, 1u } afrMap[30] */
/* ITEM {  799u,   147u, 1u } afrMap[31] */
/* ITEM {  800u,   147u, 1u } afrMap[32] */
/* ITEM {  801u,   147u, 1u } afrMap[33] */
/* ITEM {  802u,   147u, 1u } afrMap[34] */
/* ITEM {  803u,   147u, 1u } afrMap[35] */
/* ITEM {  804u,   147u, 1u } afrMap[36] */
/* ITEM {  805u,   147u, 1u } afrMap[37] */
/* ITEM {  806u,   147u, 1u } afrMap[38] */
/* ITEM {  807u,   147u, 1u } afrMap[39] */
/* ITEM {  808u,   147u, 1u } afrMap[40] */
/* ITEM {  809u,   147u, 1u } afrMap[41] */
/* ITEM {  810u,   147u, 1u } afrMap[42] */
/* ITEM {  811u,   147u, 1u } afrMap[43] */
/* ITEM {  812u,   147u, 1u } afrMap[44] */
/* ITEM {  813u,   147u, 1u } afrMap[45] */
/* ITEM {  814u,   147u, 1u } afrMap[46] */
/* ITEM {  815u,   147u, 1u } afrMap[47] */
/* ITEM {  816u,   147u, 1u } afrMap[48] */
/* ITEM {  817u,   147u, 1u } afrMap[49] */
/* ITEM {  818u,   147u, 1u } afrMap[50] */
/* ITEM {  819u,   147u, 1u } afrMap[51] */
/* ITEM {  820u,   147u, 1u } afrMap[52] */
/* ITEM {  821u,   147u, 1u } afrMap[53] */
/* ITEM {  822u,   147u, 1u } afrMap[54] */
/* ITEM {  823u,   147u, 1u } afrMap[55] */
/* ITEM {  824u,   147u, 1u } afrMap[56] */
/* ITEM {  825u,   147u, 1u } afrMap[57] */
/* ITEM {  826u,   147u, 1u } afrMap[58] */
/* ITEM {  827u,   147u, 1u } afrMap[59] */
/* ITEM {  828u,   147u, 1u } afrMap[60] */
/* ITEM {  829u,   147u, 1u } afrMap[61] */
/* ITEM {  830u,   147u, 1u } afrMap[62] */
/* ITEM {  831u,   147u, 1u } afrMap[63] */
/* ITEM {  832u,   147u, 1u } afrMap[64] */
/* ITEM {  833u,   147u, 1u } afrMap[65] */
/* ITEM {  834u,   147u, 1u } afrMap[66] */
/* ITEM {  835u,   147u, 1u } afrMap[67] */
/* ITEM {  836u,   147u, 1u } afrMap[68] */
/* ITEM {  837u,   147u, 1u } afrMap[69] */
/* ITEM {  838u,   147u, 1u } afrMap[70] */
/* ITEM {  839u,   147u, 1u } afrMap[71] */
/* ITEM {  840u,   147u, 1u } afrMap[72] */
/* ITEM {  841u,   147u, 1u } afrMap[73] */
/* ITEM {  842u,   147u, 1u } afrMap[74] */
/* ITEM {  843u,   147u, 1u } afrMap[75] */
/* ITEM {  844u,   147u, 1u } afrMap[76] */
/* ITEM {  845u,   147u, 1u } afrMap[77] */
/* ITEM {  846u,   147u, 1u } afrMap[78] */
/* ITEM {  847u,   147u, 1u } afrMap[79] */
/* ITEM {  848u,   147u, 1u } afrMap[80] */
/* ITEM {  849u,   147u, 1u } afrMap[81] */
/* ITEM {  850u,   147u, 1u } afrMap[82] */
/* ITEM {  851u,   147u, 1u } afrMap[83] */
/* ITEM {  852u,   147u, 1u } afrMap[84] */
/* ITEM {  853u,   147u, 1u } afrMap[85] */
/* ITEM {  854u,   147u, 1u } afrMap[86] */
/* ITEM {  855u,   147u, 1u } afrMap[87] */
/* ITEM {  856u,   147u, 1u } afrMap[88] */
/* ITEM {  857u,   147u, 1u } afrMap[89] */
/* ITEM {  858u,   147u, 1u } afrMap[90] */
/* ITEM {  859u,   147u, 1u } afrMap[91] */
/* ITEM {  860u,   147u, 1u } afrMap[92] */
/* ITEM {  861u,   147u, 1u } afrMap[93] */
/* ITEM {  862u,   147u, 1u } afrMap[94] */
/* ITEM {  863u,   147u, 1u } afrMap[95] */
/* ITEM {  864u,   147u, 1u } afrMap[96] */
/* ITEM {  865u,   147u, 1u } afrMap[97] */
/* ITEM {  866u,   147u, 1u } afrMap[98] */
/* ITEM {  867u,   147u, 1u } afrMap[99] */
/* ITEM {  868u,   147u, 1u } afrMap[100] */
/* ITEM {  869u,   147u, 1u } afrMap[101] */
/* ITEM {  870u,   147u, 1u } afrMap[102] */
/* ITEM {  871u,   147u, 1u } afrMap[103] */
/* ITEM {  872u,   147u, 1u } afrMap[104] */
/* ITEM {  873u,   147u, 1u } afrMap[105] */
/* ITEM {  874u,   147u, 1u } afrMap[106] */
/* ITEM {  875u,   147u, 1u } afrMap[107] */
/* ITEM {  876u,   147u, 1u } afrMap[108] */
/* ITEM {  877u,   147u, 1u } afrMap[109] */
/* ITEM {  878u,   147u, 1u } afrMap[110] */
/* ITEM {  879u,   147u, 1u } afrMap[111] */
/* ITEM {  880u,   147u, 1u } afrMap[112] */
/* ITEM {  881u,   147u, 1u } afrMap[113] */
/* ITEM {  882u,   147u, 1u } afrMap[114] */
/* ITEM {  883u,   147u, 1u } afrMap[115] */
/* ITEM {  884u,   147u, 1u } afrMap[116] */
/* ITEM {  885u,   147u, 1u } afrMap[117] */
/* ITEM {  886u,   147u, 1u } afrMap[118] */
/* ITEM {  887u,   147u, 1u } afrMap[119] */
/* ITEM {  888u,   147u, 1u } afrMap[120] */
/* ITEM {  889u,   147u, 1u } afrMap[121] */
/* ITEM {  890u,   147u, 1u } afrMap[122] */
/* ITEM {  891u,   147u, 1u } afrMap[123] */
/* ITEM {  892u,   147u, 1u } afrMap[124] */
/* ITEM {  893u,   147u, 1u } afrMap[125] */
/* ITEM {  894u,   147u, 1u } afrMap[126] */
/* ITEM {  895u,   147u, 1u } afrMap[127] */
/* ITEM {  896u,   147u, 1u } afrMap[128] */
/* ITEM {  897u,   147u, 1u } afrMap[129] */
/* ITEM {  898u,   147u, 1u } afrMap[130] */
/* ITEM {  899u,   147u, 1u } afrMap[131] */
/* ITEM {  900u,   147u, 1u } afrMap[132] */
/* ITEM {  901u,   147u, 1u } afrMap[133] */
/* ITEM {  902u,   147u, 1u } afrMap[134] */
/* ITEM {  903u,   147u, 1u } afrMap[135] */
/* ITEM {  904u,   147u, 1u } afrMap[136] */
/* ITEM {  905u,   147u, 1u } afrMap[137] */
/* ITEM {  906u,   147u, 1u } afrMap[138] */
/* ITEM {  907u,   147u, 1u } afrMap[139] */
/* ITEM {  908u,   147u, 1u } afrMap[140] */
/* ITEM {  909u,   147u, 1u } afrMap[141] */
/* ITEM {  910u,   147u, 1u } afrMap[142] */
/* ITEM {  911u,   147u, 1u } afrMap[143] */
/* ITEM {  912u,   147u, 1u } afrMap[144] */
/* ITEM {  913u,   147u, 1u } afrMap[145] */
/* ITEM {  914u,   147u, 1u } afrMap[146] */
/* ITEM {  915u,   147u, 1u } afrMap[147] */
/* ITEM {  916u,   147u, 1u } afrMap[148] */
/* ITEM {  917u,   147u, 1u } afrMap[149] */
/* ITEM {  918u,   147u, 1u } afrMap[150] */
/* ITEM {  919u,   147u, 1u } afrMap[151] */
/* ITEM {  920u,   147u, 1u } afrMap[152] */
/* ITEM {  921u,   147u, 1u } afrMap[153] */
/* ITEM {  922u,   147u, 1u } afrMap[154] */
/* ITEM {  923u,   147u, 1u } afrMap[155] */
/* ITEM {  924u,   147u, 1u } afrMap[156] */
/* ITEM {  925u,   147u, 1u } afrMap[157] */
/* ITEM {  926u,   147u, 1u } afrMap[158] */
/* ITEM {  927u,   147u, 1u } afrMap[159] */
/* ITEM {  928u,   147u, 1u } afrMap[160] */
/* ITEM {  929u,   147u, 1u } afrMap[161] */
/* ITEM {  930u,   147u, 1u } afrMap[162] */
/* ITEM {  931u,   147u, 1u } afrMap[163] */
/* ITEM {  932u,   147u, 1u } afrMap[164] */
/* ITEM {  933u,   147u, 1u } afrMap[165] */
/* ITEM {  934u,   147u, 1u } afrMap[166] */
/* ITEM {  935u,   147u, 1u } afrMap[167] */
/* ITEM {  936u,   147u, 1u } afrMap[168] */
/* ITEM {  937u,   147u, 1u } afrMap[169] */
/* ITEM {  938u,   147u, 1u } afrMap[170] */
/* ITEM {  939u,   147u, 1u } afrMap[171] */
/* ITEM {  940u,   147u, 1u } afrMap[172] */
/* ITEM {  941u,   147u, 1u } afrMap[173] */
/* ITEM {  942u,   147u, 1u } afrMap[174] */
/* ITEM {  943u,   147u, 1u } afrMap[175] */
/* ITEM {  944u,   147u, 1u } afrMap[176] */
/* ITEM {  945u,   147u, 1u } afrMap[177] */
/* ITEM {  946u,   147u, 1u } afrMap[178] */
/* ITEM {  947u,   147u, 1u } afrMap[179] */
/* ITEM {  948u,   147u, 1u } afrMap[180] */
/* ITEM {  949u,   147u, 1u } afrMap[181] */
/* ITEM {  950u,   147u, 1u } afrMap[182] */
/* ITEM {  951u,   147u, 1u } afrMap[183] */
/* ITEM {  952u,   147u, 1u } afrMap[184] */
/* ITEM {  953u,   147u, 1u } afrMap[185] */
/* ITEM {  954u,   147u, 1u } afrMap[186] */
/* ITEM {  955u,   147u, 1u } afrMap[187] */
/* ITEM {  956u,   147u, 1u } afrMap[188] */
/* ITEM {  957u,   147u, 1u } afrMap[189] */
/* ITEM {  958u,   147u, 1u } afrMap[190] */
/* ITEM {  959u,   147u, 1u } afrMap[191] */
/* ITEM {  960u,   147u, 1u } afrMap[192] */
/* ITEM {  961u,   147u, 1u } afrMap[193] */
/* ITEM {  962u,   147u, 1u } afrMap[194] */
/* ITEM {  963u,   147u, 1u } afrMap[195] */
/* ITEM {  964u,   147u, 1u } afrMap[196] */
/* ITEM {  965u,   147u, 1u } afrMap[197] */
/* ITEM {  966u,   147u, 1u } afrMap[198] */
/* ITEM {  967u,   147u, 1u } afrMap[199] */
/* ITEM {  968u,   147u, 1u } afrMap[200] */
/* ITEM {  969u,   147u, 1u } afrMap[201] */
/* ITEM {  970u,   147u, 1u } afrMap[202] */
/* ITEM {  971u,   147u, 1u } afrMap[203] */
/* ITEM {  972u,   147u, 1u } afrMap[204] */
/* ITEM {  973u,   147u, 1u } afrMap[205] */
/* ITEM {  974u,   147u, 1u } afrMap[206] */
/* ITEM {  975u,   147u, 1u } afrMap[207] */
/* ITEM {  976u,   140u, 1u } afrMap[208] */
/* ITEM {  977u,   140u, 1u } afrMap[209] */
/* ITEM {  978u,   140u, 1u } afrMap[210] */
/* ITEM {  979u,   140u, 1u } afrMap[211] */
/* ITEM {  980u,   129u, 1u } afrMap[212] */
/* ITEM {  981u,   129u, 1u } afrMap[213] */
/* ITEM {  982u,   121u, 1u } afrMap[214] */
/* ITEM {  983u,   121u, 1u } afrMap[215] */
/* ITEM {  984u,   121u, 1u } afrMap[216] */
/* ITEM {  985u,   121u, 1u } afrMap[217] */
/* ITEM {  986u,   121u, 1u } afrMap[218] */
/* ITEM {  987u,   121u, 1u } afrMap[219] */
/* ITEM {  988u,   121u, 1u } afrMap[220] */
/* ITEM {  989u,   121u, 1u } afrMap[221] */
/* ITEM {  990u,   121u, 1u } afrMap[222] */
/* ITEM {  991u,   121u, 1u } afrMap[223] */
/* ITEM {  992u,   140u, 1u } afrMap[224] */
/* ITEM {  993u,   140u, 1u } afrMap[225] */
/* ITEM {  994u,   140u, 1u } afrMap[226] */
/* ITEM {  995u,   140u, 1u } afrMap[227] */
/* ITEM {  996u,   129u, 1u } afrMap[228] */
/* ITEM {  997u,   129u, 1u } afrMap[229] */
/* ITEM {  998u,   121u, 1u } afrMap[230] */
/* ITEM {  999u,   121u, 1u } afrMap[231] */
/* ITEM { 1000u,   121u, 1u } afrMap[232] */
/* ITEM { 1001u,   121u, 1u } afrMap[233] */
/* ITEM { 1002u,   121u, 1u } afrMap[234] */
/* ITEM { 1003u,   121u, 1u } afrMap[235] */
/* ITEM { 1004u,   121u, 1u } afrMap[236] */
/* ITEM { 1005u,   121u, 1u } afrMap[237] */
/* ITEM { 1006u,   121u, 1u } afrMap[238] */
/* ITEM { 1007u,   121u, 1u } afrMap[239] */
/* ITEM { 1008u,   140u, 1u } afrMap[240] */
/* ITEM { 1009u,   140u, 1u } afrMap[241] */
/* ITEM { 1010u,   140u, 1u } afrMap[242] */
/* ITEM { 1011u,   140u, 1u } afrMap[243] */
/* ITEM { 1012u,   129u, 1u } afrMap[244] */
/* ITEM { 1013u,   129u, 1u } afrMap[245] */
/* ITEM { 1014u,   121u, 1u } afrMap[246] */
/* ITEM { 1015u,   121u, 1u } afrMap[247] */
/* ITEM { 1016u,   121u, 1u } afrMap[248] */
/* ITEM { 1017u,   121u, 1u } afrMap[249] */
/* ITEM { 1018u,   121u, 1u } afrMap[250] */
/* ITEM { 1019u,   121u, 1u } afrMap[251] */
/* ITEM { 1020u,   121u, 1u } afrMap[252] */
/* ITEM { 1021u,   121u, 1u } afrMap[253] */
/* ITEM { 1022u,   121u, 1u } afrMap[254] */
/* ITEM { 1023u,   121u, 1u } afrMap[255] */
/* ITEM { 1024u,  9700u, 2u } cltEnrAx[0] */
/* ITEM { 1026u,  9800u, 2u } cltEnrAx[1] */
/* ITEM { 1028u,  9900u, 2u } cltEnrAx[2] */
/* ITEM { 1030u, 10000u, 2u } cltEnrAx[3] */
/* ITEM { 1032u, 10100u, 2u } cltEnrAx[4] */
/* ITEM { 1034u, 10200u, 2u } cltEnrAx[5] */
/* ITEM { 1036u, 10300u, 2u } cltEnrAx[6] */
/* ITEM { 1038u, 10400u, 2u } cltEnrAx[7] */
/* ITEM { 1040u, 10500u, 2u } cltEnrAx[8] */
/* ITEM { 1042u, 10600u, 2u } cltEnrAx[9] */
/* ITEM { 1044u, 10700u, 2u } cltEnrAx[10] */
/* ITEM { 1046u, 10800u, 2u } cltEnrAx[11] */
/* ITEM { 1048u, 10900u, 2u } cltEnrAx[12] */
/* ITEM { 1050u, 11000u, 2u } cltEnrAx[13] */
/* ITEM { 1052u, 11100u, 2u } cltEnrAx[14] */
/* ITEM { 1054u, 11200u, 2u } cltEnrAx[15] */
/* ITEM { 1056u,   170u, 1u } cltEnrVal[0] */
/* ITEM { 1057u,   160u, 1u } cltEnrVal[1] */
/* ITEM { 1058u,   150u, 1u } cltEnrVal[2] */
/* ITEM { 1059u,   140u, 1u } cltEnrVal[3] */
/* ITEM { 1060u,   131u, 1u } cltEnrVal[4] */
/* ITEM { 1061u,   122u, 1u } cltEnrVal[5] */
/* ITEM { 1062u,   116u, 1u } cltEnrVal[6] */
/* ITEM { 1063u,   111u, 1u } cltEnrVal[7] */
/* ITEM { 1064u,   107u, 1u } cltEnrVal[8] */
/* ITEM { 1065u,   104u, 1u } cltEnrVal[9] */
/* ITEM { 1066u,   102u, 1u } cltEnrVal[10] */
/* ITEM { 1067u,   100u, 1u } cltEnrVal[11] */
/* ITEM { 1068u,   100u, 1u } cltEnrVal[12] */
/* ITEM { 1069u,   100u, 1u } cltEnrVal[13] */
/* ITEM { 1070u,   100u, 1u } cltEnrVal[14] */
/* ITEM { 1071u,   100u, 1u } cltEnrVal[15] */
/* ITEM { 2732u,     1u, 1u } transEnable */
/* ITEM { 2736u,    70u, 1u } wwXPct[0] */
/* ITEM { 2737u,    70u, 1u } wwXPct[1] */
/* ITEM { 2738u,    70u, 1u } wwXPct[2] */
/* ITEM { 2739u,    69u, 1u } wwXPct[3] */
/* ITEM { 2740u,    68u, 1u } wwXPct[4] */
/* ITEM { 2741u,    67u, 1u } wwXPct[5] */
/* ITEM { 2742u,    66u, 1u } wwXPct[6] */
/* ITEM { 2743u,    65u, 1u } wwXPct[7] */
/* ITEM { 2744u,    64u, 1u } wwXPct[8] */
/* ITEM { 2745u,    63u, 1u } wwXPct[9] */
/* ITEM { 2746u,    62u, 1u } wwXPct[10] */
/* ITEM { 2747u,    60u, 1u } wwXPct[11] */
/* ITEM { 2748u,    60u, 1u } wwXPct[12] */
/* ITEM { 2749u,    60u, 1u } wwXPct[13] */
/* ITEM { 2750u,    60u, 1u } wwXPct[14] */
/* ITEM { 2751u,    60u, 1u } wwXPct[15] */
/* ITEM { 2752u,   100u, 1u } wwTau[0] */
/* ITEM { 2753u,    85u, 1u } wwTau[1] */
/* ITEM { 2754u,    70u, 1u } wwTau[2] */
/* ITEM { 2755u,    60u, 1u } wwTau[3] */
/* ITEM { 2756u,    50u, 1u } wwTau[4] */
/* ITEM { 2757u,    40u, 1u } wwTau[5] */
/* ITEM { 2758u,    32u, 1u } wwTau[6] */
/* ITEM { 2759u,    26u, 1u } wwTau[7] */
/* ITEM { 2760u,    22u, 1u } wwTau[8] */
/* ITEM { 2761u,    19u, 1u } wwTau[9] */
/* ITEM { 2762u,    17u, 1u } wwTau[10] */
/* ITEM { 2763u,    15u, 1u } wwTau[11] */
/* ITEM { 2764u,    15u, 1u } wwTau[12] */
/* ITEM { 2765u,    15u, 1u } wwTau[13] */
/* ITEM { 2766u,    15u, 1u } wwTau[14] */
/* ITEM { 2767u,    15u, 1u } wwTau[15] */
/* ITEM { 2768u,    60u, 1u } asPct[0] */
/* ITEM { 2769u,    50u, 1u } asPct[1] */
/* ITEM { 2770u,    42u, 1u } asPct[2] */
/* ITEM { 2771u,    35u, 1u } asPct[3] */
/* ITEM { 2772u,    28u, 1u } asPct[4] */
/* ITEM { 2773u,    22u, 1u } asPct[5] */
/* ITEM { 2774u,    18u, 1u } asPct[6] */
/* ITEM { 2775u,    14u, 1u } asPct[7] */
/* ITEM { 2776u,    11u, 1u } asPct[8] */
/* ITEM { 2777u,     9u, 1u } asPct[9] */
/* ITEM { 2778u,     7u, 1u } asPct[10] */
/* ITEM { 2779u,     5u, 1u } asPct[11] */
/* ITEM { 2780u,     4u, 1u } asPct[12] */
/* ITEM { 2781u,     4u, 1u } asPct[13] */
/* ITEM { 2782u,     4u, 1u } asPct[14] */
/* ITEM { 2783u,     4u, 1u } asPct[15] */
/* ITEM { 2734u,  5000u, 2u } asDecayMs */
/* ITEM { 2784u,     0u, 2u } ignCltCorr[0] */
/* ITEM { 2786u,     0u, 2u } ignCltCorr[1] */
/* ITEM { 2788u,     0u, 2u } ignCltCorr[2] */
/* ITEM { 2790u,     0u, 2u } ignCltCorr[3] */
/* ITEM { 2792u,     0u, 2u } ignCltCorr[4] */
/* ITEM { 2794u,     0u, 2u } ignCltCorr[5] */
/* ITEM { 2796u,     0u, 2u } ignCltCorr[6] */
/* ITEM { 2798u,     0u, 2u } ignCltCorr[7] */
/* ITEM { 2800u,     0u, 2u } ignCltCorr[8] */
/* ITEM { 2802u,     0u, 2u } ignCltCorr[9] */
/* ITEM { 2804u,     0u, 2u } ignCltCorr[10] */
/* ITEM { 2806u,     0u, 2u } ignCltCorr[11] */
/* ITEM { 2808u,     0u, 2u } ignCltCorr[12] */
/* ITEM { 2810u,     0u, 2u } ignCltCorr[13] */
/* ITEM { 2812u,     0u, 2u } ignCltCorr[14] */
/* ITEM { 2814u,     0u, 2u } ignCltCorr[15] */
/* ITEM { 2816u,  9800u, 2u } ignIatAx[0] */
/* ITEM { 2818u, 10000u, 2u } ignIatAx[1] */
/* ITEM { 2820u, 10200u, 2u } ignIatAx[2] */
/* ITEM { 2822u, 10400u, 2u } ignIatAx[3] */
/* ITEM { 2824u, 10600u, 2u } ignIatAx[4] */
/* ITEM { 2826u, 10800u, 2u } ignIatAx[5] */
/* ITEM { 2828u, 11000u, 2u } ignIatAx[6] */
/* ITEM { 2830u, 11200u, 2u } ignIatAx[7] */
/* ITEM { 2832u,     0u, 2u } ignIatCorr[0] */
/* ITEM { 2834u,     0u, 2u } ignIatCorr[1] */
/* ITEM { 2836u,     0u, 2u } ignIatCorr[2] */
/* ITEM { 2838u,     0u, 2u } ignIatCorr[3] */
/* ITEM { 2840u,     0u, 2u } ignIatCorr[4] */
/* ITEM { 2842u,     0u, 2u } ignIatCorr[5] */
/* ITEM { 2844u,     0u, 2u } ignIatCorr[6] */
/* ITEM { 2846u,     0u, 2u } ignIatCorr[7] */
/* ITEM { 2848u,     1u, 1u } idleTimingEnable */
/* ITEM { 2850u,   100u, 2u } idleTimingKp */
/* ITEM { 2852u, 65436u, 2u } idleTimingMinX10 = -100 */
/* ITEM { 2854u,   100u, 2u } idleTimingMaxX10 */
/* ITEM { 2856u,  1000u, 2u } idleTimingSoftMs */
/* ITEM { 2858u,    15u, 2u } idleDashX10 */
/* ITEM { 2860u,  1000u, 2u } idleDashHoldMs */
/* ITEM { 2862u,  1500u, 2u } idleDashDecayMs */
/* ITEM { 2716u,  3000u, 2u } etbLimpRpm */
/* ITEM { 2592u,    37u, 1u } pinTacho */
/* ITEM { 2865u,    47u, 1u } pinMil */
/* ITEM { 2864u,     0u, 1u } celEnable */
/* ITEM { 2866u,     1u, 1u } celTestEnable */
/* ITEM { 2868u,  3000u, 2u } celTestOnMs */
/* ITEM { 2870u,  1000u, 2u } celTestGapMs */
/* ITEM { 2976u,     0u, 1u } vvtMode[0] */
/* ITEM { 2977u,     0u, 1u } vvtMode[1] */
/* ITEM { 2594u,   115u, 1u } pinCam1Sol */
/* ITEM { 2980u,   250u, 2u } vvtFreqHz */
/* ITEM { 2872u,     0u, 1u } knockMode */
/* ITEM { 2975u,   100u, 1u } knockDiagN */
/* ITEM { 2974u,    48u, 1u } knockSafeQ */
/* ITEM { 2973u,    51u, 1u } knockMaxQ */
/* ITEM { 2972u,    12u, 1u } knockStepQ */
/* ITEM { 2971u,     0u, 1u } knockStopN */
/* ITEM { 2970u,    20u, 1u } knockLearn */
/* ITEM { 2968u,  1000u, 2u } knockRefMax */
/* ITEM { 2966u,     5u, 2u } knockRefMin */
/* ITEM { 2964u,  1500u, 2u } knockDiagRpm */
/* ITEM { 2962u,  1000u, 2u } knockReapplyMs */
/* ITEM { 2960u,   204u, 2u } knockRefInit */
/* ITEM { 2958u, 10390u, 2u } knockCltMin */
/* ITEM { 2956u,   400u, 2u } knockRpmMin */
/* ITEM { 2955u,    31u, 1u } knockLoadMin */
/* ITEM { 2954u,     4u, 1u } knockTpDyn */
/* ITEM { 2953u,    16u, 1u } knockTp */
/* ITEM { 2952u,    18u, 1u } knockKefDyn */
/* ITEM { 2946u,    50u, 1u } knockKef[0] */
/* ITEM { 2947u,    50u, 1u } knockKef[1] */
/* ITEM { 2948u,    46u, 1u } knockKef[2] */
/* ITEM { 2949u,    40u, 1u } knockKef[3] */
/* ITEM { 2950u,    36u, 1u } knockKef[4] */
/* ITEM { 2951u,    34u, 1u } knockKef[5] */
/* ITEM { 2938u,    20u, 1u } knockKefRpm[0] */
/* ITEM { 2939u,    40u, 1u } knockKefRpm[1] */
/* ITEM { 2940u,    60u, 1u } knockKefRpm[2] */
/* ITEM { 2941u,    80u, 1u } knockKefRpm[3] */
/* ITEM { 2942u,   100u, 1u } knockKefRpm[4] */
/* ITEM { 2943u,   120u, 1u } knockKefRpm[5] */
/* ITEM { 2926u,    36u, 1u } knockWinLen[0] */
/* ITEM { 2927u,    36u, 1u } knockWinLen[1] */
/* ITEM { 2928u,    37u, 1u } knockWinLen[2] */
/* ITEM { 2929u,    44u, 1u } knockWinLen[3] */
/* ITEM { 2930u,    48u, 1u } knockWinLen[4] */
/* ITEM { 2931u,    53u, 1u } knockWinLen[5] */
/* ITEM { 2932u,    55u, 1u } knockWinLen[6] */
/* ITEM { 2933u,    55u, 1u } knockWinLen[7] */
/* ITEM { 2894u,    16u, 1u } knockWinStart[0] */
/* ITEM { 2895u,    26u, 1u } knockWinStart[1] */
/* ITEM { 2896u,    22u, 1u } knockWinStart[2] */
/* ITEM { 2897u,    23u, 1u } knockWinStart[3] */
/* ITEM { 2898u,    26u, 1u } knockWinStart[4] */
/* ITEM { 2899u,    27u, 1u } knockWinStart[5] */
/* ITEM { 2900u,    24u, 1u } knockWinStart[6] */
/* ITEM { 2901u,    24u, 1u } knockWinStart[7] */
/* ITEM { 2902u,    16u, 1u } knockWinStart[8] */
/* ITEM { 2903u,    26u, 1u } knockWinStart[9] */
/* ITEM { 2904u,    22u, 1u } knockWinStart[10] */
/* ITEM { 2905u,    23u, 1u } knockWinStart[11] */
/* ITEM { 2906u,    26u, 1u } knockWinStart[12] */
/* ITEM { 2907u,    27u, 1u } knockWinStart[13] */
/* ITEM { 2908u,    24u, 1u } knockWinStart[14] */
/* ITEM { 2909u,    24u, 1u } knockWinStart[15] */
/* ITEM { 2910u,    16u, 1u } knockWinStart[16] */
/* ITEM { 2911u,    26u, 1u } knockWinStart[17] */
/* ITEM { 2912u,    22u, 1u } knockWinStart[18] */
/* ITEM { 2913u,    23u, 1u } knockWinStart[19] */
/* ITEM { 2914u,    26u, 1u } knockWinStart[20] */
/* ITEM { 2915u,    27u, 1u } knockWinStart[21] */
/* ITEM { 2916u,    24u, 1u } knockWinStart[22] */
/* ITEM { 2917u,    24u, 1u } knockWinStart[23] */
/* ITEM { 2918u,    16u, 1u } knockWinStart[24] */
/* ITEM { 2919u,    26u, 1u } knockWinStart[25] */
/* ITEM { 2920u,    22u, 1u } knockWinStart[26] */
/* ITEM { 2921u,    23u, 1u } knockWinStart[27] */
/* ITEM { 2922u,    26u, 1u } knockWinStart[28] */
/* ITEM { 2923u,    27u, 1u } knockWinStart[29] */
/* ITEM { 2924u,    24u, 1u } knockWinStart[30] */
/* ITEM { 2925u,    24u, 1u } knockWinStart[31] */
/* ITEM { 2934u,    25u, 1u } knockWinLoadAx[0] */
/* ITEM { 2935u,    38u, 1u } knockWinLoadAx[1] */
/* ITEM { 2936u,    50u, 1u } knockWinLoadAx[2] */
/* ITEM { 2937u,    65u, 1u } knockWinLoadAx[3] */
/* ITEM { 2886u,    16u, 1u } knockRpmAx[0] */
/* ITEM { 2887u,    32u, 1u } knockRpmAx[1] */
/* ITEM { 2888u,    48u, 1u } knockRpmAx[2] */
/* ITEM { 2889u,    64u, 1u } knockRpmAx[3] */
/* ITEM { 2890u,    80u, 1u } knockRpmAx[4] */
/* ITEM { 2891u,    96u, 1u } knockRpmAx[5] */
/* ITEM { 2892u,   112u, 1u } knockRpmAx[6] */
/* ITEM { 2893u,   128u, 1u } knockRpmAx[7] */
/* ITEM { 2878u,     1u, 1u } knockSensor[0] */
/* ITEM { 2879u,     1u, 1u } knockSensor[1] */
/* ITEM { 2880u,     0u, 1u } knockSensor[2] */
/* ITEM { 2881u,     0u, 1u } knockSensor[3] */
/* ITEM { 2882u,     0u, 1u } knockSensor[4] */
/* ITEM { 2883u,     0u, 1u } knockSensor[5] */
/* ITEM { 2884u,     0u, 1u } knockSensor[6] */
/* ITEM { 2885u,     0u, 1u } knockSensor[7] */
/* ITEM { 2874u,     2u, 1u } knockGain[0] */
/* ITEM { 2875u,     2u, 1u } knockGain[1] */
/* ITEM { 2876u,     2u, 1u } knockGain[2] */
/* ITEM { 2877u,     2u, 1u } knockGain[3] */
/* ITEM { 2873u,     7u, 1u } knockBand */
/* ITEM { 1626u,   500u, 2u } pedalRpmAx[0] */
/* ITEM { 1628u,   950u, 2u } pedalRpmAx[1] */
/* ITEM { 1630u,  1400u, 2u } pedalRpmAx[2] */
/* ITEM { 1632u,  1850u, 2u } pedalRpmAx[3] */
/* ITEM { 1634u,  2300u, 2u } pedalRpmAx[4] */
/* ITEM { 1636u,  2750u, 2u } pedalRpmAx[5] */
/* ITEM { 1638u,  3200u, 2u } pedalRpmAx[6] */
/* ITEM { 1640u,  3650u, 2u } pedalRpmAx[7] */
/* ITEM { 1642u,  4100u, 2u } pedalRpmAx[8] */
/* ITEM { 1644u,  4550u, 2u } pedalRpmAx[9] */
/* ITEM { 1646u,  5000u, 2u } pedalRpmAx[10] */
/* ITEM { 1648u,  5450u, 2u } pedalRpmAx[11] */
/* ITEM { 1650u,  5900u, 2u } pedalRpmAx[12] */
/* ITEM { 1652u,  6350u, 2u } pedalRpmAx[13] */
/* ITEM { 1654u,  6800u, 2u } pedalRpmAx[14] */
/* ITEM { 1656u,  7250u, 2u } pedalRpmAx[15] */
/* ITEM { 1658u,     0u, 2u } pedalAx[0] */
/* ITEM { 1660u,    50u, 2u } pedalAx[1] */
/* ITEM { 1662u,   100u, 2u } pedalAx[2] */
/* ITEM { 1664u,   150u, 2u } pedalAx[3] */
/* ITEM { 1666u,   200u, 2u } pedalAx[4] */
/* ITEM { 1668u,   250u, 2u } pedalAx[5] */
/* ITEM { 1670u,   300u, 2u } pedalAx[6] */
/* ITEM { 1672u,   400u, 2u } pedalAx[7] */
/* ITEM { 1674u,   500u, 2u } pedalAx[8] */
/* ITEM { 1676u,   600u, 2u } pedalAx[9] */
/* ITEM { 1678u,   700u, 2u } pedalAx[10] */
/* ITEM { 1680u,   800u, 2u } pedalAx[11] */
/* ITEM { 1682u,   850u, 2u } pedalAx[12] */
/* ITEM { 1684u,   900u, 2u } pedalAx[13] */
/* ITEM { 1686u,   950u, 2u } pedalAx[14] */
/* ITEM { 1688u,  1000u, 2u } pedalAx[15] */
/* ITEM { 1370u,     0u, 1u } pedalMap[0] */
/* ITEM { 1371u,     0u, 1u } pedalMap[1] */
/* ITEM { 1372u,     0u, 1u } pedalMap[2] */
/* ITEM { 1373u,     0u, 1u } pedalMap[3] */
/* ITEM { 1374u,     0u, 1u } pedalMap[4] */
/* ITEM { 1375u,     0u, 1u } pedalMap[5] */
/* ITEM { 1376u,     0u, 1u } pedalMap[6] */
/* ITEM { 1377u,     0u, 1u } pedalMap[7] */
/* ITEM { 1378u,     0u, 1u } pedalMap[8] */
/* ITEM { 1379u,     0u, 1u } pedalMap[9] */
/* ITEM { 1380u,     0u, 1u } pedalMap[10] */
/* ITEM { 1381u,     0u, 1u } pedalMap[11] */
/* ITEM { 1382u,     0u, 1u } pedalMap[12] */
/* ITEM { 1383u,     0u, 1u } pedalMap[13] */
/* ITEM { 1384u,     0u, 1u } pedalMap[14] */
/* ITEM { 1385u,     0u, 1u } pedalMap[15] */
/* ITEM { 1386u,    12u, 1u } pedalMap[16] */
/* ITEM { 1387u,    12u, 1u } pedalMap[17] */
/* ITEM { 1388u,    12u, 1u } pedalMap[18] */
/* ITEM { 1389u,    12u, 1u } pedalMap[19] */
/* ITEM { 1390u,    12u, 1u } pedalMap[20] */
/* ITEM { 1391u,    12u, 1u } pedalMap[21] */
/* ITEM { 1392u,    12u, 1u } pedalMap[22] */
/* ITEM { 1393u,    12u, 1u } pedalMap[23] */
/* ITEM { 1394u,    12u, 1u } pedalMap[24] */
/* ITEM { 1395u,    12u, 1u } pedalMap[25] */
/* ITEM { 1396u,    12u, 1u } pedalMap[26] */
/* ITEM { 1397u,    12u, 1u } pedalMap[27] */
/* ITEM { 1398u,    12u, 1u } pedalMap[28] */
/* ITEM { 1399u,    12u, 1u } pedalMap[29] */
/* ITEM { 1400u,    12u, 1u } pedalMap[30] */
/* ITEM { 1401u,    12u, 1u } pedalMap[31] */
/* ITEM { 1402u,    16u, 1u } pedalMap[32] */
/* ITEM { 1403u,    16u, 1u } pedalMap[33] */
/* ITEM { 1404u,    16u, 1u } pedalMap[34] */
/* ITEM { 1405u,    16u, 1u } pedalMap[35] */
/* ITEM { 1406u,    16u, 1u } pedalMap[36] */
/* ITEM { 1407u,    16u, 1u } pedalMap[37] */
/* ITEM { 1408u,    16u, 1u } pedalMap[38] */
/* ITEM { 1409u,    16u, 1u } pedalMap[39] */
/* ITEM { 1410u,    16u, 1u } pedalMap[40] */
/* ITEM { 1411u,    16u, 1u } pedalMap[41] */
/* ITEM { 1412u,    16u, 1u } pedalMap[42] */
/* ITEM { 1413u,    16u, 1u } pedalMap[43] */
/* ITEM { 1414u,    16u, 1u } pedalMap[44] */
/* ITEM { 1415u,    16u, 1u } pedalMap[45] */
/* ITEM { 1416u,    16u, 1u } pedalMap[46] */
/* ITEM { 1417u,    16u, 1u } pedalMap[47] */
/* ITEM { 1418u,    21u, 1u } pedalMap[48] */
/* ITEM { 1419u,    21u, 1u } pedalMap[49] */
/* ITEM { 1420u,    21u, 1u } pedalMap[50] */
/* ITEM { 1421u,    21u, 1u } pedalMap[51] */
/* ITEM { 1422u,    21u, 1u } pedalMap[52] */
/* ITEM { 1423u,    21u, 1u } pedalMap[53] */
/* ITEM { 1424u,    21u, 1u } pedalMap[54] */
/* ITEM { 1425u,    21u, 1u } pedalMap[55] */
/* ITEM { 1426u,    21u, 1u } pedalMap[56] */
/* ITEM { 1427u,    21u, 1u } pedalMap[57] */
/* ITEM { 1428u,    21u, 1u } pedalMap[58] */
/* ITEM { 1429u,    21u, 1u } pedalMap[59] */
/* ITEM { 1430u,    21u, 1u } pedalMap[60] */
/* ITEM { 1431u,    21u, 1u } pedalMap[61] */
/* ITEM { 1432u,    21u, 1u } pedalMap[62] */
/* ITEM { 1433u,    21u, 1u } pedalMap[63] */
/* ITEM { 1434u,    27u, 1u } pedalMap[64] */
/* ITEM { 1435u,    27u, 1u } pedalMap[65] */
/* ITEM { 1436u,    27u, 1u } pedalMap[66] */
/* ITEM { 1437u,    27u, 1u } pedalMap[67] */
/* ITEM { 1438u,    27u, 1u } pedalMap[68] */
/* ITEM { 1439u,    27u, 1u } pedalMap[69] */
/* ITEM { 1440u,    27u, 1u } pedalMap[70] */
/* ITEM { 1441u,    27u, 1u } pedalMap[71] */
/* ITEM { 1442u,    27u, 1u } pedalMap[72] */
/* ITEM { 1443u,    27u, 1u } pedalMap[73] */
/* ITEM { 1444u,    27u, 1u } pedalMap[74] */
/* ITEM { 1445u,    27u, 1u } pedalMap[75] */
/* ITEM { 1446u,    27u, 1u } pedalMap[76] */
/* ITEM { 1447u,    27u, 1u } pedalMap[77] */
/* ITEM { 1448u,    27u, 1u } pedalMap[78] */
/* ITEM { 1449u,    27u, 1u } pedalMap[79] */
/* ITEM { 1450u,    33u, 1u } pedalMap[80] */
/* ITEM { 1451u,    33u, 1u } pedalMap[81] */
/* ITEM { 1452u,    33u, 1u } pedalMap[82] */
/* ITEM { 1453u,    33u, 1u } pedalMap[83] */
/* ITEM { 1454u,    33u, 1u } pedalMap[84] */
/* ITEM { 1455u,    33u, 1u } pedalMap[85] */
/* ITEM { 1456u,    33u, 1u } pedalMap[86] */
/* ITEM { 1457u,    33u, 1u } pedalMap[87] */
/* ITEM { 1458u,    33u, 1u } pedalMap[88] */
/* ITEM { 1459u,    33u, 1u } pedalMap[89] */
/* ITEM { 1460u,    33u, 1u } pedalMap[90] */
/* ITEM { 1461u,    33u, 1u } pedalMap[91] */
/* ITEM { 1462u,    33u, 1u } pedalMap[92] */
/* ITEM { 1463u,    33u, 1u } pedalMap[93] */
/* ITEM { 1464u,    33u, 1u } pedalMap[94] */
/* ITEM { 1465u,    33u, 1u } pedalMap[95] */
/* ITEM { 1466u,    40u, 1u } pedalMap[96] */
/* ITEM { 1467u,    40u, 1u } pedalMap[97] */
/* ITEM { 1468u,    40u, 1u } pedalMap[98] */
/* ITEM { 1469u,    40u, 1u } pedalMap[99] */
/* ITEM { 1470u,    40u, 1u } pedalMap[100] */
/* ITEM { 1471u,    40u, 1u } pedalMap[101] */
/* ITEM { 1472u,    40u, 1u } pedalMap[102] */
/* ITEM { 1473u,    40u, 1u } pedalMap[103] */
/* ITEM { 1474u,    40u, 1u } pedalMap[104] */
/* ITEM { 1475u,    40u, 1u } pedalMap[105] */
/* ITEM { 1476u,    40u, 1u } pedalMap[106] */
/* ITEM { 1477u,    40u, 1u } pedalMap[107] */
/* ITEM { 1478u,    40u, 1u } pedalMap[108] */
/* ITEM { 1479u,    40u, 1u } pedalMap[109] */
/* ITEM { 1480u,    40u, 1u } pedalMap[110] */
/* ITEM { 1481u,    40u, 1u } pedalMap[111] */
/* ITEM { 1482u,    56u, 1u } pedalMap[112] */
/* ITEM { 1483u,    56u, 1u } pedalMap[113] */
/* ITEM { 1484u,    56u, 1u } pedalMap[114] */
/* ITEM { 1485u,    56u, 1u } pedalMap[115] */
/* ITEM { 1486u,    56u, 1u } pedalMap[116] */
/* ITEM { 1487u,    56u, 1u } pedalMap[117] */
/* ITEM { 1488u,    56u, 1u } pedalMap[118] */
/* ITEM { 1489u,    56u, 1u } pedalMap[119] */
/* ITEM { 1490u,    56u, 1u } pedalMap[120] */
/* ITEM { 1491u,    56u, 1u } pedalMap[121] */
/* ITEM { 1492u,    56u, 1u } pedalMap[122] */
/* ITEM { 1493u,    56u, 1u } pedalMap[123] */
/* ITEM { 1494u,    56u, 1u } pedalMap[124] */
/* ITEM { 1495u,    56u, 1u } pedalMap[125] */
/* ITEM { 1496u,    56u, 1u } pedalMap[126] */
/* ITEM { 1497u,    56u, 1u } pedalMap[127] */
/* ITEM { 1498u,    74u, 1u } pedalMap[128] */
/* ITEM { 1499u,    74u, 1u } pedalMap[129] */
/* ITEM { 1500u,    74u, 1u } pedalMap[130] */
/* ITEM { 1501u,    74u, 1u } pedalMap[131] */
/* ITEM { 1502u,    74u, 1u } pedalMap[132] */
/* ITEM { 1503u,    74u, 1u } pedalMap[133] */
/* ITEM { 1504u,    74u, 1u } pedalMap[134] */
/* ITEM { 1505u,    74u, 1u } pedalMap[135] */
/* ITEM { 1506u,    74u, 1u } pedalMap[136] */
/* ITEM { 1507u,    74u, 1u } pedalMap[137] */
/* ITEM { 1508u,    74u, 1u } pedalMap[138] */
/* ITEM { 1509u,    74u, 1u } pedalMap[139] */
/* ITEM { 1510u,    74u, 1u } pedalMap[140] */
/* ITEM { 1511u,    74u, 1u } pedalMap[141] */
/* ITEM { 1512u,    74u, 1u } pedalMap[142] */
/* ITEM { 1513u,    74u, 1u } pedalMap[143] */
/* ITEM { 1514u,    94u, 1u } pedalMap[144] */
/* ITEM { 1515u,    94u, 1u } pedalMap[145] */
/* ITEM { 1516u,    94u, 1u } pedalMap[146] */
/* ITEM { 1517u,    94u, 1u } pedalMap[147] */
/* ITEM { 1518u,    94u, 1u } pedalMap[148] */
/* ITEM { 1519u,    94u, 1u } pedalMap[149] */
/* ITEM { 1520u,    94u, 1u } pedalMap[150] */
/* ITEM { 1521u,    94u, 1u } pedalMap[151] */
/* ITEM { 1522u,    94u, 1u } pedalMap[152] */
/* ITEM { 1523u,    94u, 1u } pedalMap[153] */
/* ITEM { 1524u,    94u, 1u } pedalMap[154] */
/* ITEM { 1525u,    94u, 1u } pedalMap[155] */
/* ITEM { 1526u,    94u, 1u } pedalMap[156] */
/* ITEM { 1527u,    94u, 1u } pedalMap[157] */
/* ITEM { 1528u,    94u, 1u } pedalMap[158] */
/* ITEM { 1529u,    94u, 1u } pedalMap[159] */
/* ITEM { 1530u,   116u, 1u } pedalMap[160] */
/* ITEM { 1531u,   116u, 1u } pedalMap[161] */
/* ITEM { 1532u,   116u, 1u } pedalMap[162] */
/* ITEM { 1533u,   116u, 1u } pedalMap[163] */
/* ITEM { 1534u,   116u, 1u } pedalMap[164] */
/* ITEM { 1535u,   116u, 1u } pedalMap[165] */
/* ITEM { 1536u,   116u, 1u } pedalMap[166] */
/* ITEM { 1537u,   116u, 1u } pedalMap[167] */
/* ITEM { 1538u,   116u, 1u } pedalMap[168] */
/* ITEM { 1539u,   116u, 1u } pedalMap[169] */
/* ITEM { 1540u,   116u, 1u } pedalMap[170] */
/* ITEM { 1541u,   116u, 1u } pedalMap[171] */
/* ITEM { 1542u,   116u, 1u } pedalMap[172] */
/* ITEM { 1543u,   116u, 1u } pedalMap[173] */
/* ITEM { 1544u,   116u, 1u } pedalMap[174] */
/* ITEM { 1545u,   116u, 1u } pedalMap[175] */
/* ITEM { 1546u,   140u, 1u } pedalMap[176] */
/* ITEM { 1547u,   140u, 1u } pedalMap[177] */
/* ITEM { 1548u,   140u, 1u } pedalMap[178] */
/* ITEM { 1549u,   140u, 1u } pedalMap[179] */
/* ITEM { 1550u,   140u, 1u } pedalMap[180] */
/* ITEM { 1551u,   140u, 1u } pedalMap[181] */
/* ITEM { 1552u,   140u, 1u } pedalMap[182] */
/* ITEM { 1553u,   140u, 1u } pedalMap[183] */
/* ITEM { 1554u,   140u, 1u } pedalMap[184] */
/* ITEM { 1555u,   140u, 1u } pedalMap[185] */
/* ITEM { 1556u,   140u, 1u } pedalMap[186] */
/* ITEM { 1557u,   140u, 1u } pedalMap[187] */
/* ITEM { 1558u,   140u, 1u } pedalMap[188] */
/* ITEM { 1559u,   140u, 1u } pedalMap[189] */
/* ITEM { 1560u,   140u, 1u } pedalMap[190] */
/* ITEM { 1561u,   140u, 1u } pedalMap[191] */
/* ITEM { 1562u,   153u, 1u } pedalMap[192] */
/* ITEM { 1563u,   153u, 1u } pedalMap[193] */
/* ITEM { 1564u,   153u, 1u } pedalMap[194] */
/* ITEM { 1565u,   153u, 1u } pedalMap[195] */
/* ITEM { 1566u,   153u, 1u } pedalMap[196] */
/* ITEM { 1567u,   153u, 1u } pedalMap[197] */
/* ITEM { 1568u,   153u, 1u } pedalMap[198] */
/* ITEM { 1569u,   153u, 1u } pedalMap[199] */
/* ITEM { 1570u,   153u, 1u } pedalMap[200] */
/* ITEM { 1571u,   153u, 1u } pedalMap[201] */
/* ITEM { 1572u,   153u, 1u } pedalMap[202] */
/* ITEM { 1573u,   153u, 1u } pedalMap[203] */
/* ITEM { 1574u,   153u, 1u } pedalMap[204] */
/* ITEM { 1575u,   153u, 1u } pedalMap[205] */
/* ITEM { 1576u,   153u, 1u } pedalMap[206] */
/* ITEM { 1577u,   153u, 1u } pedalMap[207] */
/* ITEM { 1578u,   167u, 1u } pedalMap[208] */
/* ITEM { 1579u,   167u, 1u } pedalMap[209] */
/* ITEM { 1580u,   167u, 1u } pedalMap[210] */
/* ITEM { 1581u,   167u, 1u } pedalMap[211] */
/* ITEM { 1582u,   167u, 1u } pedalMap[212] */
/* ITEM { 1583u,   167u, 1u } pedalMap[213] */
/* ITEM { 1584u,   167u, 1u } pedalMap[214] */
/* ITEM { 1585u,   167u, 1u } pedalMap[215] */
/* ITEM { 1586u,   167u, 1u } pedalMap[216] */
/* ITEM { 1587u,   167u, 1u } pedalMap[217] */
/* ITEM { 1588u,   167u, 1u } pedalMap[218] */
/* ITEM { 1589u,   167u, 1u } pedalMap[219] */
/* ITEM { 1590u,   167u, 1u } pedalMap[220] */
/* ITEM { 1591u,   167u, 1u } pedalMap[221] */
/* ITEM { 1592u,   167u, 1u } pedalMap[222] */
/* ITEM { 1593u,   167u, 1u } pedalMap[223] */
/* ITEM { 1594u,   183u, 1u } pedalMap[224] */
/* ITEM { 1595u,   183u, 1u } pedalMap[225] */
/* ITEM { 1596u,   183u, 1u } pedalMap[226] */
/* ITEM { 1597u,   183u, 1u } pedalMap[227] */
/* ITEM { 1598u,   183u, 1u } pedalMap[228] */
/* ITEM { 1599u,   183u, 1u } pedalMap[229] */
/* ITEM { 1600u,   183u, 1u } pedalMap[230] */
/* ITEM { 1601u,   183u, 1u } pedalMap[231] */
/* ITEM { 1602u,   183u, 1u } pedalMap[232] */
/* ITEM { 1603u,   183u, 1u } pedalMap[233] */
/* ITEM { 1604u,   183u, 1u } pedalMap[234] */
/* ITEM { 1605u,   183u, 1u } pedalMap[235] */
/* ITEM { 1606u,   183u, 1u } pedalMap[236] */
/* ITEM { 1607u,   183u, 1u } pedalMap[237] */
/* ITEM { 1608u,   183u, 1u } pedalMap[238] */
/* ITEM { 1609u,   183u, 1u } pedalMap[239] */
/* ITEM { 1610u,   200u, 1u } pedalMap[240] */
/* ITEM { 1611u,   200u, 1u } pedalMap[241] */
/* ITEM { 1612u,   200u, 1u } pedalMap[242] */
/* ITEM { 1613u,   200u, 1u } pedalMap[243] */
/* ITEM { 1614u,   200u, 1u } pedalMap[244] */
/* ITEM { 1615u,   200u, 1u } pedalMap[245] */
/* ITEM { 1616u,   200u, 1u } pedalMap[246] */
/* ITEM { 1617u,   200u, 1u } pedalMap[247] */
/* ITEM { 1618u,   200u, 1u } pedalMap[248] */
/* ITEM { 1619u,   200u, 1u } pedalMap[249] */
/* ITEM { 1620u,   200u, 1u } pedalMap[250] */
/* ITEM { 1621u,   200u, 1u } pedalMap[251] */
/* ITEM { 1622u,   200u, 1u } pedalMap[252] */
/* ITEM { 1623u,   200u, 1u } pedalMap[253] */
/* ITEM { 1624u,   200u, 1u } pedalMap[254] */
/* ITEM { 1625u,   200u, 1u } pedalMap[255] */
/* ITEM { 3548u,   100u, 1u } etbIdleRange */
/* ITEM { 2684u,   800u, 2u } dbwMaxDutyX10 */
/* ITEM { 2726u,   140u, 2u } dbwFaultDebounceMs */
/* ITEM { 3746u,  2000u, 2u } dbwPwmHz */
/* ITEM { 3748u,    80u, 2u } dbwFrictionX10 */
/* ITEM { 2688u,     2u, 2u } dbwDeadbandX10 */
/* ITEM { 1320u,     1u, 2u } dbwSfMode */
/* ITEM { 2588u,   100u, 1u } pinLambda1 */
/* ITEM {   50u,  6000u, 2u } revLimit */
/* ITEM { 4479u,    10u, 1u } knockBoostKpa */
/* ITEM { 4178u,    20u, 1u } etbDevCutPct */
/* ITEM { 4179u,    50u, 1u } etbDevCutTime */
/* ITEM { 4180u,     1u, 1u } etbPairAction */
/* ITEM { 4186u,    10u, 1u } idleIgnKi */
/* ITEM { 4187u,    30u, 1u } idleIgnFade */
/* ITEM { 4188u,    70u, 1u } idleCorrThr */
/* ITEM { 4189u,    20u, 1u } idleCorrPeriod */
/* ITEM { 4190u,     5u, 1u } idleCorrStep */
/* ITEM { 4191u,    30u, 1u } idleCorrMax */
/* ITEM { 4192u,     6u, 1u } idleKickDrop[0] */
/* ITEM { 4193u,    12u, 1u } idleKickDrop[1] */
/* ITEM { 4194u,    20u, 1u } idleKickDrop[2] */
/* ITEM { 4195u,     3u, 1u } idleKickStep[0] */
/* ITEM { 4196u,     6u, 1u } idleKickStep[1] */
/* ITEM { 4197u,    10u, 1u } idleKickStep[2] */
/* ITEM { 4198u,     5u, 1u } idleKickReset */
/* ITEM { 4199u,     1u, 1u } idleAdaptRate */
/* ITEM { 4200u,    20u, 1u } idleAdaptMax */
/* ITEM { 4096u, 10750u, 2u } idleAdaptClt */
/* ITEM { 4201u,    15u, 1u } stallRpm */
/* ITEM { 4202u,    20u, 1u } stallGain */
/* ITEM { 4203u,    50u, 1u } stallMax */
/* ITEM { 4212u,    30u, 1u } crankFuelHold */
/* ITEM { 4213u,    50u, 1u } crankFuelDecay */
/* ITEM { 4214u,    60u, 1u } crankFuelFloor */
/* ITEM { 4215u,    25u, 1u } firstRevsAdd */
/* ITEM { 4216u,     3u, 1u } firstRevsN */
/* ITEM { 4217u,    10u, 1u } aseHold */
/* ITEM { 4218u,     0u, 1u } wuLambdaEnable */
/* ITEM { 4098u,  9800u, 2u } wuLambdaClt[0] */
/* ITEM { 4100u, 10000u, 2u } wuLambdaClt[1] */
/* ITEM { 4102u, 10200u, 2u } wuLambdaClt[2] */
/* ITEM { 4104u, 10400u, 2u } wuLambdaClt[3] */
/* ITEM { 4106u, 10600u, 2u } wuLambdaClt[4] */
/* ITEM { 4108u, 10700u, 2u } wuLambdaClt[5] */
/* ITEM { 4219u,    30u, 1u } wuLambdaVal[0] */
/* ITEM { 4220u,    34u, 1u } wuLambdaVal[1] */
/* ITEM { 4221u,    40u, 1u } wuLambdaVal[2] */
/* ITEM { 4222u,    48u, 1u } wuLambdaVal[3] */
/* ITEM { 4223u,    56u, 1u } wuLambdaVal[4] */
/* ITEM { 4224u,    60u, 1u } wuLambdaVal[5] */
/* ITEM { 4227u,    20u, 1u } dfcoCutTime */
/* ITEM { 4228u,    20u, 1u } dfcoRestoreTime */
/* ITEM { 4229u,    10u, 1u } dfcoRestoreAdd */
/* ITEM { 4230u,    30u, 1u } o2SatLambda */
/* ITEM { 4231u,    10u, 1u } o2SatRecLambda */
/* ITEM { 4232u,    15u, 1u } o2SatRecTime */
/* ITEM { 4233u,    15u, 1u } o2SatTps */
/* ITEM { 4234u,    15u, 1u } stftLeanLock */
/* ITEM { 4235u,     0u, 1u } stftKp[0] */
/* ITEM { 4236u,     0u, 1u } stftKp[1] */
/* ITEM { 4237u,    10u, 1u } stftKp[2] */
/* ITEM { 4238u,    10u, 1u } stftKp[3] */
/* ITEM { 4239u,     0u, 1u } knockAmpEnable */
/* ITEM { 4240u,    20u, 1u } knockAmpRpmAx[0] */
/* ITEM { 4241u,    35u, 1u } knockAmpRpmAx[1] */
/* ITEM { 4242u,    50u, 1u } knockAmpRpmAx[2] */
/* ITEM { 4243u,    65u, 1u } knockAmpRpmAx[3] */
/* ITEM { 4244u,    15u, 1u } knockAmpAx[0] */
/* ITEM { 4245u,    20u, 1u } knockAmpAx[1] */
/* ITEM { 4246u,    30u, 1u } knockAmpAx[2] */
/* ITEM { 4247u,    40u, 1u } knockAmpAx[3] */
/* ITEM { 4248u,     6u, 1u } knockAmpMap[0] */
/* ITEM { 4249u,     6u, 1u } knockAmpMap[1] */
/* ITEM { 4250u,     6u, 1u } knockAmpMap[2] */
/* ITEM { 4251u,     6u, 1u } knockAmpMap[3] */
/* ITEM { 4252u,     8u, 1u } knockAmpMap[4] */
/* ITEM { 4253u,     8u, 1u } knockAmpMap[5] */
/* ITEM { 4254u,     8u, 1u } knockAmpMap[6] */
/* ITEM { 4255u,     8u, 1u } knockAmpMap[7] */
/* ITEM { 4256u,    10u, 1u } knockAmpMap[8] */
/* ITEM { 4257u,    10u, 1u } knockAmpMap[9] */
/* ITEM { 4258u,    10u, 1u } knockAmpMap[10] */
/* ITEM { 4259u,    10u, 1u } knockAmpMap[11] */
/* ITEM { 4260u,    14u, 1u } knockAmpMap[12] */
/* ITEM { 4261u,    14u, 1u } knockAmpMap[13] */
/* ITEM { 4262u,    12u, 1u } knockAmpMap[14] */
/* ITEM { 4263u,    12u, 1u } knockAmpMap[15] */
/* ITEM { 4264u,     0u, 1u } knockAdaptMode */
/* ITEM { 4265u,     2u, 1u } knockAdaptCyl */
/* ITEM { 4266u,    50u, 1u } knockAdaptAttack */
/* ITEM { 4267u,     5u, 1u } knockAdaptDecay */
/* ITEM { 4268u,    24u, 1u } knockAdaptMax */
/* ITEM { 4269u,    20u, 1u } knockAdaptLoadAx[0] */
/* ITEM { 4270u,    40u, 1u } knockAdaptLoadAx[1] */
/* ITEM { 4271u,    60u, 1u } knockAdaptLoadAx[2] */
/* ITEM { 4272u,    80u, 1u } knockAdaptLoadAx[3] */
/* ITEM { 4273u,    20u, 1u } boostIRpmAx[0] */
/* ITEM { 4274u,    30u, 1u } boostIRpmAx[1] */
/* ITEM { 4275u,    40u, 1u } boostIRpmAx[2] */
/* ITEM { 4276u,    50u, 1u } boostIRpmAx[3] */
/* ITEM { 4277u,    60u, 1u } boostIRpmAx[4] */
/* ITEM { 4278u,    70u, 1u } boostIRpmAx[5] */
/* ITEM { 4279u,    20u, 1u } boostIMin[0] */
/* ITEM { 4280u,    20u, 1u } boostIMin[1] */
/* ITEM { 4281u,    20u, 1u } boostIMin[2] */
/* ITEM { 4282u,    20u, 1u } boostIMin[3] */
/* ITEM { 4283u,    20u, 1u } boostIMin[4] */
/* ITEM { 4284u,    20u, 1u } boostIMin[5] */
/* ITEM { 4285u,    30u, 1u } boostIMax[0] */
/* ITEM { 4286u,    30u, 1u } boostIMax[1] */
/* ITEM { 4287u,    30u, 1u } boostIMax[2] */
/* ITEM { 4288u,    25u, 1u } boostIMax[3] */
/* ITEM { 4289u,    25u, 1u } boostIMax[4] */
/* ITEM { 4290u,    25u, 1u } boostIMax[5] */
/* ITEM { 4110u, 10400u, 2u } boostLimIatAx[0] */
/* ITEM { 4112u, 10600u, 2u } boostLimIatAx[1] */
/* ITEM { 4114u, 10800u, 2u } boostLimIatAx[2] */
/* ITEM { 4116u, 11000u, 2u } boostLimIatAx[3] */
/* ITEM { 4291u,   125u, 1u } boostLimIat[0] */
/* ITEM { 4292u,   120u, 1u } boostLimIat[1] */
/* ITEM { 4293u,   100u, 1u } boostLimIat[2] */
/* ITEM { 4294u,    80u, 1u } boostLimIat[3] */
/* ITEM { 4118u, 10000u, 2u } boostLimCltAx[0] */
/* ITEM { 4120u, 10600u, 2u } boostLimCltAx[1] */
/* ITEM { 4122u, 11050u, 2u } boostLimCltAx[2] */
/* ITEM { 4124u, 11150u, 2u } boostLimCltAx[3] */
/* ITEM { 4295u,    85u, 1u } boostLimClt[0] */
/* ITEM { 4296u,   125u, 1u } boostLimClt[1] */
/* ITEM { 4297u,   125u, 1u } boostLimClt[2] */
/* ITEM { 4298u,    80u, 1u } boostLimClt[3] */
/* ITEM { 4299u,     6u, 1u } limpEnable */
/* ITEM { 4300u,    30u, 1u } limpThrottle */
/* ITEM { 4301u,    15u, 1u } limpLean */
/* ITEM { 4302u,    50u, 1u } limpLeanTps */
/* ITEM { 4303u,    20u, 1u } limpLeanTime */
/* ITEM { 4304u,   130u, 1u } limpMap */
/* ITEM { 4305u,    10u, 1u } limpMapTime */
/* ITEM { 4126u, 11150u, 2u } limpClt */
/* ITEM { 4306u,    24u, 1u } limpKnock */
/* ITEM { 4307u,     3u, 1u } limpKnockCyl */
/* ITEM { 4324u,     3u, 1u } dbwSpeedAx[0] */
/* ITEM { 4325u,    10u, 1u } dbwSpeedAx[1] */
/* ITEM { 4326u,    50u, 1u } dbwSpeedAx[2] */
/* ITEM { 4327u,   100u, 1u } dbwSpeedAx[3] */
/* ITEM { 4332u,    10u, 1u } dbwSpeedClose[0] */
/* ITEM { 4333u,    30u, 1u } dbwSpeedClose[1] */
/* ITEM { 4334u,    60u, 1u } dbwSpeedClose[2] */
/* ITEM { 4335u,    60u, 1u } dbwSpeedClose[3] */
/* ITEM { 4336u,     8u, 1u } dbwOverrunRpmAx[0] */
/* ITEM { 4337u,    15u, 1u } dbwOverrunRpmAx[1] */
/* ITEM { 4338u,    25u, 1u } dbwOverrunRpmAx[2] */
/* ITEM { 4339u,    40u, 1u } dbwOverrunRpmAx[3] */
/* ITEM { 4340u,    70u, 1u } dbwOverrunMax[0] */
/* ITEM { 4341u,    45u, 1u } dbwOverrunMax[1] */
/* ITEM { 4342u,    30u, 1u } dbwOverrunMax[2] */
/* ITEM { 4343u,    30u, 1u } dbwOverrunMax[3] */
/* ITEM { 4345u,     5u, 1u } tcRetard */
/* ITEM { 4346u,    30u, 1u } tcCut */
static const unsigned char HC_PRESET_MEM runs_audi_27t_me71[] = {
    0x00u, 0x02u, 14u, /* offset 2 */
        0x06u, 0x04u, 0x00u, 0x00u, 0x12u, 0xC0u, 0x09u, 0x60u, 0x04u, 0xB0u, 0x17u, 0x70u,
        0x0Eu, 0x10u,
    0x0Cu, 0xEAu, 1u, /* offset 3306 */
        0x1Bu,
    0x09u, 0xD4u, 6u, /* offset 2516 */
        0x01u, 0x01u, 0x01u, 0x02u, 0x02u, 0x02u,
    0x00u, 0x14u, 8u, /* offset 20 */
        0x00u, 0x3Cu, 0x02u, 0x00u, 0x00u, 0x19u, 0x06u, 0xC8u,
    0x09u, 0xEBu, 1u, /* offset 2539 */
        0x01u,
    0x00u, 0x20u, 1u, /* offset 32 */
        0x00u,
    0x09u, 0xEAu, 1u, /* offset 2538 */
        0x01u,
    0x00u, 0x1Cu, 4u, /* offset 28 */
        0x1Du, 0x4Cu, 0x00u, 0x50u,
    0x09u, 0xF7u, 6u, /* offset 2551 */
        0x60u, 0x70u, 0x58u, 0x61u, 0x71u, 0x59u,
    0x0Au, 0x03u, 6u, /* offset 2563 */
        0x66u, 0x6Eu, 0x5Eu, 0x67u, 0x6Fu, 0x5Fu,
    0x00u, 0x22u, 6u, /* offset 34 */
        0x00u, 0x04u, 0x02u, 0x01u, 0x05u, 0x03u,
    0x00u, 0x2Au, 6u, /* offset 42 */
        0x00u, 0x04u, 0x02u, 0x01u, 0x05u, 0x03u,
    0x09u, 0xF4u, 3u, /* offset 2548 */
        0x52u, 0x56u, 0x57u,
    0x0Au, 0x13u, 4u, /* offset 2579 */
        0x5Cu, 0x54u, 0x23u, 0x22u,
    0x0Au, 0x0Fu, 1u, /* offset 2575 */
        0x65u,
    0x0Au, 0x11u, 2u, /* offset 2577 */
        0x5Du, 0x55u,
    0x09u, 0xE8u, 2u, /* offset 2536 */
        0x00u, 0x01u,
    0x0Au, 0xAAu, 1u, /* offset 2730 */
        0x01u,
    0x00u, 0x3Au, 2u, /* offset 58 */
        0x11u, 0x30u,
    0x0Au, 0x46u, 2u, /* offset 2630 */
        0x02u, 0x01u,
    0x0Au, 0x42u, 2u, /* offset 2626 */
        0x00u, 0x07u,
    0x0Au, 0x49u, 1u, /* offset 2633 */
        0x00u,
    0x0Au, 0x1Fu, 1u, /* offset 2591 */
        0x41u,
    0x04u, 0x80u, 64u, /* offset 1152 */
        0x00u, 0x1Cu, 0x00u, 0x24u, 0x00u, 0x34u, 0x00u, 0x44u, 0x00u, 0x58u, 0x00u, 0x70u,
        0x00u, 0x94u, 0x00u, 0xBCu, 0x01u, 0x38u, 0x01u, 0x88u, 0x02u, 0xA4u, 0x02u, 0xF8u,
        0x03u, 0x3Cu, 0x03u, 0x6Cu, 0x03u, 0x88u, 0x03u, 0x98u, 0x2Cu, 0xA8u, 0x2Cu, 0x22u,
        0x2Bu, 0x5Eu, 0x2Au, 0xF6u, 0x2Au, 0x94u, 0x2Au, 0x32u, 0x29u, 0xCAu, 0x29u, 0x68u,
        0x28u, 0x9Eu, 0x28u, 0x3Cu, 0x27u, 0x10u, 0x26u, 0xAEu, 0x26u, 0x46u, 0x25u, 0xE4u,
        0x25u, 0x82u, 0x25u, 0x30u,
    0x04u, 0xE6u, 64u, /* offset 1254 */
        0x00u, 0x20u, 0x00u, 0x30u, 0x00u, 0x48u, 0x00u, 0x5Cu, 0x00u, 0x74u, 0x00u, 0x94u,
        0x00u, 0xC0u, 0x00u, 0xF4u, 0x01u, 0x34u, 0x01u, 0xB0u, 0x02u, 0x3Cu, 0x02u, 0x98u,
        0x02u, 0xE8u, 0x03u, 0x30u, 0x03u, 0x60u, 0x03u, 0x84u, 0x2Cu, 0x8Au, 0x2Bu, 0xC0u,
        0x2Au, 0xF6u, 0x2Au, 0x94u, 0x2Au, 0x32u, 0x29u, 0xCAu, 0x29u, 0x68u, 0x29u, 0x06u,
        0x28u, 0x9Eu, 0x28u, 0x08u, 0x27u, 0x72u, 0x27u, 0x10u, 0x26u, 0xAEu, 0x26u, 0x46u,
        0x25u, 0xE4u, 0x25u, 0x82u,
    0x0Au, 0x21u, 1u, /* offset 2593 */
        0x68u,
    0x09u, 0xCEu, 2u, /* offset 2510 */
        0x0Au, 0x6Fu,
    0x0Au, 0x4Eu, 4u, /* offset 2638 */
        0x01u, 0x34u, 0x01u, 0x2Cu,
    0x0Eu, 0xF9u, 3u, /* offset 3833 */
        0x01u, 0x01u, 0x2Cu,
    0x04u, 0x70u, 16u, /* offset 1136 */
        0x07u, 0xD0u, 0x06u, 0x8Cu, 0x04u, 0x06u, 0x03u, 0x27u, 0x02u, 0xF2u, 0x02u, 0xC3u,
        0x02u, 0x90u, 0x02u, 0x60u,
    0x04u, 0x60u, 16u, /* offset 1120 */
        0x03u, 0xE8u, 0x03u, 0x02u, 0x01u, 0x72u, 0x00u, 0xE6u, 0x00u, 0xC8u, 0x00u, 0xB4u,
        0x00u, 0x96u, 0x00u, 0x82u,
    0x04u, 0x50u, 16u, /* offset 1104 */
        0x02u, 0x56u, 0x03u, 0x23u, 0x03u, 0xE8u, 0x04u, 0xADu, 0x05u, 0x16u, 0x05u, 0x79u,
        0x06u, 0x3Eu, 0x07u, 0x03u,
    0x0Au, 0x52u, 2u, /* offset 2642 */
        0x00u, 0x00u,
    0x04u, 0xC0u, 4u, /* offset 1216 */
        0x00u, 0x00u, 0x0Au, 0x52u,
    0x04u, 0xD4u, 1u, /* offset 1236 */
        0x01u,
    0x0Eu, 0x7Eu, 2u, /* offset 3710 */
        0x00u, 0x02u,
    0x0Eu, 0x81u, 1u, /* offset 3713 */
        0x02u,
    0x02u, 0x80u, 64u, /* offset 640 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x0Au,
        0x00u, 0x14u, 0x00u, 0x1Eu, 0x00u, 0x28u, 0x00u, 0x37u, 0x00u, 0x46u, 0x00u, 0x64u,
        0x00u, 0x82u, 0x00u, 0xA0u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x03u, 0xE8u,
    0x00u, 0x80u, 254u, /* offset 128 */
        0x00u, 0x3Bu, 0x00u, 0x1Fu, 0x00u, 0x15u, 0x00u, 0x10u, 0x00u, 0x0Du, 0x00u, 0x0Bu,
        0x00u, 0x09u, 0x00u, 0x08u, 0x00u, 0x07u, 0x00u, 0x07u, 0x00u, 0x06u, 0x00u, 0x05u,
        0x00u, 0x05u, 0x00u, 0x05u, 0x00u, 0x04u, 0x00u, 0x04u, 0x00u, 0xA9u, 0x00u, 0x59u,
        0x00u, 0x3Du, 0x00u, 0x2Eu, 0x00u, 0x26u, 0x00u, 0x20u, 0x00u, 0x1Cu, 0x00u, 0x18u,
        0x00u, 0x16u, 0x00u, 0x13u, 0x00u, 0x11u, 0x00u, 0x0Fu, 0x00u, 0x0Eu, 0x00u, 0x0Du,
        0x00u, 0x0Cu, 0x00u, 0x0Cu, 0x01u, 0x19u, 0x00u, 0x94u, 0x00u, 0x65u, 0x00u, 0x4Du,
        0x00u, 0x3Fu, 0x00u, 0x35u, 0x00u, 0x2Eu, 0x00u, 0x29u, 0x00u, 0x24u, 0x00u, 0x20u,
        0x00u, 0x1Cu, 0x00u, 0x1Au, 0x00u, 0x18u, 0x00u, 0x16u, 0x00u, 0x14u, 0x00u, 0x13u,
        0x01u, 0x92u, 0x00u, 0xD3u, 0x00u, 0x90u, 0x00u, 0x6Eu, 0x00u, 0x59u, 0x00u, 0x4Bu,
        0x00u, 0x41u, 0x00u, 0x39u, 0x00u, 0x33u, 0x00u, 0x2Du, 0x00u, 0x28u, 0x00u, 0x25u,
        0x00u, 0x22u, 0x00u, 0x20u, 0x00u, 0x1Eu, 0x00u, 0x1Cu, 0x02u, 0x11u, 0x01u, 0x1Cu,
        0x00u, 0xC2u, 0x00u, 0x95u, 0x00u, 0x78u, 0x00u, 0x64u, 0x00u, 0x56u, 0x00u, 0x4Cu,
        0x00u, 0x44u, 0x00u, 0x3Du, 0x00u, 0x37u, 0x00u, 0x32u, 0x00u, 0x2Fu, 0x00u, 0x2Bu,
        0x00u, 0x28u, 0x00u, 0x26u, 0x02u, 0x97u, 0x01u, 0x88u, 0x01u, 0x0Du, 0x00u, 0xCFu,
        0x00u, 0xA7u, 0x00u, 0x8Bu, 0x00u, 0x77u, 0x00u, 0x68u, 0x00u, 0x5Du, 0x00u, 0x54u,
        0x00u, 0x4Du, 0x00u, 0x46u, 0x00u, 0x41u, 0x00u, 0x3Cu, 0x00u, 0x38u, 0x00u, 0x35u,
        0x02u, 0xF0u, 0x01u, 0xFBu, 0x01u, 0x62u, 0x01u, 0x12u, 0x00u, 0xDEu, 0x00u, 0xB9u,
        0x00u, 0x9Fu, 0x00u, 0x8Bu, 0x00u, 0x7Cu, 0x00u, 0x6Fu, 0x00u, 0x65u, 0x00u, 0x5Du,
        0x00u, 0x56u, 0x00u, 0x4Fu, 0x00u, 0x4Au, 0x00u, 0x46u, 0x03u, 0x4Fu, 0x02u, 0xADu,
        0x02u, 0x16u, 0x01u, 0xA0u, 0x01u, 0x54u, 0x01u, 0x1Fu, 0x00u, 0xF8u, 0x00u, 0xDAu,
        0x00u, 0xC2u, 0x00u, 0xADu, 0x00u, 0x9Cu, 0x00u, 0x8Fu, 0x00u, 0x84u, 0x00u, 0x7Au,
        0x00u, 0x72u,
    0x01u, 0x7Eu, 254u, /* offset 382 */
        0x00u, 0x6Bu, 0x03u, 0x7Du, 0x03u, 0x20u, 0x02u, 0xAFu, 0x02u, 0x31u, 0x01u, 0xCEu,
        0x01u, 0x8Au, 0x01u, 0x59u, 0x01u, 0x32u, 0x01u, 0x13u, 0x00u, 0xF6u, 0x00u, 0xDFu,
        0x00u, 0xCCu, 0x00u, 0xBBu, 0x00u, 0xAEu, 0x00u, 0xA2u, 0x00u, 0x98u, 0x03u, 0x92u,
        0x03u, 0x5Fu, 0x03u, 0x17u, 0x02u, 0xAAu, 0x02u, 0x48u, 0x01u, 0xFBu, 0x01u, 0xBDu,
        0x01u, 0x8Fu, 0x01u, 0x6Au, 0x01u, 0x47u, 0x01u, 0x2Bu, 0x01u, 0x10u, 0x00u, 0xF9u,
        0x00u, 0xE7u, 0x00u, 0xD7u, 0x00u, 0xCAu, 0x03u, 0x9Bu, 0x03u, 0x7Bu, 0x03u, 0x57u,
        0x03u, 0x14u, 0x02u, 0xCEu, 0x02u, 0x92u, 0x02u, 0x58u, 0x02u, 0x1Eu, 0x01u, 0xECu,
        0x01u, 0xC5u, 0x01u, 0xA6u, 0x01u, 0x80u, 0x01u, 0x61u, 0x01u, 0x47u, 0x01u, 0x32u,
        0x01u, 0x1Fu, 0x03u, 0xA2u, 0x03u, 0x92u, 0x03u, 0x8Fu, 0x03u, 0x75u, 0x03u, 0x4Du,
        0x03u, 0x26u, 0x02u, 0xFDu, 0x02u, 0xCAu, 0x02u, 0x9Cu, 0x02u, 0x76u, 0x02u, 0x51u,
        0x02u, 0x26u, 0x02u, 0x01u, 0x01u, 0xDEu, 0x01u, 0xBFu, 0x01u, 0xA3u, 0x03u, 0xA7u,
        0x03u, 0xA5u, 0x03u, 0xB1u, 0x03u, 0xA5u, 0x03u, 0x89u, 0x03u, 0x6Eu, 0x03u, 0x53u,
        0x03u, 0x2Fu, 0x03u, 0x0Eu, 0x02u, 0xF3u, 0x02u, 0xD6u, 0x02u, 0xABu, 0x02u, 0x85u,
        0x02u, 0x64u, 0x02u, 0x45u, 0x02u, 0x27u, 0x03u, 0xABu, 0x03u, 0xB3u, 0x03u, 0xCDu,
        0x03u, 0xCDu, 0x03u, 0xBFu, 0x03u, 0xB2u, 0x03u, 0xA9u, 0x03u, 0x98u, 0x03u, 0x8Cu,
        0x03u, 0x84u, 0x03u, 0x7Au, 0x03u, 0x52u, 0x03u, 0x2Cu, 0x03u, 0x14u, 0x02u, 0xFFu,
        0x02u, 0xEAu, 0x03u, 0xAEu, 0x03u, 0xB7u, 0x03u, 0xD5u, 0x03u, 0xDAu, 0x03u, 0xD1u,
        0x03u, 0xCDu, 0x03u, 0xCDu, 0x03u, 0xC8u, 0x03u, 0xCAu, 0x03u, 0xCEu, 0x03u, 0xD0u,
        0x03u, 0xAAu, 0x03u, 0x84u, 0x03u, 0x74u, 0x03u, 0x68u, 0x03u, 0x5Cu, 0x03u, 0xAEu,
        0x03u, 0xB9u, 0x03u, 0xD8u, 0x03u, 0xE0u, 0x03u, 0xDAu, 0x03u, 0xD9u, 0x03u, 0xDEu,
        0x03u, 0xDEu, 0x03u, 0xE6u, 0x03u, 0xF1u, 0x03u, 0xFCu, 0x03u, 0xD9u, 0x03u, 0xB6u,
        0x03u, 0xACu,
    0x02u, 0x7Cu, 4u, /* offset 636 */
        0x03u, 0xA7u, 0x03u, 0xA3u,
    0x04u, 0xD8u, 1u, /* offset 1240 */
        0x00u,
    0x0Au, 0x4Cu, 2u, /* offset 2636 */
        0x05u, 0xBEu,
    0x04u, 0xDAu, 4u, /* offset 1242 */
        0x14u, 0x00u, 0xB7u, 0x98u,
    0x05u, 0x2Au, 2u, /* offset 1322 */
        0x44u, 0xC0u,
    0x05u, 0x34u, 32u, /* offset 1332 */
        0x00u, 0x00u, 0x00u, 0x0Au, 0x00u, 0x32u, 0x00u, 0x46u, 0x00u, 0x8Cu, 0x02u, 0x8Au,
        0x02u, 0x94u, 0x03u, 0xE8u, 0x03u, 0x52u, 0x03u, 0x52u, 0x03u, 0x84u, 0x03u, 0xE8u,
        0x04u, 0xA6u, 0x04u, 0xB0u, 0x04u, 0xECu, 0x05u, 0x00u,
    0x0Au, 0x3Cu, 2u, /* offset 2620 */
        0x01u, 0x01u,
    0x00u, 0x48u, 1u, /* offset 72 */
        0x01u,
    0x0Au, 0x78u, 1u, /* offset 2680 */
        0x01u,
    0x09u, 0xECu, 2u, /* offset 2540 */
        0xFCu, 0xF4u,
    0x02u, 0xC0u, 32u, /* offset 704 */
        0x01u, 0xF4u, 0x03u, 0x20u, 0x03u, 0xE8u, 0x04u, 0xE2u, 0x05u, 0xDCu, 0x06u, 0xD6u,
        0x07u, 0xD0u, 0x09u, 0xC4u, 0x0Bu, 0xB8u, 0x0Du, 0xACu, 0x0Fu, 0xA0u, 0x11u, 0x94u,
        0x13u, 0x88u, 0x15u, 0x7Cu, 0x17u, 0x70u, 0x1Au, 0x90u,
    0x0Cu, 0xECu, 1u, /* offset 3308 */
        0x03u,
    0x02u, 0xE0u, 32u, /* offset 736 */
        0x00u, 0x64u, 0x00u, 0x96u, 0x00u, 0xC8u, 0x01u, 0x0Eu, 0x01u, 0x5Eu, 0x01u, 0xC2u,
        0x02u, 0x26u, 0x02u, 0x8Au, 0x03u, 0x20u, 0x03u, 0xE8u, 0x04u, 0xB0u, 0x05u, 0x78u,
        0x06u, 0x40u, 0x07u, 0x08u, 0x07u, 0xD0u, 0x08u, 0x98u,
    0x0Cu, 0xEEu, 64u, /* offset 3310 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x0Au,
        0x00u, 0x14u, 0x00u, 0x1Eu, 0x00u, 0x28u, 0x00u, 0x37u, 0x00u, 0x46u, 0x00u, 0x64u,
        0x00u, 0x82u, 0x00u, 0xA0u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x03u, 0xE8u,
    0x0Du, 0x3Eu, 16u, /* offset 3390 */
        0x00u, 0x00u, 0x00u, 0x32u, 0x00u, 0x64u, 0x00u, 0xC8u, 0x01u, 0x90u, 0x02u, 0x58u,
        0x03u, 0x20u, 0x03u, 0xE8u,
    0x0Du, 0x2Eu, 16u, /* offset 3374 */
        0x03u, 0x20u, 0x05u, 0xDCu, 0x07u, 0xD0u, 0x09u, 0xC4u, 0x0Bu, 0xB8u, 0x0Fu, 0xA0u,
        0x13u, 0x88u, 0x19u, 0x64u,
    0x0Du, 0x4Eu, 64u, /* offset 3406 */
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x69u, 0x73u, 0x7Du, 0x7Du, 0x78u, 0x73u,
        0x64u, 0x64u, 0x6Eu, 0x7Du, 0x8Cu, 0x8Cu, 0x87u, 0x7Du, 0x64u, 0x69u, 0x73u, 0x87u,
        0x96u, 0x96u, 0x91u, 0x87u,
    0x0Du, 0xA5u, 1u, /* offset 3493 */
        0x00u,
    0x0Du, 0xB2u, 8u, /* offset 3506 */
        0x0Au, 0x00u, 0x05u, 0x0Au, 0x0Au, 0x00u, 0x00u, 0x0Au,
    0x0Du, 0xACu, 2u, /* offset 3500 */
        0x02u, 0x28u,
    0x09u, 0x72u, 2u, /* offset 2418 */
        0x07u, 0xD0u,
    0x09u, 0x76u, 2u, /* offset 2422 */
        0x06u, 0x40u,
    0x09u, 0x74u, 2u, /* offset 2420 */
        0x00u, 0x14u,
    0x0Au, 0x6Eu, 2u, /* offset 2670 */
        0x2Bu, 0x8Eu,
    0x09u, 0x7Au, 1u, /* offset 2426 */
        0x01u,
    0x09u, 0xC2u, 2u, /* offset 2498 */
        0x01u, 0x2Cu,
    0x09u, 0xC0u, 2u, /* offset 2496 */
        0x00u, 0x14u,
    0x09u, 0xBCu, 4u, /* offset 2492 */
        0x00u, 0x03u, 0x00u, 0x02u,
    0x0Au, 0x96u, 4u, /* offset 2710 */
        0x00u, 0x14u, 0x03u, 0xE8u,
    0x0Eu, 0xFEu, 255u, /* offset 3838 */
        0x5Cu, 0x62u, 0x64u, 0x62u, 0x62u, 0x68u, 0x68u, 0x78u, 0x7Du, 0x7Bu, 0x7Au, 0x7Au,
        0x7Au, 0x7Au, 0x7Au, 0x7Au, 0x5Cu, 0x62u, 0x64u, 0x62u, 0x62u, 0x68u, 0x68u, 0x77u,
        0x7Cu, 0x7Au, 0x7Au, 0x78u, 0x7Au, 0x7Au, 0x7Au, 0x7Au, 0x5Au, 0x60u, 0x63u, 0x62u,
        0x62u, 0x67u, 0x67u, 0x74u, 0x78u, 0x77u, 0x76u, 0x74u, 0x79u, 0x79u, 0x7Au, 0x7Au,
        0x51u, 0x59u, 0x5Eu, 0x61u, 0x61u, 0x61u, 0x61u, 0x6Bu, 0x72u, 0x72u, 0x6Du, 0x6Cu,
        0x74u, 0x76u, 0x76u, 0x78u, 0x4Au, 0x52u, 0x57u, 0x5Bu, 0x5Du, 0x5Du, 0x5Fu, 0x66u,
        0x6Cu, 0x6Eu, 0x69u, 0x69u, 0x70u, 0x70u, 0x73u, 0x74u, 0x45u, 0x4Bu, 0x50u, 0x54u,
        0x57u, 0x58u, 0x5Cu, 0x61u, 0x66u, 0x6Au, 0x65u, 0x67u, 0x6Au, 0x6Au, 0x6Du, 0x6Eu,
        0x3Du, 0x42u, 0x46u, 0x4Du, 0x51u, 0x54u, 0x58u, 0x5Du, 0x60u, 0x63u, 0x62u, 0x61u,
        0x61u, 0x62u, 0x66u, 0x6Au, 0x30u, 0x36u, 0x3Cu, 0x45u, 0x4Cu, 0x50u, 0x53u, 0x59u,
        0x5Bu, 0x5Bu, 0x5Cu, 0x59u, 0x56u, 0x57u, 0x60u, 0x65u, 0x21u, 0x2Bu, 0x35u, 0x3Du,
        0x43u, 0x46u, 0x48u, 0x4Fu, 0x51u, 0x53u, 0x52u, 0x4Eu, 0x4Eu, 0x4Fu, 0x55u, 0x5Cu,
        0x19u, 0x27u, 0x2Eu, 0x35u, 0x3Au, 0x3Du, 0x40u, 0x46u, 0x45u, 0x49u, 0x47u, 0x45u,
        0x45u, 0x48u, 0x4Du, 0x54u, 0x0Cu, 0x17u, 0x1Cu, 0x23u, 0x2Bu, 0x30u, 0x33u, 0x36u,
        0x38u, 0x39u, 0x3Cu, 0x3Cu, 0x3Bu, 0x3Fu, 0x45u, 0x4Au, 0x0Au, 0x11u, 0x14u, 0x18u,
        0x1Cu, 0x25u, 0x2Du, 0x30u, 0x34u, 0x34u, 0x36u, 0x38u, 0x38u, 0x3Au, 0x3Au, 0x3Du,
        0x0Au, 0x0Bu, 0x0Eu, 0x0Fu, 0x13u, 0x1Au, 0x24u, 0x26u, 0x29u, 0x29u, 0x2Bu, 0x2Du,
        0x2Cu, 0x2Cu, 0x2Du, 0x2Fu, 0x0Au, 0x0Au, 0x0Bu, 0x0Bu, 0x0Cu, 0x11u, 0x19u, 0x1Bu,
        0x1Eu, 0x1Fu, 0x1Fu, 0x20u, 0x1Fu, 0x1Fu, 0x20u, 0x25u, 0x0Au, 0x0Au, 0x0Au, 0x0Au,
        0x0Au, 0x0Au, 0x12u, 0x13u, 0x16u, 0x18u, 0x18u, 0x18u, 0x16u, 0x16u, 0x18u, 0x1Fu,
        0x0Au, 0x0Au, 0x0Au, 0x0Au, 0x0Au, 0x0Au, 0x0Eu, 0x0Fu, 0x12u, 0x13u, 0x14u, 0x14u,
        0x12u, 0x12u, 0x14u,
    0x0Fu, 0xFDu, 1u, /* offset 4093 */
        0x1Bu,
    0x03u, 0x00u, 255u, /* offset 768 */
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x81u, 0x81u, 0x79u, 0x79u,
        0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x81u, 0x81u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u,
        0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x81u, 0x81u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u,
        0x79u, 0x79u, 0x79u,
    0x03u, 0xFFu, 49u, /* offset 1023 */
        0x79u, 0x25u, 0xE4u, 0x26u, 0x48u, 0x26u, 0xACu, 0x27u, 0x10u, 0x27u, 0x74u, 0x27u,
        0xD8u, 0x28u, 0x3Cu, 0x28u, 0xA0u, 0x29u, 0x04u, 0x29u, 0x68u, 0x29u, 0xCCu, 0x2Au,
        0x30u, 0x2Au, 0x94u, 0x2Au, 0xF8u, 0x2Bu, 0x5Cu, 0x2Bu, 0xC0u, 0xAAu, 0xA0u, 0x96u,
        0x8Cu, 0x83u, 0x7Au, 0x74u, 0x6Fu, 0x6Bu, 0x68u, 0x66u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u,
    0x0Au, 0xACu, 1u, /* offset 2732 */
        0x01u,
    0x0Au, 0xB0u, 48u, /* offset 2736 */
        0x46u, 0x46u, 0x46u, 0x45u, 0x44u, 0x43u, 0x42u, 0x41u, 0x40u, 0x3Fu, 0x3Eu, 0x3Cu,
        0x3Cu, 0x3Cu, 0x3Cu, 0x3Cu, 0x64u, 0x55u, 0x46u, 0x3Cu, 0x32u, 0x28u, 0x20u, 0x1Au,
        0x16u, 0x13u, 0x11u, 0x0Fu, 0x0Fu, 0x0Fu, 0x0Fu, 0x0Fu, 0x3Cu, 0x32u, 0x2Au, 0x23u,
        0x1Cu, 0x16u, 0x12u, 0x0Eu, 0x0Bu, 0x09u, 0x07u, 0x05u, 0x04u, 0x04u, 0x04u, 0x04u,
    0x0Au, 0xAEu, 2u, /* offset 2734 */
        0x13u, 0x88u,
    0x0Au, 0xE0u, 65u, /* offset 2784 */
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x26u, 0x48u, 0x27u, 0x10u,
        0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u, 0x2Au, 0xF8u, 0x2Bu, 0xC0u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x01u,
    0x0Bu, 0x22u, 14u, /* offset 2850 */
        0x00u, 0x64u, 0xFFu, 0x9Cu, 0x00u, 0x64u, 0x03u, 0xE8u, 0x00u, 0x0Fu, 0x03u, 0xE8u,
        0x05u, 0xDCu,
    0x0Au, 0x9Cu, 2u, /* offset 2716 */
        0x0Bu, 0xB8u,
    0x0Au, 0x20u, 1u, /* offset 2592 */
        0x25u,
    0x0Bu, 0x31u, 1u, /* offset 2865 */
        0x2Fu,
    0x0Bu, 0x30u, 1u, /* offset 2864 */
        0x00u,
    0x0Bu, 0x32u, 1u, /* offset 2866 */
        0x01u,
    0x0Bu, 0x34u, 4u, /* offset 2868 */
        0x0Bu, 0xB8u, 0x03u, 0xE8u,
    0x0Bu, 0xA0u, 2u, /* offset 2976 */
        0x00u, 0x00u,
    0x0Au, 0x22u, 1u, /* offset 2594 */
        0x73u,
    0x0Bu, 0xA4u, 2u, /* offset 2980 */
        0x00u, 0xFAu,
    0x0Bu, 0x38u, 1u, /* offset 2872 */
        0x00u,
    0x0Bu, 0x9Fu, 1u, /* offset 2975 */
        0x64u,
    0x0Bu, 0x9Eu, 1u, /* offset 2974 */
        0x30u,
    0x0Bu, 0x9Du, 1u, /* offset 2973 */
        0x33u,
    0x0Bu, 0x9Cu, 1u, /* offset 2972 */
        0x0Cu,
    0x0Bu, 0x9Bu, 1u, /* offset 2971 */
        0x00u,
    0x0Bu, 0x9Au, 1u, /* offset 2970 */
        0x14u,
    0x0Bu, 0x98u, 2u, /* offset 2968 */
        0x03u, 0xE8u,
    0x0Bu, 0x96u, 2u, /* offset 2966 */
        0x00u, 0x05u,
    0x0Bu, 0x94u, 2u, /* offset 2964 */
        0x05u, 0xDCu,
    0x0Bu, 0x92u, 2u, /* offset 2962 */
        0x03u, 0xE8u,
    0x0Bu, 0x90u, 2u, /* offset 2960 */
        0x00u, 0xCCu,
    0x0Bu, 0x8Eu, 2u, /* offset 2958 */
        0x28u, 0x96u,
    0x0Bu, 0x8Cu, 2u, /* offset 2956 */
        0x01u, 0x90u,
    0x0Bu, 0x8Bu, 1u, /* offset 2955 */
        0x1Fu,
    0x0Bu, 0x8Au, 1u, /* offset 2954 */
        0x04u,
    0x0Bu, 0x89u, 1u, /* offset 2953 */
        0x10u,
    0x0Bu, 0x88u, 1u, /* offset 2952 */
        0x12u,
    0x0Bu, 0x82u, 6u, /* offset 2946 */
        0x32u, 0x32u, 0x2Eu, 0x28u, 0x24u, 0x22u,
    0x0Bu, 0x7Au, 6u, /* offset 2938 */
        0x14u, 0x28u, 0x3Cu, 0x50u, 0x64u, 0x78u,
    0x0Bu, 0x6Eu, 8u, /* offset 2926 */
        0x24u, 0x24u, 0x25u, 0x2Cu, 0x30u, 0x35u, 0x37u, 0x37u,
    0x0Bu, 0x4Eu, 32u, /* offset 2894 */
        0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u, 0x10u, 0x1Au, 0x16u, 0x17u,
        0x1Au, 0x1Bu, 0x18u, 0x18u, 0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u,
        0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u,
    0x0Bu, 0x76u, 4u, /* offset 2934 */
        0x19u, 0x26u, 0x32u, 0x41u,
    0x0Bu, 0x46u, 8u, /* offset 2886 */
        0x10u, 0x20u, 0x30u, 0x40u, 0x50u, 0x60u, 0x70u, 0x80u,
    0x0Bu, 0x3Eu, 8u, /* offset 2878 */
        0x01u, 0x01u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
    0x0Bu, 0x3Au, 4u, /* offset 2874 */
        0x02u, 0x02u, 0x02u, 0x02u,
    0x0Bu, 0x39u, 1u, /* offset 2873 */
        0x07u,
    0x06u, 0x5Au, 64u, /* offset 1626 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x32u,
        0x00u, 0x64u, 0x00u, 0x96u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x02u, 0x58u, 0x02u, 0xBCu, 0x03u, 0x20u, 0x03u, 0x52u, 0x03u, 0x84u,
        0x03u, 0xB6u, 0x03u, 0xE8u,
    0x05u, 0x5Au, 255u, /* offset 1370 */
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu,
        0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x10u, 0x10u, 0x10u, 0x10u,
        0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u,
        0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u,
        0x15u, 0x15u, 0x15u, 0x15u, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu,
        0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x21u, 0x21u, 0x21u, 0x21u,
        0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u,
        0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x4Au, 0x4Au, 0x4Au, 0x4Au,
        0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au,
        0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu,
        0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u,
        0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u,
        0x99u, 0x99u, 0x99u, 0x99u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u,
        0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u,
        0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u,
        0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u,
        0xC8u, 0xC8u, 0xC8u,
    0x06u, 0x59u, 1u, /* offset 1625 */
        0xC8u,
    0x0Du, 0xDCu, 1u, /* offset 3548 */
        0x64u,
    0x0Au, 0x7Cu, 2u, /* offset 2684 */
        0x03u, 0x20u,
    0x0Au, 0xA6u, 2u, /* offset 2726 */
        0x00u, 0x8Cu,
    0x0Eu, 0xA2u, 4u, /* offset 3746 */
        0x07u, 0xD0u, 0x00u, 0x50u,
    0x0Au, 0x80u, 2u, /* offset 2688 */
        0x00u, 0x02u,
    0x05u, 0x28u, 2u, /* offset 1320 */
        0x00u, 0x01u,
    0x0Au, 0x1Cu, 1u, /* offset 2588 */
        0x64u,
    0x00u, 0x32u, 2u, /* offset 50 */
        0x17u, 0x70u,
    0x11u, 0x7Fu, 1u, /* offset 4479 */
        0x0Au,
    0x10u, 0x52u, 3u, /* offset 4178 */
        0x14u, 0x32u, 0x01u,
    0x10u, 0x5Au, 15u, /* offset 4186 */
        0x0Au, 0x1Eu, 0x46u, 0x14u, 0x05u, 0x1Eu, 0x06u, 0x0Cu, 0x14u, 0x03u, 0x06u, 0x0Au,
        0x05u, 0x01u, 0x14u,
    0x10u, 0x00u, 2u, /* offset 4096 */
        0x29u, 0xFEu,
    0x10u, 0x69u, 3u, /* offset 4201 */
        0x0Fu, 0x14u, 0x32u,
    0x10u, 0x74u, 7u, /* offset 4212 */
        0x1Eu, 0x32u, 0x3Cu, 0x19u, 0x03u, 0x0Au, 0x00u,
    0x10u, 0x02u, 12u, /* offset 4098 */
        0x26u, 0x48u, 0x27u, 0x10u, 0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x29u, 0xCCu,
    0x10u, 0x7Bu, 6u, /* offset 4219 */
        0x1Eu, 0x22u, 0x28u, 0x30u, 0x38u, 0x3Cu,
    0x10u, 0x83u, 64u, /* offset 4227 */
        0x14u, 0x14u, 0x0Au, 0x1Eu, 0x0Au, 0x0Fu, 0x0Fu, 0x0Fu, 0x00u, 0x00u, 0x0Au, 0x0Au,
        0x00u, 0x14u, 0x23u, 0x32u, 0x41u, 0x0Fu, 0x14u, 0x1Eu, 0x28u, 0x06u, 0x06u, 0x06u,
        0x06u, 0x08u, 0x08u, 0x08u, 0x08u, 0x0Au, 0x0Au, 0x0Au, 0x0Au, 0x0Eu, 0x0Eu, 0x0Cu,
        0x0Cu, 0x00u, 0x02u, 0x32u, 0x05u, 0x18u, 0x14u, 0x28u, 0x3Cu, 0x50u, 0x14u, 0x1Eu,
        0x28u, 0x32u, 0x3Cu, 0x46u, 0x14u, 0x14u, 0x14u, 0x14u, 0x14u, 0x14u, 0x1Eu, 0x1Eu,
        0x1Eu, 0x19u, 0x19u, 0x19u,
    0x10u, 0x0Eu, 8u, /* offset 4110 */
        0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u, 0x2Au, 0xF8u,
    0x10u, 0xC3u, 4u, /* offset 4291 */
        0x7Du, 0x78u, 0x64u, 0x50u,
    0x10u, 0x16u, 8u, /* offset 4118 */
        0x27u, 0x10u, 0x29u, 0x68u, 0x2Bu, 0x2Au, 0x2Bu, 0x8Eu,
    0x10u, 0xC7u, 11u, /* offset 4295 */
        0x55u, 0x7Du, 0x7Du, 0x50u, 0x06u, 0x1Eu, 0x0Fu, 0x32u, 0x14u, 0x82u, 0x0Au,
    0x10u, 0x1Eu, 2u, /* offset 4126 */
        0x2Bu, 0x8Eu,
    0x10u, 0xD2u, 2u, /* offset 4306 */
        0x18u, 0x03u,
    0x10u, 0xE4u, 4u, /* offset 4324 */
        0x03u, 0x0Au, 0x32u, 0x64u,
    0x10u, 0xECu, 12u, /* offset 4332 */
        0x0Au, 0x1Eu, 0x3Cu, 0x3Cu, 0x08u, 0x0Fu, 0x19u, 0x28u, 0x46u, 0x2Du, 0x1Eu, 0x1Eu,
    0x10u, 0xF9u, 2u, /* offset 4345 */
        0x05u, 0x1Eu,
};
#endif

/* Board defaults - routing only, no engine */
#if HC_PRESET_DC
/* ITEM { 2548u,    82u, 1u } pinCrank */
/* ITEM { 2549u,    86u, 1u } pinCam1 */
/* ITEM { 2538u,     1u, 1u } syncMode */
/* ITEM { 2579u,    92u, 1u } pinTps1 */
/* ITEM { 2580u,    84u, 1u } pinTps2 */
/* ITEM { 2581u,    35u, 1u } pinApp1 */
/* ITEM { 2582u,    34u, 1u } pinApp2 */
/* ITEM { 2591u,    65u, 1u } pinFuelPump */
/* ITEM { 2577u,    93u, 1u } pinClt */
/* ITEM { 2578u,    85u, 1u } pinIat */
/* ITEM { 1152u,    28u, 2u } cltSensAx[0] */
/* ITEM { 1154u,    36u, 2u } cltSensAx[1] */
/* ITEM { 1156u,    52u, 2u } cltSensAx[2] */
/* ITEM { 1158u,    68u, 2u } cltSensAx[3] */
/* ITEM { 1160u,    88u, 2u } cltSensAx[4] */
/* ITEM { 1162u,   112u, 2u } cltSensAx[5] */
/* ITEM { 1164u,   148u, 2u } cltSensAx[6] */
/* ITEM { 1166u,   188u, 2u } cltSensAx[7] */
/* ITEM { 1168u,   312u, 2u } cltSensAx[8] */
/* ITEM { 1170u,   392u, 2u } cltSensAx[9] */
/* ITEM { 1172u,   676u, 2u } cltSensAx[10] */
/* ITEM { 1174u,   760u, 2u } cltSensAx[11] */
/* ITEM { 1176u,   828u, 2u } cltSensAx[12] */
/* ITEM { 1178u,   876u, 2u } cltSensAx[13] */
/* ITEM { 1180u,   904u, 2u } cltSensAx[14] */
/* ITEM { 1182u,   920u, 2u } cltSensAx[15] */
/* ITEM { 1184u, 11432u, 2u } cltSensVal[0] */
/* ITEM { 1186u, 11298u, 2u } cltSensVal[1] */
/* ITEM { 1188u, 11102u, 2u } cltSensVal[2] */
/* ITEM { 1190u, 10998u, 2u } cltSensVal[3] */
/* ITEM { 1192u, 10900u, 2u } cltSensVal[4] */
/* ITEM { 1194u, 10802u, 2u } cltSensVal[5] */
/* ITEM { 1196u, 10698u, 2u } cltSensVal[6] */
/* ITEM { 1198u, 10600u, 2u } cltSensVal[7] */
/* ITEM { 1200u, 10398u, 2u } cltSensVal[8] */
/* ITEM { 1202u, 10300u, 2u } cltSensVal[9] */
/* ITEM { 1204u, 10000u, 2u } cltSensVal[10] */
/* ITEM { 1206u,  9902u, 2u } cltSensVal[11] */
/* ITEM { 1208u,  9798u, 2u } cltSensVal[12] */
/* ITEM { 1210u,  9700u, 2u } cltSensVal[13] */
/* ITEM { 1212u,  9602u, 2u } cltSensVal[14] */
/* ITEM { 1214u,  9520u, 2u } cltSensVal[15] */
/* ITEM { 1254u,    32u, 2u } iatSensAx[0] */
/* ITEM { 1256u,    48u, 2u } iatSensAx[1] */
/* ITEM { 1258u,    72u, 2u } iatSensAx[2] */
/* ITEM { 1260u,    92u, 2u } iatSensAx[3] */
/* ITEM { 1262u,   116u, 2u } iatSensAx[4] */
/* ITEM { 1264u,   148u, 2u } iatSensAx[5] */
/* ITEM { 1266u,   192u, 2u } iatSensAx[6] */
/* ITEM { 1268u,   244u, 2u } iatSensAx[7] */
/* ITEM { 1270u,   308u, 2u } iatSensAx[8] */
/* ITEM { 1272u,   432u, 2u } iatSensAx[9] */
/* ITEM { 1274u,   572u, 2u } iatSensAx[10] */
/* ITEM { 1276u,   664u, 2u } iatSensAx[11] */
/* ITEM { 1278u,   744u, 2u } iatSensAx[12] */
/* ITEM { 1280u,   816u, 2u } iatSensAx[13] */
/* ITEM { 1282u,   864u, 2u } iatSensAx[14] */
/* ITEM { 1284u,   900u, 2u } iatSensAx[15] */
/* ITEM { 1286u, 11402u, 2u } iatSensVal[0] */
/* ITEM { 1288u, 11200u, 2u } iatSensVal[1] */
/* ITEM { 1290u, 10998u, 2u } iatSensVal[2] */
/* ITEM { 1292u, 10900u, 2u } iatSensVal[3] */
/* ITEM { 1294u, 10802u, 2u } iatSensVal[4] */
/* ITEM { 1296u, 10698u, 2u } iatSensVal[5] */
/* ITEM { 1298u, 10600u, 2u } iatSensVal[6] */
/* ITEM { 1300u, 10502u, 2u } iatSensVal[7] */
/* ITEM { 1302u, 10398u, 2u } iatSensVal[8] */
/* ITEM { 1304u, 10248u, 2u } iatSensVal[9] */
/* ITEM { 1306u, 10098u, 2u } iatSensVal[10] */
/* ITEM { 1308u, 10000u, 2u } iatSensVal[11] */
/* ITEM { 1310u,  9902u, 2u } iatSensVal[12] */
/* ITEM { 1312u,  9798u, 2u } iatSensVal[13] */
/* ITEM { 1314u,  9700u, 2u } iatSensVal[14] */
/* ITEM { 1316u,  9602u, 2u } iatSensVal[15] */
/* ITEM { 2678u,     4u, 1u } s5500WindowBase */
/* ITEM { 2865u,    47u, 1u } pinMil */
/* ITEM { 2651u,    54u, 1u } pinVss */
/* ITEM { 2864u,     0u, 1u } celEnable */
/* ITEM { 2866u,     1u, 1u } celTestEnable */
/* ITEM { 2868u,  3000u, 2u } celTestOnMs */
/* ITEM { 2870u,  1000u, 2u } celTestGapMs */
/* ITEM { 1240u,     0u, 1u } dbwEnable */
/* ITEM { 4429u,     1u, 1u } wallFilmModel */
/* ITEM { 4430u,     0u, 1u } wfLoadAx[0] */
/* ITEM { 4431u,     8u, 1u } wfLoadAx[1] */
/* ITEM { 4432u,    16u, 1u } wfLoadAx[2] */
/* ITEM { 4433u,    24u, 1u } wfLoadAx[3] */
/* ITEM { 4434u,    32u, 1u } wfLoadAx[4] */
/* ITEM { 4435u,    40u, 1u } wfLoadAx[5] */
/* ITEM { 4436u,    56u, 1u } wfLoadAx[6] */
/* ITEM { 4437u,    72u, 1u } wfLoadAx[7] */
/* ITEM { 4438u,    96u, 1u } wfLoadAx[8] */
/* ITEM { 4439u,   128u, 1u } wfLoadAx[9] */
/* ITEM { 4440u,   176u, 1u } wfLoadAx[10] */
/* ITEM { 4441u,   240u, 1u } wfLoadAx[11] */
/* ITEM { 4442u,    21u, 1u } wfFuel[0] */
/* ITEM { 4443u,    22u, 1u } wfFuel[1] */
/* ITEM { 4444u,    24u, 1u } wfFuel[2] */
/* ITEM { 4445u,    29u, 1u } wfFuel[3] */
/* ITEM { 4446u,    38u, 1u } wfFuel[4] */
/* ITEM { 4447u,    47u, 1u } wfFuel[5] */
/* ITEM { 4448u,    66u, 1u } wfFuel[6] */
/* ITEM { 4449u,    82u, 1u } wfFuel[7] */
/* ITEM { 4450u,   103u, 1u } wfFuel[8] */
/* ITEM { 4451u,   127u, 1u } wfFuel[9] */
/* ITEM { 4452u,   153u, 1u } wfFuel[10] */
/* ITEM { 4453u,   180u, 1u } wfFuel[11] */
/* ITEM { 4454u,    97u, 1u } wfAccFactor[0] */
/* ITEM { 4455u,    93u, 1u } wfAccFactor[1] */
/* ITEM { 4456u,    88u, 1u } wfAccFactor[2] */
/* ITEM { 4457u,    83u, 1u } wfAccFactor[3] */
/* ITEM { 4458u,    77u, 1u } wfAccFactor[4] */
/* ITEM { 4459u,    70u, 1u } wfAccFactor[5] */
/* ITEM { 4460u,    63u, 1u } wfAccFactor[6] */
/* ITEM { 4461u,    56u, 1u } wfAccFactor[7] */
/* ITEM { 4462u,    50u, 1u } wfAccFactor[8] */
/* ITEM { 4463u,    43u, 1u } wfAccFactor[9] */
/* ITEM { 4464u,    36u, 1u } wfAccFactor[10] */
/* ITEM { 4465u,    29u, 1u } wfAccFactor[11] */
/* ITEM { 4466u,    23u, 1u } wfAccFactor[12] */
/* ITEM { 4467u,    21u, 1u } wfAccFactor[13] */
/* ITEM { 4468u,    19u, 1u } wfAccFactor[14] */
/* ITEM { 4469u,    19u, 1u } wfAccFactor[15] */
/* ITEM { 4470u,    75u, 1u } wfDecPct */
/* ITEM { 4471u,    44u, 1u } wfFastAcc */
/* ITEM { 4472u,    36u, 1u } wfFastDec */
/* ITEM { 4473u,    25u, 1u } wfFastRelease */
/* ITEM { 4474u,    34u, 1u } wfSlowRelease */
/* ITEM { 4475u,     4u, 1u } wfFastMin */
/* ITEM { 4421u,   100u, 1u } lateShotPct */
/* ITEM { 4422u,    20u, 1u } lateShotMinUs */
/* ITEM { 4476u,    15u, 1u } coastRpm */
/* ITEM { 4477u,     8u, 1u } idleDAirX10 */
/* ITEM { 4478u,    44u, 1u } dfcoResumeLift */
/* ITEM { 4479u,    10u, 1u } knockBoostKpa */
static const unsigned char HC_PRESET_MEM runs_me75_dc_board[] = {
    0x09u, 0xF4u, 2u, /* offset 2548 */
        0x52u, 0x56u,
    0x09u, 0xEAu, 1u, /* offset 2538 */
        0x01u,
    0x0Au, 0x13u, 4u, /* offset 2579 */
        0x5Cu, 0x54u, 0x23u, 0x22u,
    0x0Au, 0x1Fu, 1u, /* offset 2591 */
        0x41u,
    0x0Au, 0x11u, 2u, /* offset 2577 */
        0x5Du, 0x55u,
    0x04u, 0x80u, 64u, /* offset 1152 */
        0x00u, 0x1Cu, 0x00u, 0x24u, 0x00u, 0x34u, 0x00u, 0x44u, 0x00u, 0x58u, 0x00u, 0x70u,
        0x00u, 0x94u, 0x00u, 0xBCu, 0x01u, 0x38u, 0x01u, 0x88u, 0x02u, 0xA4u, 0x02u, 0xF8u,
        0x03u, 0x3Cu, 0x03u, 0x6Cu, 0x03u, 0x88u, 0x03u, 0x98u, 0x2Cu, 0xA8u, 0x2Cu, 0x22u,
        0x2Bu, 0x5Eu, 0x2Au, 0xF6u, 0x2Au, 0x94u, 0x2Au, 0x32u, 0x29u, 0xCAu, 0x29u, 0x68u,
        0x28u, 0x9Eu, 0x28u, 0x3Cu, 0x27u, 0x10u, 0x26u, 0xAEu, 0x26u, 0x46u, 0x25u, 0xE4u,
        0x25u, 0x82u, 0x25u, 0x30u,
    0x04u, 0xE6u, 64u, /* offset 1254 */
        0x00u, 0x20u, 0x00u, 0x30u, 0x00u, 0x48u, 0x00u, 0x5Cu, 0x00u, 0x74u, 0x00u, 0x94u,
        0x00u, 0xC0u, 0x00u, 0xF4u, 0x01u, 0x34u, 0x01u, 0xB0u, 0x02u, 0x3Cu, 0x02u, 0x98u,
        0x02u, 0xE8u, 0x03u, 0x30u, 0x03u, 0x60u, 0x03u, 0x84u, 0x2Cu, 0x8Au, 0x2Bu, 0xC0u,
        0x2Au, 0xF6u, 0x2Au, 0x94u, 0x2Au, 0x32u, 0x29u, 0xCAu, 0x29u, 0x68u, 0x29u, 0x06u,
        0x28u, 0x9Eu, 0x28u, 0x08u, 0x27u, 0x72u, 0x27u, 0x10u, 0x26u, 0xAEu, 0x26u, 0x46u,
        0x25u, 0xE4u, 0x25u, 0x82u,
    0x0Au, 0x76u, 1u, /* offset 2678 */
        0x04u,
    0x0Bu, 0x31u, 1u, /* offset 2865 */
        0x2Fu,
    0x0Au, 0x5Bu, 1u, /* offset 2651 */
        0x36u,
    0x0Bu, 0x30u, 1u, /* offset 2864 */
        0x00u,
    0x0Bu, 0x32u, 1u, /* offset 2866 */
        0x01u,
    0x0Bu, 0x34u, 4u, /* offset 2868 */
        0x0Bu, 0xB8u, 0x03u, 0xE8u,
    0x04u, 0xD8u, 1u, /* offset 1240 */
        0x00u,
    0x11u, 0x4Du, 47u, /* offset 4429 */
        0x01u, 0x00u, 0x08u, 0x10u, 0x18u, 0x20u, 0x28u, 0x38u, 0x48u, 0x60u, 0x80u, 0xB0u,
        0xF0u, 0x15u, 0x16u, 0x18u, 0x1Du, 0x26u, 0x2Fu, 0x42u, 0x52u, 0x67u, 0x7Fu, 0x99u,
        0xB4u, 0x61u, 0x5Du, 0x58u, 0x53u, 0x4Du, 0x46u, 0x3Fu, 0x38u, 0x32u, 0x2Bu, 0x24u,
        0x1Du, 0x17u, 0x15u, 0x13u, 0x13u, 0x4Bu, 0x2Cu, 0x24u, 0x19u, 0x22u, 0x04u,
    0x11u, 0x45u, 2u, /* offset 4421 */
        0x64u, 0x14u,
    0x11u, 0x7Cu, 4u, /* offset 4476 */
        0x0Fu, 0x08u, 0x2Cu, 0x0Au,
};
#endif

/* VAG 1.8T BFB (Audi A4 B7) */
#if HC_PRESET_BFB
/* ITEM {    2u,     4u, 1u } cylinders */
/* ITEM {    3u,     4u, 1u } strokes */
/* ITEM {    4u,     0u, 2u } tdcCylDegX10[0] */
/* ITEM {    6u,  5400u, 2u } tdcCylDegX10[1] */
/* ITEM {    8u,  1800u, 2u } tdcCylDegX10[2] */
/* ITEM {   10u,  3600u, 2u } tdcCylDegX10[3] */
/* ITEM { 3306u,     1u, 1u } firingOrder */
/* ITEM { 2516u,     1u, 1u } cylBank[0] */
/* ITEM { 2517u,     1u, 1u } cylBank[1] */
/* ITEM { 2518u,     1u, 1u } cylBank[2] */
/* ITEM { 2519u,     1u, 1u } cylBank[3] */
/* ITEM {   20u,    60u, 2u } syTeeth */
/* ITEM {   22u,     2u, 1u } syGap */
/* ITEM {   23u,     0u, 1u } trigEdge */
/* ITEM {   24u,    25u, 2u } trigGapRatioX10 */
/* ITEM {   26u,     2u, 1u } trigMinTeeth */
/* ITEM {   27u,   200u, 1u } trigTimeoutMs */
/* ITEM { 2539u,     1u, 1u } trigDecoder */
/* ITEM {   32u,     1u, 1u } camEnable */
/* ITEM { 2538u,     2u, 1u } syncMode */
/* ITEM {   28u,  7500u, 2u } revMax */
/* ITEM {   30u,    80u, 2u } revMin */
/* ITEM { 2551u,    96u, 1u } injPin[0] */
/* ITEM { 2552u,    89u, 1u } injPin[1] */
/* ITEM { 2553u,    97u, 1u } injPin[2] */
/* ITEM { 2554u,    88u, 1u } injPin[3] */
/* ITEM { 2555u,   255u, 1u } injPin[4] */
/* ITEM { 2556u,   255u, 1u } injPin[5] */
/* ITEM { 2557u,   255u, 1u } injPin[6] */
/* ITEM { 2558u,   255u, 1u } injPin[7] */
/* ITEM { 2559u,   255u, 1u } injPin[8] */
/* ITEM { 2560u,   255u, 1u } injPin[9] */
/* ITEM { 2561u,   255u, 1u } injPin[10] */
/* ITEM { 2562u,   255u, 1u } injPin[11] */
/* ITEM { 2563u,   102u, 1u } ignPin[0] */
/* ITEM { 2564u,    95u, 1u } ignPin[1] */
/* ITEM { 2565u,   103u, 1u } ignPin[2] */
/* ITEM { 2566u,    94u, 1u } ignPin[3] */
/* ITEM { 2567u,   255u, 1u } ignPin[4] */
/* ITEM { 2568u,   255u, 1u } ignPin[5] */
/* ITEM { 2569u,   255u, 1u } ignPin[6] */
/* ITEM { 2570u,   255u, 1u } ignPin[7] */
/* ITEM { 2571u,   255u, 1u } ignPin[8] */
/* ITEM { 2572u,   255u, 1u } ignPin[9] */
/* ITEM { 2573u,   255u, 1u } ignPin[10] */
/* ITEM { 2574u,   255u, 1u } ignPin[11] */
/* ITEM {   34u,     0u, 1u } injChannel[0] */
/* ITEM {   35u,     3u, 1u } injChannel[1] */
/* ITEM {   36u,     1u, 1u } injChannel[2] */
/* ITEM {   37u,     2u, 1u } injChannel[3] */
/* ITEM {   42u,     0u, 1u } ignChannel[0] */
/* ITEM {   43u,     3u, 1u } ignChannel[1] */
/* ITEM {   44u,     1u, 1u } ignChannel[2] */
/* ITEM {   45u,     2u, 1u } ignChannel[3] */
/* ITEM { 2548u,    82u, 1u } pinCrank */
/* ITEM { 2549u,    86u, 1u } pinCam1 */
/* ITEM { 2550u,   255u, 1u } pinCam2 */
/* ITEM { 2579u,    92u, 1u } pinTps1 */
/* ITEM { 2580u,    84u, 1u } pinTps2 */
/* ITEM { 2581u,    35u, 1u } pinApp1 */
/* ITEM { 2582u,    34u, 1u } pinApp2 */
/* ITEM { 2575u,   101u, 1u } pinMap */
/* ITEM { 2577u,    93u, 1u } pinClt */
/* ITEM { 2578u,    85u, 1u } pinIat */
/* ITEM { 2536u,     0u, 1u } injStrategy */
/* ITEM { 2537u,     1u, 1u } ignStrategy */
/* ITEM { 2730u,     1u, 1u } injTimingMode */
/* ITEM {   58u,  4400u, 2u } injStartDegX10 */
/* ITEM { 2630u,     1u, 1u } lambda1Source */
/* ITEM { 2631u,     1u, 1u } lambda1Bank */
/* ITEM { 2626u,    15u, 2u } lambda1CylMask */
/* ITEM { 2633u,     0u, 1u } lambda2Source */
/* ITEM { 2591u,    65u, 1u } pinFuelPump */
/* ITEM { 1152u,    28u, 2u } cltSensAx[0] */
/* ITEM { 1154u,    36u, 2u } cltSensAx[1] */
/* ITEM { 1156u,    52u, 2u } cltSensAx[2] */
/* ITEM { 1158u,    68u, 2u } cltSensAx[3] */
/* ITEM { 1160u,    88u, 2u } cltSensAx[4] */
/* ITEM { 1162u,   112u, 2u } cltSensAx[5] */
/* ITEM { 1164u,   148u, 2u } cltSensAx[6] */
/* ITEM { 1166u,   188u, 2u } cltSensAx[7] */
/* ITEM { 1168u,   312u, 2u } cltSensAx[8] */
/* ITEM { 1170u,   392u, 2u } cltSensAx[9] */
/* ITEM { 1172u,   676u, 2u } cltSensAx[10] */
/* ITEM { 1174u,   760u, 2u } cltSensAx[11] */
/* ITEM { 1176u,   828u, 2u } cltSensAx[12] */
/* ITEM { 1178u,   876u, 2u } cltSensAx[13] */
/* ITEM { 1180u,   904u, 2u } cltSensAx[14] */
/* ITEM { 1182u,   920u, 2u } cltSensAx[15] */
/* ITEM { 1184u, 11432u, 2u } cltSensVal[0] */
/* ITEM { 1186u, 11298u, 2u } cltSensVal[1] */
/* ITEM { 1188u, 11102u, 2u } cltSensVal[2] */
/* ITEM { 1190u, 10998u, 2u } cltSensVal[3] */
/* ITEM { 1192u, 10900u, 2u } cltSensVal[4] */
/* ITEM { 1194u, 10802u, 2u } cltSensVal[5] */
/* ITEM { 1196u, 10698u, 2u } cltSensVal[6] */
/* ITEM { 1198u, 10600u, 2u } cltSensVal[7] */
/* ITEM { 1200u, 10398u, 2u } cltSensVal[8] */
/* ITEM { 1202u, 10300u, 2u } cltSensVal[9] */
/* ITEM { 1204u, 10000u, 2u } cltSensVal[10] */
/* ITEM { 1206u,  9902u, 2u } cltSensVal[11] */
/* ITEM { 1208u,  9798u, 2u } cltSensVal[12] */
/* ITEM { 1210u,  9700u, 2u } cltSensVal[13] */
/* ITEM { 1212u,  9602u, 2u } cltSensVal[14] */
/* ITEM { 1214u,  9520u, 2u } cltSensVal[15] */
/* ITEM { 1254u,    32u, 2u } iatSensAx[0] */
/* ITEM { 1256u,    48u, 2u } iatSensAx[1] */
/* ITEM { 1258u,    72u, 2u } iatSensAx[2] */
/* ITEM { 1260u,    92u, 2u } iatSensAx[3] */
/* ITEM { 1262u,   116u, 2u } iatSensAx[4] */
/* ITEM { 1264u,   148u, 2u } iatSensAx[5] */
/* ITEM { 1266u,   192u, 2u } iatSensAx[6] */
/* ITEM { 1268u,   244u, 2u } iatSensAx[7] */
/* ITEM { 1270u,   308u, 2u } iatSensAx[8] */
/* ITEM { 1272u,   432u, 2u } iatSensAx[9] */
/* ITEM { 1274u,   572u, 2u } iatSensAx[10] */
/* ITEM { 1276u,   664u, 2u } iatSensAx[11] */
/* ITEM { 1278u,   744u, 2u } iatSensAx[12] */
/* ITEM { 1280u,   816u, 2u } iatSensAx[13] */
/* ITEM { 1282u,   864u, 2u } iatSensAx[14] */
/* ITEM { 1284u,   900u, 2u } iatSensAx[15] */
/* ITEM { 1286u, 11402u, 2u } iatSensVal[0] */
/* ITEM { 1288u, 11200u, 2u } iatSensVal[1] */
/* ITEM { 1290u, 10998u, 2u } iatSensVal[2] */
/* ITEM { 1292u, 10900u, 2u } iatSensVal[3] */
/* ITEM { 1294u, 10802u, 2u } iatSensVal[4] */
/* ITEM { 1296u, 10698u, 2u } iatSensVal[5] */
/* ITEM { 1298u, 10600u, 2u } iatSensVal[6] */
/* ITEM { 1300u, 10502u, 2u } iatSensVal[7] */
/* ITEM { 1302u, 10398u, 2u } iatSensVal[8] */
/* ITEM { 1304u, 10248u, 2u } iatSensVal[9] */
/* ITEM { 1306u, 10098u, 2u } iatSensVal[10] */
/* ITEM { 1308u, 10000u, 2u } iatSensVal[11] */
/* ITEM { 1310u,  9902u, 2u } iatSensVal[12] */
/* ITEM { 1312u,  9798u, 2u } iatSensVal[13] */
/* ITEM { 1314u,  9700u, 2u } iatSensVal[14] */
/* ITEM { 1316u,  9602u, 2u } iatSensVal[15] */
/* ITEM { 2593u,   104u, 1u } pinBoost */
/* ITEM { 2510u,  1781u, 2u } displacementCc */
/* ITEM { 2638u,   301u, 2u } injFlowCcMin */
/* ITEM { 2640u,   300u, 2u } injRefPressureKpa */
/* ITEM { 3833u,     1u, 1u } injPressMode */
/* ITEM { 3834u,   300u, 2u } fuelRegKpa */
/* ITEM { 1136u,  1405u, 2u } deadtimeVal[0] */
/* ITEM { 1138u,  1395u, 2u } deadtimeVal[1] */
/* ITEM { 1140u,   877u, 2u } deadtimeVal[2] */
/* ITEM { 1142u,   608u, 2u } deadtimeVal[3] */
/* ITEM { 1144u,   527u, 2u } deadtimeVal[4] */
/* ITEM { 1146u,   446u, 2u } deadtimeVal[5] */
/* ITEM { 1148u,   331u, 2u } deadtimeVal[6] */
/* ITEM { 1150u,   331u, 2u } deadtimeVal[7] */
/* ITEM { 1120u,  1000u, 2u } dwellBattVal[0] */
/* ITEM { 1122u,   800u, 2u } dwellBattVal[1] */
/* ITEM { 1124u,   420u, 2u } dwellBattVal[2] */
/* ITEM { 1126u,   320u, 2u } dwellBattVal[3] */
/* ITEM { 1128u,   290u, 2u } dwellBattVal[4] */
/* ITEM { 1130u,   270u, 2u } dwellBattVal[5] */
/* ITEM { 1132u,   240u, 2u } dwellBattVal[6] */
/* ITEM { 1134u,   200u, 2u } dwellBattVal[7] */
/* ITEM { 1104u,   598u, 2u } dwellBattAx[0] */
/* ITEM { 1106u,   803u, 2u } dwellBattAx[1] */
/* ITEM { 1108u,  1000u, 2u } dwellBattAx[2] */
/* ITEM { 1110u,  1197u, 2u } dwellBattAx[3] */
/* ITEM { 1112u,  1302u, 2u } dwellBattAx[4] */
/* ITEM { 1114u,  1401u, 2u } dwellBattAx[5] */
/* ITEM { 1116u,  1598u, 2u } dwellBattAx[6] */
/* ITEM { 1118u,  1795u, 2u } dwellBattAx[7] */
/* ITEM { 2642u,     0u, 2u } crankingDwellMsX100 */
/* ITEM { 1216u,     0u, 2u } mapSensOff */
/* ITEM { 1218u,  2642u, 2u } mapSensGrd */
/* ITEM { 1236u,     1u, 1u } loadSource */
/* ITEM { 3710u,     0u, 1u } fuelModel */
/* ITEM { 3711u,     2u, 1u } pressureRole */
/* ITEM { 3713u,     2u, 1u } ambientSource */
/* ITEM {  640u,   500u, 2u } fuelRpmAx[0] */
/* ITEM {  642u,   950u, 2u } fuelRpmAx[1] */
/* ITEM {  644u,  1400u, 2u } fuelRpmAx[2] */
/* ITEM {  646u,  1850u, 2u } fuelRpmAx[3] */
/* ITEM {  648u,  2300u, 2u } fuelRpmAx[4] */
/* ITEM {  650u,  2750u, 2u } fuelRpmAx[5] */
/* ITEM {  652u,  3200u, 2u } fuelRpmAx[6] */
/* ITEM {  654u,  3650u, 2u } fuelRpmAx[7] */
/* ITEM {  656u,  4100u, 2u } fuelRpmAx[8] */
/* ITEM {  658u,  4550u, 2u } fuelRpmAx[9] */
/* ITEM {  660u,  5000u, 2u } fuelRpmAx[10] */
/* ITEM {  662u,  5450u, 2u } fuelRpmAx[11] */
/* ITEM {  664u,  5900u, 2u } fuelRpmAx[12] */
/* ITEM {  666u,  6350u, 2u } fuelRpmAx[13] */
/* ITEM {  668u,  6800u, 2u } fuelRpmAx[14] */
/* ITEM {  670u,  7250u, 2u } fuelRpmAx[15] */
/* ITEM {  672u,     0u, 2u } fuelLoadAx[0] */
/* ITEM {  674u,    10u, 2u } fuelLoadAx[1] */
/* ITEM {  676u,    20u, 2u } fuelLoadAx[2] */
/* ITEM {  678u,    30u, 2u } fuelLoadAx[3] */
/* ITEM {  680u,    40u, 2u } fuelLoadAx[4] */
/* ITEM {  682u,    55u, 2u } fuelLoadAx[5] */
/* ITEM {  684u,    70u, 2u } fuelLoadAx[6] */
/* ITEM {  686u,   100u, 2u } fuelLoadAx[7] */
/* ITEM {  688u,   130u, 2u } fuelLoadAx[8] */
/* ITEM {  690u,   160u, 2u } fuelLoadAx[9] */
/* ITEM {  692u,   200u, 2u } fuelLoadAx[10] */
/* ITEM {  694u,   250u, 2u } fuelLoadAx[11] */
/* ITEM {  696u,   300u, 2u } fuelLoadAx[12] */
/* ITEM {  698u,   400u, 2u } fuelLoadAx[13] */
/* ITEM {  700u,   500u, 2u } fuelLoadAx[14] */
/* ITEM {  702u,  1000u, 2u } fuelLoadAx[15] */
/* ITEM {  128u,    90u, 2u } veTable[0] */
/* ITEM {  130u,    48u, 2u } veTable[1] */
/* ITEM {  132u,    32u, 2u } veTable[2] */
/* ITEM {  134u,    24u, 2u } veTable[3] */
/* ITEM {  136u,    20u, 2u } veTable[4] */
/* ITEM {  138u,    16u, 2u } veTable[5] */
/* ITEM {  140u,    14u, 2u } veTable[6] */
/* ITEM {  142u,    12u, 2u } veTable[7] */
/* ITEM {  144u,    11u, 2u } veTable[8] */
/* ITEM {  146u,    10u, 2u } veTable[9] */
/* ITEM {  148u,     9u, 2u } veTable[10] */
/* ITEM {  150u,     8u, 2u } veTable[11] */
/* ITEM {  152u,     8u, 2u } veTable[12] */
/* ITEM {  154u,     7u, 2u } veTable[13] */
/* ITEM {  156u,     7u, 2u } veTable[14] */
/* ITEM {  158u,     6u, 2u } veTable[15] */
/* ITEM {  160u,   181u, 2u } veTable[16] */
/* ITEM {  162u,    95u, 2u } veTable[17] */
/* ITEM {  164u,    64u, 2u } veTable[18] */
/* ITEM {  166u,    48u, 2u } veTable[19] */
/* ITEM {  168u,    39u, 2u } veTable[20] */
/* ITEM {  170u,    32u, 2u } veTable[21] */
/* ITEM {  172u,    28u, 2u } veTable[22] */
/* ITEM {  174u,    24u, 2u } veTable[23] */
/* ITEM {  176u,    22u, 2u } veTable[24] */
/* ITEM {  178u,    20u, 2u } veTable[25] */
/* ITEM {  180u,    18u, 2u } veTable[26] */
/* ITEM {  182u,    16u, 2u } veTable[27] */
/* ITEM {  184u,    15u, 2u } veTable[28] */
/* ITEM {  186u,    14u, 2u } veTable[29] */
/* ITEM {  188u,    13u, 2u } veTable[30] */
/* ITEM {  190u,    12u, 2u } veTable[31] */
/* ITEM {  192u,   301u, 2u } veTable[32] */
/* ITEM {  194u,   159u, 2u } veTable[33] */
/* ITEM {  196u,   106u, 2u } veTable[34] */
/* ITEM {  198u,    79u, 2u } veTable[35] */
/* ITEM {  200u,    64u, 2u } veTable[36] */
/* ITEM {  202u,    53u, 2u } veTable[37] */
/* ITEM {  204u,    46u, 2u } veTable[38] */
/* ITEM {  206u,    40u, 2u } veTable[39] */
/* ITEM {  208u,    36u, 2u } veTable[40] */
/* ITEM {  210u,    32u, 2u } veTable[41] */
/* ITEM {  212u,    29u, 2u } veTable[42] */
/* ITEM {  214u,    27u, 2u } veTable[43] */
/* ITEM {  216u,    25u, 2u } veTable[44] */
/* ITEM {  218u,    23u, 2u } veTable[45] */
/* ITEM {  220u,    21u, 2u } veTable[46] */
/* ITEM {  222u,    20u, 2u } veTable[47] */
/* ITEM {  224u,   444u, 2u } veTable[48] */
/* ITEM {  226u,   234u, 2u } veTable[49] */
/* ITEM {  228u,   157u, 2u } veTable[50] */
/* ITEM {  230u,   118u, 2u } veTable[51] */
/* ITEM {  232u,    95u, 2u } veTable[52] */
/* ITEM {  234u,    79u, 2u } veTable[53] */
/* ITEM {  236u,    68u, 2u } veTable[54] */
/* ITEM {  238u,    60u, 2u } veTable[55] */
/* ITEM {  240u,    53u, 2u } veTable[56] */
/* ITEM {  242u,    48u, 2u } veTable[57] */
/* ITEM {  244u,    44u, 2u } veTable[58] */
/* ITEM {  246u,    40u, 2u } veTable[59] */
/* ITEM {  248u,    37u, 2u } veTable[60] */
/* ITEM {  250u,    34u, 2u } veTable[61] */
/* ITEM {  252u,    32u, 2u } veTable[62] */
/* ITEM {  254u,    30u, 2u } veTable[63] */
/* ITEM {  256u,   557u, 2u } veTable[64] */
/* ITEM {  258u,   309u, 2u } veTable[65] */
/* ITEM {  260u,   209u, 2u } veTable[66] */
/* ITEM {  262u,   157u, 2u } veTable[67] */
/* ITEM {  264u,   126u, 2u } veTable[68] */
/* ITEM {  266u,   105u, 2u } veTable[69] */
/* ITEM {  268u,    90u, 2u } veTable[70] */
/* ITEM {  270u,    79u, 2u } veTable[71] */
/* ITEM {  272u,    71u, 2u } veTable[72] */
/* ITEM {  274u,    64u, 2u } veTable[73] */
/* ITEM {  276u,    58u, 2u } veTable[74] */
/* ITEM {  278u,    53u, 2u } veTable[75] */
/* ITEM {  280u,    49u, 2u } veTable[76] */
/* ITEM {  282u,    46u, 2u } veTable[77] */
/* ITEM {  284u,    43u, 2u } veTable[78] */
/* ITEM {  286u,    40u, 2u } veTable[79] */
/* ITEM {  288u,   680u, 2u } veTable[80] */
/* ITEM {  290u,   448u, 2u } veTable[81] */
/* ITEM {  292u,   302u, 2u } veTable[82] */
/* ITEM {  294u,   226u, 2u } veTable[83] */
/* ITEM {  296u,   181u, 2u } veTable[84] */
/* ITEM {  298u,   152u, 2u } veTable[85] */
/* ITEM {  300u,   130u, 2u } veTable[86] */
/* ITEM {  302u,   113u, 2u } veTable[87] */
/* ITEM {  304u,   100u, 2u } veTable[88] */
/* ITEM {  306u,    90u, 2u } veTable[89] */
/* ITEM {  308u,    83u, 2u } veTable[90] */
/* ITEM {  310u,    76u, 2u } veTable[91] */
/* ITEM {  312u,    70u, 2u } veTable[92] */
/* ITEM {  314u,    65u, 2u } veTable[93] */
/* ITEM {  316u,    61u, 2u } veTable[94] */
/* ITEM {  318u,    57u, 2u } veTable[95] */
/* ITEM {  320u,   741u, 2u } veTable[96] */
/* ITEM {  322u,   559u, 2u } veTable[97] */
/* ITEM {  324u,   395u, 2u } veTable[98] */
/* ITEM {  326u,   296u, 2u } veTable[99] */
/* ITEM {  328u,   237u, 2u } veTable[100] */
/* ITEM {  330u,   198u, 2u } veTable[101] */
/* ITEM {  332u,   169u, 2u } veTable[102] */
/* ITEM {  334u,   146u, 2u } veTable[103] */
/* ITEM {  336u,   129u, 2u } veTable[104] */
/* ITEM {  338u,   117u, 2u } veTable[105] */
/* ITEM {  340u,   108u, 2u } veTable[106] */
/* ITEM {  342u,    99u, 2u } veTable[107] */
/* ITEM {  344u,    91u, 2u } veTable[108] */
/* ITEM {  346u,    85u, 2u } veTable[109] */
/* ITEM {  348u,    79u, 2u } veTable[110] */
/* ITEM {  350u,    74u, 2u } veTable[111] */
/* ITEM {  352u,   799u, 2u } veTable[112] */
/* ITEM {  354u,   695u, 2u } veTable[113] */
/* ITEM {  356u,   567u, 2u } veTable[114] */
/* ITEM {  358u,   444u, 2u } veTable[115] */
/* ITEM {  360u,   358u, 2u } veTable[116] */
/* ITEM {  362u,   302u, 2u } veTable[117] */
/* ITEM {  364u,   260u, 2u } veTable[118] */
/* ITEM {  366u,   228u, 2u } veTable[119] */
/* ITEM {  368u,   203u, 2u } veTable[120] */
/* ITEM {  370u,   181u, 2u } veTable[121] */
/* ITEM {  372u,   163u, 2u } veTable[122] */
/* ITEM {  374u,   148u, 2u } veTable[123] */
/* ITEM {  376u,   136u, 2u } veTable[124] */
/* ITEM {  378u,   126u, 2u } veTable[125] */
/* ITEM {  380u,   117u, 2u } veTable[126] */
/* ITEM {  382u,   110u, 2u } veTable[127] */
/* ITEM {  384u,   820u, 2u } veTable[128] */
/* ITEM {  386u,   758u, 2u } veTable[129] */
/* ITEM {  388u,   671u, 2u } veTable[130] */
/* ITEM {  390u,   578u, 2u } veTable[131] */
/* ITEM {  392u,   492u, 2u } veTable[132] */
/* ITEM {  394u,   423u, 2u } veTable[133] */
/* ITEM {  396u,   369u, 2u } veTable[134] */
/* ITEM {  398u,   325u, 2u } veTable[135] */
/* ITEM {  400u,   290u, 2u } veTable[136] */
/* ITEM {  402u,   260u, 2u } veTable[137] */
/* ITEM {  404u,   235u, 2u } veTable[138] */
/* ITEM {  406u,   212u, 2u } veTable[139] */
/* ITEM {  408u,   192u, 2u } veTable[140] */
/* ITEM {  410u,   178u, 2u } veTable[141] */
/* ITEM {  412u,   166u, 2u } veTable[142] */
/* ITEM {  414u,   156u, 2u } veTable[143] */
/* ITEM {  416u,   833u, 2u } veTable[144] */
/* ITEM {  418u,   799u, 2u } veTable[145] */
/* ITEM {  420u,   745u, 2u } veTable[146] */
/* ITEM {  422u,   684u, 2u } veTable[147] */
/* ITEM {  424u,   611u, 2u } veTable[148] */
/* ITEM {  426u,   541u, 2u } veTable[149] */
/* ITEM {  428u,   479u, 2u } veTable[150] */
/* ITEM {  430u,   428u, 2u } veTable[151] */
/* ITEM {  432u,   387u, 2u } veTable[152] */
/* ITEM {  434u,   351u, 2u } veTable[153] */
/* ITEM {  436u,   322u, 2u } veTable[154] */
/* ITEM {  438u,   291u, 2u } veTable[155] */
/* ITEM {  440u,   264u, 2u } veTable[156] */
/* ITEM {  442u,   244u, 2u } veTable[157] */
/* ITEM {  444u,   228u, 2u } veTable[158] */
/* ITEM {  446u,   214u, 2u } veTable[159] */
/* ITEM {  448u,   841u, 2u } veTable[160] */
/* ITEM {  450u,   826u, 2u } veTable[161] */
/* ITEM {  452u,   798u, 2u } veTable[162] */
/* ITEM {  454u,   767u, 2u } veTable[163] */
/* ITEM {  456u,   718u, 2u } veTable[164] */
/* ITEM {  458u,   665u, 2u } veTable[165] */
/* ITEM {  460u,   613u, 2u } veTable[166] */
/* ITEM {  462u,   561u, 2u } veTable[167] */
/* ITEM {  464u,   514u, 2u } veTable[168] */
/* ITEM {  466u,   473u, 2u } veTable[169] */
/* ITEM {  468u,   437u, 2u } veTable[170] */
/* ITEM {  470u,   397u, 2u } veTable[171] */
/* ITEM {  472u,   363u, 2u } veTable[172] */
/* ITEM {  474u,   337u, 2u } veTable[173] */
/* ITEM {  476u,   315u, 2u } veTable[174] */
/* ITEM {  478u,   295u, 2u } veTable[175] */
/* ITEM {  480u,   845u, 2u } veTable[176] */
/* ITEM {  482u,   841u, 2u } veTable[177] */
/* ITEM {  484u,   829u, 2u } veTable[178] */
/* ITEM {  486u,   819u, 2u } veTable[179] */
/* ITEM {  488u,   796u, 2u } veTable[180] */
/* ITEM {  490u,   773u, 2u } veTable[181] */
/* ITEM {  492u,   750u, 2u } veTable[182] */
/* ITEM {  494u,   715u, 2u } veTable[183] */
/* ITEM {  496u,   678u, 2u } veTable[184] */
/* ITEM {  498u,   640u, 2u } veTable[185] */
/* ITEM {  500u,   596u, 2u } veTable[186] */
/* ITEM {  502u,   551u, 2u } veTable[187] */
/* ITEM {  504u,   509u, 2u } veTable[188] */
/* ITEM {  506u,   474u, 2u } veTable[189] */
/* ITEM {  508u,   443u, 2u } veTable[190] */
/* ITEM {  510u,   416u, 2u } veTable[191] */
/* ITEM {  512u,   847u, 2u } veTable[192] */
/* ITEM {  514u,   846u, 2u } veTable[193] */
/* ITEM {  516u,   840u, 2u } veTable[194] */
/* ITEM {  518u,   838u, 2u } veTable[195] */
/* ITEM {  520u,   825u, 2u } veTable[196] */
/* ITEM {  522u,   814u, 2u } veTable[197] */
/* ITEM {  524u,   804u, 2u } veTable[198] */
/* ITEM {  526u,   778u, 2u } veTable[199] */
/* ITEM {  528u,   752u, 2u } veTable[200] */
/* ITEM {  530u,   732u, 2u } veTable[201] */
/* ITEM {  532u,   708u, 2u } veTable[202] */
/* ITEM {  534u,   669u, 2u } veTable[203] */
/* ITEM {  536u,   632u, 2u } veTable[204] */
/* ITEM {  538u,   599u, 2u } veTable[205] */
/* ITEM {  540u,   569u, 2u } veTable[206] */
/* ITEM {  542u,   540u, 2u } veTable[207] */
/* ITEM {  544u,   848u, 2u } veTable[208] */
/* ITEM {  546u,   852u, 2u } veTable[209] */
/* ITEM {  548u,   851u, 2u } veTable[210] */
/* ITEM {  550u,   857u, 2u } veTable[211] */
/* ITEM {  552u,   856u, 2u } veTable[212] */
/* ITEM {  554u,   860u, 2u } veTable[213] */
/* ITEM {  556u,   868u, 2u } veTable[214] */
/* ITEM {  558u,   859u, 2u } veTable[215] */
/* ITEM {  560u,   851u, 2u } veTable[216] */
/* ITEM {  562u,   854u, 2u } veTable[217] */
/* ITEM {  564u,   854u, 2u } veTable[218] */
/* ITEM {  566u,   826u, 2u } veTable[219] */
/* ITEM {  568u,   798u, 2u } veTable[220] */
/* ITEM {  570u,   776u, 2u } veTable[221] */
/* ITEM {  572u,   755u, 2u } veTable[222] */
/* ITEM {  574u,   734u, 2u } veTable[223] */
/* ITEM {  576u,   849u, 2u } veTable[224] */
/* ITEM {  578u,   853u, 2u } veTable[225] */
/* ITEM {  580u,   854u, 2u } veTable[226] */
/* ITEM {  582u,   863u, 2u } veTable[227] */
/* ITEM {  584u,   864u, 2u } veTable[228] */
/* ITEM {  586u,   872u, 2u } veTable[229] */
/* ITEM {  588u,   885u, 2u } veTable[230] */
/* ITEM {  590u,   881u, 2u } veTable[231] */
/* ITEM {  592u,   879u, 2u } veTable[232] */
/* ITEM {  594u,   891u, 2u } veTable[233] */
/* ITEM {  596u,   899u, 2u } veTable[234] */
/* ITEM {  598u,   876u, 2u } veTable[235] */
/* ITEM {  600u,   853u, 2u } veTable[236] */
/* ITEM {  602u,   836u, 2u } veTable[237] */
/* ITEM {  604u,   822u, 2u } veTable[238] */
/* ITEM {  606u,   806u, 2u } veTable[239] */
/* ITEM {  608u,   850u, 2u } veTable[240] */
/* ITEM {  610u,   856u, 2u } veTable[241] */
/* ITEM {  612u,   858u, 2u } veTable[242] */
/* ITEM {  614u,   869u, 2u } veTable[243] */
/* ITEM {  616u,   874u, 2u } veTable[244] */
/* ITEM {  618u,   888u, 2u } veTable[245] */
/* ITEM {  620u,   909u, 2u } veTable[246] */
/* ITEM {  622u,   912u, 2u } veTable[247] */
/* ITEM {  624u,   919u, 2u } veTable[248] */
/* ITEM {  626u,   943u, 2u } veTable[249] */
/* ITEM {  628u,   967u, 2u } veTable[250] */
/* ITEM {  630u,   952u, 2u } veTable[251] */
/* ITEM {  632u,   938u, 2u } veTable[252] */
/* ITEM {  634u,   932u, 2u } veTable[253] */
/* ITEM {  636u,   929u, 2u } veTable[254] */
/* ITEM {  638u,   926u, 2u } veTable[255] */
/* ITEM { 1240u,     0u, 1u } dbwEnable */
/* ITEM { 2636u,  1470u, 2u } stoichAfrX100 */
/* ITEM { 1242u,  5120u, 2u } dbwKp */
/* ITEM { 1244u, 47000u, 2u } dbwKi */
/* ITEM { 1322u, 17600u, 2u } dbwKd */
/* ITEM { 1332u,     0u, 2u } dbwBiasAx[0] */
/* ITEM { 1334u,    10u, 2u } dbwBiasAx[1] */
/* ITEM { 1336u,    50u, 2u } dbwBiasAx[2] */
/* ITEM { 1338u,    70u, 2u } dbwBiasAx[3] */
/* ITEM { 1340u,   140u, 2u } dbwBiasAx[4] */
/* ITEM { 1342u,   650u, 2u } dbwBiasAx[5] */
/* ITEM { 1344u,   660u, 2u } dbwBiasAx[6] */
/* ITEM { 1346u,  1000u, 2u } dbwBiasAx[7] */
/* ITEM { 1348u,   850u, 2u } dbwBiasVal[0] */
/* ITEM { 1350u,   850u, 2u } dbwBiasVal[1] */
/* ITEM { 1352u,   900u, 2u } dbwBiasVal[2] */
/* ITEM { 1354u,  1000u, 2u } dbwBiasVal[3] */
/* ITEM { 1356u,  1190u, 2u } dbwBiasVal[4] */
/* ITEM { 1358u,  1200u, 2u } dbwBiasVal[5] */
/* ITEM { 1360u,  1260u, 2u } dbwBiasVal[6] */
/* ITEM { 1362u,  1280u, 2u } dbwBiasVal[7] */
/* ITEM { 2620u,     1u, 1u } tpsCorrelation */
/* ITEM { 2621u,     1u, 1u } appCorrelation */
/* ITEM {   72u,     1u, 1u } trigSource */
/* ITEM { 2680u,     1u, 1u } fuelPumpMode */
/* ITEM { 2540u, 64756u, 2u } trigAngleX10 = -780 */
/* ITEM {  704u,   500u, 2u } ignRpmAx[0] */
/* ITEM {  706u,   800u, 2u } ignRpmAx[1] */
/* ITEM {  708u,  1000u, 2u } ignRpmAx[2] */
/* ITEM {  710u,  1250u, 2u } ignRpmAx[3] */
/* ITEM {  712u,  1500u, 2u } ignRpmAx[4] */
/* ITEM {  714u,  1750u, 2u } ignRpmAx[5] */
/* ITEM {  716u,  2000u, 2u } ignRpmAx[6] */
/* ITEM {  718u,  2500u, 2u } ignRpmAx[7] */
/* ITEM {  720u,  3000u, 2u } ignRpmAx[8] */
/* ITEM {  722u,  3500u, 2u } ignRpmAx[9] */
/* ITEM {  724u,  4000u, 2u } ignRpmAx[10] */
/* ITEM {  726u,  4500u, 2u } ignRpmAx[11] */
/* ITEM {  728u,  5000u, 2u } ignRpmAx[12] */
/* ITEM {  730u,  5500u, 2u } ignRpmAx[13] */
/* ITEM {  732u,  6000u, 2u } ignRpmAx[14] */
/* ITEM {  734u,  6800u, 2u } ignRpmAx[15] */
/* ITEM { 3308u,     3u, 1u } ignLoadMode */
/* ITEM {  736u,   100u, 2u } ignLoadAx[0] */
/* ITEM {  738u,   150u, 2u } ignLoadAx[1] */
/* ITEM {  740u,   200u, 2u } ignLoadAx[2] */
/* ITEM {  742u,   270u, 2u } ignLoadAx[3] */
/* ITEM {  744u,   350u, 2u } ignLoadAx[4] */
/* ITEM {  746u,   450u, 2u } ignLoadAx[5] */
/* ITEM {  748u,   550u, 2u } ignLoadAx[6] */
/* ITEM {  750u,   650u, 2u } ignLoadAx[7] */
/* ITEM {  752u,   800u, 2u } ignLoadAx[8] */
/* ITEM {  754u,   900u, 2u } ignLoadAx[9] */
/* ITEM {  756u,  1000u, 2u } ignLoadAx[10] */
/* ITEM {  758u,  1100u, 2u } ignLoadAx[11] */
/* ITEM {  760u,  1200u, 2u } ignLoadAx[12] */
/* ITEM {  762u,  1300u, 2u } ignLoadAx[13] */
/* ITEM {  764u,  1400u, 2u } ignLoadAx[14] */
/* ITEM {  766u,  1600u, 2u } ignLoadAx[15] */
/* ITEM { 3310u,   500u, 2u } lambdaRpmAx[0] */
/* ITEM { 3312u,   950u, 2u } lambdaRpmAx[1] */
/* ITEM { 3314u,  1400u, 2u } lambdaRpmAx[2] */
/* ITEM { 3316u,  1850u, 2u } lambdaRpmAx[3] */
/* ITEM { 3318u,  2300u, 2u } lambdaRpmAx[4] */
/* ITEM { 3320u,  2750u, 2u } lambdaRpmAx[5] */
/* ITEM { 3322u,  3200u, 2u } lambdaRpmAx[6] */
/* ITEM { 3324u,  3650u, 2u } lambdaRpmAx[7] */
/* ITEM { 3326u,  4100u, 2u } lambdaRpmAx[8] */
/* ITEM { 3328u,  4550u, 2u } lambdaRpmAx[9] */
/* ITEM { 3330u,  5000u, 2u } lambdaRpmAx[10] */
/* ITEM { 3332u,  5450u, 2u } lambdaRpmAx[11] */
/* ITEM { 3334u,  5900u, 2u } lambdaRpmAx[12] */
/* ITEM { 3336u,  6350u, 2u } lambdaRpmAx[13] */
/* ITEM { 3338u,  6800u, 2u } lambdaRpmAx[14] */
/* ITEM { 3340u,  7250u, 2u } lambdaRpmAx[15] */
/* ITEM { 3342u,     0u, 2u } lambdaLoadAx[0] */
/* ITEM { 3344u,    10u, 2u } lambdaLoadAx[1] */
/* ITEM { 3346u,    20u, 2u } lambdaLoadAx[2] */
/* ITEM { 3348u,    30u, 2u } lambdaLoadAx[3] */
/* ITEM { 3350u,    40u, 2u } lambdaLoadAx[4] */
/* ITEM { 3352u,    55u, 2u } lambdaLoadAx[5] */
/* ITEM { 3354u,    70u, 2u } lambdaLoadAx[6] */
/* ITEM { 3356u,   100u, 2u } lambdaLoadAx[7] */
/* ITEM { 3358u,   130u, 2u } lambdaLoadAx[8] */
/* ITEM { 3360u,   160u, 2u } lambdaLoadAx[9] */
/* ITEM { 3362u,   200u, 2u } lambdaLoadAx[10] */
/* ITEM { 3364u,   250u, 2u } lambdaLoadAx[11] */
/* ITEM { 3366u,   300u, 2u } lambdaLoadAx[12] */
/* ITEM { 3368u,   400u, 2u } lambdaLoadAx[13] */
/* ITEM { 3370u,   500u, 2u } lambdaLoadAx[14] */
/* ITEM { 3372u,  1000u, 2u } lambdaLoadAx[15] */
/* ITEM { 3390u,     0u, 2u } mapEstTpsAx[0] */
/* ITEM { 3392u,    50u, 2u } mapEstTpsAx[1] */
/* ITEM { 3394u,   100u, 2u } mapEstTpsAx[2] */
/* ITEM { 3396u,   200u, 2u } mapEstTpsAx[3] */
/* ITEM { 3398u,   400u, 2u } mapEstTpsAx[4] */
/* ITEM { 3400u,   600u, 2u } mapEstTpsAx[5] */
/* ITEM { 3402u,   800u, 2u } mapEstTpsAx[6] */
/* ITEM { 3404u,  1000u, 2u } mapEstTpsAx[7] */
/* ITEM { 3374u,   800u, 2u } mapEstRpmAx[0] */
/* ITEM { 3376u,  1500u, 2u } mapEstRpmAx[1] */
/* ITEM { 3378u,  2000u, 2u } mapEstRpmAx[2] */
/* ITEM { 3380u,  2500u, 2u } mapEstRpmAx[3] */
/* ITEM { 3382u,  3000u, 2u } mapEstRpmAx[4] */
/* ITEM { 3384u,  4000u, 2u } mapEstRpmAx[5] */
/* ITEM { 3386u,  5000u, 2u } mapEstRpmAx[6] */
/* ITEM { 3388u,  6500u, 2u } mapEstRpmAx[7] */
/* ITEM { 3406u,   100u, 1u } mapEstimate[0] */
/* ITEM { 3407u,   100u, 1u } mapEstimate[1] */
/* ITEM { 3408u,   100u, 1u } mapEstimate[2] */
/* ITEM { 3409u,   100u, 1u } mapEstimate[3] */
/* ITEM { 3410u,   100u, 1u } mapEstimate[4] */
/* ITEM { 3411u,   100u, 1u } mapEstimate[5] */
/* ITEM { 3412u,   100u, 1u } mapEstimate[6] */
/* ITEM { 3413u,   100u, 1u } mapEstimate[7] */
/* ITEM { 3414u,   100u, 1u } mapEstimate[8] */
/* ITEM { 3415u,   100u, 1u } mapEstimate[9] */
/* ITEM { 3416u,   100u, 1u } mapEstimate[10] */
/* ITEM { 3417u,   100u, 1u } mapEstimate[11] */
/* ITEM { 3418u,   100u, 1u } mapEstimate[12] */
/* ITEM { 3419u,   100u, 1u } mapEstimate[13] */
/* ITEM { 3420u,   100u, 1u } mapEstimate[14] */
/* ITEM { 3421u,   100u, 1u } mapEstimate[15] */
/* ITEM { 3422u,   100u, 1u } mapEstimate[16] */
/* ITEM { 3423u,   100u, 1u } mapEstimate[17] */
/* ITEM { 3424u,   100u, 1u } mapEstimate[18] */
/* ITEM { 3425u,   100u, 1u } mapEstimate[19] */
/* ITEM { 3426u,   100u, 1u } mapEstimate[20] */
/* ITEM { 3427u,   100u, 1u } mapEstimate[21] */
/* ITEM { 3428u,   100u, 1u } mapEstimate[22] */
/* ITEM { 3429u,   100u, 1u } mapEstimate[23] */
/* ITEM { 3430u,   100u, 1u } mapEstimate[24] */
/* ITEM { 3431u,   100u, 1u } mapEstimate[25] */
/* ITEM { 3432u,   100u, 1u } mapEstimate[26] */
/* ITEM { 3433u,   100u, 1u } mapEstimate[27] */
/* ITEM { 3434u,   100u, 1u } mapEstimate[28] */
/* ITEM { 3435u,   100u, 1u } mapEstimate[29] */
/* ITEM { 3436u,   100u, 1u } mapEstimate[30] */
/* ITEM { 3437u,   100u, 1u } mapEstimate[31] */
/* ITEM { 3438u,   100u, 1u } mapEstimate[32] */
/* ITEM { 3439u,   100u, 1u } mapEstimate[33] */
/* ITEM { 3440u,   100u, 1u } mapEstimate[34] */
/* ITEM { 3441u,   100u, 1u } mapEstimate[35] */
/* ITEM { 3442u,   100u, 1u } mapEstimate[36] */
/* ITEM { 3443u,   100u, 1u } mapEstimate[37] */
/* ITEM { 3444u,   100u, 1u } mapEstimate[38] */
/* ITEM { 3445u,   100u, 1u } mapEstimate[39] */
/* ITEM { 3446u,   100u, 1u } mapEstimate[40] */
/* ITEM { 3447u,   100u, 1u } mapEstimate[41] */
/* ITEM { 3448u,   105u, 1u } mapEstimate[42] */
/* ITEM { 3449u,   115u, 1u } mapEstimate[43] */
/* ITEM { 3450u,   125u, 1u } mapEstimate[44] */
/* ITEM { 3451u,   125u, 1u } mapEstimate[45] */
/* ITEM { 3452u,   120u, 1u } mapEstimate[46] */
/* ITEM { 3453u,   115u, 1u } mapEstimate[47] */
/* ITEM { 3454u,   100u, 1u } mapEstimate[48] */
/* ITEM { 3455u,   100u, 1u } mapEstimate[49] */
/* ITEM { 3456u,   110u, 1u } mapEstimate[50] */
/* ITEM { 3457u,   125u, 1u } mapEstimate[51] */
/* ITEM { 3458u,   140u, 1u } mapEstimate[52] */
/* ITEM { 3459u,   140u, 1u } mapEstimate[53] */
/* ITEM { 3460u,   135u, 1u } mapEstimate[54] */
/* ITEM { 3461u,   125u, 1u } mapEstimate[55] */
/* ITEM { 3462u,   100u, 1u } mapEstimate[56] */
/* ITEM { 3463u,   105u, 1u } mapEstimate[57] */
/* ITEM { 3464u,   115u, 1u } mapEstimate[58] */
/* ITEM { 3465u,   135u, 1u } mapEstimate[59] */
/* ITEM { 3466u,   150u, 1u } mapEstimate[60] */
/* ITEM { 3467u,   150u, 1u } mapEstimate[61] */
/* ITEM { 3468u,   145u, 1u } mapEstimate[62] */
/* ITEM { 3469u,   135u, 1u } mapEstimate[63] */
/* ITEM { 3493u,     0u, 1u } stftEnable */
/* ITEM { 3506u,    10u, 1u } stftMaxAdd[0] */
/* ITEM { 3507u,     0u, 1u } stftMaxAdd[1] */
/* ITEM { 3508u,     5u, 1u } stftMaxAdd[2] */
/* ITEM { 3509u,    10u, 1u } stftMaxAdd[3] */
/* ITEM { 3510u,    10u, 1u } stftMaxRemove[0] */
/* ITEM { 3511u,     0u, 1u } stftMaxRemove[1] */
/* ITEM { 3512u,     0u, 1u } stftMaxRemove[2] */
/* ITEM { 3513u,    10u, 1u } stftMaxRemove[3] */
/* ITEM { 3500u,     2u, 1u } stftOverrunLoad */
/* ITEM { 3501u,    40u, 1u } stftPowerLoad */
/* ITEM { 2418u,  2000u, 2u } overrunRpm */
/* ITEM { 2422u,  1600u, 2u } overrunResume */
/* ITEM { 2420u,    20u, 2u } overrunTpsX10 */
/* ITEM { 2670u, 11150u, 2u } cltMaxDegX10 */
/* ITEM { 2426u,     1u, 1u } idleEnable */
/* ITEM { 2476u,    75u, 2u } idleBaseVal[0] */
/* ITEM { 2478u,    68u, 2u } idleBaseVal[1] */
/* ITEM { 2480u,    52u, 2u } idleBaseVal[2] */
/* ITEM { 2482u,    37u, 2u } idleBaseVal[3] */
/* ITEM { 2484u,    30u, 2u } idleBaseVal[4] */
/* ITEM { 2486u,    26u, 2u } idleBaseVal[5] */
/* ITEM { 2488u,    26u, 2u } idleBaseVal[6] */
/* ITEM { 2490u,    26u, 2u } idleBaseVal[7] */
/* ITEM { 2498u,   300u, 2u } idleRpmBand */
/* ITEM { 2496u,    20u, 2u } idleRangeX10 */
/* ITEM { 2492u,     3u, 2u } idleKp */
/* ITEM { 2494u,     2u, 2u } idleKi */
/* ITEM { 2710u,    20u, 2u } idlePedalX10 */
/* ITEM { 2712u,  1000u, 2u } idleStartMs */
/* ITEM { 3838u,    64u, 1u } ignMap[0] */
/* ITEM { 3839u,    64u, 1u } ignMap[1] */
/* ITEM { 3840u,    64u, 1u } ignMap[2] */
/* ITEM { 3841u,    64u, 1u } ignMap[3] */
/* ITEM { 3842u,    66u, 1u } ignMap[4] */
/* ITEM { 3843u,    72u, 1u } ignMap[5] */
/* ITEM { 3844u,    80u, 1u } ignMap[6] */
/* ITEM { 3845u,    95u, 1u } ignMap[7] */
/* ITEM { 3846u,    97u, 1u } ignMap[8] */
/* ITEM { 3847u,    97u, 1u } ignMap[9] */
/* ITEM { 3848u,    96u, 1u } ignMap[10] */
/* ITEM { 3849u,    96u, 1u } ignMap[11] */
/* ITEM { 3850u,   100u, 1u } ignMap[12] */
/* ITEM { 3851u,   107u, 1u } ignMap[13] */
/* ITEM { 3852u,   114u, 1u } ignMap[14] */
/* ITEM { 3853u,   120u, 1u } ignMap[15] */
/* ITEM { 3854u,    64u, 1u } ignMap[16] */
/* ITEM { 3855u,    64u, 1u } ignMap[17] */
/* ITEM { 3856u,    64u, 1u } ignMap[18] */
/* ITEM { 3857u,    64u, 1u } ignMap[19] */
/* ITEM { 3858u,    66u, 1u } ignMap[20] */
/* ITEM { 3859u,    72u, 1u } ignMap[21] */
/* ITEM { 3860u,    80u, 1u } ignMap[22] */
/* ITEM { 3861u,    95u, 1u } ignMap[23] */
/* ITEM { 3862u,    97u, 1u } ignMap[24] */
/* ITEM { 3863u,    97u, 1u } ignMap[25] */
/* ITEM { 3864u,    96u, 1u } ignMap[26] */
/* ITEM { 3865u,    96u, 1u } ignMap[27] */
/* ITEM { 3866u,   100u, 1u } ignMap[28] */
/* ITEM { 3867u,   107u, 1u } ignMap[29] */
/* ITEM { 3868u,   114u, 1u } ignMap[30] */
/* ITEM { 3869u,   120u, 1u } ignMap[31] */
/* ITEM { 3870u,    64u, 1u } ignMap[32] */
/* ITEM { 3871u,    64u, 1u } ignMap[33] */
/* ITEM { 3872u,    64u, 1u } ignMap[34] */
/* ITEM { 3873u,    64u, 1u } ignMap[35] */
/* ITEM { 3874u,    66u, 1u } ignMap[36] */
/* ITEM { 3875u,    72u, 1u } ignMap[37] */
/* ITEM { 3876u,    80u, 1u } ignMap[38] */
/* ITEM { 3877u,   115u, 1u } ignMap[39] */
/* ITEM { 3878u,   123u, 1u } ignMap[40] */
/* ITEM { 3879u,   124u, 1u } ignMap[41] */
/* ITEM { 3880u,   126u, 1u } ignMap[42] */
/* ITEM { 3881u,   119u, 1u } ignMap[43] */
/* ITEM { 3882u,   117u, 1u } ignMap[44] */
/* ITEM { 3883u,   116u, 1u } ignMap[45] */
/* ITEM { 3884u,   119u, 1u } ignMap[46] */
/* ITEM { 3885u,   122u, 1u } ignMap[47] */
/* ITEM { 3886u,    61u, 1u } ignMap[48] */
/* ITEM { 3887u,    64u, 1u } ignMap[49] */
/* ITEM { 3888u,    64u, 1u } ignMap[50] */
/* ITEM { 3889u,    64u, 1u } ignMap[51] */
/* ITEM { 3890u,    66u, 1u } ignMap[52] */
/* ITEM { 3891u,    72u, 1u } ignMap[53] */
/* ITEM { 3892u,    80u, 1u } ignMap[54] */
/* ITEM { 3893u,   112u, 1u } ignMap[55] */
/* ITEM { 3894u,   119u, 1u } ignMap[56] */
/* ITEM { 3895u,   121u, 1u } ignMap[57] */
/* ITEM { 3896u,   122u, 1u } ignMap[58] */
/* ITEM { 3897u,   118u, 1u } ignMap[59] */
/* ITEM { 3898u,   115u, 1u } ignMap[60] */
/* ITEM { 3899u,   114u, 1u } ignMap[61] */
/* ITEM { 3900u,   117u, 1u } ignMap[62] */
/* ITEM { 3901u,   121u, 1u } ignMap[63] */
/* ITEM { 3902u,    54u, 1u } ignMap[64] */
/* ITEM { 3903u,    64u, 1u } ignMap[65] */
/* ITEM { 3904u,    64u, 1u } ignMap[66] */
/* ITEM { 3905u,    64u, 1u } ignMap[67] */
/* ITEM { 3906u,    66u, 1u } ignMap[68] */
/* ITEM { 3907u,    72u, 1u } ignMap[69] */
/* ITEM { 3908u,    80u, 1u } ignMap[70] */
/* ITEM { 3909u,   107u, 1u } ignMap[71] */
/* ITEM { 3910u,   114u, 1u } ignMap[72] */
/* ITEM { 3911u,   115u, 1u } ignMap[73] */
/* ITEM { 3912u,   117u, 1u } ignMap[74] */
/* ITEM { 3913u,   115u, 1u } ignMap[75] */
/* ITEM { 3914u,   111u, 1u } ignMap[76] */
/* ITEM { 3915u,   111u, 1u } ignMap[77] */
/* ITEM { 3916u,   115u, 1u } ignMap[78] */
/* ITEM { 3917u,   120u, 1u } ignMap[79] */
/* ITEM { 3918u,    49u, 1u } ignMap[80] */
/* ITEM { 3919u,    70u, 1u } ignMap[81] */
/* ITEM { 3920u,    79u, 1u } ignMap[82] */
/* ITEM { 3921u,    85u, 1u } ignMap[83] */
/* ITEM { 3922u,    87u, 1u } ignMap[84] */
/* ITEM { 3923u,    92u, 1u } ignMap[85] */
/* ITEM { 3924u,    94u, 1u } ignMap[86] */
/* ITEM { 3925u,   102u, 1u } ignMap[87] */
/* ITEM { 3926u,   108u, 1u } ignMap[88] */
/* ITEM { 3927u,   109u, 1u } ignMap[89] */
/* ITEM { 3928u,   111u, 1u } ignMap[90] */
/* ITEM { 3929u,   109u, 1u } ignMap[91] */
/* ITEM { 3930u,   106u, 1u } ignMap[92] */
/* ITEM { 3931u,   106u, 1u } ignMap[93] */
/* ITEM { 3932u,   110u, 1u } ignMap[94] */
/* ITEM { 3933u,   115u, 1u } ignMap[95] */
/* ITEM { 3934u,    44u, 1u } ignMap[96] */
/* ITEM { 3935u,    62u, 1u } ignMap[97] */
/* ITEM { 3936u,    71u, 1u } ignMap[98] */
/* ITEM { 3937u,    77u, 1u } ignMap[99] */
/* ITEM { 3938u,    80u, 1u } ignMap[100] */
/* ITEM { 3939u,    84u, 1u } ignMap[101] */
/* ITEM { 3940u,    88u, 1u } ignMap[102] */
/* ITEM { 3941u,    97u, 1u } ignMap[103] */
/* ITEM { 3942u,   102u, 1u } ignMap[104] */
/* ITEM { 3943u,   104u, 1u } ignMap[105] */
/* ITEM { 3944u,   106u, 1u } ignMap[106] */
/* ITEM { 3945u,   104u, 1u } ignMap[107] */
/* ITEM { 3946u,   102u, 1u } ignMap[108] */
/* ITEM { 3947u,   102u, 1u } ignMap[109] */
/* ITEM { 3948u,   106u, 1u } ignMap[110] */
/* ITEM { 3949u,   110u, 1u } ignMap[111] */
/* ITEM { 3950u,    40u, 1u } ignMap[112] */
/* ITEM { 3951u,    53u, 1u } ignMap[113] */
/* ITEM { 3952u,    60u, 1u } ignMap[114] */
/* ITEM { 3953u,    69u, 1u } ignMap[115] */
/* ITEM { 3954u,    73u, 1u } ignMap[116] */
/* ITEM { 3955u,    77u, 1u } ignMap[117] */
/* ITEM { 3956u,    81u, 1u } ignMap[118] */
/* ITEM { 3957u,    92u, 1u } ignMap[119] */
/* ITEM { 3958u,    97u, 1u } ignMap[120] */
/* ITEM { 3959u,   100u, 1u } ignMap[121] */
/* ITEM { 3960u,   102u, 1u } ignMap[122] */
/* ITEM { 3961u,   100u, 1u } ignMap[123] */
/* ITEM { 3962u,    99u, 1u } ignMap[124] */
/* ITEM { 3963u,    99u, 1u } ignMap[125] */
/* ITEM { 3964u,   103u, 1u } ignMap[126] */
/* ITEM { 3965u,   106u, 1u } ignMap[127] */
/* ITEM { 3966u,    40u, 1u } ignMap[128] */
/* ITEM { 3967u,    45u, 1u } ignMap[129] */
/* ITEM { 3968u,    49u, 1u } ignMap[130] */
/* ITEM { 3969u,    57u, 1u } ignMap[131] */
/* ITEM { 3970u,    61u, 1u } ignMap[132] */
/* ITEM { 3971u,    66u, 1u } ignMap[133] */
/* ITEM { 3972u,    69u, 1u } ignMap[134] */
/* ITEM { 3973u,    83u, 1u } ignMap[135] */
/* ITEM { 3974u,    88u, 1u } ignMap[136] */
/* ITEM { 3975u,    92u, 1u } ignMap[137] */
/* ITEM { 3976u,    94u, 1u } ignMap[138] */
/* ITEM { 3977u,    94u, 1u } ignMap[139] */
/* ITEM { 3978u,    91u, 1u } ignMap[140] */
/* ITEM { 3979u,    93u, 1u } ignMap[141] */
/* ITEM { 3980u,    99u, 1u } ignMap[142] */
/* ITEM { 3981u,   102u, 1u } ignMap[143] */
/* ITEM { 3982u,    40u, 1u } ignMap[144] */
/* ITEM { 3983u,    41u, 1u } ignMap[145] */
/* ITEM { 3984u,    44u, 1u } ignMap[146] */
/* ITEM { 3985u,    49u, 1u } ignMap[147] */
/* ITEM { 3986u,    55u, 1u } ignMap[148] */
/* ITEM { 3987u,    59u, 1u } ignMap[149] */
/* ITEM { 3988u,    62u, 1u } ignMap[150] */
/* ITEM { 3989u,    74u, 1u } ignMap[151] */
/* ITEM { 3990u,    82u, 1u } ignMap[152] */
/* ITEM { 3991u,    88u, 1u } ignMap[153] */
/* ITEM { 3992u,    88u, 1u } ignMap[154] */
/* ITEM { 3993u,    88u, 1u } ignMap[155] */
/* ITEM { 3994u,    86u, 1u } ignMap[156] */
/* ITEM { 3995u,    90u, 1u } ignMap[157] */
/* ITEM { 3996u,    96u, 1u } ignMap[158] */
/* ITEM { 3997u,    98u, 1u } ignMap[159] */
/* ITEM { 3998u,    40u, 1u } ignMap[160] */
/* ITEM { 3999u,    40u, 1u } ignMap[161] */
/* ITEM { 4000u,    42u, 1u } ignMap[162] */
/* ITEM { 4001u,    46u, 1u } ignMap[163] */
/* ITEM { 4002u,    50u, 1u } ignMap[164] */
/* ITEM { 4003u,    54u, 1u } ignMap[165] */
/* ITEM { 4004u,    57u, 1u } ignMap[166] */
/* ITEM { 4005u,    68u, 1u } ignMap[167] */
/* ITEM { 4006u,    76u, 1u } ignMap[168] */
/* ITEM { 4007u,    81u, 1u } ignMap[169] */
/* ITEM { 4008u,    79u, 1u } ignMap[170] */
/* ITEM { 4009u,    81u, 1u } ignMap[171] */
/* ITEM { 4010u,    82u, 1u } ignMap[172] */
/* ITEM { 4011u,    85u, 1u } ignMap[173] */
/* ITEM { 4012u,    90u, 1u } ignMap[174] */
/* ITEM { 4013u,    93u, 1u } ignMap[175] */
/* ITEM { 4014u,    40u, 1u } ignMap[176] */
/* ITEM { 4015u,    40u, 1u } ignMap[177] */
/* ITEM { 4016u,    40u, 1u } ignMap[178] */
/* ITEM { 4017u,    40u, 1u } ignMap[179] */
/* ITEM { 4018u,    43u, 1u } ignMap[180] */
/* ITEM { 4019u,    45u, 1u } ignMap[181] */
/* ITEM { 4020u,    48u, 1u } ignMap[182] */
/* ITEM { 4021u,    61u, 1u } ignMap[183] */
/* ITEM { 4022u,    66u, 1u } ignMap[184] */
/* ITEM { 4023u,    70u, 1u } ignMap[185] */
/* ITEM { 4024u,    69u, 1u } ignMap[186] */
/* ITEM { 4025u,    71u, 1u } ignMap[187] */
/* ITEM { 4026u,    72u, 1u } ignMap[188] */
/* ITEM { 4027u,    76u, 1u } ignMap[189] */
/* ITEM { 4028u,    81u, 1u } ignMap[190] */
/* ITEM { 4029u,    83u, 1u } ignMap[191] */
/* ITEM { 4030u,    40u, 1u } ignMap[192] */
/* ITEM { 4031u,    40u, 1u } ignMap[193] */
/* ITEM { 4032u,    40u, 1u } ignMap[194] */
/* ITEM { 4033u,    40u, 1u } ignMap[195] */
/* ITEM { 4034u,    40u, 1u } ignMap[196] */
/* ITEM { 4035u,    42u, 1u } ignMap[197] */
/* ITEM { 4036u,    44u, 1u } ignMap[198] */
/* ITEM { 4037u,    56u, 1u } ignMap[199] */
/* ITEM { 4038u,    60u, 1u } ignMap[200] */
/* ITEM { 4039u,    64u, 1u } ignMap[201] */
/* ITEM { 4040u,    64u, 1u } ignMap[202] */
/* ITEM { 4041u,    66u, 1u } ignMap[203] */
/* ITEM { 4042u,    68u, 1u } ignMap[204] */
/* ITEM { 4043u,    72u, 1u } ignMap[205] */
/* ITEM { 4044u,    76u, 1u } ignMap[206] */
/* ITEM { 4045u,    78u, 1u } ignMap[207] */
/* ITEM { 4046u,    40u, 1u } ignMap[208] */
/* ITEM { 4047u,    40u, 1u } ignMap[209] */
/* ITEM { 4048u,    40u, 1u } ignMap[210] */
/* ITEM { 4049u,    40u, 1u } ignMap[211] */
/* ITEM { 4050u,    40u, 1u } ignMap[212] */
/* ITEM { 4051u,    40u, 1u } ignMap[213] */
/* ITEM { 4052u,    40u, 1u } ignMap[214] */
/* ITEM { 4053u,    51u, 1u } ignMap[215] */
/* ITEM { 4054u,    54u, 1u } ignMap[216] */
/* ITEM { 4055u,    59u, 1u } ignMap[217] */
/* ITEM { 4056u,    60u, 1u } ignMap[218] */
/* ITEM { 4057u,    62u, 1u } ignMap[219] */
/* ITEM { 4058u,    65u, 1u } ignMap[220] */
/* ITEM { 4059u,    68u, 1u } ignMap[221] */
/* ITEM { 4060u,    72u, 1u } ignMap[222] */
/* ITEM { 4061u,    74u, 1u } ignMap[223] */
/* ITEM { 4062u,    40u, 1u } ignMap[224] */
/* ITEM { 4063u,    40u, 1u } ignMap[225] */
/* ITEM { 4064u,    40u, 1u } ignMap[226] */
/* ITEM { 4065u,    40u, 1u } ignMap[227] */
/* ITEM { 4066u,    40u, 1u } ignMap[228] */
/* ITEM { 4067u,    40u, 1u } ignMap[229] */
/* ITEM { 4068u,    40u, 1u } ignMap[230] */
/* ITEM { 4069u,    45u, 1u } ignMap[231] */
/* ITEM { 4070u,    48u, 1u } ignMap[232] */
/* ITEM { 4071u,    54u, 1u } ignMap[233] */
/* ITEM { 4072u,    57u, 1u } ignMap[234] */
/* ITEM { 4073u,    59u, 1u } ignMap[235] */
/* ITEM { 4074u,    60u, 1u } ignMap[236] */
/* ITEM { 4075u,    64u, 1u } ignMap[237] */
/* ITEM { 4076u,    68u, 1u } ignMap[238] */
/* ITEM { 4077u,    71u, 1u } ignMap[239] */
/* ITEM { 4078u,    40u, 1u } ignMap[240] */
/* ITEM { 4079u,    40u, 1u } ignMap[241] */
/* ITEM { 4080u,    40u, 1u } ignMap[242] */
/* ITEM { 4081u,    40u, 1u } ignMap[243] */
/* ITEM { 4082u,    40u, 1u } ignMap[244] */
/* ITEM { 4083u,    40u, 1u } ignMap[245] */
/* ITEM { 4084u,    40u, 1u } ignMap[246] */
/* ITEM { 4085u,    40u, 1u } ignMap[247] */
/* ITEM { 4086u,    42u, 1u } ignMap[248] */
/* ITEM { 4087u,    48u, 1u } ignMap[249] */
/* ITEM { 4088u,    51u, 1u } ignMap[250] */
/* ITEM { 4089u,    52u, 1u } ignMap[251] */
/* ITEM { 4090u,    54u, 1u } ignMap[252] */
/* ITEM { 4091u,    58u, 1u } ignMap[253] */
/* ITEM { 4092u,    62u, 1u } ignMap[254] */
/* ITEM { 4093u,    64u, 1u } ignMap[255] */
/* ITEM {  768u,   147u, 1u } afrMap[0] */
/* ITEM {  769u,   147u, 1u } afrMap[1] */
/* ITEM {  770u,   147u, 1u } afrMap[2] */
/* ITEM {  771u,   147u, 1u } afrMap[3] */
/* ITEM {  772u,   147u, 1u } afrMap[4] */
/* ITEM {  773u,   147u, 1u } afrMap[5] */
/* ITEM {  774u,   147u, 1u } afrMap[6] */
/* ITEM {  775u,   147u, 1u } afrMap[7] */
/* ITEM {  776u,   147u, 1u } afrMap[8] */
/* ITEM {  777u,   147u, 1u } afrMap[9] */
/* ITEM {  778u,   147u, 1u } afrMap[10] */
/* ITEM {  779u,   147u, 1u } afrMap[11] */
/* ITEM {  780u,   147u, 1u } afrMap[12] */
/* ITEM {  781u,   147u, 1u } afrMap[13] */
/* ITEM {  782u,   147u, 1u } afrMap[14] */
/* ITEM {  783u,   147u, 1u } afrMap[15] */
/* ITEM {  784u,   147u, 1u } afrMap[16] */
/* ITEM {  785u,   147u, 1u } afrMap[17] */
/* ITEM {  786u,   147u, 1u } afrMap[18] */
/* ITEM {  787u,   147u, 1u } afrMap[19] */
/* ITEM {  788u,   147u, 1u } afrMap[20] */
/* ITEM {  789u,   147u, 1u } afrMap[21] */
/* ITEM {  790u,   147u, 1u } afrMap[22] */
/* ITEM {  791u,   147u, 1u } afrMap[23] */
/* ITEM {  792u,   147u, 1u } afrMap[24] */
/* ITEM {  793u,   147u, 1u } afrMap[25] */
/* ITEM {  794u,   147u, 1u } afrMap[26] */
/* ITEM {  795u,   147u, 1u } afrMap[27] */
/* ITEM {  796u,   147u, 1u } afrMap[28] */
/* ITEM {  797u,   147u, 1u } afrMap[29] */
/* ITEM {  798u,   147u, 1u } afrMap[30] */
/* ITEM {  799u,   147u, 1u } afrMap[31] */
/* ITEM {  800u,   147u, 1u } afrMap[32] */
/* ITEM {  801u,   147u, 1u } afrMap[33] */
/* ITEM {  802u,   147u, 1u } afrMap[34] */
/* ITEM {  803u,   147u, 1u } afrMap[35] */
/* ITEM {  804u,   147u, 1u } afrMap[36] */
/* ITEM {  805u,   147u, 1u } afrMap[37] */
/* ITEM {  806u,   147u, 1u } afrMap[38] */
/* ITEM {  807u,   147u, 1u } afrMap[39] */
/* ITEM {  808u,   147u, 1u } afrMap[40] */
/* ITEM {  809u,   147u, 1u } afrMap[41] */
/* ITEM {  810u,   147u, 1u } afrMap[42] */
/* ITEM {  811u,   147u, 1u } afrMap[43] */
/* ITEM {  812u,   147u, 1u } afrMap[44] */
/* ITEM {  813u,   147u, 1u } afrMap[45] */
/* ITEM {  814u,   147u, 1u } afrMap[46] */
/* ITEM {  815u,   147u, 1u } afrMap[47] */
/* ITEM {  816u,   147u, 1u } afrMap[48] */
/* ITEM {  817u,   147u, 1u } afrMap[49] */
/* ITEM {  818u,   147u, 1u } afrMap[50] */
/* ITEM {  819u,   147u, 1u } afrMap[51] */
/* ITEM {  820u,   147u, 1u } afrMap[52] */
/* ITEM {  821u,   147u, 1u } afrMap[53] */
/* ITEM {  822u,   147u, 1u } afrMap[54] */
/* ITEM {  823u,   147u, 1u } afrMap[55] */
/* ITEM {  824u,   147u, 1u } afrMap[56] */
/* ITEM {  825u,   147u, 1u } afrMap[57] */
/* ITEM {  826u,   147u, 1u } afrMap[58] */
/* ITEM {  827u,   147u, 1u } afrMap[59] */
/* ITEM {  828u,   147u, 1u } afrMap[60] */
/* ITEM {  829u,   147u, 1u } afrMap[61] */
/* ITEM {  830u,   147u, 1u } afrMap[62] */
/* ITEM {  831u,   147u, 1u } afrMap[63] */
/* ITEM {  832u,   147u, 1u } afrMap[64] */
/* ITEM {  833u,   147u, 1u } afrMap[65] */
/* ITEM {  834u,   147u, 1u } afrMap[66] */
/* ITEM {  835u,   147u, 1u } afrMap[67] */
/* ITEM {  836u,   147u, 1u } afrMap[68] */
/* ITEM {  837u,   147u, 1u } afrMap[69] */
/* ITEM {  838u,   147u, 1u } afrMap[70] */
/* ITEM {  839u,   147u, 1u } afrMap[71] */
/* ITEM {  840u,   147u, 1u } afrMap[72] */
/* ITEM {  841u,   147u, 1u } afrMap[73] */
/* ITEM {  842u,   147u, 1u } afrMap[74] */
/* ITEM {  843u,   147u, 1u } afrMap[75] */
/* ITEM {  844u,   147u, 1u } afrMap[76] */
/* ITEM {  845u,   147u, 1u } afrMap[77] */
/* ITEM {  846u,   147u, 1u } afrMap[78] */
/* ITEM {  847u,   147u, 1u } afrMap[79] */
/* ITEM {  848u,   147u, 1u } afrMap[80] */
/* ITEM {  849u,   147u, 1u } afrMap[81] */
/* ITEM {  850u,   147u, 1u } afrMap[82] */
/* ITEM {  851u,   147u, 1u } afrMap[83] */
/* ITEM {  852u,   147u, 1u } afrMap[84] */
/* ITEM {  853u,   147u, 1u } afrMap[85] */
/* ITEM {  854u,   147u, 1u } afrMap[86] */
/* ITEM {  855u,   147u, 1u } afrMap[87] */
/* ITEM {  856u,   147u, 1u } afrMap[88] */
/* ITEM {  857u,   147u, 1u } afrMap[89] */
/* ITEM {  858u,   147u, 1u } afrMap[90] */
/* ITEM {  859u,   147u, 1u } afrMap[91] */
/* ITEM {  860u,   147u, 1u } afrMap[92] */
/* ITEM {  861u,   147u, 1u } afrMap[93] */
/* ITEM {  862u,   147u, 1u } afrMap[94] */
/* ITEM {  863u,   147u, 1u } afrMap[95] */
/* ITEM {  864u,   147u, 1u } afrMap[96] */
/* ITEM {  865u,   147u, 1u } afrMap[97] */
/* ITEM {  866u,   147u, 1u } afrMap[98] */
/* ITEM {  867u,   147u, 1u } afrMap[99] */
/* ITEM {  868u,   147u, 1u } afrMap[100] */
/* ITEM {  869u,   147u, 1u } afrMap[101] */
/* ITEM {  870u,   147u, 1u } afrMap[102] */
/* ITEM {  871u,   147u, 1u } afrMap[103] */
/* ITEM {  872u,   147u, 1u } afrMap[104] */
/* ITEM {  873u,   147u, 1u } afrMap[105] */
/* ITEM {  874u,   147u, 1u } afrMap[106] */
/* ITEM {  875u,   147u, 1u } afrMap[107] */
/* ITEM {  876u,   147u, 1u } afrMap[108] */
/* ITEM {  877u,   147u, 1u } afrMap[109] */
/* ITEM {  878u,   147u, 1u } afrMap[110] */
/* ITEM {  879u,   147u, 1u } afrMap[111] */
/* ITEM {  880u,   147u, 1u } afrMap[112] */
/* ITEM {  881u,   147u, 1u } afrMap[113] */
/* ITEM {  882u,   147u, 1u } afrMap[114] */
/* ITEM {  883u,   147u, 1u } afrMap[115] */
/* ITEM {  884u,   147u, 1u } afrMap[116] */
/* ITEM {  885u,   147u, 1u } afrMap[117] */
/* ITEM {  886u,   147u, 1u } afrMap[118] */
/* ITEM {  887u,   147u, 1u } afrMap[119] */
/* ITEM {  888u,   147u, 1u } afrMap[120] */
/* ITEM {  889u,   147u, 1u } afrMap[121] */
/* ITEM {  890u,   147u, 1u } afrMap[122] */
/* ITEM {  891u,   147u, 1u } afrMap[123] */
/* ITEM {  892u,   147u, 1u } afrMap[124] */
/* ITEM {  893u,   147u, 1u } afrMap[125] */
/* ITEM {  894u,   147u, 1u } afrMap[126] */
/* ITEM {  895u,   147u, 1u } afrMap[127] */
/* ITEM {  896u,   147u, 1u } afrMap[128] */
/* ITEM {  897u,   147u, 1u } afrMap[129] */
/* ITEM {  898u,   147u, 1u } afrMap[130] */
/* ITEM {  899u,   147u, 1u } afrMap[131] */
/* ITEM {  900u,   147u, 1u } afrMap[132] */
/* ITEM {  901u,   147u, 1u } afrMap[133] */
/* ITEM {  902u,   147u, 1u } afrMap[134] */
/* ITEM {  903u,   147u, 1u } afrMap[135] */
/* ITEM {  904u,   147u, 1u } afrMap[136] */
/* ITEM {  905u,   147u, 1u } afrMap[137] */
/* ITEM {  906u,   147u, 1u } afrMap[138] */
/* ITEM {  907u,   147u, 1u } afrMap[139] */
/* ITEM {  908u,   147u, 1u } afrMap[140] */
/* ITEM {  909u,   147u, 1u } afrMap[141] */
/* ITEM {  910u,   147u, 1u } afrMap[142] */
/* ITEM {  911u,   147u, 1u } afrMap[143] */
/* ITEM {  912u,   147u, 1u } afrMap[144] */
/* ITEM {  913u,   147u, 1u } afrMap[145] */
/* ITEM {  914u,   147u, 1u } afrMap[146] */
/* ITEM {  915u,   147u, 1u } afrMap[147] */
/* ITEM {  916u,   147u, 1u } afrMap[148] */
/* ITEM {  917u,   147u, 1u } afrMap[149] */
/* ITEM {  918u,   147u, 1u } afrMap[150] */
/* ITEM {  919u,   147u, 1u } afrMap[151] */
/* ITEM {  920u,   147u, 1u } afrMap[152] */
/* ITEM {  921u,   147u, 1u } afrMap[153] */
/* ITEM {  922u,   147u, 1u } afrMap[154] */
/* ITEM {  923u,   147u, 1u } afrMap[155] */
/* ITEM {  924u,   147u, 1u } afrMap[156] */
/* ITEM {  925u,   147u, 1u } afrMap[157] */
/* ITEM {  926u,   147u, 1u } afrMap[158] */
/* ITEM {  927u,   147u, 1u } afrMap[159] */
/* ITEM {  928u,   147u, 1u } afrMap[160] */
/* ITEM {  929u,   147u, 1u } afrMap[161] */
/* ITEM {  930u,   147u, 1u } afrMap[162] */
/* ITEM {  931u,   147u, 1u } afrMap[163] */
/* ITEM {  932u,   147u, 1u } afrMap[164] */
/* ITEM {  933u,   147u, 1u } afrMap[165] */
/* ITEM {  934u,   147u, 1u } afrMap[166] */
/* ITEM {  935u,   147u, 1u } afrMap[167] */
/* ITEM {  936u,   147u, 1u } afrMap[168] */
/* ITEM {  937u,   147u, 1u } afrMap[169] */
/* ITEM {  938u,   147u, 1u } afrMap[170] */
/* ITEM {  939u,   147u, 1u } afrMap[171] */
/* ITEM {  940u,   147u, 1u } afrMap[172] */
/* ITEM {  941u,   147u, 1u } afrMap[173] */
/* ITEM {  942u,   147u, 1u } afrMap[174] */
/* ITEM {  943u,   147u, 1u } afrMap[175] */
/* ITEM {  944u,   147u, 1u } afrMap[176] */
/* ITEM {  945u,   147u, 1u } afrMap[177] */
/* ITEM {  946u,   147u, 1u } afrMap[178] */
/* ITEM {  947u,   147u, 1u } afrMap[179] */
/* ITEM {  948u,   147u, 1u } afrMap[180] */
/* ITEM {  949u,   147u, 1u } afrMap[181] */
/* ITEM {  950u,   147u, 1u } afrMap[182] */
/* ITEM {  951u,   147u, 1u } afrMap[183] */
/* ITEM {  952u,   147u, 1u } afrMap[184] */
/* ITEM {  953u,   147u, 1u } afrMap[185] */
/* ITEM {  954u,   147u, 1u } afrMap[186] */
/* ITEM {  955u,   147u, 1u } afrMap[187] */
/* ITEM {  956u,   147u, 1u } afrMap[188] */
/* ITEM {  957u,   147u, 1u } afrMap[189] */
/* ITEM {  958u,   147u, 1u } afrMap[190] */
/* ITEM {  959u,   147u, 1u } afrMap[191] */
/* ITEM {  960u,   147u, 1u } afrMap[192] */
/* ITEM {  961u,   147u, 1u } afrMap[193] */
/* ITEM {  962u,   147u, 1u } afrMap[194] */
/* ITEM {  963u,   147u, 1u } afrMap[195] */
/* ITEM {  964u,   147u, 1u } afrMap[196] */
/* ITEM {  965u,   147u, 1u } afrMap[197] */
/* ITEM {  966u,   147u, 1u } afrMap[198] */
/* ITEM {  967u,   147u, 1u } afrMap[199] */
/* ITEM {  968u,   147u, 1u } afrMap[200] */
/* ITEM {  969u,   147u, 1u } afrMap[201] */
/* ITEM {  970u,   147u, 1u } afrMap[202] */
/* ITEM {  971u,   147u, 1u } afrMap[203] */
/* ITEM {  972u,   147u, 1u } afrMap[204] */
/* ITEM {  973u,   147u, 1u } afrMap[205] */
/* ITEM {  974u,   147u, 1u } afrMap[206] */
/* ITEM {  975u,   147u, 1u } afrMap[207] */
/* ITEM {  976u,   140u, 1u } afrMap[208] */
/* ITEM {  977u,   140u, 1u } afrMap[209] */
/* ITEM {  978u,   140u, 1u } afrMap[210] */
/* ITEM {  979u,   140u, 1u } afrMap[211] */
/* ITEM {  980u,   129u, 1u } afrMap[212] */
/* ITEM {  981u,   129u, 1u } afrMap[213] */
/* ITEM {  982u,   121u, 1u } afrMap[214] */
/* ITEM {  983u,   121u, 1u } afrMap[215] */
/* ITEM {  984u,   121u, 1u } afrMap[216] */
/* ITEM {  985u,   121u, 1u } afrMap[217] */
/* ITEM {  986u,   121u, 1u } afrMap[218] */
/* ITEM {  987u,   121u, 1u } afrMap[219] */
/* ITEM {  988u,   121u, 1u } afrMap[220] */
/* ITEM {  989u,   121u, 1u } afrMap[221] */
/* ITEM {  990u,   121u, 1u } afrMap[222] */
/* ITEM {  991u,   121u, 1u } afrMap[223] */
/* ITEM {  992u,   140u, 1u } afrMap[224] */
/* ITEM {  993u,   140u, 1u } afrMap[225] */
/* ITEM {  994u,   140u, 1u } afrMap[226] */
/* ITEM {  995u,   140u, 1u } afrMap[227] */
/* ITEM {  996u,   129u, 1u } afrMap[228] */
/* ITEM {  997u,   129u, 1u } afrMap[229] */
/* ITEM {  998u,   121u, 1u } afrMap[230] */
/* ITEM {  999u,   121u, 1u } afrMap[231] */
/* ITEM { 1000u,   121u, 1u } afrMap[232] */
/* ITEM { 1001u,   121u, 1u } afrMap[233] */
/* ITEM { 1002u,   121u, 1u } afrMap[234] */
/* ITEM { 1003u,   121u, 1u } afrMap[235] */
/* ITEM { 1004u,   121u, 1u } afrMap[236] */
/* ITEM { 1005u,   121u, 1u } afrMap[237] */
/* ITEM { 1006u,   121u, 1u } afrMap[238] */
/* ITEM { 1007u,   121u, 1u } afrMap[239] */
/* ITEM { 1008u,   140u, 1u } afrMap[240] */
/* ITEM { 1009u,   140u, 1u } afrMap[241] */
/* ITEM { 1010u,   140u, 1u } afrMap[242] */
/* ITEM { 1011u,   140u, 1u } afrMap[243] */
/* ITEM { 1012u,   129u, 1u } afrMap[244] */
/* ITEM { 1013u,   129u, 1u } afrMap[245] */
/* ITEM { 1014u,   121u, 1u } afrMap[246] */
/* ITEM { 1015u,   121u, 1u } afrMap[247] */
/* ITEM { 1016u,   121u, 1u } afrMap[248] */
/* ITEM { 1017u,   121u, 1u } afrMap[249] */
/* ITEM { 1018u,   121u, 1u } afrMap[250] */
/* ITEM { 1019u,   121u, 1u } afrMap[251] */
/* ITEM { 1020u,   121u, 1u } afrMap[252] */
/* ITEM { 1021u,   121u, 1u } afrMap[253] */
/* ITEM { 1022u,   121u, 1u } afrMap[254] */
/* ITEM { 1023u,   121u, 1u } afrMap[255] */
/* ITEM { 1024u,  9700u, 2u } cltEnrAx[0] */
/* ITEM { 1026u,  9800u, 2u } cltEnrAx[1] */
/* ITEM { 1028u,  9900u, 2u } cltEnrAx[2] */
/* ITEM { 1030u, 10000u, 2u } cltEnrAx[3] */
/* ITEM { 1032u, 10100u, 2u } cltEnrAx[4] */
/* ITEM { 1034u, 10200u, 2u } cltEnrAx[5] */
/* ITEM { 1036u, 10300u, 2u } cltEnrAx[6] */
/* ITEM { 1038u, 10400u, 2u } cltEnrAx[7] */
/* ITEM { 1040u, 10500u, 2u } cltEnrAx[8] */
/* ITEM { 1042u, 10600u, 2u } cltEnrAx[9] */
/* ITEM { 1044u, 10700u, 2u } cltEnrAx[10] */
/* ITEM { 1046u, 10800u, 2u } cltEnrAx[11] */
/* ITEM { 1048u, 10900u, 2u } cltEnrAx[12] */
/* ITEM { 1050u, 11000u, 2u } cltEnrAx[13] */
/* ITEM { 1052u, 11100u, 2u } cltEnrAx[14] */
/* ITEM { 1054u, 11200u, 2u } cltEnrAx[15] */
/* ITEM { 1056u,   150u, 1u } cltEnrVal[0] */
/* ITEM { 1057u,   143u, 1u } cltEnrVal[1] */
/* ITEM { 1058u,   136u, 1u } cltEnrVal[2] */
/* ITEM { 1059u,   130u, 1u } cltEnrVal[3] */
/* ITEM { 1060u,   125u, 1u } cltEnrVal[4] */
/* ITEM { 1061u,   120u, 1u } cltEnrVal[5] */
/* ITEM { 1062u,   115u, 1u } cltEnrVal[6] */
/* ITEM { 1063u,   110u, 1u } cltEnrVal[7] */
/* ITEM { 1064u,   106u, 1u } cltEnrVal[8] */
/* ITEM { 1065u,   103u, 1u } cltEnrVal[9] */
/* ITEM { 1066u,   101u, 1u } cltEnrVal[10] */
/* ITEM { 1067u,   100u, 1u } cltEnrVal[11] */
/* ITEM { 1068u,   100u, 1u } cltEnrVal[12] */
/* ITEM { 1069u,   100u, 1u } cltEnrVal[13] */
/* ITEM { 1070u,   100u, 1u } cltEnrVal[14] */
/* ITEM { 1071u,   100u, 1u } cltEnrVal[15] */
/* ITEM { 2732u,     1u, 1u } transEnable */
/* ITEM { 2736u,    70u, 1u } wwXPct[0] */
/* ITEM { 2737u,    70u, 1u } wwXPct[1] */
/* ITEM { 2738u,    70u, 1u } wwXPct[2] */
/* ITEM { 2739u,    69u, 1u } wwXPct[3] */
/* ITEM { 2740u,    68u, 1u } wwXPct[4] */
/* ITEM { 2741u,    67u, 1u } wwXPct[5] */
/* ITEM { 2742u,    66u, 1u } wwXPct[6] */
/* ITEM { 2743u,    65u, 1u } wwXPct[7] */
/* ITEM { 2744u,    64u, 1u } wwXPct[8] */
/* ITEM { 2745u,    63u, 1u } wwXPct[9] */
/* ITEM { 2746u,    62u, 1u } wwXPct[10] */
/* ITEM { 2747u,    60u, 1u } wwXPct[11] */
/* ITEM { 2748u,    60u, 1u } wwXPct[12] */
/* ITEM { 2749u,    60u, 1u } wwXPct[13] */
/* ITEM { 2750u,    60u, 1u } wwXPct[14] */
/* ITEM { 2751u,    60u, 1u } wwXPct[15] */
/* ITEM { 2752u,   100u, 1u } wwTau[0] */
/* ITEM { 2753u,    85u, 1u } wwTau[1] */
/* ITEM { 2754u,    70u, 1u } wwTau[2] */
/* ITEM { 2755u,    60u, 1u } wwTau[3] */
/* ITEM { 2756u,    50u, 1u } wwTau[4] */
/* ITEM { 2757u,    40u, 1u } wwTau[5] */
/* ITEM { 2758u,    32u, 1u } wwTau[6] */
/* ITEM { 2759u,    26u, 1u } wwTau[7] */
/* ITEM { 2760u,    22u, 1u } wwTau[8] */
/* ITEM { 2761u,    19u, 1u } wwTau[9] */
/* ITEM { 2762u,    17u, 1u } wwTau[10] */
/* ITEM { 2763u,    15u, 1u } wwTau[11] */
/* ITEM { 2764u,    15u, 1u } wwTau[12] */
/* ITEM { 2765u,    15u, 1u } wwTau[13] */
/* ITEM { 2766u,    15u, 1u } wwTau[14] */
/* ITEM { 2767u,    15u, 1u } wwTau[15] */
/* ITEM { 2768u,   100u, 1u } asPct[0] */
/* ITEM { 2769u,    90u, 1u } asPct[1] */
/* ITEM { 2770u,    75u, 1u } asPct[2] */
/* ITEM { 2771u,    55u, 1u } asPct[3] */
/* ITEM { 2772u,    38u, 1u } asPct[4] */
/* ITEM { 2773u,    25u, 1u } asPct[5] */
/* ITEM { 2774u,    17u, 1u } asPct[6] */
/* ITEM { 2775u,    12u, 1u } asPct[7] */
/* ITEM { 2776u,     9u, 1u } asPct[8] */
/* ITEM { 2777u,     6u, 1u } asPct[9] */
/* ITEM { 2778u,     4u, 1u } asPct[10] */
/* ITEM { 2779u,     3u, 1u } asPct[11] */
/* ITEM { 2780u,     3u, 1u } asPct[12] */
/* ITEM { 2781u,     3u, 1u } asPct[13] */
/* ITEM { 2782u,     3u, 1u } asPct[14] */
/* ITEM { 2783u,     3u, 1u } asPct[15] */
/* ITEM { 2734u, 15000u, 2u } asDecayMs */
/* ITEM { 2784u,     0u, 2u } ignCltCorr[0] */
/* ITEM { 2786u,     0u, 2u } ignCltCorr[1] */
/* ITEM { 2788u,     0u, 2u } ignCltCorr[2] */
/* ITEM { 2790u,     0u, 2u } ignCltCorr[3] */
/* ITEM { 2792u,     0u, 2u } ignCltCorr[4] */
/* ITEM { 2794u,     0u, 2u } ignCltCorr[5] */
/* ITEM { 2796u,     0u, 2u } ignCltCorr[6] */
/* ITEM { 2798u,     0u, 2u } ignCltCorr[7] */
/* ITEM { 2800u,     0u, 2u } ignCltCorr[8] */
/* ITEM { 2802u,     0u, 2u } ignCltCorr[9] */
/* ITEM { 2804u,     0u, 2u } ignCltCorr[10] */
/* ITEM { 2806u,     0u, 2u } ignCltCorr[11] */
/* ITEM { 2808u,     0u, 2u } ignCltCorr[12] */
/* ITEM { 2810u,     0u, 2u } ignCltCorr[13] */
/* ITEM { 2812u, 65516u, 2u } ignCltCorr[14] = -20 */
/* ITEM { 2814u, 65486u, 2u } ignCltCorr[15] = -50 */
/* ITEM { 2816u,  9800u, 2u } ignIatAx[0] */
/* ITEM { 2818u, 10000u, 2u } ignIatAx[1] */
/* ITEM { 2820u, 10200u, 2u } ignIatAx[2] */
/* ITEM { 2822u, 10400u, 2u } ignIatAx[3] */
/* ITEM { 2824u, 10600u, 2u } ignIatAx[4] */
/* ITEM { 2826u, 10800u, 2u } ignIatAx[5] */
/* ITEM { 2828u, 11000u, 2u } ignIatAx[6] */
/* ITEM { 2830u, 11200u, 2u } ignIatAx[7] */
/* ITEM { 2832u,     0u, 2u } ignIatCorr[0] */
/* ITEM { 2834u,     0u, 2u } ignIatCorr[1] */
/* ITEM { 2836u,     0u, 2u } ignIatCorr[2] */
/* ITEM { 2838u,     0u, 2u } ignIatCorr[3] */
/* ITEM { 2840u, 65526u, 2u } ignIatCorr[4] = -10 */
/* ITEM { 2842u, 65506u, 2u } ignIatCorr[5] = -30 */
/* ITEM { 2844u, 65486u, 2u } ignIatCorr[6] = -50 */
/* ITEM { 2846u, 65466u, 2u } ignIatCorr[7] = -70 */
/* ITEM { 2848u,     1u, 1u } idleTimingEnable */
/* ITEM { 2850u,   100u, 2u } idleTimingKp */
/* ITEM { 2852u, 65436u, 2u } idleTimingMinX10 = -100 */
/* ITEM { 2854u,   100u, 2u } idleTimingMaxX10 */
/* ITEM { 2856u,  1000u, 2u } idleTimingSoftMs */
/* ITEM { 2858u,    15u, 2u } idleDashX10 */
/* ITEM { 2860u,  1000u, 2u } idleDashHoldMs */
/* ITEM { 2862u,  1500u, 2u } idleDashDecayMs */
/* ITEM { 2716u,  3000u, 2u } etbLimpRpm */
/* ITEM { 2592u,    37u, 1u } pinTacho */
/* ITEM { 2865u,    47u, 1u } pinMil */
/* ITEM { 2864u,     0u, 1u } celEnable */
/* ITEM { 2866u,     1u, 1u } celTestEnable */
/* ITEM { 2868u,  3000u, 2u } celTestOnMs */
/* ITEM { 2870u,  1000u, 2u } celTestGapMs */
/* ITEM { 2976u,     0u, 1u } vvtMode[0] */
/* ITEM { 2977u,     0u, 1u } vvtMode[1] */
/* ITEM { 2594u,   115u, 1u } pinCam1Sol */
/* ITEM { 2980u,   250u, 2u } vvtFreqHz */
/* ITEM { 2872u,     0u, 1u } knockMode */
/* ITEM { 2975u,   100u, 1u } knockDiagN */
/* ITEM { 2974u,    48u, 1u } knockSafeQ */
/* ITEM { 2973u,    51u, 1u } knockMaxQ */
/* ITEM { 2972u,    12u, 1u } knockStepQ */
/* ITEM { 2971u,     0u, 1u } knockStopN */
/* ITEM { 2970u,    20u, 1u } knockLearn */
/* ITEM { 2968u,  1000u, 2u } knockRefMax */
/* ITEM { 2966u,     5u, 2u } knockRefMin */
/* ITEM { 2964u,  1500u, 2u } knockDiagRpm */
/* ITEM { 2962u,  1000u, 2u } knockReapplyMs */
/* ITEM { 2960u,   204u, 2u } knockRefInit */
/* ITEM { 2958u, 10390u, 2u } knockCltMin */
/* ITEM { 2956u,   400u, 2u } knockRpmMin */
/* ITEM { 2955u,    31u, 1u } knockLoadMin */
/* ITEM { 2954u,     4u, 1u } knockTpDyn */
/* ITEM { 2953u,    16u, 1u } knockTp */
/* ITEM { 2952u,    18u, 1u } knockKefDyn */
/* ITEM { 2946u,    50u, 1u } knockKef[0] */
/* ITEM { 2947u,    50u, 1u } knockKef[1] */
/* ITEM { 2948u,    46u, 1u } knockKef[2] */
/* ITEM { 2949u,    40u, 1u } knockKef[3] */
/* ITEM { 2950u,    36u, 1u } knockKef[4] */
/* ITEM { 2951u,    34u, 1u } knockKef[5] */
/* ITEM { 2938u,    20u, 1u } knockKefRpm[0] */
/* ITEM { 2939u,    40u, 1u } knockKefRpm[1] */
/* ITEM { 2940u,    60u, 1u } knockKefRpm[2] */
/* ITEM { 2941u,    80u, 1u } knockKefRpm[3] */
/* ITEM { 2942u,   100u, 1u } knockKefRpm[4] */
/* ITEM { 2943u,   120u, 1u } knockKefRpm[5] */
/* ITEM { 2926u,    36u, 1u } knockWinLen[0] */
/* ITEM { 2927u,    36u, 1u } knockWinLen[1] */
/* ITEM { 2928u,    37u, 1u } knockWinLen[2] */
/* ITEM { 2929u,    44u, 1u } knockWinLen[3] */
/* ITEM { 2930u,    48u, 1u } knockWinLen[4] */
/* ITEM { 2931u,    53u, 1u } knockWinLen[5] */
/* ITEM { 2932u,    55u, 1u } knockWinLen[6] */
/* ITEM { 2933u,    55u, 1u } knockWinLen[7] */
/* ITEM { 2894u,    16u, 1u } knockWinStart[0] */
/* ITEM { 2895u,    26u, 1u } knockWinStart[1] */
/* ITEM { 2896u,    22u, 1u } knockWinStart[2] */
/* ITEM { 2897u,    23u, 1u } knockWinStart[3] */
/* ITEM { 2898u,    26u, 1u } knockWinStart[4] */
/* ITEM { 2899u,    27u, 1u } knockWinStart[5] */
/* ITEM { 2900u,    24u, 1u } knockWinStart[6] */
/* ITEM { 2901u,    24u, 1u } knockWinStart[7] */
/* ITEM { 2902u,    16u, 1u } knockWinStart[8] */
/* ITEM { 2903u,    26u, 1u } knockWinStart[9] */
/* ITEM { 2904u,    22u, 1u } knockWinStart[10] */
/* ITEM { 2905u,    23u, 1u } knockWinStart[11] */
/* ITEM { 2906u,    26u, 1u } knockWinStart[12] */
/* ITEM { 2907u,    27u, 1u } knockWinStart[13] */
/* ITEM { 2908u,    24u, 1u } knockWinStart[14] */
/* ITEM { 2909u,    24u, 1u } knockWinStart[15] */
/* ITEM { 2910u,    16u, 1u } knockWinStart[16] */
/* ITEM { 2911u,    26u, 1u } knockWinStart[17] */
/* ITEM { 2912u,    22u, 1u } knockWinStart[18] */
/* ITEM { 2913u,    23u, 1u } knockWinStart[19] */
/* ITEM { 2914u,    26u, 1u } knockWinStart[20] */
/* ITEM { 2915u,    27u, 1u } knockWinStart[21] */
/* ITEM { 2916u,    24u, 1u } knockWinStart[22] */
/* ITEM { 2917u,    24u, 1u } knockWinStart[23] */
/* ITEM { 2918u,    16u, 1u } knockWinStart[24] */
/* ITEM { 2919u,    26u, 1u } knockWinStart[25] */
/* ITEM { 2920u,    22u, 1u } knockWinStart[26] */
/* ITEM { 2921u,    23u, 1u } knockWinStart[27] */
/* ITEM { 2922u,    26u, 1u } knockWinStart[28] */
/* ITEM { 2923u,    27u, 1u } knockWinStart[29] */
/* ITEM { 2924u,    24u, 1u } knockWinStart[30] */
/* ITEM { 2925u,    24u, 1u } knockWinStart[31] */
/* ITEM { 2934u,    25u, 1u } knockWinLoadAx[0] */
/* ITEM { 2935u,    38u, 1u } knockWinLoadAx[1] */
/* ITEM { 2936u,    50u, 1u } knockWinLoadAx[2] */
/* ITEM { 2937u,    65u, 1u } knockWinLoadAx[3] */
/* ITEM { 2886u,    16u, 1u } knockRpmAx[0] */
/* ITEM { 2887u,    32u, 1u } knockRpmAx[1] */
/* ITEM { 2888u,    48u, 1u } knockRpmAx[2] */
/* ITEM { 2889u,    64u, 1u } knockRpmAx[3] */
/* ITEM { 2890u,    80u, 1u } knockRpmAx[4] */
/* ITEM { 2891u,    96u, 1u } knockRpmAx[5] */
/* ITEM { 2892u,   112u, 1u } knockRpmAx[6] */
/* ITEM { 2893u,   128u, 1u } knockRpmAx[7] */
/* ITEM { 2878u,     1u, 1u } knockSensor[0] */
/* ITEM { 2879u,     1u, 1u } knockSensor[1] */
/* ITEM { 2880u,     0u, 1u } knockSensor[2] */
/* ITEM { 2881u,     0u, 1u } knockSensor[3] */
/* ITEM { 2882u,     0u, 1u } knockSensor[4] */
/* ITEM { 2883u,     0u, 1u } knockSensor[5] */
/* ITEM { 2884u,     0u, 1u } knockSensor[6] */
/* ITEM { 2885u,     0u, 1u } knockSensor[7] */
/* ITEM { 2874u,     2u, 1u } knockGain[0] */
/* ITEM { 2875u,     2u, 1u } knockGain[1] */
/* ITEM { 2876u,     2u, 1u } knockGain[2] */
/* ITEM { 2877u,     2u, 1u } knockGain[3] */
/* ITEM { 2873u,     7u, 1u } knockBand */
/* ITEM { 1626u,   500u, 2u } pedalRpmAx[0] */
/* ITEM { 1628u,   950u, 2u } pedalRpmAx[1] */
/* ITEM { 1630u,  1400u, 2u } pedalRpmAx[2] */
/* ITEM { 1632u,  1850u, 2u } pedalRpmAx[3] */
/* ITEM { 1634u,  2300u, 2u } pedalRpmAx[4] */
/* ITEM { 1636u,  2750u, 2u } pedalRpmAx[5] */
/* ITEM { 1638u,  3200u, 2u } pedalRpmAx[6] */
/* ITEM { 1640u,  3650u, 2u } pedalRpmAx[7] */
/* ITEM { 1642u,  4100u, 2u } pedalRpmAx[8] */
/* ITEM { 1644u,  4550u, 2u } pedalRpmAx[9] */
/* ITEM { 1646u,  5000u, 2u } pedalRpmAx[10] */
/* ITEM { 1648u,  5450u, 2u } pedalRpmAx[11] */
/* ITEM { 1650u,  5900u, 2u } pedalRpmAx[12] */
/* ITEM { 1652u,  6350u, 2u } pedalRpmAx[13] */
/* ITEM { 1654u,  6800u, 2u } pedalRpmAx[14] */
/* ITEM { 1656u,  7250u, 2u } pedalRpmAx[15] */
/* ITEM { 1658u,     0u, 2u } pedalAx[0] */
/* ITEM { 1660u,    50u, 2u } pedalAx[1] */
/* ITEM { 1662u,   100u, 2u } pedalAx[2] */
/* ITEM { 1664u,   150u, 2u } pedalAx[3] */
/* ITEM { 1666u,   200u, 2u } pedalAx[4] */
/* ITEM { 1668u,   250u, 2u } pedalAx[5] */
/* ITEM { 1670u,   300u, 2u } pedalAx[6] */
/* ITEM { 1672u,   400u, 2u } pedalAx[7] */
/* ITEM { 1674u,   500u, 2u } pedalAx[8] */
/* ITEM { 1676u,   600u, 2u } pedalAx[9] */
/* ITEM { 1678u,   700u, 2u } pedalAx[10] */
/* ITEM { 1680u,   800u, 2u } pedalAx[11] */
/* ITEM { 1682u,   850u, 2u } pedalAx[12] */
/* ITEM { 1684u,   900u, 2u } pedalAx[13] */
/* ITEM { 1686u,   950u, 2u } pedalAx[14] */
/* ITEM { 1688u,  1000u, 2u } pedalAx[15] */
/* ITEM { 1370u,     0u, 1u } pedalMap[0] */
/* ITEM { 1371u,     0u, 1u } pedalMap[1] */
/* ITEM { 1372u,     0u, 1u } pedalMap[2] */
/* ITEM { 1373u,     0u, 1u } pedalMap[3] */
/* ITEM { 1374u,     0u, 1u } pedalMap[4] */
/* ITEM { 1375u,     0u, 1u } pedalMap[5] */
/* ITEM { 1376u,     0u, 1u } pedalMap[6] */
/* ITEM { 1377u,     0u, 1u } pedalMap[7] */
/* ITEM { 1378u,     0u, 1u } pedalMap[8] */
/* ITEM { 1379u,     0u, 1u } pedalMap[9] */
/* ITEM { 1380u,     0u, 1u } pedalMap[10] */
/* ITEM { 1381u,     0u, 1u } pedalMap[11] */
/* ITEM { 1382u,     0u, 1u } pedalMap[12] */
/* ITEM { 1383u,     0u, 1u } pedalMap[13] */
/* ITEM { 1384u,     0u, 1u } pedalMap[14] */
/* ITEM { 1385u,     0u, 1u } pedalMap[15] */
/* ITEM { 1386u,    12u, 1u } pedalMap[16] */
/* ITEM { 1387u,    12u, 1u } pedalMap[17] */
/* ITEM { 1388u,    12u, 1u } pedalMap[18] */
/* ITEM { 1389u,    12u, 1u } pedalMap[19] */
/* ITEM { 1390u,    12u, 1u } pedalMap[20] */
/* ITEM { 1391u,    12u, 1u } pedalMap[21] */
/* ITEM { 1392u,    12u, 1u } pedalMap[22] */
/* ITEM { 1393u,    12u, 1u } pedalMap[23] */
/* ITEM { 1394u,    12u, 1u } pedalMap[24] */
/* ITEM { 1395u,    12u, 1u } pedalMap[25] */
/* ITEM { 1396u,    12u, 1u } pedalMap[26] */
/* ITEM { 1397u,    12u, 1u } pedalMap[27] */
/* ITEM { 1398u,    12u, 1u } pedalMap[28] */
/* ITEM { 1399u,    12u, 1u } pedalMap[29] */
/* ITEM { 1400u,    12u, 1u } pedalMap[30] */
/* ITEM { 1401u,    12u, 1u } pedalMap[31] */
/* ITEM { 1402u,    16u, 1u } pedalMap[32] */
/* ITEM { 1403u,    16u, 1u } pedalMap[33] */
/* ITEM { 1404u,    16u, 1u } pedalMap[34] */
/* ITEM { 1405u,    16u, 1u } pedalMap[35] */
/* ITEM { 1406u,    16u, 1u } pedalMap[36] */
/* ITEM { 1407u,    16u, 1u } pedalMap[37] */
/* ITEM { 1408u,    16u, 1u } pedalMap[38] */
/* ITEM { 1409u,    16u, 1u } pedalMap[39] */
/* ITEM { 1410u,    16u, 1u } pedalMap[40] */
/* ITEM { 1411u,    16u, 1u } pedalMap[41] */
/* ITEM { 1412u,    16u, 1u } pedalMap[42] */
/* ITEM { 1413u,    16u, 1u } pedalMap[43] */
/* ITEM { 1414u,    16u, 1u } pedalMap[44] */
/* ITEM { 1415u,    16u, 1u } pedalMap[45] */
/* ITEM { 1416u,    16u, 1u } pedalMap[46] */
/* ITEM { 1417u,    16u, 1u } pedalMap[47] */
/* ITEM { 1418u,    21u, 1u } pedalMap[48] */
/* ITEM { 1419u,    21u, 1u } pedalMap[49] */
/* ITEM { 1420u,    21u, 1u } pedalMap[50] */
/* ITEM { 1421u,    21u, 1u } pedalMap[51] */
/* ITEM { 1422u,    21u, 1u } pedalMap[52] */
/* ITEM { 1423u,    21u, 1u } pedalMap[53] */
/* ITEM { 1424u,    21u, 1u } pedalMap[54] */
/* ITEM { 1425u,    21u, 1u } pedalMap[55] */
/* ITEM { 1426u,    21u, 1u } pedalMap[56] */
/* ITEM { 1427u,    21u, 1u } pedalMap[57] */
/* ITEM { 1428u,    21u, 1u } pedalMap[58] */
/* ITEM { 1429u,    21u, 1u } pedalMap[59] */
/* ITEM { 1430u,    21u, 1u } pedalMap[60] */
/* ITEM { 1431u,    21u, 1u } pedalMap[61] */
/* ITEM { 1432u,    21u, 1u } pedalMap[62] */
/* ITEM { 1433u,    21u, 1u } pedalMap[63] */
/* ITEM { 1434u,    27u, 1u } pedalMap[64] */
/* ITEM { 1435u,    27u, 1u } pedalMap[65] */
/* ITEM { 1436u,    27u, 1u } pedalMap[66] */
/* ITEM { 1437u,    27u, 1u } pedalMap[67] */
/* ITEM { 1438u,    27u, 1u } pedalMap[68] */
/* ITEM { 1439u,    27u, 1u } pedalMap[69] */
/* ITEM { 1440u,    27u, 1u } pedalMap[70] */
/* ITEM { 1441u,    27u, 1u } pedalMap[71] */
/* ITEM { 1442u,    27u, 1u } pedalMap[72] */
/* ITEM { 1443u,    27u, 1u } pedalMap[73] */
/* ITEM { 1444u,    27u, 1u } pedalMap[74] */
/* ITEM { 1445u,    27u, 1u } pedalMap[75] */
/* ITEM { 1446u,    27u, 1u } pedalMap[76] */
/* ITEM { 1447u,    27u, 1u } pedalMap[77] */
/* ITEM { 1448u,    27u, 1u } pedalMap[78] */
/* ITEM { 1449u,    27u, 1u } pedalMap[79] */
/* ITEM { 1450u,    33u, 1u } pedalMap[80] */
/* ITEM { 1451u,    33u, 1u } pedalMap[81] */
/* ITEM { 1452u,    33u, 1u } pedalMap[82] */
/* ITEM { 1453u,    33u, 1u } pedalMap[83] */
/* ITEM { 1454u,    33u, 1u } pedalMap[84] */
/* ITEM { 1455u,    33u, 1u } pedalMap[85] */
/* ITEM { 1456u,    33u, 1u } pedalMap[86] */
/* ITEM { 1457u,    33u, 1u } pedalMap[87] */
/* ITEM { 1458u,    33u, 1u } pedalMap[88] */
/* ITEM { 1459u,    33u, 1u } pedalMap[89] */
/* ITEM { 1460u,    33u, 1u } pedalMap[90] */
/* ITEM { 1461u,    33u, 1u } pedalMap[91] */
/* ITEM { 1462u,    33u, 1u } pedalMap[92] */
/* ITEM { 1463u,    33u, 1u } pedalMap[93] */
/* ITEM { 1464u,    33u, 1u } pedalMap[94] */
/* ITEM { 1465u,    33u, 1u } pedalMap[95] */
/* ITEM { 1466u,    40u, 1u } pedalMap[96] */
/* ITEM { 1467u,    40u, 1u } pedalMap[97] */
/* ITEM { 1468u,    40u, 1u } pedalMap[98] */
/* ITEM { 1469u,    40u, 1u } pedalMap[99] */
/* ITEM { 1470u,    40u, 1u } pedalMap[100] */
/* ITEM { 1471u,    40u, 1u } pedalMap[101] */
/* ITEM { 1472u,    40u, 1u } pedalMap[102] */
/* ITEM { 1473u,    40u, 1u } pedalMap[103] */
/* ITEM { 1474u,    40u, 1u } pedalMap[104] */
/* ITEM { 1475u,    40u, 1u } pedalMap[105] */
/* ITEM { 1476u,    40u, 1u } pedalMap[106] */
/* ITEM { 1477u,    40u, 1u } pedalMap[107] */
/* ITEM { 1478u,    40u, 1u } pedalMap[108] */
/* ITEM { 1479u,    40u, 1u } pedalMap[109] */
/* ITEM { 1480u,    40u, 1u } pedalMap[110] */
/* ITEM { 1481u,    40u, 1u } pedalMap[111] */
/* ITEM { 1482u,    56u, 1u } pedalMap[112] */
/* ITEM { 1483u,    56u, 1u } pedalMap[113] */
/* ITEM { 1484u,    56u, 1u } pedalMap[114] */
/* ITEM { 1485u,    56u, 1u } pedalMap[115] */
/* ITEM { 1486u,    56u, 1u } pedalMap[116] */
/* ITEM { 1487u,    56u, 1u } pedalMap[117] */
/* ITEM { 1488u,    56u, 1u } pedalMap[118] */
/* ITEM { 1489u,    56u, 1u } pedalMap[119] */
/* ITEM { 1490u,    56u, 1u } pedalMap[120] */
/* ITEM { 1491u,    56u, 1u } pedalMap[121] */
/* ITEM { 1492u,    56u, 1u } pedalMap[122] */
/* ITEM { 1493u,    56u, 1u } pedalMap[123] */
/* ITEM { 1494u,    56u, 1u } pedalMap[124] */
/* ITEM { 1495u,    56u, 1u } pedalMap[125] */
/* ITEM { 1496u,    56u, 1u } pedalMap[126] */
/* ITEM { 1497u,    56u, 1u } pedalMap[127] */
/* ITEM { 1498u,    74u, 1u } pedalMap[128] */
/* ITEM { 1499u,    74u, 1u } pedalMap[129] */
/* ITEM { 1500u,    74u, 1u } pedalMap[130] */
/* ITEM { 1501u,    74u, 1u } pedalMap[131] */
/* ITEM { 1502u,    74u, 1u } pedalMap[132] */
/* ITEM { 1503u,    74u, 1u } pedalMap[133] */
/* ITEM { 1504u,    74u, 1u } pedalMap[134] */
/* ITEM { 1505u,    74u, 1u } pedalMap[135] */
/* ITEM { 1506u,    74u, 1u } pedalMap[136] */
/* ITEM { 1507u,    74u, 1u } pedalMap[137] */
/* ITEM { 1508u,    74u, 1u } pedalMap[138] */
/* ITEM { 1509u,    74u, 1u } pedalMap[139] */
/* ITEM { 1510u,    74u, 1u } pedalMap[140] */
/* ITEM { 1511u,    74u, 1u } pedalMap[141] */
/* ITEM { 1512u,    74u, 1u } pedalMap[142] */
/* ITEM { 1513u,    74u, 1u } pedalMap[143] */
/* ITEM { 1514u,    94u, 1u } pedalMap[144] */
/* ITEM { 1515u,    94u, 1u } pedalMap[145] */
/* ITEM { 1516u,    94u, 1u } pedalMap[146] */
/* ITEM { 1517u,    94u, 1u } pedalMap[147] */
/* ITEM { 1518u,    94u, 1u } pedalMap[148] */
/* ITEM { 1519u,    94u, 1u } pedalMap[149] */
/* ITEM { 1520u,    94u, 1u } pedalMap[150] */
/* ITEM { 1521u,    94u, 1u } pedalMap[151] */
/* ITEM { 1522u,    94u, 1u } pedalMap[152] */
/* ITEM { 1523u,    94u, 1u } pedalMap[153] */
/* ITEM { 1524u,    94u, 1u } pedalMap[154] */
/* ITEM { 1525u,    94u, 1u } pedalMap[155] */
/* ITEM { 1526u,    94u, 1u } pedalMap[156] */
/* ITEM { 1527u,    94u, 1u } pedalMap[157] */
/* ITEM { 1528u,    94u, 1u } pedalMap[158] */
/* ITEM { 1529u,    94u, 1u } pedalMap[159] */
/* ITEM { 1530u,   116u, 1u } pedalMap[160] */
/* ITEM { 1531u,   116u, 1u } pedalMap[161] */
/* ITEM { 1532u,   116u, 1u } pedalMap[162] */
/* ITEM { 1533u,   116u, 1u } pedalMap[163] */
/* ITEM { 1534u,   116u, 1u } pedalMap[164] */
/* ITEM { 1535u,   116u, 1u } pedalMap[165] */
/* ITEM { 1536u,   116u, 1u } pedalMap[166] */
/* ITEM { 1537u,   116u, 1u } pedalMap[167] */
/* ITEM { 1538u,   116u, 1u } pedalMap[168] */
/* ITEM { 1539u,   116u, 1u } pedalMap[169] */
/* ITEM { 1540u,   116u, 1u } pedalMap[170] */
/* ITEM { 1541u,   116u, 1u } pedalMap[171] */
/* ITEM { 1542u,   116u, 1u } pedalMap[172] */
/* ITEM { 1543u,   116u, 1u } pedalMap[173] */
/* ITEM { 1544u,   116u, 1u } pedalMap[174] */
/* ITEM { 1545u,   116u, 1u } pedalMap[175] */
/* ITEM { 1546u,   140u, 1u } pedalMap[176] */
/* ITEM { 1547u,   140u, 1u } pedalMap[177] */
/* ITEM { 1548u,   140u, 1u } pedalMap[178] */
/* ITEM { 1549u,   140u, 1u } pedalMap[179] */
/* ITEM { 1550u,   140u, 1u } pedalMap[180] */
/* ITEM { 1551u,   140u, 1u } pedalMap[181] */
/* ITEM { 1552u,   140u, 1u } pedalMap[182] */
/* ITEM { 1553u,   140u, 1u } pedalMap[183] */
/* ITEM { 1554u,   140u, 1u } pedalMap[184] */
/* ITEM { 1555u,   140u, 1u } pedalMap[185] */
/* ITEM { 1556u,   140u, 1u } pedalMap[186] */
/* ITEM { 1557u,   140u, 1u } pedalMap[187] */
/* ITEM { 1558u,   140u, 1u } pedalMap[188] */
/* ITEM { 1559u,   140u, 1u } pedalMap[189] */
/* ITEM { 1560u,   140u, 1u } pedalMap[190] */
/* ITEM { 1561u,   140u, 1u } pedalMap[191] */
/* ITEM { 1562u,   153u, 1u } pedalMap[192] */
/* ITEM { 1563u,   153u, 1u } pedalMap[193] */
/* ITEM { 1564u,   153u, 1u } pedalMap[194] */
/* ITEM { 1565u,   153u, 1u } pedalMap[195] */
/* ITEM { 1566u,   153u, 1u } pedalMap[196] */
/* ITEM { 1567u,   153u, 1u } pedalMap[197] */
/* ITEM { 1568u,   153u, 1u } pedalMap[198] */
/* ITEM { 1569u,   153u, 1u } pedalMap[199] */
/* ITEM { 1570u,   153u, 1u } pedalMap[200] */
/* ITEM { 1571u,   153u, 1u } pedalMap[201] */
/* ITEM { 1572u,   153u, 1u } pedalMap[202] */
/* ITEM { 1573u,   153u, 1u } pedalMap[203] */
/* ITEM { 1574u,   153u, 1u } pedalMap[204] */
/* ITEM { 1575u,   153u, 1u } pedalMap[205] */
/* ITEM { 1576u,   153u, 1u } pedalMap[206] */
/* ITEM { 1577u,   153u, 1u } pedalMap[207] */
/* ITEM { 1578u,   167u, 1u } pedalMap[208] */
/* ITEM { 1579u,   167u, 1u } pedalMap[209] */
/* ITEM { 1580u,   167u, 1u } pedalMap[210] */
/* ITEM { 1581u,   167u, 1u } pedalMap[211] */
/* ITEM { 1582u,   167u, 1u } pedalMap[212] */
/* ITEM { 1583u,   167u, 1u } pedalMap[213] */
/* ITEM { 1584u,   167u, 1u } pedalMap[214] */
/* ITEM { 1585u,   167u, 1u } pedalMap[215] */
/* ITEM { 1586u,   167u, 1u } pedalMap[216] */
/* ITEM { 1587u,   167u, 1u } pedalMap[217] */
/* ITEM { 1588u,   167u, 1u } pedalMap[218] */
/* ITEM { 1589u,   167u, 1u } pedalMap[219] */
/* ITEM { 1590u,   167u, 1u } pedalMap[220] */
/* ITEM { 1591u,   167u, 1u } pedalMap[221] */
/* ITEM { 1592u,   167u, 1u } pedalMap[222] */
/* ITEM { 1593u,   167u, 1u } pedalMap[223] */
/* ITEM { 1594u,   183u, 1u } pedalMap[224] */
/* ITEM { 1595u,   183u, 1u } pedalMap[225] */
/* ITEM { 1596u,   183u, 1u } pedalMap[226] */
/* ITEM { 1597u,   183u, 1u } pedalMap[227] */
/* ITEM { 1598u,   183u, 1u } pedalMap[228] */
/* ITEM { 1599u,   183u, 1u } pedalMap[229] */
/* ITEM { 1600u,   183u, 1u } pedalMap[230] */
/* ITEM { 1601u,   183u, 1u } pedalMap[231] */
/* ITEM { 1602u,   183u, 1u } pedalMap[232] */
/* ITEM { 1603u,   183u, 1u } pedalMap[233] */
/* ITEM { 1604u,   183u, 1u } pedalMap[234] */
/* ITEM { 1605u,   183u, 1u } pedalMap[235] */
/* ITEM { 1606u,   183u, 1u } pedalMap[236] */
/* ITEM { 1607u,   183u, 1u } pedalMap[237] */
/* ITEM { 1608u,   183u, 1u } pedalMap[238] */
/* ITEM { 1609u,   183u, 1u } pedalMap[239] */
/* ITEM { 1610u,   200u, 1u } pedalMap[240] */
/* ITEM { 1611u,   200u, 1u } pedalMap[241] */
/* ITEM { 1612u,   200u, 1u } pedalMap[242] */
/* ITEM { 1613u,   200u, 1u } pedalMap[243] */
/* ITEM { 1614u,   200u, 1u } pedalMap[244] */
/* ITEM { 1615u,   200u, 1u } pedalMap[245] */
/* ITEM { 1616u,   200u, 1u } pedalMap[246] */
/* ITEM { 1617u,   200u, 1u } pedalMap[247] */
/* ITEM { 1618u,   200u, 1u } pedalMap[248] */
/* ITEM { 1619u,   200u, 1u } pedalMap[249] */
/* ITEM { 1620u,   200u, 1u } pedalMap[250] */
/* ITEM { 1621u,   200u, 1u } pedalMap[251] */
/* ITEM { 1622u,   200u, 1u } pedalMap[252] */
/* ITEM { 1623u,   200u, 1u } pedalMap[253] */
/* ITEM { 1624u,   200u, 1u } pedalMap[254] */
/* ITEM { 1625u,   200u, 1u } pedalMap[255] */
/* ITEM { 3548u,   100u, 1u } etbIdleRange */
/* ITEM { 2694u,     1u, 1u } camPhaseMode */
/* ITEM { 2695u,     1u, 1u } camPhaseLevel */
/* ITEM { 2696u,  1260u, 2u } camPhaseAngleX10 */
/* ITEM { 2698u,     2u, 1u } camPhaseConfirm */
/* ITEM { 2704u,    10u, 1u } camToothTol */
/* ITEM { 2700u,     3u, 1u } cam1Pattern */
/* ITEM { 2701u,     0u, 1u } cam2Pattern */
/* ITEM { 2684u,   800u, 2u } dbwMaxDutyX10 */
/* ITEM { 2726u,   140u, 2u } dbwFaultDebounceMs */
/* ITEM { 3746u,  2000u, 2u } dbwPwmHz */
/* ITEM { 3748u,    80u, 2u } dbwFrictionX10 */
/* ITEM { 2688u,     2u, 2u } dbwDeadbandX10 */
/* ITEM { 1320u,     1u, 2u } dbwSfMode */
/* ITEM {   50u,  7000u, 2u } revLimit */
/* ITEM { 2583u,    26u, 1u } pinVbat */
/* ITEM { 2681u,     1u, 1u } lambdaHeatPolicy */
/* ITEM { 4429u,     1u, 1u } wallFilmModel */
/* ITEM { 4430u,     0u, 1u } wfLoadAx[0] */
/* ITEM { 4431u,     8u, 1u } wfLoadAx[1] */
/* ITEM { 4432u,    16u, 1u } wfLoadAx[2] */
/* ITEM { 4433u,    24u, 1u } wfLoadAx[3] */
/* ITEM { 4434u,    32u, 1u } wfLoadAx[4] */
/* ITEM { 4435u,    40u, 1u } wfLoadAx[5] */
/* ITEM { 4436u,    56u, 1u } wfLoadAx[6] */
/* ITEM { 4437u,    72u, 1u } wfLoadAx[7] */
/* ITEM { 4438u,    96u, 1u } wfLoadAx[8] */
/* ITEM { 4439u,   128u, 1u } wfLoadAx[9] */
/* ITEM { 4440u,   176u, 1u } wfLoadAx[10] */
/* ITEM { 4441u,   240u, 1u } wfLoadAx[11] */
/* ITEM { 4442u,    21u, 1u } wfFuel[0] */
/* ITEM { 4443u,    22u, 1u } wfFuel[1] */
/* ITEM { 4444u,    24u, 1u } wfFuel[2] */
/* ITEM { 4445u,    29u, 1u } wfFuel[3] */
/* ITEM { 4446u,    38u, 1u } wfFuel[4] */
/* ITEM { 4447u,    47u, 1u } wfFuel[5] */
/* ITEM { 4448u,    66u, 1u } wfFuel[6] */
/* ITEM { 4449u,    82u, 1u } wfFuel[7] */
/* ITEM { 4450u,   103u, 1u } wfFuel[8] */
/* ITEM { 4451u,   127u, 1u } wfFuel[9] */
/* ITEM { 4452u,   153u, 1u } wfFuel[10] */
/* ITEM { 4453u,   180u, 1u } wfFuel[11] */
/* ITEM { 4454u,    97u, 1u } wfAccFactor[0] */
/* ITEM { 4455u,    93u, 1u } wfAccFactor[1] */
/* ITEM { 4456u,    88u, 1u } wfAccFactor[2] */
/* ITEM { 4457u,    83u, 1u } wfAccFactor[3] */
/* ITEM { 4458u,    77u, 1u } wfAccFactor[4] */
/* ITEM { 4459u,    70u, 1u } wfAccFactor[5] */
/* ITEM { 4460u,    63u, 1u } wfAccFactor[6] */
/* ITEM { 4461u,    56u, 1u } wfAccFactor[7] */
/* ITEM { 4462u,    50u, 1u } wfAccFactor[8] */
/* ITEM { 4463u,    43u, 1u } wfAccFactor[9] */
/* ITEM { 4464u,    36u, 1u } wfAccFactor[10] */
/* ITEM { 4465u,    29u, 1u } wfAccFactor[11] */
/* ITEM { 4466u,    23u, 1u } wfAccFactor[12] */
/* ITEM { 4467u,    21u, 1u } wfAccFactor[13] */
/* ITEM { 4468u,    19u, 1u } wfAccFactor[14] */
/* ITEM { 4469u,    19u, 1u } wfAccFactor[15] */
/* ITEM { 4470u,    75u, 1u } wfDecPct */
/* ITEM { 4471u,    44u, 1u } wfFastAcc */
/* ITEM { 4472u,    36u, 1u } wfFastDec */
/* ITEM { 4473u,    25u, 1u } wfFastRelease */
/* ITEM { 4474u,    34u, 1u } wfSlowRelease */
/* ITEM { 4475u,     4u, 1u } wfFastMin */
/* ITEM { 4421u,   100u, 1u } lateShotPct */
/* ITEM { 4422u,    20u, 1u } lateShotMinUs */
/* ITEM { 4476u,    15u, 1u } coastRpm */
/* ITEM { 4477u,     8u, 1u } idleDAirX10 */
/* ITEM { 4478u,    44u, 1u } dfcoResumeLift */
/* ITEM { 4347u,     0u, 1u } canEnable */
/* ITEM { 4348u,     1u, 1u } canVag */
/* ITEM { 4349u,    10u, 1u } canVers */
/* ITEM { 4350u,    34u, 1u } canEngineCode */
/* ITEM { 4351u,    15u, 1u } canGearboxCode */
/* ITEM { 4352u,     4u, 1u } canEngineType */
/* ITEM { 4128u,   400u, 2u } canTorqueNorm */
/* ITEM { 4130u,   230u, 2u } canTorqueMax */
/* ITEM { 4132u,  2000u, 2u } canTorqueMaxRpm */
/* ITEM { 4134u,   780u, 2u } canConsumptionNorm */
/* ITEM { 4354u,     3u, 1u } canEpcSource */
/* ITEM { 4136u, 11200u, 2u } canHotClt */
/* ITEM { 4407u,     0u, 1u } purgeEnable */
/* ITEM { 4176u, 10700u, 2u } purgeCltMin */
/* ITEM { 4409u,    60u, 1u } purgeDelayS */
/* ITEM { 4410u,     5u, 1u } purgeRampS */
/* ITEM { 4408u,    15u, 1u } purgeFreqHz */
/* ITEM { 4411u,    20u, 1u } purgeLoadAx[0] */
/* ITEM { 4412u,    40u, 1u } purgeLoadAx[1] */
/* ITEM { 4413u,    60u, 1u } purgeLoadAx[2] */
/* ITEM { 4414u,    90u, 1u } purgeLoadAx[3] */
/* ITEM { 4415u,    30u, 1u } purgeDuty[0] */
/* ITEM { 4416u,    20u, 1u } purgeDuty[1] */
/* ITEM { 4417u,     8u, 1u } purgeDuty[2] */
/* ITEM { 4418u,     0u, 1u } purgeDuty[3] */
/* ITEM { 4158u,  4131u, 2u } vssPulsesPerKm */
/* ITEM { 4479u,    10u, 1u } knockBoostKpa */
/* ITEM { 4178u,    20u, 1u } etbDevCutPct */
/* ITEM { 4179u,    50u, 1u } etbDevCutTime */
/* ITEM { 4180u,     1u, 1u } etbPairAction */
/* ITEM { 4186u,    10u, 1u } idleIgnKi */
/* ITEM { 4187u,    30u, 1u } idleIgnFade */
/* ITEM { 4188u,    70u, 1u } idleCorrThr */
/* ITEM { 4189u,    20u, 1u } idleCorrPeriod */
/* ITEM { 4190u,     5u, 1u } idleCorrStep */
/* ITEM { 4191u,    30u, 1u } idleCorrMax */
/* ITEM { 4192u,     6u, 1u } idleKickDrop[0] */
/* ITEM { 4193u,    12u, 1u } idleKickDrop[1] */
/* ITEM { 4194u,    20u, 1u } idleKickDrop[2] */
/* ITEM { 4195u,     3u, 1u } idleKickStep[0] */
/* ITEM { 4196u,     6u, 1u } idleKickStep[1] */
/* ITEM { 4197u,    10u, 1u } idleKickStep[2] */
/* ITEM { 4198u,     5u, 1u } idleKickReset */
/* ITEM { 4199u,     1u, 1u } idleAdaptRate */
/* ITEM { 4200u,    20u, 1u } idleAdaptMax */
/* ITEM { 4096u, 10750u, 2u } idleAdaptClt */
/* ITEM { 4201u,    15u, 1u } stallRpm */
/* ITEM { 4202u,    20u, 1u } stallGain */
/* ITEM { 4203u,    50u, 1u } stallMax */
/* ITEM { 4212u,    30u, 1u } crankFuelHold */
/* ITEM { 4213u,    50u, 1u } crankFuelDecay */
/* ITEM { 4214u,    60u, 1u } crankFuelFloor */
/* ITEM { 4215u,    25u, 1u } firstRevsAdd */
/* ITEM { 4216u,     3u, 1u } firstRevsN */
/* ITEM { 4217u,    20u, 1u } aseHold */
/* ITEM { 4218u,     0u, 1u } wuLambdaEnable */
/* ITEM { 4098u,  9800u, 2u } wuLambdaClt[0] */
/* ITEM { 4100u, 10000u, 2u } wuLambdaClt[1] */
/* ITEM { 4102u, 10200u, 2u } wuLambdaClt[2] */
/* ITEM { 4104u, 10400u, 2u } wuLambdaClt[3] */
/* ITEM { 4106u, 10600u, 2u } wuLambdaClt[4] */
/* ITEM { 4108u, 10700u, 2u } wuLambdaClt[5] */
/* ITEM { 4219u,    30u, 1u } wuLambdaVal[0] */
/* ITEM { 4220u,    34u, 1u } wuLambdaVal[1] */
/* ITEM { 4221u,    40u, 1u } wuLambdaVal[2] */
/* ITEM { 4222u,    48u, 1u } wuLambdaVal[3] */
/* ITEM { 4223u,    56u, 1u } wuLambdaVal[4] */
/* ITEM { 4224u,    60u, 1u } wuLambdaVal[5] */
/* ITEM { 4227u,    20u, 1u } dfcoCutTime */
/* ITEM { 4228u,    20u, 1u } dfcoRestoreTime */
/* ITEM { 4229u,    10u, 1u } dfcoRestoreAdd */
/* ITEM { 4230u,    30u, 1u } o2SatLambda */
/* ITEM { 4231u,    10u, 1u } o2SatRecLambda */
/* ITEM { 4232u,    15u, 1u } o2SatRecTime */
/* ITEM { 4233u,    15u, 1u } o2SatTps */
/* ITEM { 4234u,    15u, 1u } stftLeanLock */
/* ITEM { 4235u,     0u, 1u } stftKp[0] */
/* ITEM { 4236u,     0u, 1u } stftKp[1] */
/* ITEM { 4237u,    10u, 1u } stftKp[2] */
/* ITEM { 4238u,    10u, 1u } stftKp[3] */
/* ITEM { 4239u,     0u, 1u } knockAmpEnable */
/* ITEM { 4240u,    20u, 1u } knockAmpRpmAx[0] */
/* ITEM { 4241u,    35u, 1u } knockAmpRpmAx[1] */
/* ITEM { 4242u,    50u, 1u } knockAmpRpmAx[2] */
/* ITEM { 4243u,    65u, 1u } knockAmpRpmAx[3] */
/* ITEM { 4244u,    15u, 1u } knockAmpAx[0] */
/* ITEM { 4245u,    20u, 1u } knockAmpAx[1] */
/* ITEM { 4246u,    30u, 1u } knockAmpAx[2] */
/* ITEM { 4247u,    40u, 1u } knockAmpAx[3] */
/* ITEM { 4248u,     6u, 1u } knockAmpMap[0] */
/* ITEM { 4249u,     6u, 1u } knockAmpMap[1] */
/* ITEM { 4250u,     6u, 1u } knockAmpMap[2] */
/* ITEM { 4251u,     6u, 1u } knockAmpMap[3] */
/* ITEM { 4252u,     8u, 1u } knockAmpMap[4] */
/* ITEM { 4253u,     8u, 1u } knockAmpMap[5] */
/* ITEM { 4254u,     8u, 1u } knockAmpMap[6] */
/* ITEM { 4255u,     8u, 1u } knockAmpMap[7] */
/* ITEM { 4256u,    10u, 1u } knockAmpMap[8] */
/* ITEM { 4257u,    10u, 1u } knockAmpMap[9] */
/* ITEM { 4258u,    10u, 1u } knockAmpMap[10] */
/* ITEM { 4259u,    10u, 1u } knockAmpMap[11] */
/* ITEM { 4260u,    14u, 1u } knockAmpMap[12] */
/* ITEM { 4261u,    14u, 1u } knockAmpMap[13] */
/* ITEM { 4262u,    12u, 1u } knockAmpMap[14] */
/* ITEM { 4263u,    12u, 1u } knockAmpMap[15] */
/* ITEM { 4264u,     0u, 1u } knockAdaptMode */
/* ITEM { 4265u,     2u, 1u } knockAdaptCyl */
/* ITEM { 4266u,    50u, 1u } knockAdaptAttack */
/* ITEM { 4267u,     5u, 1u } knockAdaptDecay */
/* ITEM { 4268u,    24u, 1u } knockAdaptMax */
/* ITEM { 4269u,    20u, 1u } knockAdaptLoadAx[0] */
/* ITEM { 4270u,    40u, 1u } knockAdaptLoadAx[1] */
/* ITEM { 4271u,    60u, 1u } knockAdaptLoadAx[2] */
/* ITEM { 4272u,    80u, 1u } knockAdaptLoadAx[3] */
/* ITEM { 4273u,    20u, 1u } boostIRpmAx[0] */
/* ITEM { 4274u,    30u, 1u } boostIRpmAx[1] */
/* ITEM { 4275u,    40u, 1u } boostIRpmAx[2] */
/* ITEM { 4276u,    50u, 1u } boostIRpmAx[3] */
/* ITEM { 4277u,    60u, 1u } boostIRpmAx[4] */
/* ITEM { 4278u,    70u, 1u } boostIRpmAx[5] */
/* ITEM { 4279u,    20u, 1u } boostIMin[0] */
/* ITEM { 4280u,    20u, 1u } boostIMin[1] */
/* ITEM { 4281u,    20u, 1u } boostIMin[2] */
/* ITEM { 4282u,    20u, 1u } boostIMin[3] */
/* ITEM { 4283u,    20u, 1u } boostIMin[4] */
/* ITEM { 4284u,    20u, 1u } boostIMin[5] */
/* ITEM { 4285u,    30u, 1u } boostIMax[0] */
/* ITEM { 4286u,    30u, 1u } boostIMax[1] */
/* ITEM { 4287u,    30u, 1u } boostIMax[2] */
/* ITEM { 4288u,    25u, 1u } boostIMax[3] */
/* ITEM { 4289u,    25u, 1u } boostIMax[4] */
/* ITEM { 4290u,    25u, 1u } boostIMax[5] */
/* ITEM { 4110u, 10400u, 2u } boostLimIatAx[0] */
/* ITEM { 4112u, 10600u, 2u } boostLimIatAx[1] */
/* ITEM { 4114u, 10800u, 2u } boostLimIatAx[2] */
/* ITEM { 4116u, 11000u, 2u } boostLimIatAx[3] */
/* ITEM { 4291u,   125u, 1u } boostLimIat[0] */
/* ITEM { 4292u,   120u, 1u } boostLimIat[1] */
/* ITEM { 4293u,   100u, 1u } boostLimIat[2] */
/* ITEM { 4294u,    80u, 1u } boostLimIat[3] */
/* ITEM { 4118u, 10000u, 2u } boostLimCltAx[0] */
/* ITEM { 4120u, 10600u, 2u } boostLimCltAx[1] */
/* ITEM { 4122u, 11050u, 2u } boostLimCltAx[2] */
/* ITEM { 4124u, 11150u, 2u } boostLimCltAx[3] */
/* ITEM { 4295u,    85u, 1u } boostLimClt[0] */
/* ITEM { 4296u,   125u, 1u } boostLimClt[1] */
/* ITEM { 4297u,   125u, 1u } boostLimClt[2] */
/* ITEM { 4298u,    80u, 1u } boostLimClt[3] */
/* ITEM { 4299u,     6u, 1u } limpEnable */
/* ITEM { 4300u,    30u, 1u } limpThrottle */
/* ITEM { 4301u,    15u, 1u } limpLean */
/* ITEM { 4302u,    50u, 1u } limpLeanTps */
/* ITEM { 4303u,    20u, 1u } limpLeanTime */
/* ITEM { 4304u,   130u, 1u } limpMap */
/* ITEM { 4305u,    10u, 1u } limpMapTime */
/* ITEM { 4126u, 11150u, 2u } limpClt */
/* ITEM { 4306u,    24u, 1u } limpKnock */
/* ITEM { 4307u,     3u, 1u } limpKnockCyl */
/* ITEM { 4324u,     3u, 1u } dbwSpeedAx[0] */
/* ITEM { 4325u,    10u, 1u } dbwSpeedAx[1] */
/* ITEM { 4326u,    50u, 1u } dbwSpeedAx[2] */
/* ITEM { 4327u,   100u, 1u } dbwSpeedAx[3] */
/* ITEM { 4332u,    10u, 1u } dbwSpeedClose[0] */
/* ITEM { 4333u,    30u, 1u } dbwSpeedClose[1] */
/* ITEM { 4334u,    60u, 1u } dbwSpeedClose[2] */
/* ITEM { 4335u,    60u, 1u } dbwSpeedClose[3] */
/* ITEM { 4336u,     8u, 1u } dbwOverrunRpmAx[0] */
/* ITEM { 4337u,    15u, 1u } dbwOverrunRpmAx[1] */
/* ITEM { 4338u,    25u, 1u } dbwOverrunRpmAx[2] */
/* ITEM { 4339u,    40u, 1u } dbwOverrunRpmAx[3] */
/* ITEM { 4340u,    70u, 1u } dbwOverrunMax[0] */
/* ITEM { 4341u,    45u, 1u } dbwOverrunMax[1] */
/* ITEM { 4342u,    30u, 1u } dbwOverrunMax[2] */
/* ITEM { 4343u,    30u, 1u } dbwOverrunMax[3] */
/* ITEM { 4345u,     5u, 1u } tcRetard */
/* ITEM { 4346u,    30u, 1u } tcCut */
/* ITEM { 4181u,    25u, 1u } tpsExpected[0] */
/* ITEM { 4182u,   233u, 1u } tpsExpected[1] */
/* ITEM { 4183u,   225u, 1u } tpsExpected[2] */
/* ITEM { 4184u,    17u, 1u } tpsExpected[3] */
/* ITEM { 4185u,    25u, 1u } tpsExpTol */
/* ITEM { 1072u,  9700u, 2u } crankPwAx[0] */
/* ITEM { 1074u,  9900u, 2u } crankPwAx[1] */
/* ITEM { 1076u, 10100u, 2u } crankPwAx[2] */
/* ITEM { 1078u, 10300u, 2u } crankPwAx[3] */
/* ITEM { 1080u, 10500u, 2u } crankPwAx[4] */
/* ITEM { 1082u, 10700u, 2u } crankPwAx[5] */
/* ITEM { 1084u, 10900u, 2u } crankPwAx[6] */
/* ITEM { 1086u, 11100u, 2u } crankPwAx[7] */
/* ITEM { 1088u,  1287u, 2u } crankPwVal[0] */
/* ITEM { 1090u,  1033u, 2u } crankPwVal[1] */
/* ITEM { 1092u,   536u, 2u } crankPwVal[2] */
/* ITEM { 1094u,   344u, 2u } crankPwVal[3] */
/* ITEM { 1096u,   264u, 2u } crankPwVal[4] */
/* ITEM { 1098u,   241u, 2u } crankPwVal[5] */
/* ITEM { 1100u,   232u, 2u } crankPwVal[6] */
/* ITEM { 1102u,   228u, 2u } crankPwVal[7] */
/* ITEM {   52u,   550u, 2u } crankRpmMax */
/* ITEM { 2428u,  9800u, 2u } idleTargetAx[0] */
/* ITEM { 2430u, 10000u, 2u } idleTargetAx[1] */
/* ITEM { 2432u, 10200u, 2u } idleTargetAx[2] */
/* ITEM { 2434u, 10400u, 2u } idleTargetAx[3] */
/* ITEM { 2436u, 10600u, 2u } idleTargetAx[4] */
/* ITEM { 2438u, 10800u, 2u } idleTargetAx[5] */
/* ITEM { 2440u, 11000u, 2u } idleTargetAx[6] */
/* ITEM { 2442u, 11200u, 2u } idleTargetAx[7] */
/* ITEM { 2444u,  1250u, 2u } idleTargetVal[0] */
/* ITEM { 2446u,  1200u, 2u } idleTargetVal[1] */
/* ITEM { 2448u,  1150u, 2u } idleTargetVal[2] */
/* ITEM { 2450u,  1050u, 2u } idleTargetVal[3] */
/* ITEM { 2452u,   900u, 2u } idleTargetVal[4] */
/* ITEM { 2454u,   850u, 2u } idleTargetVal[5] */
/* ITEM { 2456u,   850u, 2u } idleTargetVal[6] */
/* ITEM { 2458u,   850u, 2u } idleTargetVal[7] */
static const unsigned char HC_PRESET_MEM runs_vag_18t_me75_bfb[] = {
    0x00u, 0x02u, 10u, /* offset 2 */
        0x04u, 0x04u, 0x00u, 0x00u, 0x15u, 0x18u, 0x07u, 0x08u, 0x0Eu, 0x10u,
    0x0Cu, 0xEAu, 1u, /* offset 3306 */
        0x01u,
    0x09u, 0xD4u, 4u, /* offset 2516 */
        0x01u, 0x01u, 0x01u, 0x01u,
    0x00u, 0x14u, 8u, /* offset 20 */
        0x00u, 0x3Cu, 0x02u, 0x00u, 0x00u, 0x19u, 0x02u, 0xC8u,
    0x09u, 0xEBu, 1u, /* offset 2539 */
        0x01u,
    0x00u, 0x20u, 1u, /* offset 32 */
        0x01u,
    0x09u, 0xEAu, 1u, /* offset 2538 */
        0x02u,
    0x00u, 0x1Cu, 4u, /* offset 28 */
        0x1Du, 0x4Cu, 0x00u, 0x50u,
    0x09u, 0xF7u, 24u, /* offset 2551 */
        0x60u, 0x59u, 0x61u, 0x58u, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu,
        0x66u, 0x5Fu, 0x67u, 0x5Eu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu,
    0x00u, 0x22u, 4u, /* offset 34 */
        0x00u, 0x03u, 0x01u, 0x02u,
    0x00u, 0x2Au, 4u, /* offset 42 */
        0x00u, 0x03u, 0x01u, 0x02u,
    0x09u, 0xF4u, 3u, /* offset 2548 */
        0x52u, 0x56u, 0xFFu,
    0x0Au, 0x13u, 4u, /* offset 2579 */
        0x5Cu, 0x54u, 0x23u, 0x22u,
    0x0Au, 0x0Fu, 1u, /* offset 2575 */
        0x65u,
    0x0Au, 0x11u, 2u, /* offset 2577 */
        0x5Du, 0x55u,
    0x09u, 0xE8u, 2u, /* offset 2536 */
        0x00u, 0x01u,
    0x0Au, 0xAAu, 1u, /* offset 2730 */
        0x01u,
    0x00u, 0x3Au, 2u, /* offset 58 */
        0x11u, 0x30u,
    0x0Au, 0x46u, 2u, /* offset 2630 */
        0x01u, 0x01u,
    0x0Au, 0x42u, 2u, /* offset 2626 */
        0x00u, 0x0Fu,
    0x0Au, 0x49u, 1u, /* offset 2633 */
        0x00u,
    0x0Au, 0x1Fu, 1u, /* offset 2591 */
        0x41u,
    0x04u, 0x80u, 64u, /* offset 1152 */
        0x00u, 0x1Cu, 0x00u, 0x24u, 0x00u, 0x34u, 0x00u, 0x44u, 0x00u, 0x58u, 0x00u, 0x70u,
        0x00u, 0x94u, 0x00u, 0xBCu, 0x01u, 0x38u, 0x01u, 0x88u, 0x02u, 0xA4u, 0x02u, 0xF8u,
        0x03u, 0x3Cu, 0x03u, 0x6Cu, 0x03u, 0x88u, 0x03u, 0x98u, 0x2Cu, 0xA8u, 0x2Cu, 0x22u,
        0x2Bu, 0x5Eu, 0x2Au, 0xF6u, 0x2Au, 0x94u, 0x2Au, 0x32u, 0x29u, 0xCAu, 0x29u, 0x68u,
        0x28u, 0x9Eu, 0x28u, 0x3Cu, 0x27u, 0x10u, 0x26u, 0xAEu, 0x26u, 0x46u, 0x25u, 0xE4u,
        0x25u, 0x82u, 0x25u, 0x30u,
    0x04u, 0xE6u, 64u, /* offset 1254 */
        0x00u, 0x20u, 0x00u, 0x30u, 0x00u, 0x48u, 0x00u, 0x5Cu, 0x00u, 0x74u, 0x00u, 0x94u,
        0x00u, 0xC0u, 0x00u, 0xF4u, 0x01u, 0x34u, 0x01u, 0xB0u, 0x02u, 0x3Cu, 0x02u, 0x98u,
        0x02u, 0xE8u, 0x03u, 0x30u, 0x03u, 0x60u, 0x03u, 0x84u, 0x2Cu, 0x8Au, 0x2Bu, 0xC0u,
        0x2Au, 0xF6u, 0x2Au, 0x94u, 0x2Au, 0x32u, 0x29u, 0xCAu, 0x29u, 0x68u, 0x29u, 0x06u,
        0x28u, 0x9Eu, 0x28u, 0x08u, 0x27u, 0x72u, 0x27u, 0x10u, 0x26u, 0xAEu, 0x26u, 0x46u,
        0x25u, 0xE4u, 0x25u, 0x82u,
    0x0Au, 0x21u, 1u, /* offset 2593 */
        0x68u,
    0x09u, 0xCEu, 2u, /* offset 2510 */
        0x06u, 0xF5u,
    0x0Au, 0x4Eu, 4u, /* offset 2638 */
        0x01u, 0x2Du, 0x01u, 0x2Cu,
    0x0Eu, 0xF9u, 3u, /* offset 3833 */
        0x01u, 0x01u, 0x2Cu,
    0x04u, 0x70u, 16u, /* offset 1136 */
        0x05u, 0x7Du, 0x05u, 0x73u, 0x03u, 0x6Du, 0x02u, 0x60u, 0x02u, 0x0Fu, 0x01u, 0xBEu,
        0x01u, 0x4Bu, 0x01u, 0x4Bu,
    0x04u, 0x60u, 16u, /* offset 1120 */
        0x03u, 0xE8u, 0x03u, 0x20u, 0x01u, 0xA4u, 0x01u, 0x40u, 0x01u, 0x22u, 0x01u, 0x0Eu,
        0x00u, 0xF0u, 0x00u, 0xC8u,
    0x04u, 0x50u, 16u, /* offset 1104 */
        0x02u, 0x56u, 0x03u, 0x23u, 0x03u, 0xE8u, 0x04u, 0xADu, 0x05u, 0x16u, 0x05u, 0x79u,
        0x06u, 0x3Eu, 0x07u, 0x03u,
    0x0Au, 0x52u, 2u, /* offset 2642 */
        0x00u, 0x00u,
    0x04u, 0xC0u, 4u, /* offset 1216 */
        0x00u, 0x00u, 0x0Au, 0x52u,
    0x04u, 0xD4u, 1u, /* offset 1236 */
        0x01u,
    0x0Eu, 0x7Eu, 2u, /* offset 3710 */
        0x00u, 0x02u,
    0x0Eu, 0x81u, 1u, /* offset 3713 */
        0x02u,
    0x02u, 0x80u, 64u, /* offset 640 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x0Au,
        0x00u, 0x14u, 0x00u, 0x1Eu, 0x00u, 0x28u, 0x00u, 0x37u, 0x00u, 0x46u, 0x00u, 0x64u,
        0x00u, 0x82u, 0x00u, 0xA0u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x03u, 0xE8u,
    0x00u, 0x80u, 254u, /* offset 128 */
        0x00u, 0x5Au, 0x00u, 0x30u, 0x00u, 0x20u, 0x00u, 0x18u, 0x00u, 0x14u, 0x00u, 0x10u,
        0x00u, 0x0Eu, 0x00u, 0x0Cu, 0x00u, 0x0Bu, 0x00u, 0x0Au, 0x00u, 0x09u, 0x00u, 0x08u,
        0x00u, 0x08u, 0x00u, 0x07u, 0x00u, 0x07u, 0x00u, 0x06u, 0x00u, 0xB5u, 0x00u, 0x5Fu,
        0x00u, 0x40u, 0x00u, 0x30u, 0x00u, 0x27u, 0x00u, 0x20u, 0x00u, 0x1Cu, 0x00u, 0x18u,
        0x00u, 0x16u, 0x00u, 0x14u, 0x00u, 0x12u, 0x00u, 0x10u, 0x00u, 0x0Fu, 0x00u, 0x0Eu,
        0x00u, 0x0Du, 0x00u, 0x0Cu, 0x01u, 0x2Du, 0x00u, 0x9Fu, 0x00u, 0x6Au, 0x00u, 0x4Fu,
        0x00u, 0x40u, 0x00u, 0x35u, 0x00u, 0x2Eu, 0x00u, 0x28u, 0x00u, 0x24u, 0x00u, 0x20u,
        0x00u, 0x1Du, 0x00u, 0x1Bu, 0x00u, 0x19u, 0x00u, 0x17u, 0x00u, 0x15u, 0x00u, 0x14u,
        0x01u, 0xBCu, 0x00u, 0xEAu, 0x00u, 0x9Du, 0x00u, 0x76u, 0x00u, 0x5Fu, 0x00u, 0x4Fu,
        0x00u, 0x44u, 0x00u, 0x3Cu, 0x00u, 0x35u, 0x00u, 0x30u, 0x00u, 0x2Cu, 0x00u, 0x28u,
        0x00u, 0x25u, 0x00u, 0x22u, 0x00u, 0x20u, 0x00u, 0x1Eu, 0x02u, 0x2Du, 0x01u, 0x35u,
        0x00u, 0xD1u, 0x00u, 0x9Du, 0x00u, 0x7Eu, 0x00u, 0x69u, 0x00u, 0x5Au, 0x00u, 0x4Fu,
        0x00u, 0x47u, 0x00u, 0x40u, 0x00u, 0x3Au, 0x00u, 0x35u, 0x00u, 0x31u, 0x00u, 0x2Eu,
        0x00u, 0x2Bu, 0x00u, 0x28u, 0x02u, 0xA8u, 0x01u, 0xC0u, 0x01u, 0x2Eu, 0x00u, 0xE2u,
        0x00u, 0xB5u, 0x00u, 0x98u, 0x00u, 0x82u, 0x00u, 0x71u, 0x00u, 0x64u, 0x00u, 0x5Au,
        0x00u, 0x53u, 0x00u, 0x4Cu, 0x00u, 0x46u, 0x00u, 0x41u, 0x00u, 0x3Du, 0x00u, 0x39u,
        0x02u, 0xE5u, 0x02u, 0x2Fu, 0x01u, 0x8Bu, 0x01u, 0x28u, 0x00u, 0xEDu, 0x00u, 0xC6u,
        0x00u, 0xA9u, 0x00u, 0x92u, 0x00u, 0x81u, 0x00u, 0x75u, 0x00u, 0x6Cu, 0x00u, 0x63u,
        0x00u, 0x5Bu, 0x00u, 0x55u, 0x00u, 0x4Fu, 0x00u, 0x4Au, 0x03u, 0x1Fu, 0x02u, 0xB7u,
        0x02u, 0x37u, 0x01u, 0xBCu, 0x01u, 0x66u, 0x01u, 0x2Eu, 0x01u, 0x04u, 0x00u, 0xE4u,
        0x00u, 0xCBu, 0x00u, 0xB5u, 0x00u, 0xA3u, 0x00u, 0x94u, 0x00u, 0x88u, 0x00u, 0x7Eu,
        0x00u, 0x75u,
    0x01u, 0x7Eu, 254u, /* offset 382 */
        0x00u, 0x6Eu, 0x03u, 0x34u, 0x02u, 0xF6u, 0x02u, 0x9Fu, 0x02u, 0x42u, 0x01u, 0xECu,
        0x01u, 0xA7u, 0x01u, 0x71u, 0x01u, 0x45u, 0x01u, 0x22u, 0x01u, 0x04u, 0x00u, 0xEBu,
        0x00u, 0xD4u, 0x00u, 0xC0u, 0x00u, 0xB2u, 0x00u, 0xA6u, 0x00u, 0x9Cu, 0x03u, 0x41u,
        0x03u, 0x1Fu, 0x02u, 0xE9u, 0x02u, 0xACu, 0x02u, 0x63u, 0x02u, 0x1Du, 0x01u, 0xDFu,
        0x01u, 0xACu, 0x01u, 0x83u, 0x01u, 0x5Fu, 0x01u, 0x42u, 0x01u, 0x23u, 0x01u, 0x08u,
        0x00u, 0xF4u, 0x00u, 0xE4u, 0x00u, 0xD6u, 0x03u, 0x49u, 0x03u, 0x3Au, 0x03u, 0x1Eu,
        0x02u, 0xFFu, 0x02u, 0xCEu, 0x02u, 0x99u, 0x02u, 0x65u, 0x02u, 0x31u, 0x02u, 0x02u,
        0x01u, 0xD9u, 0x01u, 0xB5u, 0x01u, 0x8Du, 0x01u, 0x6Bu, 0x01u, 0x51u, 0x01u, 0x3Bu,
        0x01u, 0x27u, 0x03u, 0x4Du, 0x03u, 0x49u, 0x03u, 0x3Du, 0x03u, 0x33u, 0x03u, 0x1Cu,
        0x03u, 0x05u, 0x02u, 0xEEu, 0x02u, 0xCBu, 0x02u, 0xA6u, 0x02u, 0x80u, 0x02u, 0x54u,
        0x02u, 0x27u, 0x01u, 0xFDu, 0x01u, 0xDAu, 0x01u, 0xBBu, 0x01u, 0xA0u, 0x03u, 0x4Fu,
        0x03u, 0x4Eu, 0x03u, 0x48u, 0x03u, 0x46u, 0x03u, 0x39u, 0x03u, 0x2Eu, 0x03u, 0x24u,
        0x03u, 0x0Au, 0x02u, 0xF0u, 0x02u, 0xDCu, 0x02u, 0xC4u, 0x02u, 0x9Du, 0x02u, 0x78u,
        0x02u, 0x57u, 0x02u, 0x39u, 0x02u, 0x1Cu, 0x03u, 0x50u, 0x03u, 0x54u, 0x03u, 0x53u,
        0x03u, 0x59u, 0x03u, 0x58u, 0x03u, 0x5Cu, 0x03u, 0x64u, 0x03u, 0x5Bu, 0x03u, 0x53u,
        0x03u, 0x56u, 0x03u, 0x56u, 0x03u, 0x3Au, 0x03u, 0x1Eu, 0x03u, 0x08u, 0x02u, 0xF3u,
        0x02u, 0xDEu, 0x03u, 0x51u, 0x03u, 0x55u, 0x03u, 0x56u, 0x03u, 0x5Fu, 0x03u, 0x60u,
        0x03u, 0x68u, 0x03u, 0x75u, 0x03u, 0x71u, 0x03u, 0x6Fu, 0x03u, 0x7Bu, 0x03u, 0x83u,
        0x03u, 0x6Cu, 0x03u, 0x55u, 0x03u, 0x44u, 0x03u, 0x36u, 0x03u, 0x26u, 0x03u, 0x52u,
        0x03u, 0x58u, 0x03u, 0x5Au, 0x03u, 0x65u, 0x03u, 0x6Au, 0x03u, 0x78u, 0x03u, 0x8Du,
        0x03u, 0x90u, 0x03u, 0x97u, 0x03u, 0xAFu, 0x03u, 0xC7u, 0x03u, 0xB8u, 0x03u, 0xAAu,
        0x03u, 0xA4u,
    0x02u, 0x7Cu, 4u, /* offset 636 */
        0x03u, 0xA1u, 0x03u, 0x9Eu,
    0x04u, 0xD8u, 1u, /* offset 1240 */
        0x00u,
    0x0Au, 0x4Cu, 2u, /* offset 2636 */
        0x05u, 0xBEu,
    0x04u, 0xDAu, 4u, /* offset 1242 */
        0x14u, 0x00u, 0xB7u, 0x98u,
    0x05u, 0x2Au, 2u, /* offset 1322 */
        0x44u, 0xC0u,
    0x05u, 0x34u, 32u, /* offset 1332 */
        0x00u, 0x00u, 0x00u, 0x0Au, 0x00u, 0x32u, 0x00u, 0x46u, 0x00u, 0x8Cu, 0x02u, 0x8Au,
        0x02u, 0x94u, 0x03u, 0xE8u, 0x03u, 0x52u, 0x03u, 0x52u, 0x03u, 0x84u, 0x03u, 0xE8u,
        0x04u, 0xA6u, 0x04u, 0xB0u, 0x04u, 0xECu, 0x05u, 0x00u,
    0x0Au, 0x3Cu, 2u, /* offset 2620 */
        0x01u, 0x01u,
    0x00u, 0x48u, 1u, /* offset 72 */
        0x01u,
    0x0Au, 0x78u, 1u, /* offset 2680 */
        0x01u,
    0x09u, 0xECu, 2u, /* offset 2540 */
        0xFCu, 0xF4u,
    0x02u, 0xC0u, 32u, /* offset 704 */
        0x01u, 0xF4u, 0x03u, 0x20u, 0x03u, 0xE8u, 0x04u, 0xE2u, 0x05u, 0xDCu, 0x06u, 0xD6u,
        0x07u, 0xD0u, 0x09u, 0xC4u, 0x0Bu, 0xB8u, 0x0Du, 0xACu, 0x0Fu, 0xA0u, 0x11u, 0x94u,
        0x13u, 0x88u, 0x15u, 0x7Cu, 0x17u, 0x70u, 0x1Au, 0x90u,
    0x0Cu, 0xECu, 1u, /* offset 3308 */
        0x03u,
    0x02u, 0xE0u, 32u, /* offset 736 */
        0x00u, 0x64u, 0x00u, 0x96u, 0x00u, 0xC8u, 0x01u, 0x0Eu, 0x01u, 0x5Eu, 0x01u, 0xC2u,
        0x02u, 0x26u, 0x02u, 0x8Au, 0x03u, 0x20u, 0x03u, 0x84u, 0x03u, 0xE8u, 0x04u, 0x4Cu,
        0x04u, 0xB0u, 0x05u, 0x14u, 0x05u, 0x78u, 0x06u, 0x40u,
    0x0Cu, 0xEEu, 64u, /* offset 3310 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x0Au,
        0x00u, 0x14u, 0x00u, 0x1Eu, 0x00u, 0x28u, 0x00u, 0x37u, 0x00u, 0x46u, 0x00u, 0x64u,
        0x00u, 0x82u, 0x00u, 0xA0u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x03u, 0xE8u,
    0x0Du, 0x3Eu, 16u, /* offset 3390 */
        0x00u, 0x00u, 0x00u, 0x32u, 0x00u, 0x64u, 0x00u, 0xC8u, 0x01u, 0x90u, 0x02u, 0x58u,
        0x03u, 0x20u, 0x03u, 0xE8u,
    0x0Du, 0x2Eu, 16u, /* offset 3374 */
        0x03u, 0x20u, 0x05u, 0xDCu, 0x07u, 0xD0u, 0x09u, 0xC4u, 0x0Bu, 0xB8u, 0x0Fu, 0xA0u,
        0x13u, 0x88u, 0x19u, 0x64u,
    0x0Du, 0x4Eu, 64u, /* offset 3406 */
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x69u, 0x73u, 0x7Du, 0x7Du, 0x78u, 0x73u,
        0x64u, 0x64u, 0x6Eu, 0x7Du, 0x8Cu, 0x8Cu, 0x87u, 0x7Du, 0x64u, 0x69u, 0x73u, 0x87u,
        0x96u, 0x96u, 0x91u, 0x87u,
    0x0Du, 0xA5u, 1u, /* offset 3493 */
        0x00u,
    0x0Du, 0xB2u, 8u, /* offset 3506 */
        0x0Au, 0x00u, 0x05u, 0x0Au, 0x0Au, 0x00u, 0x00u, 0x0Au,
    0x0Du, 0xACu, 2u, /* offset 3500 */
        0x02u, 0x28u,
    0x09u, 0x72u, 2u, /* offset 2418 */
        0x07u, 0xD0u,
    0x09u, 0x76u, 2u, /* offset 2422 */
        0x06u, 0x40u,
    0x09u, 0x74u, 2u, /* offset 2420 */
        0x00u, 0x14u,
    0x0Au, 0x6Eu, 2u, /* offset 2670 */
        0x2Bu, 0x8Eu,
    0x09u, 0x7Au, 1u, /* offset 2426 */
        0x01u,
    0x09u, 0xACu, 16u, /* offset 2476 */
        0x00u, 0x4Bu, 0x00u, 0x44u, 0x00u, 0x34u, 0x00u, 0x25u, 0x00u, 0x1Eu, 0x00u, 0x1Au,
        0x00u, 0x1Au, 0x00u, 0x1Au,
    0x09u, 0xC2u, 2u, /* offset 2498 */
        0x01u, 0x2Cu,
    0x09u, 0xC0u, 2u, /* offset 2496 */
        0x00u, 0x14u,
    0x09u, 0xBCu, 4u, /* offset 2492 */
        0x00u, 0x03u, 0x00u, 0x02u,
    0x0Au, 0x96u, 4u, /* offset 2710 */
        0x00u, 0x14u, 0x03u, 0xE8u,
    0x0Eu, 0xFEu, 255u, /* offset 3838 */
        0x40u, 0x40u, 0x40u, 0x40u, 0x42u, 0x48u, 0x50u, 0x5Fu, 0x61u, 0x61u, 0x60u, 0x60u,
        0x64u, 0x6Bu, 0x72u, 0x78u, 0x40u, 0x40u, 0x40u, 0x40u, 0x42u, 0x48u, 0x50u, 0x5Fu,
        0x61u, 0x61u, 0x60u, 0x60u, 0x64u, 0x6Bu, 0x72u, 0x78u, 0x40u, 0x40u, 0x40u, 0x40u,
        0x42u, 0x48u, 0x50u, 0x73u, 0x7Bu, 0x7Cu, 0x7Eu, 0x77u, 0x75u, 0x74u, 0x77u, 0x7Au,
        0x3Du, 0x40u, 0x40u, 0x40u, 0x42u, 0x48u, 0x50u, 0x70u, 0x77u, 0x79u, 0x7Au, 0x76u,
        0x73u, 0x72u, 0x75u, 0x79u, 0x36u, 0x40u, 0x40u, 0x40u, 0x42u, 0x48u, 0x50u, 0x6Bu,
        0x72u, 0x73u, 0x75u, 0x73u, 0x6Fu, 0x6Fu, 0x73u, 0x78u, 0x31u, 0x46u, 0x4Fu, 0x55u,
        0x57u, 0x5Cu, 0x5Eu, 0x66u, 0x6Cu, 0x6Du, 0x6Fu, 0x6Du, 0x6Au, 0x6Au, 0x6Eu, 0x73u,
        0x2Cu, 0x3Eu, 0x47u, 0x4Du, 0x50u, 0x54u, 0x58u, 0x61u, 0x66u, 0x68u, 0x6Au, 0x68u,
        0x66u, 0x66u, 0x6Au, 0x6Eu, 0x28u, 0x35u, 0x3Cu, 0x45u, 0x49u, 0x4Du, 0x51u, 0x5Cu,
        0x61u, 0x64u, 0x66u, 0x64u, 0x63u, 0x63u, 0x67u, 0x6Au, 0x28u, 0x2Du, 0x31u, 0x39u,
        0x3Du, 0x42u, 0x45u, 0x53u, 0x58u, 0x5Cu, 0x5Eu, 0x5Eu, 0x5Bu, 0x5Du, 0x63u, 0x66u,
        0x28u, 0x29u, 0x2Cu, 0x31u, 0x37u, 0x3Bu, 0x3Eu, 0x4Au, 0x52u, 0x58u, 0x58u, 0x58u,
        0x56u, 0x5Au, 0x60u, 0x62u, 0x28u, 0x28u, 0x2Au, 0x2Eu, 0x32u, 0x36u, 0x39u, 0x44u,
        0x4Cu, 0x51u, 0x4Fu, 0x51u, 0x52u, 0x55u, 0x5Au, 0x5Du, 0x28u, 0x28u, 0x28u, 0x28u,
        0x2Bu, 0x2Du, 0x30u, 0x3Du, 0x42u, 0x46u, 0x45u, 0x47u, 0x48u, 0x4Cu, 0x51u, 0x53u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x2Au, 0x2Cu, 0x38u, 0x3Cu, 0x40u, 0x40u, 0x42u,
        0x44u, 0x48u, 0x4Cu, 0x4Eu, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x33u,
        0x36u, 0x3Bu, 0x3Cu, 0x3Eu, 0x41u, 0x44u, 0x48u, 0x4Au, 0x28u, 0x28u, 0x28u, 0x28u,
        0x28u, 0x28u, 0x28u, 0x2Du, 0x30u, 0x36u, 0x39u, 0x3Bu, 0x3Cu, 0x40u, 0x44u, 0x47u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x2Au, 0x30u, 0x33u, 0x34u,
        0x36u, 0x3Au, 0x3Eu,
    0x0Fu, 0xFDu, 1u, /* offset 4093 */
        0x40u,
    0x03u, 0x00u, 255u, /* offset 768 */
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x81u, 0x81u, 0x79u, 0x79u,
        0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x81u, 0x81u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u,
        0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x81u, 0x81u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u,
        0x79u, 0x79u, 0x79u,
    0x03u, 0xFFu, 49u, /* offset 1023 */
        0x79u, 0x25u, 0xE4u, 0x26u, 0x48u, 0x26u, 0xACu, 0x27u, 0x10u, 0x27u, 0x74u, 0x27u,
        0xD8u, 0x28u, 0x3Cu, 0x28u, 0xA0u, 0x29u, 0x04u, 0x29u, 0x68u, 0x29u, 0xCCu, 0x2Au,
        0x30u, 0x2Au, 0x94u, 0x2Au, 0xF8u, 0x2Bu, 0x5Cu, 0x2Bu, 0xC0u, 0x96u, 0x8Fu, 0x88u,
        0x82u, 0x7Du, 0x78u, 0x73u, 0x6Eu, 0x6Au, 0x67u, 0x65u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u,
    0x0Au, 0xACu, 1u, /* offset 2732 */
        0x01u,
    0x0Au, 0xB0u, 48u, /* offset 2736 */
        0x46u, 0x46u, 0x46u, 0x45u, 0x44u, 0x43u, 0x42u, 0x41u, 0x40u, 0x3Fu, 0x3Eu, 0x3Cu,
        0x3Cu, 0x3Cu, 0x3Cu, 0x3Cu, 0x64u, 0x55u, 0x46u, 0x3Cu, 0x32u, 0x28u, 0x20u, 0x1Au,
        0x16u, 0x13u, 0x11u, 0x0Fu, 0x0Fu, 0x0Fu, 0x0Fu, 0x0Fu, 0x64u, 0x5Au, 0x4Bu, 0x37u,
        0x26u, 0x19u, 0x11u, 0x0Cu, 0x09u, 0x06u, 0x04u, 0x03u, 0x03u, 0x03u, 0x03u, 0x03u,
    0x0Au, 0xAEu, 2u, /* offset 2734 */
        0x3Au, 0x98u,
    0x0Au, 0xE0u, 65u, /* offset 2784 */
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0xFFu, 0xECu, 0xFFu, 0xCEu, 0x26u, 0x48u, 0x27u, 0x10u,
        0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u, 0x2Au, 0xF8u, 0x2Bu, 0xC0u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0xFFu, 0xF6u, 0xFFu, 0xE2u,
        0xFFu, 0xCEu, 0xFFu, 0xBAu, 0x01u,
    0x0Bu, 0x22u, 14u, /* offset 2850 */
        0x00u, 0x64u, 0xFFu, 0x9Cu, 0x00u, 0x64u, 0x03u, 0xE8u, 0x00u, 0x0Fu, 0x03u, 0xE8u,
        0x05u, 0xDCu,
    0x0Au, 0x9Cu, 2u, /* offset 2716 */
        0x0Bu, 0xB8u,
    0x0Au, 0x20u, 1u, /* offset 2592 */
        0x25u,
    0x0Bu, 0x31u, 1u, /* offset 2865 */
        0x2Fu,
    0x0Bu, 0x30u, 1u, /* offset 2864 */
        0x00u,
    0x0Bu, 0x32u, 1u, /* offset 2866 */
        0x01u,
    0x0Bu, 0x34u, 4u, /* offset 2868 */
        0x0Bu, 0xB8u, 0x03u, 0xE8u,
    0x0Bu, 0xA0u, 2u, /* offset 2976 */
        0x00u, 0x00u,
    0x0Au, 0x22u, 1u, /* offset 2594 */
        0x73u,
    0x0Bu, 0xA4u, 2u, /* offset 2980 */
        0x00u, 0xFAu,
    0x0Bu, 0x38u, 1u, /* offset 2872 */
        0x00u,
    0x0Bu, 0x9Fu, 1u, /* offset 2975 */
        0x64u,
    0x0Bu, 0x9Eu, 1u, /* offset 2974 */
        0x30u,
    0x0Bu, 0x9Du, 1u, /* offset 2973 */
        0x33u,
    0x0Bu, 0x9Cu, 1u, /* offset 2972 */
        0x0Cu,
    0x0Bu, 0x9Bu, 1u, /* offset 2971 */
        0x00u,
    0x0Bu, 0x9Au, 1u, /* offset 2970 */
        0x14u,
    0x0Bu, 0x98u, 2u, /* offset 2968 */
        0x03u, 0xE8u,
    0x0Bu, 0x96u, 2u, /* offset 2966 */
        0x00u, 0x05u,
    0x0Bu, 0x94u, 2u, /* offset 2964 */
        0x05u, 0xDCu,
    0x0Bu, 0x92u, 2u, /* offset 2962 */
        0x03u, 0xE8u,
    0x0Bu, 0x90u, 2u, /* offset 2960 */
        0x00u, 0xCCu,
    0x0Bu, 0x8Eu, 2u, /* offset 2958 */
        0x28u, 0x96u,
    0x0Bu, 0x8Cu, 2u, /* offset 2956 */
        0x01u, 0x90u,
    0x0Bu, 0x8Bu, 1u, /* offset 2955 */
        0x1Fu,
    0x0Bu, 0x8Au, 1u, /* offset 2954 */
        0x04u,
    0x0Bu, 0x89u, 1u, /* offset 2953 */
        0x10u,
    0x0Bu, 0x88u, 1u, /* offset 2952 */
        0x12u,
    0x0Bu, 0x82u, 6u, /* offset 2946 */
        0x32u, 0x32u, 0x2Eu, 0x28u, 0x24u, 0x22u,
    0x0Bu, 0x7Au, 6u, /* offset 2938 */
        0x14u, 0x28u, 0x3Cu, 0x50u, 0x64u, 0x78u,
    0x0Bu, 0x6Eu, 8u, /* offset 2926 */
        0x24u, 0x24u, 0x25u, 0x2Cu, 0x30u, 0x35u, 0x37u, 0x37u,
    0x0Bu, 0x4Eu, 32u, /* offset 2894 */
        0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u, 0x10u, 0x1Au, 0x16u, 0x17u,
        0x1Au, 0x1Bu, 0x18u, 0x18u, 0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u,
        0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u,
    0x0Bu, 0x76u, 4u, /* offset 2934 */
        0x19u, 0x26u, 0x32u, 0x41u,
    0x0Bu, 0x46u, 8u, /* offset 2886 */
        0x10u, 0x20u, 0x30u, 0x40u, 0x50u, 0x60u, 0x70u, 0x80u,
    0x0Bu, 0x3Eu, 8u, /* offset 2878 */
        0x01u, 0x01u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
    0x0Bu, 0x3Au, 4u, /* offset 2874 */
        0x02u, 0x02u, 0x02u, 0x02u,
    0x0Bu, 0x39u, 1u, /* offset 2873 */
        0x07u,
    0x06u, 0x5Au, 64u, /* offset 1626 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x32u,
        0x00u, 0x64u, 0x00u, 0x96u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x02u, 0x58u, 0x02u, 0xBCu, 0x03u, 0x20u, 0x03u, 0x52u, 0x03u, 0x84u,
        0x03u, 0xB6u, 0x03u, 0xE8u,
    0x05u, 0x5Au, 255u, /* offset 1370 */
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu,
        0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x10u, 0x10u, 0x10u, 0x10u,
        0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u,
        0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u,
        0x15u, 0x15u, 0x15u, 0x15u, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu,
        0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x21u, 0x21u, 0x21u, 0x21u,
        0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u,
        0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x4Au, 0x4Au, 0x4Au, 0x4Au,
        0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au,
        0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu,
        0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u,
        0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u,
        0x99u, 0x99u, 0x99u, 0x99u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u,
        0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u,
        0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u,
        0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u,
        0xC8u, 0xC8u, 0xC8u,
    0x06u, 0x59u, 1u, /* offset 1625 */
        0xC8u,
    0x0Du, 0xDCu, 1u, /* offset 3548 */
        0x64u,
    0x0Au, 0x86u, 5u, /* offset 2694 */
        0x01u, 0x01u, 0x04u, 0xECu, 0x02u,
    0x0Au, 0x90u, 1u, /* offset 2704 */
        0x0Au,
    0x0Au, 0x8Cu, 2u, /* offset 2700 */
        0x03u, 0x00u,
    0x0Au, 0x7Cu, 2u, /* offset 2684 */
        0x03u, 0x20u,
    0x0Au, 0xA6u, 2u, /* offset 2726 */
        0x00u, 0x8Cu,
    0x0Eu, 0xA2u, 4u, /* offset 3746 */
        0x07u, 0xD0u, 0x00u, 0x50u,
    0x0Au, 0x80u, 2u, /* offset 2688 */
        0x00u, 0x02u,
    0x05u, 0x28u, 2u, /* offset 1320 */
        0x00u, 0x01u,
    0x00u, 0x32u, 2u, /* offset 50 */
        0x1Bu, 0x58u,
    0x0Au, 0x17u, 1u, /* offset 2583 */
        0x1Au,
    0x0Au, 0x79u, 1u, /* offset 2681 */
        0x01u,
    0x11u, 0x4Du, 47u, /* offset 4429 */
        0x01u, 0x00u, 0x08u, 0x10u, 0x18u, 0x20u, 0x28u, 0x38u, 0x48u, 0x60u, 0x80u, 0xB0u,
        0xF0u, 0x15u, 0x16u, 0x18u, 0x1Du, 0x26u, 0x2Fu, 0x42u, 0x52u, 0x67u, 0x7Fu, 0x99u,
        0xB4u, 0x61u, 0x5Du, 0x58u, 0x53u, 0x4Du, 0x46u, 0x3Fu, 0x38u, 0x32u, 0x2Bu, 0x24u,
        0x1Du, 0x17u, 0x15u, 0x13u, 0x13u, 0x4Bu, 0x2Cu, 0x24u, 0x19u, 0x22u, 0x04u,
    0x11u, 0x45u, 2u, /* offset 4421 */
        0x64u, 0x14u,
    0x11u, 0x7Cu, 3u, /* offset 4476 */
        0x0Fu, 0x08u, 0x2Cu,
    0x10u, 0xFBu, 6u, /* offset 4347 */
        0x00u, 0x01u, 0x0Au, 0x22u, 0x0Fu, 0x04u,
    0x10u, 0x20u, 8u, /* offset 4128 */
        0x01u, 0x90u, 0x00u, 0xE6u, 0x07u, 0xD0u, 0x03u, 0x0Cu,
    0x11u, 0x02u, 1u, /* offset 4354 */
        0x03u,
    0x10u, 0x28u, 2u, /* offset 4136 */
        0x2Bu, 0xC0u,
    0x11u, 0x37u, 1u, /* offset 4407 */
        0x00u,
    0x10u, 0x50u, 2u, /* offset 4176 */
        0x29u, 0xCCu,
    0x11u, 0x39u, 2u, /* offset 4409 */
        0x3Cu, 0x05u,
    0x11u, 0x38u, 1u, /* offset 4408 */
        0x0Fu,
    0x11u, 0x3Bu, 8u, /* offset 4411 */
        0x14u, 0x28u, 0x3Cu, 0x5Au, 0x1Eu, 0x14u, 0x08u, 0x00u,
    0x10u, 0x3Eu, 2u, /* offset 4158 */
        0x10u, 0x23u,
    0x11u, 0x7Fu, 1u, /* offset 4479 */
        0x0Au,
    0x10u, 0x52u, 3u, /* offset 4178 */
        0x14u, 0x32u, 0x01u,
    0x10u, 0x5Au, 15u, /* offset 4186 */
        0x0Au, 0x1Eu, 0x46u, 0x14u, 0x05u, 0x1Eu, 0x06u, 0x0Cu, 0x14u, 0x03u, 0x06u, 0x0Au,
        0x05u, 0x01u, 0x14u,
    0x10u, 0x00u, 2u, /* offset 4096 */
        0x29u, 0xFEu,
    0x10u, 0x69u, 3u, /* offset 4201 */
        0x0Fu, 0x14u, 0x32u,
    0x10u, 0x74u, 7u, /* offset 4212 */
        0x1Eu, 0x32u, 0x3Cu, 0x19u, 0x03u, 0x14u, 0x00u,
    0x10u, 0x02u, 12u, /* offset 4098 */
        0x26u, 0x48u, 0x27u, 0x10u, 0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x29u, 0xCCu,
    0x10u, 0x7Bu, 6u, /* offset 4219 */
        0x1Eu, 0x22u, 0x28u, 0x30u, 0x38u, 0x3Cu,
    0x10u, 0x83u, 64u, /* offset 4227 */
        0x14u, 0x14u, 0x0Au, 0x1Eu, 0x0Au, 0x0Fu, 0x0Fu, 0x0Fu, 0x00u, 0x00u, 0x0Au, 0x0Au,
        0x00u, 0x14u, 0x23u, 0x32u, 0x41u, 0x0Fu, 0x14u, 0x1Eu, 0x28u, 0x06u, 0x06u, 0x06u,
        0x06u, 0x08u, 0x08u, 0x08u, 0x08u, 0x0Au, 0x0Au, 0x0Au, 0x0Au, 0x0Eu, 0x0Eu, 0x0Cu,
        0x0Cu, 0x00u, 0x02u, 0x32u, 0x05u, 0x18u, 0x14u, 0x28u, 0x3Cu, 0x50u, 0x14u, 0x1Eu,
        0x28u, 0x32u, 0x3Cu, 0x46u, 0x14u, 0x14u, 0x14u, 0x14u, 0x14u, 0x14u, 0x1Eu, 0x1Eu,
        0x1Eu, 0x19u, 0x19u, 0x19u,
    0x10u, 0x0Eu, 8u, /* offset 4110 */
        0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u, 0x2Au, 0xF8u,
    0x10u, 0xC3u, 4u, /* offset 4291 */
        0x7Du, 0x78u, 0x64u, 0x50u,
    0x10u, 0x16u, 8u, /* offset 4118 */
        0x27u, 0x10u, 0x29u, 0x68u, 0x2Bu, 0x2Au, 0x2Bu, 0x8Eu,
    0x10u, 0xC7u, 11u, /* offset 4295 */
        0x55u, 0x7Du, 0x7Du, 0x50u, 0x06u, 0x1Eu, 0x0Fu, 0x32u, 0x14u, 0x82u, 0x0Au,
    0x10u, 0x1Eu, 2u, /* offset 4126 */
        0x2Bu, 0x8Eu,
    0x10u, 0xD2u, 2u, /* offset 4306 */
        0x18u, 0x03u,
    0x10u, 0xE4u, 4u, /* offset 4324 */
        0x03u, 0x0Au, 0x32u, 0x64u,
    0x10u, 0xECu, 12u, /* offset 4332 */
        0x0Au, 0x1Eu, 0x3Cu, 0x3Cu, 0x08u, 0x0Fu, 0x19u, 0x28u, 0x46u, 0x2Du, 0x1Eu, 0x1Eu,
    0x10u, 0xF9u, 2u, /* offset 4345 */
        0x05u, 0x1Eu,
    0x10u, 0x55u, 5u, /* offset 4181 */
        0x19u, 0xE9u, 0xE1u, 0x11u, 0x19u,
    0x04u, 0x30u, 32u, /* offset 1072 */
        0x25u, 0xE4u, 0x26u, 0xACu, 0x27u, 0x74u, 0x28u, 0x3Cu, 0x29u, 0x04u, 0x29u, 0xCCu,
        0x2Au, 0x94u, 0x2Bu, 0x5Cu, 0x05u, 0x07u, 0x04u, 0x09u, 0x02u, 0x18u, 0x01u, 0x58u,
        0x01u, 0x08u, 0x00u, 0xF1u, 0x00u, 0xE8u, 0x00u, 0xE4u,
    0x00u, 0x34u, 2u, /* offset 52 */
        0x02u, 0x26u,
    0x09u, 0x7Cu, 32u, /* offset 2428 */
        0x26u, 0x48u, 0x27u, 0x10u, 0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u,
        0x2Au, 0xF8u, 0x2Bu, 0xC0u, 0x04u, 0xE2u, 0x04u, 0xB0u, 0x04u, 0x7Eu, 0x04u, 0x1Au,
        0x03u, 0x84u, 0x03u, 0x52u, 0x03u, 0x52u, 0x03u, 0x52u,
};
#endif

/* VAG 1.8T DBW */
#if 0 /* hanicore_presets.NOT_COMPILED */
/* ITEM {    2u,     4u, 1u } cylinders */
/* ITEM {    3u,     4u, 1u } strokes */
/* ITEM {    4u,     0u, 2u } tdcCylDegX10[0] */
/* ITEM {    6u,  5400u, 2u } tdcCylDegX10[1] */
/* ITEM {    8u,  1800u, 2u } tdcCylDegX10[2] */
/* ITEM {   10u,  3600u, 2u } tdcCylDegX10[3] */
/* ITEM { 3306u,     1u, 1u } firingOrder */
/* ITEM { 2516u,     1u, 1u } cylBank[0] */
/* ITEM { 2517u,     1u, 1u } cylBank[1] */
/* ITEM { 2518u,     1u, 1u } cylBank[2] */
/* ITEM { 2519u,     1u, 1u } cylBank[3] */
/* ITEM {   20u,    60u, 2u } syTeeth */
/* ITEM {   22u,     2u, 1u } syGap */
/* ITEM {   23u,     0u, 1u } trigEdge */
/* ITEM {   24u,    25u, 2u } trigGapRatioX10 */
/* ITEM {   26u,     2u, 1u } trigMinTeeth */
/* ITEM {   27u,   200u, 1u } trigTimeoutMs */
/* ITEM { 2539u,     1u, 1u } trigDecoder */
/* ITEM {   32u,     1u, 1u } camEnable */
/* ITEM { 2538u,     2u, 1u } syncMode */
/* ITEM {   28u,  7500u, 2u } revMax */
/* ITEM {   30u,    80u, 2u } revMin */
/* ITEM { 2551u,    96u, 1u } injPin[0] */
/* ITEM { 2552u,    89u, 1u } injPin[1] */
/* ITEM { 2553u,    97u, 1u } injPin[2] */
/* ITEM { 2554u,    88u, 1u } injPin[3] */
/* ITEM { 2555u,   255u, 1u } injPin[4] */
/* ITEM { 2556u,   255u, 1u } injPin[5] */
/* ITEM { 2557u,   255u, 1u } injPin[6] */
/* ITEM { 2558u,   255u, 1u } injPin[7] */
/* ITEM { 2559u,   255u, 1u } injPin[8] */
/* ITEM { 2560u,   255u, 1u } injPin[9] */
/* ITEM { 2561u,   255u, 1u } injPin[10] */
/* ITEM { 2562u,   255u, 1u } injPin[11] */
/* ITEM { 2563u,   102u, 1u } ignPin[0] */
/* ITEM { 2564u,    95u, 1u } ignPin[1] */
/* ITEM { 2565u,   103u, 1u } ignPin[2] */
/* ITEM { 2566u,    94u, 1u } ignPin[3] */
/* ITEM { 2567u,   255u, 1u } ignPin[4] */
/* ITEM { 2568u,   255u, 1u } ignPin[5] */
/* ITEM { 2569u,   255u, 1u } ignPin[6] */
/* ITEM { 2570u,   255u, 1u } ignPin[7] */
/* ITEM { 2571u,   255u, 1u } ignPin[8] */
/* ITEM { 2572u,   255u, 1u } ignPin[9] */
/* ITEM { 2573u,   255u, 1u } ignPin[10] */
/* ITEM { 2574u,   255u, 1u } ignPin[11] */
/* ITEM {   34u,     0u, 1u } injChannel[0] */
/* ITEM {   35u,     3u, 1u } injChannel[1] */
/* ITEM {   36u,     1u, 1u } injChannel[2] */
/* ITEM {   37u,     2u, 1u } injChannel[3] */
/* ITEM {   42u,     0u, 1u } ignChannel[0] */
/* ITEM {   43u,     3u, 1u } ignChannel[1] */
/* ITEM {   44u,     1u, 1u } ignChannel[2] */
/* ITEM {   45u,     2u, 1u } ignChannel[3] */
/* ITEM { 2548u,    82u, 1u } pinCrank */
/* ITEM { 2549u,    86u, 1u } pinCam1 */
/* ITEM { 2550u,   255u, 1u } pinCam2 */
/* ITEM { 2579u,    92u, 1u } pinTps1 */
/* ITEM { 2580u,    84u, 1u } pinTps2 */
/* ITEM { 2581u,    35u, 1u } pinApp1 */
/* ITEM { 2582u,    34u, 1u } pinApp2 */
/* ITEM { 2575u,   101u, 1u } pinMap */
/* ITEM { 2577u,    93u, 1u } pinClt */
/* ITEM { 2578u,    85u, 1u } pinIat */
/* ITEM { 2536u,     0u, 1u } injStrategy */
/* ITEM { 2537u,     1u, 1u } ignStrategy */
/* ITEM { 2730u,     1u, 1u } injTimingMode */
/* ITEM {   58u,  4400u, 2u } injStartDegX10 */
/* ITEM { 2630u,     2u, 1u } lambda1Source */
/* ITEM { 2631u,     1u, 1u } lambda1Bank */
/* ITEM { 2626u,    15u, 2u } lambda1CylMask */
/* ITEM { 2633u,     0u, 1u } lambda2Source */
/* ITEM { 2591u,    65u, 1u } pinFuelPump */
/* ITEM { 1152u,    28u, 2u } cltSensAx[0] */
/* ITEM { 1154u,    36u, 2u } cltSensAx[1] */
/* ITEM { 1156u,    52u, 2u } cltSensAx[2] */
/* ITEM { 1158u,    68u, 2u } cltSensAx[3] */
/* ITEM { 1160u,    88u, 2u } cltSensAx[4] */
/* ITEM { 1162u,   112u, 2u } cltSensAx[5] */
/* ITEM { 1164u,   148u, 2u } cltSensAx[6] */
/* ITEM { 1166u,   188u, 2u } cltSensAx[7] */
/* ITEM { 1168u,   312u, 2u } cltSensAx[8] */
/* ITEM { 1170u,   392u, 2u } cltSensAx[9] */
/* ITEM { 1172u,   676u, 2u } cltSensAx[10] */
/* ITEM { 1174u,   760u, 2u } cltSensAx[11] */
/* ITEM { 1176u,   828u, 2u } cltSensAx[12] */
/* ITEM { 1178u,   876u, 2u } cltSensAx[13] */
/* ITEM { 1180u,   904u, 2u } cltSensAx[14] */
/* ITEM { 1182u,   920u, 2u } cltSensAx[15] */
/* ITEM { 1184u, 11432u, 2u } cltSensVal[0] */
/* ITEM { 1186u, 11298u, 2u } cltSensVal[1] */
/* ITEM { 1188u, 11102u, 2u } cltSensVal[2] */
/* ITEM { 1190u, 10998u, 2u } cltSensVal[3] */
/* ITEM { 1192u, 10900u, 2u } cltSensVal[4] */
/* ITEM { 1194u, 10802u, 2u } cltSensVal[5] */
/* ITEM { 1196u, 10698u, 2u } cltSensVal[6] */
/* ITEM { 1198u, 10600u, 2u } cltSensVal[7] */
/* ITEM { 1200u, 10398u, 2u } cltSensVal[8] */
/* ITEM { 1202u, 10300u, 2u } cltSensVal[9] */
/* ITEM { 1204u, 10000u, 2u } cltSensVal[10] */
/* ITEM { 1206u,  9902u, 2u } cltSensVal[11] */
/* ITEM { 1208u,  9798u, 2u } cltSensVal[12] */
/* ITEM { 1210u,  9700u, 2u } cltSensVal[13] */
/* ITEM { 1212u,  9602u, 2u } cltSensVal[14] */
/* ITEM { 1214u,  9520u, 2u } cltSensVal[15] */
/* ITEM { 1254u,    32u, 2u } iatSensAx[0] */
/* ITEM { 1256u,    48u, 2u } iatSensAx[1] */
/* ITEM { 1258u,    72u, 2u } iatSensAx[2] */
/* ITEM { 1260u,    92u, 2u } iatSensAx[3] */
/* ITEM { 1262u,   116u, 2u } iatSensAx[4] */
/* ITEM { 1264u,   148u, 2u } iatSensAx[5] */
/* ITEM { 1266u,   192u, 2u } iatSensAx[6] */
/* ITEM { 1268u,   244u, 2u } iatSensAx[7] */
/* ITEM { 1270u,   308u, 2u } iatSensAx[8] */
/* ITEM { 1272u,   432u, 2u } iatSensAx[9] */
/* ITEM { 1274u,   572u, 2u } iatSensAx[10] */
/* ITEM { 1276u,   664u, 2u } iatSensAx[11] */
/* ITEM { 1278u,   744u, 2u } iatSensAx[12] */
/* ITEM { 1280u,   816u, 2u } iatSensAx[13] */
/* ITEM { 1282u,   864u, 2u } iatSensAx[14] */
/* ITEM { 1284u,   900u, 2u } iatSensAx[15] */
/* ITEM { 1286u, 11402u, 2u } iatSensVal[0] */
/* ITEM { 1288u, 11200u, 2u } iatSensVal[1] */
/* ITEM { 1290u, 10998u, 2u } iatSensVal[2] */
/* ITEM { 1292u, 10900u, 2u } iatSensVal[3] */
/* ITEM { 1294u, 10802u, 2u } iatSensVal[4] */
/* ITEM { 1296u, 10698u, 2u } iatSensVal[5] */
/* ITEM { 1298u, 10600u, 2u } iatSensVal[6] */
/* ITEM { 1300u, 10502u, 2u } iatSensVal[7] */
/* ITEM { 1302u, 10398u, 2u } iatSensVal[8] */
/* ITEM { 1304u, 10248u, 2u } iatSensVal[9] */
/* ITEM { 1306u, 10098u, 2u } iatSensVal[10] */
/* ITEM { 1308u, 10000u, 2u } iatSensVal[11] */
/* ITEM { 1310u,  9902u, 2u } iatSensVal[12] */
/* ITEM { 1312u,  9798u, 2u } iatSensVal[13] */
/* ITEM { 1314u,  9700u, 2u } iatSensVal[14] */
/* ITEM { 1316u,  9602u, 2u } iatSensVal[15] */
/* ITEM { 2593u,   104u, 1u } pinBoost */
/* ITEM { 2510u,  1781u, 2u } displacementCc */
/* ITEM { 2638u,   301u, 2u } injFlowCcMin */
/* ITEM { 2640u,   300u, 2u } injRefPressureKpa */
/* ITEM { 3833u,     1u, 1u } injPressMode */
/* ITEM { 3834u,   300u, 2u } fuelRegKpa */
/* ITEM { 1136u,  1877u, 2u } deadtimeVal[0] */
/* ITEM { 1138u,  1850u, 2u } deadtimeVal[1] */
/* ITEM { 1140u,  1085u, 2u } deadtimeVal[2] */
/* ITEM { 1142u,   685u, 2u } deadtimeVal[3] */
/* ITEM { 1144u,   557u, 2u } deadtimeVal[4] */
/* ITEM { 1146u,   437u, 2u } deadtimeVal[5] */
/* ITEM { 1148u,   267u, 2u } deadtimeVal[6] */
/* ITEM { 1150u,   267u, 2u } deadtimeVal[7] */
/* ITEM { 1120u,  1000u, 2u } dwellBattVal[0] */
/* ITEM { 1122u,   800u, 2u } dwellBattVal[1] */
/* ITEM { 1124u,   420u, 2u } dwellBattVal[2] */
/* ITEM { 1126u,   320u, 2u } dwellBattVal[3] */
/* ITEM { 1128u,   290u, 2u } dwellBattVal[4] */
/* ITEM { 1130u,   270u, 2u } dwellBattVal[5] */
/* ITEM { 1132u,   240u, 2u } dwellBattVal[6] */
/* ITEM { 1134u,   200u, 2u } dwellBattVal[7] */
/* ITEM { 1104u,   598u, 2u } dwellBattAx[0] */
/* ITEM { 1106u,   803u, 2u } dwellBattAx[1] */
/* ITEM { 1108u,  1000u, 2u } dwellBattAx[2] */
/* ITEM { 1110u,  1197u, 2u } dwellBattAx[3] */
/* ITEM { 1112u,  1302u, 2u } dwellBattAx[4] */
/* ITEM { 1114u,  1401u, 2u } dwellBattAx[5] */
/* ITEM { 1116u,  1598u, 2u } dwellBattAx[6] */
/* ITEM { 1118u,  1795u, 2u } dwellBattAx[7] */
/* ITEM { 2642u,     0u, 2u } crankingDwellMsX100 */
/* ITEM { 1216u,     0u, 2u } mapSensOff */
/* ITEM { 1218u,  2642u, 2u } mapSensGrd */
/* ITEM { 1236u,     1u, 1u } loadSource */
/* ITEM { 3710u,     0u, 1u } fuelModel */
/* ITEM { 3711u,     2u, 1u } pressureRole */
/* ITEM { 3713u,     2u, 1u } ambientSource */
/* ITEM {  640u,   500u, 2u } fuelRpmAx[0] */
/* ITEM {  642u,   950u, 2u } fuelRpmAx[1] */
/* ITEM {  644u,  1400u, 2u } fuelRpmAx[2] */
/* ITEM {  646u,  1850u, 2u } fuelRpmAx[3] */
/* ITEM {  648u,  2300u, 2u } fuelRpmAx[4] */
/* ITEM {  650u,  2750u, 2u } fuelRpmAx[5] */
/* ITEM {  652u,  3200u, 2u } fuelRpmAx[6] */
/* ITEM {  654u,  3650u, 2u } fuelRpmAx[7] */
/* ITEM {  656u,  4100u, 2u } fuelRpmAx[8] */
/* ITEM {  658u,  4550u, 2u } fuelRpmAx[9] */
/* ITEM {  660u,  5000u, 2u } fuelRpmAx[10] */
/* ITEM {  662u,  5450u, 2u } fuelRpmAx[11] */
/* ITEM {  664u,  5900u, 2u } fuelRpmAx[12] */
/* ITEM {  666u,  6350u, 2u } fuelRpmAx[13] */
/* ITEM {  668u,  6800u, 2u } fuelRpmAx[14] */
/* ITEM {  670u,  7250u, 2u } fuelRpmAx[15] */
/* ITEM {  672u,     0u, 2u } fuelLoadAx[0] */
/* ITEM {  674u,    10u, 2u } fuelLoadAx[1] */
/* ITEM {  676u,    20u, 2u } fuelLoadAx[2] */
/* ITEM {  678u,    30u, 2u } fuelLoadAx[3] */
/* ITEM {  680u,    40u, 2u } fuelLoadAx[4] */
/* ITEM {  682u,    55u, 2u } fuelLoadAx[5] */
/* ITEM {  684u,    70u, 2u } fuelLoadAx[6] */
/* ITEM {  686u,   100u, 2u } fuelLoadAx[7] */
/* ITEM {  688u,   130u, 2u } fuelLoadAx[8] */
/* ITEM {  690u,   160u, 2u } fuelLoadAx[9] */
/* ITEM {  692u,   200u, 2u } fuelLoadAx[10] */
/* ITEM {  694u,   250u, 2u } fuelLoadAx[11] */
/* ITEM {  696u,   300u, 2u } fuelLoadAx[12] */
/* ITEM {  698u,   400u, 2u } fuelLoadAx[13] */
/* ITEM {  700u,   500u, 2u } fuelLoadAx[14] */
/* ITEM {  702u,  1000u, 2u } fuelLoadAx[15] */
/* ITEM {  128u,    90u, 2u } veTable[0] */
/* ITEM {  130u,    48u, 2u } veTable[1] */
/* ITEM {  132u,    32u, 2u } veTable[2] */
/* ITEM {  134u,    24u, 2u } veTable[3] */
/* ITEM {  136u,    20u, 2u } veTable[4] */
/* ITEM {  138u,    16u, 2u } veTable[5] */
/* ITEM {  140u,    14u, 2u } veTable[6] */
/* ITEM {  142u,    12u, 2u } veTable[7] */
/* ITEM {  144u,    11u, 2u } veTable[8] */
/* ITEM {  146u,    10u, 2u } veTable[9] */
/* ITEM {  148u,     9u, 2u } veTable[10] */
/* ITEM {  150u,     8u, 2u } veTable[11] */
/* ITEM {  152u,     8u, 2u } veTable[12] */
/* ITEM {  154u,     7u, 2u } veTable[13] */
/* ITEM {  156u,     7u, 2u } veTable[14] */
/* ITEM {  158u,     6u, 2u } veTable[15] */
/* ITEM {  160u,   181u, 2u } veTable[16] */
/* ITEM {  162u,    95u, 2u } veTable[17] */
/* ITEM {  164u,    64u, 2u } veTable[18] */
/* ITEM {  166u,    48u, 2u } veTable[19] */
/* ITEM {  168u,    39u, 2u } veTable[20] */
/* ITEM {  170u,    32u, 2u } veTable[21] */
/* ITEM {  172u,    28u, 2u } veTable[22] */
/* ITEM {  174u,    24u, 2u } veTable[23] */
/* ITEM {  176u,    22u, 2u } veTable[24] */
/* ITEM {  178u,    20u, 2u } veTable[25] */
/* ITEM {  180u,    18u, 2u } veTable[26] */
/* ITEM {  182u,    16u, 2u } veTable[27] */
/* ITEM {  184u,    15u, 2u } veTable[28] */
/* ITEM {  186u,    14u, 2u } veTable[29] */
/* ITEM {  188u,    13u, 2u } veTable[30] */
/* ITEM {  190u,    12u, 2u } veTable[31] */
/* ITEM {  192u,   301u, 2u } veTable[32] */
/* ITEM {  194u,   159u, 2u } veTable[33] */
/* ITEM {  196u,   106u, 2u } veTable[34] */
/* ITEM {  198u,    79u, 2u } veTable[35] */
/* ITEM {  200u,    64u, 2u } veTable[36] */
/* ITEM {  202u,    53u, 2u } veTable[37] */
/* ITEM {  204u,    46u, 2u } veTable[38] */
/* ITEM {  206u,    40u, 2u } veTable[39] */
/* ITEM {  208u,    36u, 2u } veTable[40] */
/* ITEM {  210u,    32u, 2u } veTable[41] */
/* ITEM {  212u,    29u, 2u } veTable[42] */
/* ITEM {  214u,    27u, 2u } veTable[43] */
/* ITEM {  216u,    25u, 2u } veTable[44] */
/* ITEM {  218u,    23u, 2u } veTable[45] */
/* ITEM {  220u,    21u, 2u } veTable[46] */
/* ITEM {  222u,    20u, 2u } veTable[47] */
/* ITEM {  224u,   444u, 2u } veTable[48] */
/* ITEM {  226u,   234u, 2u } veTable[49] */
/* ITEM {  228u,   157u, 2u } veTable[50] */
/* ITEM {  230u,   118u, 2u } veTable[51] */
/* ITEM {  232u,    95u, 2u } veTable[52] */
/* ITEM {  234u,    79u, 2u } veTable[53] */
/* ITEM {  236u,    68u, 2u } veTable[54] */
/* ITEM {  238u,    60u, 2u } veTable[55] */
/* ITEM {  240u,    53u, 2u } veTable[56] */
/* ITEM {  242u,    48u, 2u } veTable[57] */
/* ITEM {  244u,    44u, 2u } veTable[58] */
/* ITEM {  246u,    40u, 2u } veTable[59] */
/* ITEM {  248u,    37u, 2u } veTable[60] */
/* ITEM {  250u,    34u, 2u } veTable[61] */
/* ITEM {  252u,    32u, 2u } veTable[62] */
/* ITEM {  254u,    30u, 2u } veTable[63] */
/* ITEM {  256u,   557u, 2u } veTable[64] */
/* ITEM {  258u,   309u, 2u } veTable[65] */
/* ITEM {  260u,   209u, 2u } veTable[66] */
/* ITEM {  262u,   157u, 2u } veTable[67] */
/* ITEM {  264u,   126u, 2u } veTable[68] */
/* ITEM {  266u,   105u, 2u } veTable[69] */
/* ITEM {  268u,    90u, 2u } veTable[70] */
/* ITEM {  270u,    79u, 2u } veTable[71] */
/* ITEM {  272u,    71u, 2u } veTable[72] */
/* ITEM {  274u,    64u, 2u } veTable[73] */
/* ITEM {  276u,    58u, 2u } veTable[74] */
/* ITEM {  278u,    53u, 2u } veTable[75] */
/* ITEM {  280u,    49u, 2u } veTable[76] */
/* ITEM {  282u,    46u, 2u } veTable[77] */
/* ITEM {  284u,    43u, 2u } veTable[78] */
/* ITEM {  286u,    40u, 2u } veTable[79] */
/* ITEM {  288u,   680u, 2u } veTable[80] */
/* ITEM {  290u,   448u, 2u } veTable[81] */
/* ITEM {  292u,   302u, 2u } veTable[82] */
/* ITEM {  294u,   226u, 2u } veTable[83] */
/* ITEM {  296u,   181u, 2u } veTable[84] */
/* ITEM {  298u,   152u, 2u } veTable[85] */
/* ITEM {  300u,   130u, 2u } veTable[86] */
/* ITEM {  302u,   113u, 2u } veTable[87] */
/* ITEM {  304u,   100u, 2u } veTable[88] */
/* ITEM {  306u,    90u, 2u } veTable[89] */
/* ITEM {  308u,    83u, 2u } veTable[90] */
/* ITEM {  310u,    76u, 2u } veTable[91] */
/* ITEM {  312u,    70u, 2u } veTable[92] */
/* ITEM {  314u,    65u, 2u } veTable[93] */
/* ITEM {  316u,    61u, 2u } veTable[94] */
/* ITEM {  318u,    57u, 2u } veTable[95] */
/* ITEM {  320u,   741u, 2u } veTable[96] */
/* ITEM {  322u,   559u, 2u } veTable[97] */
/* ITEM {  324u,   395u, 2u } veTable[98] */
/* ITEM {  326u,   296u, 2u } veTable[99] */
/* ITEM {  328u,   237u, 2u } veTable[100] */
/* ITEM {  330u,   198u, 2u } veTable[101] */
/* ITEM {  332u,   169u, 2u } veTable[102] */
/* ITEM {  334u,   146u, 2u } veTable[103] */
/* ITEM {  336u,   129u, 2u } veTable[104] */
/* ITEM {  338u,   117u, 2u } veTable[105] */
/* ITEM {  340u,   108u, 2u } veTable[106] */
/* ITEM {  342u,    99u, 2u } veTable[107] */
/* ITEM {  344u,    91u, 2u } veTable[108] */
/* ITEM {  346u,    85u, 2u } veTable[109] */
/* ITEM {  348u,    79u, 2u } veTable[110] */
/* ITEM {  350u,    74u, 2u } veTable[111] */
/* ITEM {  352u,   799u, 2u } veTable[112] */
/* ITEM {  354u,   695u, 2u } veTable[113] */
/* ITEM {  356u,   567u, 2u } veTable[114] */
/* ITEM {  358u,   444u, 2u } veTable[115] */
/* ITEM {  360u,   358u, 2u } veTable[116] */
/* ITEM {  362u,   302u, 2u } veTable[117] */
/* ITEM {  364u,   260u, 2u } veTable[118] */
/* ITEM {  366u,   228u, 2u } veTable[119] */
/* ITEM {  368u,   203u, 2u } veTable[120] */
/* ITEM {  370u,   181u, 2u } veTable[121] */
/* ITEM {  372u,   163u, 2u } veTable[122] */
/* ITEM {  374u,   148u, 2u } veTable[123] */
/* ITEM {  376u,   136u, 2u } veTable[124] */
/* ITEM {  378u,   126u, 2u } veTable[125] */
/* ITEM {  380u,   117u, 2u } veTable[126] */
/* ITEM {  382u,   110u, 2u } veTable[127] */
/* ITEM {  384u,   820u, 2u } veTable[128] */
/* ITEM {  386u,   758u, 2u } veTable[129] */
/* ITEM {  388u,   671u, 2u } veTable[130] */
/* ITEM {  390u,   578u, 2u } veTable[131] */
/* ITEM {  392u,   492u, 2u } veTable[132] */
/* ITEM {  394u,   423u, 2u } veTable[133] */
/* ITEM {  396u,   369u, 2u } veTable[134] */
/* ITEM {  398u,   325u, 2u } veTable[135] */
/* ITEM {  400u,   290u, 2u } veTable[136] */
/* ITEM {  402u,   260u, 2u } veTable[137] */
/* ITEM {  404u,   235u, 2u } veTable[138] */
/* ITEM {  406u,   212u, 2u } veTable[139] */
/* ITEM {  408u,   192u, 2u } veTable[140] */
/* ITEM {  410u,   178u, 2u } veTable[141] */
/* ITEM {  412u,   166u, 2u } veTable[142] */
/* ITEM {  414u,   156u, 2u } veTable[143] */
/* ITEM {  416u,   833u, 2u } veTable[144] */
/* ITEM {  418u,   799u, 2u } veTable[145] */
/* ITEM {  420u,   745u, 2u } veTable[146] */
/* ITEM {  422u,   684u, 2u } veTable[147] */
/* ITEM {  424u,   611u, 2u } veTable[148] */
/* ITEM {  426u,   541u, 2u } veTable[149] */
/* ITEM {  428u,   479u, 2u } veTable[150] */
/* ITEM {  430u,   428u, 2u } veTable[151] */
/* ITEM {  432u,   387u, 2u } veTable[152] */
/* ITEM {  434u,   351u, 2u } veTable[153] */
/* ITEM {  436u,   322u, 2u } veTable[154] */
/* ITEM {  438u,   291u, 2u } veTable[155] */
/* ITEM {  440u,   264u, 2u } veTable[156] */
/* ITEM {  442u,   244u, 2u } veTable[157] */
/* ITEM {  444u,   228u, 2u } veTable[158] */
/* ITEM {  446u,   214u, 2u } veTable[159] */
/* ITEM {  448u,   841u, 2u } veTable[160] */
/* ITEM {  450u,   826u, 2u } veTable[161] */
/* ITEM {  452u,   798u, 2u } veTable[162] */
/* ITEM {  454u,   767u, 2u } veTable[163] */
/* ITEM {  456u,   718u, 2u } veTable[164] */
/* ITEM {  458u,   665u, 2u } veTable[165] */
/* ITEM {  460u,   613u, 2u } veTable[166] */
/* ITEM {  462u,   561u, 2u } veTable[167] */
/* ITEM {  464u,   514u, 2u } veTable[168] */
/* ITEM {  466u,   473u, 2u } veTable[169] */
/* ITEM {  468u,   437u, 2u } veTable[170] */
/* ITEM {  470u,   397u, 2u } veTable[171] */
/* ITEM {  472u,   363u, 2u } veTable[172] */
/* ITEM {  474u,   337u, 2u } veTable[173] */
/* ITEM {  476u,   315u, 2u } veTable[174] */
/* ITEM {  478u,   295u, 2u } veTable[175] */
/* ITEM {  480u,   845u, 2u } veTable[176] */
/* ITEM {  482u,   841u, 2u } veTable[177] */
/* ITEM {  484u,   829u, 2u } veTable[178] */
/* ITEM {  486u,   819u, 2u } veTable[179] */
/* ITEM {  488u,   796u, 2u } veTable[180] */
/* ITEM {  490u,   773u, 2u } veTable[181] */
/* ITEM {  492u,   750u, 2u } veTable[182] */
/* ITEM {  494u,   715u, 2u } veTable[183] */
/* ITEM {  496u,   678u, 2u } veTable[184] */
/* ITEM {  498u,   640u, 2u } veTable[185] */
/* ITEM {  500u,   596u, 2u } veTable[186] */
/* ITEM {  502u,   551u, 2u } veTable[187] */
/* ITEM {  504u,   509u, 2u } veTable[188] */
/* ITEM {  506u,   474u, 2u } veTable[189] */
/* ITEM {  508u,   443u, 2u } veTable[190] */
/* ITEM {  510u,   416u, 2u } veTable[191] */
/* ITEM {  512u,   847u, 2u } veTable[192] */
/* ITEM {  514u,   846u, 2u } veTable[193] */
/* ITEM {  516u,   840u, 2u } veTable[194] */
/* ITEM {  518u,   838u, 2u } veTable[195] */
/* ITEM {  520u,   825u, 2u } veTable[196] */
/* ITEM {  522u,   814u, 2u } veTable[197] */
/* ITEM {  524u,   804u, 2u } veTable[198] */
/* ITEM {  526u,   778u, 2u } veTable[199] */
/* ITEM {  528u,   752u, 2u } veTable[200] */
/* ITEM {  530u,   732u, 2u } veTable[201] */
/* ITEM {  532u,   708u, 2u } veTable[202] */
/* ITEM {  534u,   669u, 2u } veTable[203] */
/* ITEM {  536u,   632u, 2u } veTable[204] */
/* ITEM {  538u,   599u, 2u } veTable[205] */
/* ITEM {  540u,   569u, 2u } veTable[206] */
/* ITEM {  542u,   540u, 2u } veTable[207] */
/* ITEM {  544u,   848u, 2u } veTable[208] */
/* ITEM {  546u,   852u, 2u } veTable[209] */
/* ITEM {  548u,   851u, 2u } veTable[210] */
/* ITEM {  550u,   857u, 2u } veTable[211] */
/* ITEM {  552u,   856u, 2u } veTable[212] */
/* ITEM {  554u,   860u, 2u } veTable[213] */
/* ITEM {  556u,   868u, 2u } veTable[214] */
/* ITEM {  558u,   859u, 2u } veTable[215] */
/* ITEM {  560u,   851u, 2u } veTable[216] */
/* ITEM {  562u,   854u, 2u } veTable[217] */
/* ITEM {  564u,   854u, 2u } veTable[218] */
/* ITEM {  566u,   826u, 2u } veTable[219] */
/* ITEM {  568u,   798u, 2u } veTable[220] */
/* ITEM {  570u,   776u, 2u } veTable[221] */
/* ITEM {  572u,   755u, 2u } veTable[222] */
/* ITEM {  574u,   734u, 2u } veTable[223] */
/* ITEM {  576u,   849u, 2u } veTable[224] */
/* ITEM {  578u,   853u, 2u } veTable[225] */
/* ITEM {  580u,   854u, 2u } veTable[226] */
/* ITEM {  582u,   863u, 2u } veTable[227] */
/* ITEM {  584u,   864u, 2u } veTable[228] */
/* ITEM {  586u,   872u, 2u } veTable[229] */
/* ITEM {  588u,   885u, 2u } veTable[230] */
/* ITEM {  590u,   881u, 2u } veTable[231] */
/* ITEM {  592u,   879u, 2u } veTable[232] */
/* ITEM {  594u,   891u, 2u } veTable[233] */
/* ITEM {  596u,   899u, 2u } veTable[234] */
/* ITEM {  598u,   876u, 2u } veTable[235] */
/* ITEM {  600u,   853u, 2u } veTable[236] */
/* ITEM {  602u,   836u, 2u } veTable[237] */
/* ITEM {  604u,   822u, 2u } veTable[238] */
/* ITEM {  606u,   806u, 2u } veTable[239] */
/* ITEM {  608u,   850u, 2u } veTable[240] */
/* ITEM {  610u,   856u, 2u } veTable[241] */
/* ITEM {  612u,   858u, 2u } veTable[242] */
/* ITEM {  614u,   869u, 2u } veTable[243] */
/* ITEM {  616u,   874u, 2u } veTable[244] */
/* ITEM {  618u,   888u, 2u } veTable[245] */
/* ITEM {  620u,   909u, 2u } veTable[246] */
/* ITEM {  622u,   912u, 2u } veTable[247] */
/* ITEM {  624u,   919u, 2u } veTable[248] */
/* ITEM {  626u,   943u, 2u } veTable[249] */
/* ITEM {  628u,   967u, 2u } veTable[250] */
/* ITEM {  630u,   952u, 2u } veTable[251] */
/* ITEM {  632u,   938u, 2u } veTable[252] */
/* ITEM {  634u,   932u, 2u } veTable[253] */
/* ITEM {  636u,   929u, 2u } veTable[254] */
/* ITEM {  638u,   926u, 2u } veTable[255] */
/* ITEM { 1240u,     0u, 1u } dbwEnable */
/* ITEM { 2636u,  1470u, 2u } stoichAfrX100 */
/* ITEM { 1242u,  5120u, 2u } dbwKp */
/* ITEM { 1244u, 47000u, 2u } dbwKi */
/* ITEM { 1322u, 17600u, 2u } dbwKd */
/* ITEM { 1332u,     0u, 2u } dbwBiasAx[0] */
/* ITEM { 1334u,    10u, 2u } dbwBiasAx[1] */
/* ITEM { 1336u,    50u, 2u } dbwBiasAx[2] */
/* ITEM { 1338u,    70u, 2u } dbwBiasAx[3] */
/* ITEM { 1340u,   140u, 2u } dbwBiasAx[4] */
/* ITEM { 1342u,   650u, 2u } dbwBiasAx[5] */
/* ITEM { 1344u,   660u, 2u } dbwBiasAx[6] */
/* ITEM { 1346u,  1000u, 2u } dbwBiasAx[7] */
/* ITEM { 1348u,   850u, 2u } dbwBiasVal[0] */
/* ITEM { 1350u,   850u, 2u } dbwBiasVal[1] */
/* ITEM { 1352u,   900u, 2u } dbwBiasVal[2] */
/* ITEM { 1354u,  1000u, 2u } dbwBiasVal[3] */
/* ITEM { 1356u,  1190u, 2u } dbwBiasVal[4] */
/* ITEM { 1358u,  1200u, 2u } dbwBiasVal[5] */
/* ITEM { 1360u,  1260u, 2u } dbwBiasVal[6] */
/* ITEM { 1362u,  1280u, 2u } dbwBiasVal[7] */
/* ITEM { 2620u,     1u, 1u } tpsCorrelation */
/* ITEM { 2621u,     1u, 1u } appCorrelation */
/* ITEM {   72u,     1u, 1u } trigSource */
/* ITEM { 2680u,     1u, 1u } fuelPumpMode */
/* ITEM { 2540u, 64756u, 2u } trigAngleX10 = -780 */
/* ITEM {  704u,   500u, 2u } ignRpmAx[0] */
/* ITEM {  706u,   800u, 2u } ignRpmAx[1] */
/* ITEM {  708u,  1000u, 2u } ignRpmAx[2] */
/* ITEM {  710u,  1250u, 2u } ignRpmAx[3] */
/* ITEM {  712u,  1500u, 2u } ignRpmAx[4] */
/* ITEM {  714u,  1750u, 2u } ignRpmAx[5] */
/* ITEM {  716u,  2000u, 2u } ignRpmAx[6] */
/* ITEM {  718u,  2500u, 2u } ignRpmAx[7] */
/* ITEM {  720u,  3000u, 2u } ignRpmAx[8] */
/* ITEM {  722u,  3500u, 2u } ignRpmAx[9] */
/* ITEM {  724u,  4000u, 2u } ignRpmAx[10] */
/* ITEM {  726u,  4500u, 2u } ignRpmAx[11] */
/* ITEM {  728u,  5000u, 2u } ignRpmAx[12] */
/* ITEM {  730u,  5500u, 2u } ignRpmAx[13] */
/* ITEM {  732u,  6000u, 2u } ignRpmAx[14] */
/* ITEM {  734u,  6800u, 2u } ignRpmAx[15] */
/* ITEM { 3308u,     3u, 1u } ignLoadMode */
/* ITEM {  736u,   100u, 2u } ignLoadAx[0] */
/* ITEM {  738u,   150u, 2u } ignLoadAx[1] */
/* ITEM {  740u,   200u, 2u } ignLoadAx[2] */
/* ITEM {  742u,   270u, 2u } ignLoadAx[3] */
/* ITEM {  744u,   350u, 2u } ignLoadAx[4] */
/* ITEM {  746u,   450u, 2u } ignLoadAx[5] */
/* ITEM {  748u,   550u, 2u } ignLoadAx[6] */
/* ITEM {  750u,   650u, 2u } ignLoadAx[7] */
/* ITEM {  752u,   800u, 2u } ignLoadAx[8] */
/* ITEM {  754u,   900u, 2u } ignLoadAx[9] */
/* ITEM {  756u,  1000u, 2u } ignLoadAx[10] */
/* ITEM {  758u,  1100u, 2u } ignLoadAx[11] */
/* ITEM {  760u,  1200u, 2u } ignLoadAx[12] */
/* ITEM {  762u,  1300u, 2u } ignLoadAx[13] */
/* ITEM {  764u,  1400u, 2u } ignLoadAx[14] */
/* ITEM {  766u,  1600u, 2u } ignLoadAx[15] */
/* ITEM { 3310u,   500u, 2u } lambdaRpmAx[0] */
/* ITEM { 3312u,   950u, 2u } lambdaRpmAx[1] */
/* ITEM { 3314u,  1400u, 2u } lambdaRpmAx[2] */
/* ITEM { 3316u,  1850u, 2u } lambdaRpmAx[3] */
/* ITEM { 3318u,  2300u, 2u } lambdaRpmAx[4] */
/* ITEM { 3320u,  2750u, 2u } lambdaRpmAx[5] */
/* ITEM { 3322u,  3200u, 2u } lambdaRpmAx[6] */
/* ITEM { 3324u,  3650u, 2u } lambdaRpmAx[7] */
/* ITEM { 3326u,  4100u, 2u } lambdaRpmAx[8] */
/* ITEM { 3328u,  4550u, 2u } lambdaRpmAx[9] */
/* ITEM { 3330u,  5000u, 2u } lambdaRpmAx[10] */
/* ITEM { 3332u,  5450u, 2u } lambdaRpmAx[11] */
/* ITEM { 3334u,  5900u, 2u } lambdaRpmAx[12] */
/* ITEM { 3336u,  6350u, 2u } lambdaRpmAx[13] */
/* ITEM { 3338u,  6800u, 2u } lambdaRpmAx[14] */
/* ITEM { 3340u,  7250u, 2u } lambdaRpmAx[15] */
/* ITEM { 3342u,     0u, 2u } lambdaLoadAx[0] */
/* ITEM { 3344u,    10u, 2u } lambdaLoadAx[1] */
/* ITEM { 3346u,    20u, 2u } lambdaLoadAx[2] */
/* ITEM { 3348u,    30u, 2u } lambdaLoadAx[3] */
/* ITEM { 3350u,    40u, 2u } lambdaLoadAx[4] */
/* ITEM { 3352u,    55u, 2u } lambdaLoadAx[5] */
/* ITEM { 3354u,    70u, 2u } lambdaLoadAx[6] */
/* ITEM { 3356u,   100u, 2u } lambdaLoadAx[7] */
/* ITEM { 3358u,   130u, 2u } lambdaLoadAx[8] */
/* ITEM { 3360u,   160u, 2u } lambdaLoadAx[9] */
/* ITEM { 3362u,   200u, 2u } lambdaLoadAx[10] */
/* ITEM { 3364u,   250u, 2u } lambdaLoadAx[11] */
/* ITEM { 3366u,   300u, 2u } lambdaLoadAx[12] */
/* ITEM { 3368u,   400u, 2u } lambdaLoadAx[13] */
/* ITEM { 3370u,   500u, 2u } lambdaLoadAx[14] */
/* ITEM { 3372u,  1000u, 2u } lambdaLoadAx[15] */
/* ITEM { 3390u,     0u, 2u } mapEstTpsAx[0] */
/* ITEM { 3392u,    50u, 2u } mapEstTpsAx[1] */
/* ITEM { 3394u,   100u, 2u } mapEstTpsAx[2] */
/* ITEM { 3396u,   200u, 2u } mapEstTpsAx[3] */
/* ITEM { 3398u,   400u, 2u } mapEstTpsAx[4] */
/* ITEM { 3400u,   600u, 2u } mapEstTpsAx[5] */
/* ITEM { 3402u,   800u, 2u } mapEstTpsAx[6] */
/* ITEM { 3404u,  1000u, 2u } mapEstTpsAx[7] */
/* ITEM { 3374u,   800u, 2u } mapEstRpmAx[0] */
/* ITEM { 3376u,  1500u, 2u } mapEstRpmAx[1] */
/* ITEM { 3378u,  2000u, 2u } mapEstRpmAx[2] */
/* ITEM { 3380u,  2500u, 2u } mapEstRpmAx[3] */
/* ITEM { 3382u,  3000u, 2u } mapEstRpmAx[4] */
/* ITEM { 3384u,  4000u, 2u } mapEstRpmAx[5] */
/* ITEM { 3386u,  5000u, 2u } mapEstRpmAx[6] */
/* ITEM { 3388u,  6500u, 2u } mapEstRpmAx[7] */
/* ITEM { 3406u,   100u, 1u } mapEstimate[0] */
/* ITEM { 3407u,   100u, 1u } mapEstimate[1] */
/* ITEM { 3408u,   100u, 1u } mapEstimate[2] */
/* ITEM { 3409u,   100u, 1u } mapEstimate[3] */
/* ITEM { 3410u,   100u, 1u } mapEstimate[4] */
/* ITEM { 3411u,   100u, 1u } mapEstimate[5] */
/* ITEM { 3412u,   100u, 1u } mapEstimate[6] */
/* ITEM { 3413u,   100u, 1u } mapEstimate[7] */
/* ITEM { 3414u,   100u, 1u } mapEstimate[8] */
/* ITEM { 3415u,   100u, 1u } mapEstimate[9] */
/* ITEM { 3416u,   100u, 1u } mapEstimate[10] */
/* ITEM { 3417u,   100u, 1u } mapEstimate[11] */
/* ITEM { 3418u,   100u, 1u } mapEstimate[12] */
/* ITEM { 3419u,   100u, 1u } mapEstimate[13] */
/* ITEM { 3420u,   100u, 1u } mapEstimate[14] */
/* ITEM { 3421u,   100u, 1u } mapEstimate[15] */
/* ITEM { 3422u,   100u, 1u } mapEstimate[16] */
/* ITEM { 3423u,   100u, 1u } mapEstimate[17] */
/* ITEM { 3424u,   100u, 1u } mapEstimate[18] */
/* ITEM { 3425u,   100u, 1u } mapEstimate[19] */
/* ITEM { 3426u,   100u, 1u } mapEstimate[20] */
/* ITEM { 3427u,   100u, 1u } mapEstimate[21] */
/* ITEM { 3428u,   100u, 1u } mapEstimate[22] */
/* ITEM { 3429u,   100u, 1u } mapEstimate[23] */
/* ITEM { 3430u,   100u, 1u } mapEstimate[24] */
/* ITEM { 3431u,   100u, 1u } mapEstimate[25] */
/* ITEM { 3432u,   100u, 1u } mapEstimate[26] */
/* ITEM { 3433u,   100u, 1u } mapEstimate[27] */
/* ITEM { 3434u,   100u, 1u } mapEstimate[28] */
/* ITEM { 3435u,   100u, 1u } mapEstimate[29] */
/* ITEM { 3436u,   100u, 1u } mapEstimate[30] */
/* ITEM { 3437u,   100u, 1u } mapEstimate[31] */
/* ITEM { 3438u,   100u, 1u } mapEstimate[32] */
/* ITEM { 3439u,   100u, 1u } mapEstimate[33] */
/* ITEM { 3440u,   100u, 1u } mapEstimate[34] */
/* ITEM { 3441u,   100u, 1u } mapEstimate[35] */
/* ITEM { 3442u,   100u, 1u } mapEstimate[36] */
/* ITEM { 3443u,   100u, 1u } mapEstimate[37] */
/* ITEM { 3444u,   100u, 1u } mapEstimate[38] */
/* ITEM { 3445u,   100u, 1u } mapEstimate[39] */
/* ITEM { 3446u,   100u, 1u } mapEstimate[40] */
/* ITEM { 3447u,   100u, 1u } mapEstimate[41] */
/* ITEM { 3448u,   105u, 1u } mapEstimate[42] */
/* ITEM { 3449u,   115u, 1u } mapEstimate[43] */
/* ITEM { 3450u,   125u, 1u } mapEstimate[44] */
/* ITEM { 3451u,   125u, 1u } mapEstimate[45] */
/* ITEM { 3452u,   120u, 1u } mapEstimate[46] */
/* ITEM { 3453u,   115u, 1u } mapEstimate[47] */
/* ITEM { 3454u,   100u, 1u } mapEstimate[48] */
/* ITEM { 3455u,   100u, 1u } mapEstimate[49] */
/* ITEM { 3456u,   110u, 1u } mapEstimate[50] */
/* ITEM { 3457u,   125u, 1u } mapEstimate[51] */
/* ITEM { 3458u,   140u, 1u } mapEstimate[52] */
/* ITEM { 3459u,   140u, 1u } mapEstimate[53] */
/* ITEM { 3460u,   135u, 1u } mapEstimate[54] */
/* ITEM { 3461u,   125u, 1u } mapEstimate[55] */
/* ITEM { 3462u,   100u, 1u } mapEstimate[56] */
/* ITEM { 3463u,   105u, 1u } mapEstimate[57] */
/* ITEM { 3464u,   115u, 1u } mapEstimate[58] */
/* ITEM { 3465u,   135u, 1u } mapEstimate[59] */
/* ITEM { 3466u,   150u, 1u } mapEstimate[60] */
/* ITEM { 3467u,   150u, 1u } mapEstimate[61] */
/* ITEM { 3468u,   145u, 1u } mapEstimate[62] */
/* ITEM { 3469u,   135u, 1u } mapEstimate[63] */
/* ITEM { 3493u,     0u, 1u } stftEnable */
/* ITEM { 3506u,    10u, 1u } stftMaxAdd[0] */
/* ITEM { 3507u,     0u, 1u } stftMaxAdd[1] */
/* ITEM { 3508u,     5u, 1u } stftMaxAdd[2] */
/* ITEM { 3509u,    10u, 1u } stftMaxAdd[3] */
/* ITEM { 3510u,    10u, 1u } stftMaxRemove[0] */
/* ITEM { 3511u,     0u, 1u } stftMaxRemove[1] */
/* ITEM { 3512u,     0u, 1u } stftMaxRemove[2] */
/* ITEM { 3513u,    10u, 1u } stftMaxRemove[3] */
/* ITEM { 3500u,     2u, 1u } stftOverrunLoad */
/* ITEM { 3501u,    40u, 1u } stftPowerLoad */
/* ITEM { 2418u,  2000u, 2u } overrunRpm */
/* ITEM { 2422u,  1600u, 2u } overrunResume */
/* ITEM { 2420u,    20u, 2u } overrunTpsX10 */
/* ITEM { 2670u, 11150u, 2u } cltMaxDegX10 */
/* ITEM { 2426u,     1u, 1u } idleEnable */
/* ITEM { 2476u,    75u, 2u } idleBaseVal[0] */
/* ITEM { 2478u,    68u, 2u } idleBaseVal[1] */
/* ITEM { 2480u,    52u, 2u } idleBaseVal[2] */
/* ITEM { 2482u,    37u, 2u } idleBaseVal[3] */
/* ITEM { 2484u,    30u, 2u } idleBaseVal[4] */
/* ITEM { 2486u,    26u, 2u } idleBaseVal[5] */
/* ITEM { 2488u,    26u, 2u } idleBaseVal[6] */
/* ITEM { 2490u,    26u, 2u } idleBaseVal[7] */
/* ITEM { 2498u,   300u, 2u } idleRpmBand */
/* ITEM { 2496u,    20u, 2u } idleRangeX10 */
/* ITEM { 2492u,     3u, 2u } idleKp */
/* ITEM { 2494u,     2u, 2u } idleKi */
/* ITEM { 2710u,    20u, 2u } idlePedalX10 */
/* ITEM { 2712u,  1000u, 2u } idleStartMs */
/* ITEM { 3838u,    64u, 1u } ignMap[0] */
/* ITEM { 3839u,    64u, 1u } ignMap[1] */
/* ITEM { 3840u,    64u, 1u } ignMap[2] */
/* ITEM { 3841u,    64u, 1u } ignMap[3] */
/* ITEM { 3842u,    66u, 1u } ignMap[4] */
/* ITEM { 3843u,    72u, 1u } ignMap[5] */
/* ITEM { 3844u,    80u, 1u } ignMap[6] */
/* ITEM { 3845u,    95u, 1u } ignMap[7] */
/* ITEM { 3846u,    97u, 1u } ignMap[8] */
/* ITEM { 3847u,    97u, 1u } ignMap[9] */
/* ITEM { 3848u,    96u, 1u } ignMap[10] */
/* ITEM { 3849u,    96u, 1u } ignMap[11] */
/* ITEM { 3850u,   100u, 1u } ignMap[12] */
/* ITEM { 3851u,   107u, 1u } ignMap[13] */
/* ITEM { 3852u,   114u, 1u } ignMap[14] */
/* ITEM { 3853u,   120u, 1u } ignMap[15] */
/* ITEM { 3854u,    64u, 1u } ignMap[16] */
/* ITEM { 3855u,    64u, 1u } ignMap[17] */
/* ITEM { 3856u,    64u, 1u } ignMap[18] */
/* ITEM { 3857u,    64u, 1u } ignMap[19] */
/* ITEM { 3858u,    66u, 1u } ignMap[20] */
/* ITEM { 3859u,    72u, 1u } ignMap[21] */
/* ITEM { 3860u,    80u, 1u } ignMap[22] */
/* ITEM { 3861u,    95u, 1u } ignMap[23] */
/* ITEM { 3862u,    97u, 1u } ignMap[24] */
/* ITEM { 3863u,    97u, 1u } ignMap[25] */
/* ITEM { 3864u,    96u, 1u } ignMap[26] */
/* ITEM { 3865u,    96u, 1u } ignMap[27] */
/* ITEM { 3866u,   100u, 1u } ignMap[28] */
/* ITEM { 3867u,   107u, 1u } ignMap[29] */
/* ITEM { 3868u,   114u, 1u } ignMap[30] */
/* ITEM { 3869u,   120u, 1u } ignMap[31] */
/* ITEM { 3870u,    64u, 1u } ignMap[32] */
/* ITEM { 3871u,    64u, 1u } ignMap[33] */
/* ITEM { 3872u,    64u, 1u } ignMap[34] */
/* ITEM { 3873u,    64u, 1u } ignMap[35] */
/* ITEM { 3874u,    66u, 1u } ignMap[36] */
/* ITEM { 3875u,    72u, 1u } ignMap[37] */
/* ITEM { 3876u,    80u, 1u } ignMap[38] */
/* ITEM { 3877u,   115u, 1u } ignMap[39] */
/* ITEM { 3878u,   123u, 1u } ignMap[40] */
/* ITEM { 3879u,   124u, 1u } ignMap[41] */
/* ITEM { 3880u,   126u, 1u } ignMap[42] */
/* ITEM { 3881u,   119u, 1u } ignMap[43] */
/* ITEM { 3882u,   117u, 1u } ignMap[44] */
/* ITEM { 3883u,   116u, 1u } ignMap[45] */
/* ITEM { 3884u,   119u, 1u } ignMap[46] */
/* ITEM { 3885u,   122u, 1u } ignMap[47] */
/* ITEM { 3886u,    61u, 1u } ignMap[48] */
/* ITEM { 3887u,    64u, 1u } ignMap[49] */
/* ITEM { 3888u,    64u, 1u } ignMap[50] */
/* ITEM { 3889u,    64u, 1u } ignMap[51] */
/* ITEM { 3890u,    66u, 1u } ignMap[52] */
/* ITEM { 3891u,    72u, 1u } ignMap[53] */
/* ITEM { 3892u,    80u, 1u } ignMap[54] */
/* ITEM { 3893u,   112u, 1u } ignMap[55] */
/* ITEM { 3894u,   119u, 1u } ignMap[56] */
/* ITEM { 3895u,   121u, 1u } ignMap[57] */
/* ITEM { 3896u,   122u, 1u } ignMap[58] */
/* ITEM { 3897u,   118u, 1u } ignMap[59] */
/* ITEM { 3898u,   115u, 1u } ignMap[60] */
/* ITEM { 3899u,   114u, 1u } ignMap[61] */
/* ITEM { 3900u,   117u, 1u } ignMap[62] */
/* ITEM { 3901u,   121u, 1u } ignMap[63] */
/* ITEM { 3902u,    54u, 1u } ignMap[64] */
/* ITEM { 3903u,    64u, 1u } ignMap[65] */
/* ITEM { 3904u,    64u, 1u } ignMap[66] */
/* ITEM { 3905u,    64u, 1u } ignMap[67] */
/* ITEM { 3906u,    66u, 1u } ignMap[68] */
/* ITEM { 3907u,    72u, 1u } ignMap[69] */
/* ITEM { 3908u,    80u, 1u } ignMap[70] */
/* ITEM { 3909u,   107u, 1u } ignMap[71] */
/* ITEM { 3910u,   114u, 1u } ignMap[72] */
/* ITEM { 3911u,   115u, 1u } ignMap[73] */
/* ITEM { 3912u,   117u, 1u } ignMap[74] */
/* ITEM { 3913u,   115u, 1u } ignMap[75] */
/* ITEM { 3914u,   111u, 1u } ignMap[76] */
/* ITEM { 3915u,   111u, 1u } ignMap[77] */
/* ITEM { 3916u,   115u, 1u } ignMap[78] */
/* ITEM { 3917u,   120u, 1u } ignMap[79] */
/* ITEM { 3918u,    49u, 1u } ignMap[80] */
/* ITEM { 3919u,    70u, 1u } ignMap[81] */
/* ITEM { 3920u,    79u, 1u } ignMap[82] */
/* ITEM { 3921u,    85u, 1u } ignMap[83] */
/* ITEM { 3922u,    87u, 1u } ignMap[84] */
/* ITEM { 3923u,    92u, 1u } ignMap[85] */
/* ITEM { 3924u,    94u, 1u } ignMap[86] */
/* ITEM { 3925u,   102u, 1u } ignMap[87] */
/* ITEM { 3926u,   108u, 1u } ignMap[88] */
/* ITEM { 3927u,   109u, 1u } ignMap[89] */
/* ITEM { 3928u,   111u, 1u } ignMap[90] */
/* ITEM { 3929u,   109u, 1u } ignMap[91] */
/* ITEM { 3930u,   106u, 1u } ignMap[92] */
/* ITEM { 3931u,   106u, 1u } ignMap[93] */
/* ITEM { 3932u,   110u, 1u } ignMap[94] */
/* ITEM { 3933u,   115u, 1u } ignMap[95] */
/* ITEM { 3934u,    44u, 1u } ignMap[96] */
/* ITEM { 3935u,    62u, 1u } ignMap[97] */
/* ITEM { 3936u,    71u, 1u } ignMap[98] */
/* ITEM { 3937u,    77u, 1u } ignMap[99] */
/* ITEM { 3938u,    80u, 1u } ignMap[100] */
/* ITEM { 3939u,    84u, 1u } ignMap[101] */
/* ITEM { 3940u,    88u, 1u } ignMap[102] */
/* ITEM { 3941u,    97u, 1u } ignMap[103] */
/* ITEM { 3942u,   102u, 1u } ignMap[104] */
/* ITEM { 3943u,   104u, 1u } ignMap[105] */
/* ITEM { 3944u,   106u, 1u } ignMap[106] */
/* ITEM { 3945u,   104u, 1u } ignMap[107] */
/* ITEM { 3946u,   102u, 1u } ignMap[108] */
/* ITEM { 3947u,   102u, 1u } ignMap[109] */
/* ITEM { 3948u,   106u, 1u } ignMap[110] */
/* ITEM { 3949u,   110u, 1u } ignMap[111] */
/* ITEM { 3950u,    40u, 1u } ignMap[112] */
/* ITEM { 3951u,    53u, 1u } ignMap[113] */
/* ITEM { 3952u,    60u, 1u } ignMap[114] */
/* ITEM { 3953u,    69u, 1u } ignMap[115] */
/* ITEM { 3954u,    73u, 1u } ignMap[116] */
/* ITEM { 3955u,    77u, 1u } ignMap[117] */
/* ITEM { 3956u,    81u, 1u } ignMap[118] */
/* ITEM { 3957u,    92u, 1u } ignMap[119] */
/* ITEM { 3958u,    97u, 1u } ignMap[120] */
/* ITEM { 3959u,   100u, 1u } ignMap[121] */
/* ITEM { 3960u,   102u, 1u } ignMap[122] */
/* ITEM { 3961u,   100u, 1u } ignMap[123] */
/* ITEM { 3962u,    99u, 1u } ignMap[124] */
/* ITEM { 3963u,    99u, 1u } ignMap[125] */
/* ITEM { 3964u,   103u, 1u } ignMap[126] */
/* ITEM { 3965u,   106u, 1u } ignMap[127] */
/* ITEM { 3966u,    40u, 1u } ignMap[128] */
/* ITEM { 3967u,    45u, 1u } ignMap[129] */
/* ITEM { 3968u,    49u, 1u } ignMap[130] */
/* ITEM { 3969u,    57u, 1u } ignMap[131] */
/* ITEM { 3970u,    61u, 1u } ignMap[132] */
/* ITEM { 3971u,    66u, 1u } ignMap[133] */
/* ITEM { 3972u,    69u, 1u } ignMap[134] */
/* ITEM { 3973u,    83u, 1u } ignMap[135] */
/* ITEM { 3974u,    88u, 1u } ignMap[136] */
/* ITEM { 3975u,    92u, 1u } ignMap[137] */
/* ITEM { 3976u,    94u, 1u } ignMap[138] */
/* ITEM { 3977u,    94u, 1u } ignMap[139] */
/* ITEM { 3978u,    91u, 1u } ignMap[140] */
/* ITEM { 3979u,    93u, 1u } ignMap[141] */
/* ITEM { 3980u,    99u, 1u } ignMap[142] */
/* ITEM { 3981u,   102u, 1u } ignMap[143] */
/* ITEM { 3982u,    40u, 1u } ignMap[144] */
/* ITEM { 3983u,    41u, 1u } ignMap[145] */
/* ITEM { 3984u,    44u, 1u } ignMap[146] */
/* ITEM { 3985u,    49u, 1u } ignMap[147] */
/* ITEM { 3986u,    55u, 1u } ignMap[148] */
/* ITEM { 3987u,    59u, 1u } ignMap[149] */
/* ITEM { 3988u,    62u, 1u } ignMap[150] */
/* ITEM { 3989u,    74u, 1u } ignMap[151] */
/* ITEM { 3990u,    82u, 1u } ignMap[152] */
/* ITEM { 3991u,    88u, 1u } ignMap[153] */
/* ITEM { 3992u,    88u, 1u } ignMap[154] */
/* ITEM { 3993u,    88u, 1u } ignMap[155] */
/* ITEM { 3994u,    86u, 1u } ignMap[156] */
/* ITEM { 3995u,    90u, 1u } ignMap[157] */
/* ITEM { 3996u,    96u, 1u } ignMap[158] */
/* ITEM { 3997u,    98u, 1u } ignMap[159] */
/* ITEM { 3998u,    40u, 1u } ignMap[160] */
/* ITEM { 3999u,    40u, 1u } ignMap[161] */
/* ITEM { 4000u,    42u, 1u } ignMap[162] */
/* ITEM { 4001u,    46u, 1u } ignMap[163] */
/* ITEM { 4002u,    50u, 1u } ignMap[164] */
/* ITEM { 4003u,    54u, 1u } ignMap[165] */
/* ITEM { 4004u,    57u, 1u } ignMap[166] */
/* ITEM { 4005u,    68u, 1u } ignMap[167] */
/* ITEM { 4006u,    76u, 1u } ignMap[168] */
/* ITEM { 4007u,    81u, 1u } ignMap[169] */
/* ITEM { 4008u,    79u, 1u } ignMap[170] */
/* ITEM { 4009u,    81u, 1u } ignMap[171] */
/* ITEM { 4010u,    82u, 1u } ignMap[172] */
/* ITEM { 4011u,    85u, 1u } ignMap[173] */
/* ITEM { 4012u,    90u, 1u } ignMap[174] */
/* ITEM { 4013u,    93u, 1u } ignMap[175] */
/* ITEM { 4014u,    40u, 1u } ignMap[176] */
/* ITEM { 4015u,    40u, 1u } ignMap[177] */
/* ITEM { 4016u,    40u, 1u } ignMap[178] */
/* ITEM { 4017u,    40u, 1u } ignMap[179] */
/* ITEM { 4018u,    43u, 1u } ignMap[180] */
/* ITEM { 4019u,    45u, 1u } ignMap[181] */
/* ITEM { 4020u,    48u, 1u } ignMap[182] */
/* ITEM { 4021u,    61u, 1u } ignMap[183] */
/* ITEM { 4022u,    66u, 1u } ignMap[184] */
/* ITEM { 4023u,    70u, 1u } ignMap[185] */
/* ITEM { 4024u,    69u, 1u } ignMap[186] */
/* ITEM { 4025u,    71u, 1u } ignMap[187] */
/* ITEM { 4026u,    72u, 1u } ignMap[188] */
/* ITEM { 4027u,    76u, 1u } ignMap[189] */
/* ITEM { 4028u,    81u, 1u } ignMap[190] */
/* ITEM { 4029u,    83u, 1u } ignMap[191] */
/* ITEM { 4030u,    40u, 1u } ignMap[192] */
/* ITEM { 4031u,    40u, 1u } ignMap[193] */
/* ITEM { 4032u,    40u, 1u } ignMap[194] */
/* ITEM { 4033u,    40u, 1u } ignMap[195] */
/* ITEM { 4034u,    40u, 1u } ignMap[196] */
/* ITEM { 4035u,    42u, 1u } ignMap[197] */
/* ITEM { 4036u,    44u, 1u } ignMap[198] */
/* ITEM { 4037u,    56u, 1u } ignMap[199] */
/* ITEM { 4038u,    60u, 1u } ignMap[200] */
/* ITEM { 4039u,    64u, 1u } ignMap[201] */
/* ITEM { 4040u,    64u, 1u } ignMap[202] */
/* ITEM { 4041u,    66u, 1u } ignMap[203] */
/* ITEM { 4042u,    68u, 1u } ignMap[204] */
/* ITEM { 4043u,    72u, 1u } ignMap[205] */
/* ITEM { 4044u,    76u, 1u } ignMap[206] */
/* ITEM { 4045u,    78u, 1u } ignMap[207] */
/* ITEM { 4046u,    40u, 1u } ignMap[208] */
/* ITEM { 4047u,    40u, 1u } ignMap[209] */
/* ITEM { 4048u,    40u, 1u } ignMap[210] */
/* ITEM { 4049u,    40u, 1u } ignMap[211] */
/* ITEM { 4050u,    40u, 1u } ignMap[212] */
/* ITEM { 4051u,    40u, 1u } ignMap[213] */
/* ITEM { 4052u,    40u, 1u } ignMap[214] */
/* ITEM { 4053u,    51u, 1u } ignMap[215] */
/* ITEM { 4054u,    54u, 1u } ignMap[216] */
/* ITEM { 4055u,    59u, 1u } ignMap[217] */
/* ITEM { 4056u,    60u, 1u } ignMap[218] */
/* ITEM { 4057u,    62u, 1u } ignMap[219] */
/* ITEM { 4058u,    65u, 1u } ignMap[220] */
/* ITEM { 4059u,    68u, 1u } ignMap[221] */
/* ITEM { 4060u,    72u, 1u } ignMap[222] */
/* ITEM { 4061u,    74u, 1u } ignMap[223] */
/* ITEM { 4062u,    40u, 1u } ignMap[224] */
/* ITEM { 4063u,    40u, 1u } ignMap[225] */
/* ITEM { 4064u,    40u, 1u } ignMap[226] */
/* ITEM { 4065u,    40u, 1u } ignMap[227] */
/* ITEM { 4066u,    40u, 1u } ignMap[228] */
/* ITEM { 4067u,    40u, 1u } ignMap[229] */
/* ITEM { 4068u,    40u, 1u } ignMap[230] */
/* ITEM { 4069u,    45u, 1u } ignMap[231] */
/* ITEM { 4070u,    48u, 1u } ignMap[232] */
/* ITEM { 4071u,    54u, 1u } ignMap[233] */
/* ITEM { 4072u,    57u, 1u } ignMap[234] */
/* ITEM { 4073u,    59u, 1u } ignMap[235] */
/* ITEM { 4074u,    60u, 1u } ignMap[236] */
/* ITEM { 4075u,    64u, 1u } ignMap[237] */
/* ITEM { 4076u,    68u, 1u } ignMap[238] */
/* ITEM { 4077u,    71u, 1u } ignMap[239] */
/* ITEM { 4078u,    40u, 1u } ignMap[240] */
/* ITEM { 4079u,    40u, 1u } ignMap[241] */
/* ITEM { 4080u,    40u, 1u } ignMap[242] */
/* ITEM { 4081u,    40u, 1u } ignMap[243] */
/* ITEM { 4082u,    40u, 1u } ignMap[244] */
/* ITEM { 4083u,    40u, 1u } ignMap[245] */
/* ITEM { 4084u,    40u, 1u } ignMap[246] */
/* ITEM { 4085u,    40u, 1u } ignMap[247] */
/* ITEM { 4086u,    42u, 1u } ignMap[248] */
/* ITEM { 4087u,    48u, 1u } ignMap[249] */
/* ITEM { 4088u,    51u, 1u } ignMap[250] */
/* ITEM { 4089u,    52u, 1u } ignMap[251] */
/* ITEM { 4090u,    54u, 1u } ignMap[252] */
/* ITEM { 4091u,    58u, 1u } ignMap[253] */
/* ITEM { 4092u,    62u, 1u } ignMap[254] */
/* ITEM { 4093u,    64u, 1u } ignMap[255] */
/* ITEM {  768u,   147u, 1u } afrMap[0] */
/* ITEM {  769u,   147u, 1u } afrMap[1] */
/* ITEM {  770u,   147u, 1u } afrMap[2] */
/* ITEM {  771u,   147u, 1u } afrMap[3] */
/* ITEM {  772u,   147u, 1u } afrMap[4] */
/* ITEM {  773u,   147u, 1u } afrMap[5] */
/* ITEM {  774u,   147u, 1u } afrMap[6] */
/* ITEM {  775u,   147u, 1u } afrMap[7] */
/* ITEM {  776u,   147u, 1u } afrMap[8] */
/* ITEM {  777u,   147u, 1u } afrMap[9] */
/* ITEM {  778u,   147u, 1u } afrMap[10] */
/* ITEM {  779u,   147u, 1u } afrMap[11] */
/* ITEM {  780u,   147u, 1u } afrMap[12] */
/* ITEM {  781u,   147u, 1u } afrMap[13] */
/* ITEM {  782u,   147u, 1u } afrMap[14] */
/* ITEM {  783u,   147u, 1u } afrMap[15] */
/* ITEM {  784u,   147u, 1u } afrMap[16] */
/* ITEM {  785u,   147u, 1u } afrMap[17] */
/* ITEM {  786u,   147u, 1u } afrMap[18] */
/* ITEM {  787u,   147u, 1u } afrMap[19] */
/* ITEM {  788u,   147u, 1u } afrMap[20] */
/* ITEM {  789u,   147u, 1u } afrMap[21] */
/* ITEM {  790u,   147u, 1u } afrMap[22] */
/* ITEM {  791u,   147u, 1u } afrMap[23] */
/* ITEM {  792u,   147u, 1u } afrMap[24] */
/* ITEM {  793u,   147u, 1u } afrMap[25] */
/* ITEM {  794u,   147u, 1u } afrMap[26] */
/* ITEM {  795u,   147u, 1u } afrMap[27] */
/* ITEM {  796u,   147u, 1u } afrMap[28] */
/* ITEM {  797u,   147u, 1u } afrMap[29] */
/* ITEM {  798u,   147u, 1u } afrMap[30] */
/* ITEM {  799u,   147u, 1u } afrMap[31] */
/* ITEM {  800u,   147u, 1u } afrMap[32] */
/* ITEM {  801u,   147u, 1u } afrMap[33] */
/* ITEM {  802u,   147u, 1u } afrMap[34] */
/* ITEM {  803u,   147u, 1u } afrMap[35] */
/* ITEM {  804u,   147u, 1u } afrMap[36] */
/* ITEM {  805u,   147u, 1u } afrMap[37] */
/* ITEM {  806u,   147u, 1u } afrMap[38] */
/* ITEM {  807u,   147u, 1u } afrMap[39] */
/* ITEM {  808u,   147u, 1u } afrMap[40] */
/* ITEM {  809u,   147u, 1u } afrMap[41] */
/* ITEM {  810u,   147u, 1u } afrMap[42] */
/* ITEM {  811u,   147u, 1u } afrMap[43] */
/* ITEM {  812u,   147u, 1u } afrMap[44] */
/* ITEM {  813u,   147u, 1u } afrMap[45] */
/* ITEM {  814u,   147u, 1u } afrMap[46] */
/* ITEM {  815u,   147u, 1u } afrMap[47] */
/* ITEM {  816u,   147u, 1u } afrMap[48] */
/* ITEM {  817u,   147u, 1u } afrMap[49] */
/* ITEM {  818u,   147u, 1u } afrMap[50] */
/* ITEM {  819u,   147u, 1u } afrMap[51] */
/* ITEM {  820u,   147u, 1u } afrMap[52] */
/* ITEM {  821u,   147u, 1u } afrMap[53] */
/* ITEM {  822u,   147u, 1u } afrMap[54] */
/* ITEM {  823u,   147u, 1u } afrMap[55] */
/* ITEM {  824u,   147u, 1u } afrMap[56] */
/* ITEM {  825u,   147u, 1u } afrMap[57] */
/* ITEM {  826u,   147u, 1u } afrMap[58] */
/* ITEM {  827u,   147u, 1u } afrMap[59] */
/* ITEM {  828u,   147u, 1u } afrMap[60] */
/* ITEM {  829u,   147u, 1u } afrMap[61] */
/* ITEM {  830u,   147u, 1u } afrMap[62] */
/* ITEM {  831u,   147u, 1u } afrMap[63] */
/* ITEM {  832u,   147u, 1u } afrMap[64] */
/* ITEM {  833u,   147u, 1u } afrMap[65] */
/* ITEM {  834u,   147u, 1u } afrMap[66] */
/* ITEM {  835u,   147u, 1u } afrMap[67] */
/* ITEM {  836u,   147u, 1u } afrMap[68] */
/* ITEM {  837u,   147u, 1u } afrMap[69] */
/* ITEM {  838u,   147u, 1u } afrMap[70] */
/* ITEM {  839u,   147u, 1u } afrMap[71] */
/* ITEM {  840u,   147u, 1u } afrMap[72] */
/* ITEM {  841u,   147u, 1u } afrMap[73] */
/* ITEM {  842u,   147u, 1u } afrMap[74] */
/* ITEM {  843u,   147u, 1u } afrMap[75] */
/* ITEM {  844u,   147u, 1u } afrMap[76] */
/* ITEM {  845u,   147u, 1u } afrMap[77] */
/* ITEM {  846u,   147u, 1u } afrMap[78] */
/* ITEM {  847u,   147u, 1u } afrMap[79] */
/* ITEM {  848u,   147u, 1u } afrMap[80] */
/* ITEM {  849u,   147u, 1u } afrMap[81] */
/* ITEM {  850u,   147u, 1u } afrMap[82] */
/* ITEM {  851u,   147u, 1u } afrMap[83] */
/* ITEM {  852u,   147u, 1u } afrMap[84] */
/* ITEM {  853u,   147u, 1u } afrMap[85] */
/* ITEM {  854u,   147u, 1u } afrMap[86] */
/* ITEM {  855u,   147u, 1u } afrMap[87] */
/* ITEM {  856u,   147u, 1u } afrMap[88] */
/* ITEM {  857u,   147u, 1u } afrMap[89] */
/* ITEM {  858u,   147u, 1u } afrMap[90] */
/* ITEM {  859u,   147u, 1u } afrMap[91] */
/* ITEM {  860u,   147u, 1u } afrMap[92] */
/* ITEM {  861u,   147u, 1u } afrMap[93] */
/* ITEM {  862u,   147u, 1u } afrMap[94] */
/* ITEM {  863u,   147u, 1u } afrMap[95] */
/* ITEM {  864u,   147u, 1u } afrMap[96] */
/* ITEM {  865u,   147u, 1u } afrMap[97] */
/* ITEM {  866u,   147u, 1u } afrMap[98] */
/* ITEM {  867u,   147u, 1u } afrMap[99] */
/* ITEM {  868u,   147u, 1u } afrMap[100] */
/* ITEM {  869u,   147u, 1u } afrMap[101] */
/* ITEM {  870u,   147u, 1u } afrMap[102] */
/* ITEM {  871u,   147u, 1u } afrMap[103] */
/* ITEM {  872u,   147u, 1u } afrMap[104] */
/* ITEM {  873u,   147u, 1u } afrMap[105] */
/* ITEM {  874u,   147u, 1u } afrMap[106] */
/* ITEM {  875u,   147u, 1u } afrMap[107] */
/* ITEM {  876u,   147u, 1u } afrMap[108] */
/* ITEM {  877u,   147u, 1u } afrMap[109] */
/* ITEM {  878u,   147u, 1u } afrMap[110] */
/* ITEM {  879u,   147u, 1u } afrMap[111] */
/* ITEM {  880u,   147u, 1u } afrMap[112] */
/* ITEM {  881u,   147u, 1u } afrMap[113] */
/* ITEM {  882u,   147u, 1u } afrMap[114] */
/* ITEM {  883u,   147u, 1u } afrMap[115] */
/* ITEM {  884u,   147u, 1u } afrMap[116] */
/* ITEM {  885u,   147u, 1u } afrMap[117] */
/* ITEM {  886u,   147u, 1u } afrMap[118] */
/* ITEM {  887u,   147u, 1u } afrMap[119] */
/* ITEM {  888u,   147u, 1u } afrMap[120] */
/* ITEM {  889u,   147u, 1u } afrMap[121] */
/* ITEM {  890u,   147u, 1u } afrMap[122] */
/* ITEM {  891u,   147u, 1u } afrMap[123] */
/* ITEM {  892u,   147u, 1u } afrMap[124] */
/* ITEM {  893u,   147u, 1u } afrMap[125] */
/* ITEM {  894u,   147u, 1u } afrMap[126] */
/* ITEM {  895u,   147u, 1u } afrMap[127] */
/* ITEM {  896u,   147u, 1u } afrMap[128] */
/* ITEM {  897u,   147u, 1u } afrMap[129] */
/* ITEM {  898u,   147u, 1u } afrMap[130] */
/* ITEM {  899u,   147u, 1u } afrMap[131] */
/* ITEM {  900u,   147u, 1u } afrMap[132] */
/* ITEM {  901u,   147u, 1u } afrMap[133] */
/* ITEM {  902u,   147u, 1u } afrMap[134] */
/* ITEM {  903u,   147u, 1u } afrMap[135] */
/* ITEM {  904u,   147u, 1u } afrMap[136] */
/* ITEM {  905u,   147u, 1u } afrMap[137] */
/* ITEM {  906u,   147u, 1u } afrMap[138] */
/* ITEM {  907u,   147u, 1u } afrMap[139] */
/* ITEM {  908u,   147u, 1u } afrMap[140] */
/* ITEM {  909u,   147u, 1u } afrMap[141] */
/* ITEM {  910u,   147u, 1u } afrMap[142] */
/* ITEM {  911u,   147u, 1u } afrMap[143] */
/* ITEM {  912u,   147u, 1u } afrMap[144] */
/* ITEM {  913u,   147u, 1u } afrMap[145] */
/* ITEM {  914u,   147u, 1u } afrMap[146] */
/* ITEM {  915u,   147u, 1u } afrMap[147] */
/* ITEM {  916u,   147u, 1u } afrMap[148] */
/* ITEM {  917u,   147u, 1u } afrMap[149] */
/* ITEM {  918u,   147u, 1u } afrMap[150] */
/* ITEM {  919u,   147u, 1u } afrMap[151] */
/* ITEM {  920u,   147u, 1u } afrMap[152] */
/* ITEM {  921u,   147u, 1u } afrMap[153] */
/* ITEM {  922u,   147u, 1u } afrMap[154] */
/* ITEM {  923u,   147u, 1u } afrMap[155] */
/* ITEM {  924u,   147u, 1u } afrMap[156] */
/* ITEM {  925u,   147u, 1u } afrMap[157] */
/* ITEM {  926u,   147u, 1u } afrMap[158] */
/* ITEM {  927u,   147u, 1u } afrMap[159] */
/* ITEM {  928u,   147u, 1u } afrMap[160] */
/* ITEM {  929u,   147u, 1u } afrMap[161] */
/* ITEM {  930u,   147u, 1u } afrMap[162] */
/* ITEM {  931u,   147u, 1u } afrMap[163] */
/* ITEM {  932u,   147u, 1u } afrMap[164] */
/* ITEM {  933u,   147u, 1u } afrMap[165] */
/* ITEM {  934u,   147u, 1u } afrMap[166] */
/* ITEM {  935u,   147u, 1u } afrMap[167] */
/* ITEM {  936u,   147u, 1u } afrMap[168] */
/* ITEM {  937u,   147u, 1u } afrMap[169] */
/* ITEM {  938u,   147u, 1u } afrMap[170] */
/* ITEM {  939u,   147u, 1u } afrMap[171] */
/* ITEM {  940u,   147u, 1u } afrMap[172] */
/* ITEM {  941u,   147u, 1u } afrMap[173] */
/* ITEM {  942u,   147u, 1u } afrMap[174] */
/* ITEM {  943u,   147u, 1u } afrMap[175] */
/* ITEM {  944u,   147u, 1u } afrMap[176] */
/* ITEM {  945u,   147u, 1u } afrMap[177] */
/* ITEM {  946u,   147u, 1u } afrMap[178] */
/* ITEM {  947u,   147u, 1u } afrMap[179] */
/* ITEM {  948u,   147u, 1u } afrMap[180] */
/* ITEM {  949u,   147u, 1u } afrMap[181] */
/* ITEM {  950u,   147u, 1u } afrMap[182] */
/* ITEM {  951u,   147u, 1u } afrMap[183] */
/* ITEM {  952u,   147u, 1u } afrMap[184] */
/* ITEM {  953u,   147u, 1u } afrMap[185] */
/* ITEM {  954u,   147u, 1u } afrMap[186] */
/* ITEM {  955u,   147u, 1u } afrMap[187] */
/* ITEM {  956u,   147u, 1u } afrMap[188] */
/* ITEM {  957u,   147u, 1u } afrMap[189] */
/* ITEM {  958u,   147u, 1u } afrMap[190] */
/* ITEM {  959u,   147u, 1u } afrMap[191] */
/* ITEM {  960u,   147u, 1u } afrMap[192] */
/* ITEM {  961u,   147u, 1u } afrMap[193] */
/* ITEM {  962u,   147u, 1u } afrMap[194] */
/* ITEM {  963u,   147u, 1u } afrMap[195] */
/* ITEM {  964u,   147u, 1u } afrMap[196] */
/* ITEM {  965u,   147u, 1u } afrMap[197] */
/* ITEM {  966u,   147u, 1u } afrMap[198] */
/* ITEM {  967u,   147u, 1u } afrMap[199] */
/* ITEM {  968u,   147u, 1u } afrMap[200] */
/* ITEM {  969u,   147u, 1u } afrMap[201] */
/* ITEM {  970u,   147u, 1u } afrMap[202] */
/* ITEM {  971u,   147u, 1u } afrMap[203] */
/* ITEM {  972u,   147u, 1u } afrMap[204] */
/* ITEM {  973u,   147u, 1u } afrMap[205] */
/* ITEM {  974u,   147u, 1u } afrMap[206] */
/* ITEM {  975u,   147u, 1u } afrMap[207] */
/* ITEM {  976u,   140u, 1u } afrMap[208] */
/* ITEM {  977u,   140u, 1u } afrMap[209] */
/* ITEM {  978u,   140u, 1u } afrMap[210] */
/* ITEM {  979u,   140u, 1u } afrMap[211] */
/* ITEM {  980u,   129u, 1u } afrMap[212] */
/* ITEM {  981u,   129u, 1u } afrMap[213] */
/* ITEM {  982u,   121u, 1u } afrMap[214] */
/* ITEM {  983u,   121u, 1u } afrMap[215] */
/* ITEM {  984u,   121u, 1u } afrMap[216] */
/* ITEM {  985u,   121u, 1u } afrMap[217] */
/* ITEM {  986u,   121u, 1u } afrMap[218] */
/* ITEM {  987u,   121u, 1u } afrMap[219] */
/* ITEM {  988u,   121u, 1u } afrMap[220] */
/* ITEM {  989u,   121u, 1u } afrMap[221] */
/* ITEM {  990u,   121u, 1u } afrMap[222] */
/* ITEM {  991u,   121u, 1u } afrMap[223] */
/* ITEM {  992u,   140u, 1u } afrMap[224] */
/* ITEM {  993u,   140u, 1u } afrMap[225] */
/* ITEM {  994u,   140u, 1u } afrMap[226] */
/* ITEM {  995u,   140u, 1u } afrMap[227] */
/* ITEM {  996u,   129u, 1u } afrMap[228] */
/* ITEM {  997u,   129u, 1u } afrMap[229] */
/* ITEM {  998u,   121u, 1u } afrMap[230] */
/* ITEM {  999u,   121u, 1u } afrMap[231] */
/* ITEM { 1000u,   121u, 1u } afrMap[232] */
/* ITEM { 1001u,   121u, 1u } afrMap[233] */
/* ITEM { 1002u,   121u, 1u } afrMap[234] */
/* ITEM { 1003u,   121u, 1u } afrMap[235] */
/* ITEM { 1004u,   121u, 1u } afrMap[236] */
/* ITEM { 1005u,   121u, 1u } afrMap[237] */
/* ITEM { 1006u,   121u, 1u } afrMap[238] */
/* ITEM { 1007u,   121u, 1u } afrMap[239] */
/* ITEM { 1008u,   140u, 1u } afrMap[240] */
/* ITEM { 1009u,   140u, 1u } afrMap[241] */
/* ITEM { 1010u,   140u, 1u } afrMap[242] */
/* ITEM { 1011u,   140u, 1u } afrMap[243] */
/* ITEM { 1012u,   129u, 1u } afrMap[244] */
/* ITEM { 1013u,   129u, 1u } afrMap[245] */
/* ITEM { 1014u,   121u, 1u } afrMap[246] */
/* ITEM { 1015u,   121u, 1u } afrMap[247] */
/* ITEM { 1016u,   121u, 1u } afrMap[248] */
/* ITEM { 1017u,   121u, 1u } afrMap[249] */
/* ITEM { 1018u,   121u, 1u } afrMap[250] */
/* ITEM { 1019u,   121u, 1u } afrMap[251] */
/* ITEM { 1020u,   121u, 1u } afrMap[252] */
/* ITEM { 1021u,   121u, 1u } afrMap[253] */
/* ITEM { 1022u,   121u, 1u } afrMap[254] */
/* ITEM { 1023u,   121u, 1u } afrMap[255] */
/* ITEM { 1024u,  9700u, 2u } cltEnrAx[0] */
/* ITEM { 1026u,  9800u, 2u } cltEnrAx[1] */
/* ITEM { 1028u,  9900u, 2u } cltEnrAx[2] */
/* ITEM { 1030u, 10000u, 2u } cltEnrAx[3] */
/* ITEM { 1032u, 10100u, 2u } cltEnrAx[4] */
/* ITEM { 1034u, 10200u, 2u } cltEnrAx[5] */
/* ITEM { 1036u, 10300u, 2u } cltEnrAx[6] */
/* ITEM { 1038u, 10400u, 2u } cltEnrAx[7] */
/* ITEM { 1040u, 10500u, 2u } cltEnrAx[8] */
/* ITEM { 1042u, 10600u, 2u } cltEnrAx[9] */
/* ITEM { 1044u, 10700u, 2u } cltEnrAx[10] */
/* ITEM { 1046u, 10800u, 2u } cltEnrAx[11] */
/* ITEM { 1048u, 10900u, 2u } cltEnrAx[12] */
/* ITEM { 1050u, 11000u, 2u } cltEnrAx[13] */
/* ITEM { 1052u, 11100u, 2u } cltEnrAx[14] */
/* ITEM { 1054u, 11200u, 2u } cltEnrAx[15] */
/* ITEM { 1056u,   150u, 1u } cltEnrVal[0] */
/* ITEM { 1057u,   143u, 1u } cltEnrVal[1] */
/* ITEM { 1058u,   136u, 1u } cltEnrVal[2] */
/* ITEM { 1059u,   130u, 1u } cltEnrVal[3] */
/* ITEM { 1060u,   125u, 1u } cltEnrVal[4] */
/* ITEM { 1061u,   120u, 1u } cltEnrVal[5] */
/* ITEM { 1062u,   115u, 1u } cltEnrVal[6] */
/* ITEM { 1063u,   110u, 1u } cltEnrVal[7] */
/* ITEM { 1064u,   106u, 1u } cltEnrVal[8] */
/* ITEM { 1065u,   103u, 1u } cltEnrVal[9] */
/* ITEM { 1066u,   101u, 1u } cltEnrVal[10] */
/* ITEM { 1067u,   100u, 1u } cltEnrVal[11] */
/* ITEM { 1068u,   100u, 1u } cltEnrVal[12] */
/* ITEM { 1069u,   100u, 1u } cltEnrVal[13] */
/* ITEM { 1070u,   100u, 1u } cltEnrVal[14] */
/* ITEM { 1071u,   100u, 1u } cltEnrVal[15] */
/* ITEM { 2732u,     1u, 1u } transEnable */
/* ITEM { 2736u,    70u, 1u } wwXPct[0] */
/* ITEM { 2737u,    70u, 1u } wwXPct[1] */
/* ITEM { 2738u,    70u, 1u } wwXPct[2] */
/* ITEM { 2739u,    69u, 1u } wwXPct[3] */
/* ITEM { 2740u,    68u, 1u } wwXPct[4] */
/* ITEM { 2741u,    67u, 1u } wwXPct[5] */
/* ITEM { 2742u,    66u, 1u } wwXPct[6] */
/* ITEM { 2743u,    65u, 1u } wwXPct[7] */
/* ITEM { 2744u,    64u, 1u } wwXPct[8] */
/* ITEM { 2745u,    63u, 1u } wwXPct[9] */
/* ITEM { 2746u,    62u, 1u } wwXPct[10] */
/* ITEM { 2747u,    60u, 1u } wwXPct[11] */
/* ITEM { 2748u,    60u, 1u } wwXPct[12] */
/* ITEM { 2749u,    60u, 1u } wwXPct[13] */
/* ITEM { 2750u,    60u, 1u } wwXPct[14] */
/* ITEM { 2751u,    60u, 1u } wwXPct[15] */
/* ITEM { 2752u,   100u, 1u } wwTau[0] */
/* ITEM { 2753u,    85u, 1u } wwTau[1] */
/* ITEM { 2754u,    70u, 1u } wwTau[2] */
/* ITEM { 2755u,    60u, 1u } wwTau[3] */
/* ITEM { 2756u,    50u, 1u } wwTau[4] */
/* ITEM { 2757u,    40u, 1u } wwTau[5] */
/* ITEM { 2758u,    32u, 1u } wwTau[6] */
/* ITEM { 2759u,    26u, 1u } wwTau[7] */
/* ITEM { 2760u,    22u, 1u } wwTau[8] */
/* ITEM { 2761u,    19u, 1u } wwTau[9] */
/* ITEM { 2762u,    17u, 1u } wwTau[10] */
/* ITEM { 2763u,    15u, 1u } wwTau[11] */
/* ITEM { 2764u,    15u, 1u } wwTau[12] */
/* ITEM { 2765u,    15u, 1u } wwTau[13] */
/* ITEM { 2766u,    15u, 1u } wwTau[14] */
/* ITEM { 2767u,    15u, 1u } wwTau[15] */
/* ITEM { 2768u,   100u, 1u } asPct[0] */
/* ITEM { 2769u,    90u, 1u } asPct[1] */
/* ITEM { 2770u,    75u, 1u } asPct[2] */
/* ITEM { 2771u,    55u, 1u } asPct[3] */
/* ITEM { 2772u,    38u, 1u } asPct[4] */
/* ITEM { 2773u,    25u, 1u } asPct[5] */
/* ITEM { 2774u,    17u, 1u } asPct[6] */
/* ITEM { 2775u,    12u, 1u } asPct[7] */
/* ITEM { 2776u,     9u, 1u } asPct[8] */
/* ITEM { 2777u,     6u, 1u } asPct[9] */
/* ITEM { 2778u,     4u, 1u } asPct[10] */
/* ITEM { 2779u,     3u, 1u } asPct[11] */
/* ITEM { 2780u,     3u, 1u } asPct[12] */
/* ITEM { 2781u,     3u, 1u } asPct[13] */
/* ITEM { 2782u,     3u, 1u } asPct[14] */
/* ITEM { 2783u,     3u, 1u } asPct[15] */
/* ITEM { 2734u, 15000u, 2u } asDecayMs */
/* ITEM { 2784u,     0u, 2u } ignCltCorr[0] */
/* ITEM { 2786u,     0u, 2u } ignCltCorr[1] */
/* ITEM { 2788u,     0u, 2u } ignCltCorr[2] */
/* ITEM { 2790u,     0u, 2u } ignCltCorr[3] */
/* ITEM { 2792u,     0u, 2u } ignCltCorr[4] */
/* ITEM { 2794u,     0u, 2u } ignCltCorr[5] */
/* ITEM { 2796u,     0u, 2u } ignCltCorr[6] */
/* ITEM { 2798u,     0u, 2u } ignCltCorr[7] */
/* ITEM { 2800u,     0u, 2u } ignCltCorr[8] */
/* ITEM { 2802u,     0u, 2u } ignCltCorr[9] */
/* ITEM { 2804u,     0u, 2u } ignCltCorr[10] */
/* ITEM { 2806u,     0u, 2u } ignCltCorr[11] */
/* ITEM { 2808u,     0u, 2u } ignCltCorr[12] */
/* ITEM { 2810u,     0u, 2u } ignCltCorr[13] */
/* ITEM { 2812u, 65516u, 2u } ignCltCorr[14] = -20 */
/* ITEM { 2814u, 65486u, 2u } ignCltCorr[15] = -50 */
/* ITEM { 2816u,  9800u, 2u } ignIatAx[0] */
/* ITEM { 2818u, 10000u, 2u } ignIatAx[1] */
/* ITEM { 2820u, 10200u, 2u } ignIatAx[2] */
/* ITEM { 2822u, 10400u, 2u } ignIatAx[3] */
/* ITEM { 2824u, 10600u, 2u } ignIatAx[4] */
/* ITEM { 2826u, 10800u, 2u } ignIatAx[5] */
/* ITEM { 2828u, 11000u, 2u } ignIatAx[6] */
/* ITEM { 2830u, 11200u, 2u } ignIatAx[7] */
/* ITEM { 2832u,     0u, 2u } ignIatCorr[0] */
/* ITEM { 2834u,     0u, 2u } ignIatCorr[1] */
/* ITEM { 2836u,     0u, 2u } ignIatCorr[2] */
/* ITEM { 2838u,     0u, 2u } ignIatCorr[3] */
/* ITEM { 2840u, 65526u, 2u } ignIatCorr[4] = -10 */
/* ITEM { 2842u, 65506u, 2u } ignIatCorr[5] = -30 */
/* ITEM { 2844u, 65486u, 2u } ignIatCorr[6] = -50 */
/* ITEM { 2846u, 65466u, 2u } ignIatCorr[7] = -70 */
/* ITEM { 2848u,     1u, 1u } idleTimingEnable */
/* ITEM { 2850u,   100u, 2u } idleTimingKp */
/* ITEM { 2852u, 65436u, 2u } idleTimingMinX10 = -100 */
/* ITEM { 2854u,   100u, 2u } idleTimingMaxX10 */
/* ITEM { 2856u,  1000u, 2u } idleTimingSoftMs */
/* ITEM { 2858u,    15u, 2u } idleDashX10 */
/* ITEM { 2860u,  1000u, 2u } idleDashHoldMs */
/* ITEM { 2862u,  1500u, 2u } idleDashDecayMs */
/* ITEM { 2716u,  3000u, 2u } etbLimpRpm */
/* ITEM { 2592u,    37u, 1u } pinTacho */
/* ITEM { 2865u,    47u, 1u } pinMil */
/* ITEM { 2864u,     0u, 1u } celEnable */
/* ITEM { 2866u,     1u, 1u } celTestEnable */
/* ITEM { 2868u,  3000u, 2u } celTestOnMs */
/* ITEM { 2870u,  1000u, 2u } celTestGapMs */
/* ITEM { 2976u,     0u, 1u } vvtMode[0] */
/* ITEM { 2977u,     0u, 1u } vvtMode[1] */
/* ITEM { 2594u,   115u, 1u } pinCam1Sol */
/* ITEM { 2980u,   250u, 2u } vvtFreqHz */
/* ITEM { 2872u,     0u, 1u } knockMode */
/* ITEM { 2975u,   100u, 1u } knockDiagN */
/* ITEM { 2974u,    48u, 1u } knockSafeQ */
/* ITEM { 2973u,    51u, 1u } knockMaxQ */
/* ITEM { 2972u,    12u, 1u } knockStepQ */
/* ITEM { 2971u,     0u, 1u } knockStopN */
/* ITEM { 2970u,    20u, 1u } knockLearn */
/* ITEM { 2968u,  1000u, 2u } knockRefMax */
/* ITEM { 2966u,     5u, 2u } knockRefMin */
/* ITEM { 2964u,  1500u, 2u } knockDiagRpm */
/* ITEM { 2962u,  1000u, 2u } knockReapplyMs */
/* ITEM { 2960u,   204u, 2u } knockRefInit */
/* ITEM { 2958u, 10390u, 2u } knockCltMin */
/* ITEM { 2956u,   400u, 2u } knockRpmMin */
/* ITEM { 2955u,    31u, 1u } knockLoadMin */
/* ITEM { 2954u,     4u, 1u } knockTpDyn */
/* ITEM { 2953u,    16u, 1u } knockTp */
/* ITEM { 2952u,    18u, 1u } knockKefDyn */
/* ITEM { 2946u,    50u, 1u } knockKef[0] */
/* ITEM { 2947u,    50u, 1u } knockKef[1] */
/* ITEM { 2948u,    46u, 1u } knockKef[2] */
/* ITEM { 2949u,    40u, 1u } knockKef[3] */
/* ITEM { 2950u,    36u, 1u } knockKef[4] */
/* ITEM { 2951u,    34u, 1u } knockKef[5] */
/* ITEM { 2938u,    20u, 1u } knockKefRpm[0] */
/* ITEM { 2939u,    40u, 1u } knockKefRpm[1] */
/* ITEM { 2940u,    60u, 1u } knockKefRpm[2] */
/* ITEM { 2941u,    80u, 1u } knockKefRpm[3] */
/* ITEM { 2942u,   100u, 1u } knockKefRpm[4] */
/* ITEM { 2943u,   120u, 1u } knockKefRpm[5] */
/* ITEM { 2926u,    36u, 1u } knockWinLen[0] */
/* ITEM { 2927u,    36u, 1u } knockWinLen[1] */
/* ITEM { 2928u,    37u, 1u } knockWinLen[2] */
/* ITEM { 2929u,    44u, 1u } knockWinLen[3] */
/* ITEM { 2930u,    48u, 1u } knockWinLen[4] */
/* ITEM { 2931u,    53u, 1u } knockWinLen[5] */
/* ITEM { 2932u,    55u, 1u } knockWinLen[6] */
/* ITEM { 2933u,    55u, 1u } knockWinLen[7] */
/* ITEM { 2894u,    16u, 1u } knockWinStart[0] */
/* ITEM { 2895u,    26u, 1u } knockWinStart[1] */
/* ITEM { 2896u,    22u, 1u } knockWinStart[2] */
/* ITEM { 2897u,    23u, 1u } knockWinStart[3] */
/* ITEM { 2898u,    26u, 1u } knockWinStart[4] */
/* ITEM { 2899u,    27u, 1u } knockWinStart[5] */
/* ITEM { 2900u,    24u, 1u } knockWinStart[6] */
/* ITEM { 2901u,    24u, 1u } knockWinStart[7] */
/* ITEM { 2902u,    16u, 1u } knockWinStart[8] */
/* ITEM { 2903u,    26u, 1u } knockWinStart[9] */
/* ITEM { 2904u,    22u, 1u } knockWinStart[10] */
/* ITEM { 2905u,    23u, 1u } knockWinStart[11] */
/* ITEM { 2906u,    26u, 1u } knockWinStart[12] */
/* ITEM { 2907u,    27u, 1u } knockWinStart[13] */
/* ITEM { 2908u,    24u, 1u } knockWinStart[14] */
/* ITEM { 2909u,    24u, 1u } knockWinStart[15] */
/* ITEM { 2910u,    16u, 1u } knockWinStart[16] */
/* ITEM { 2911u,    26u, 1u } knockWinStart[17] */
/* ITEM { 2912u,    22u, 1u } knockWinStart[18] */
/* ITEM { 2913u,    23u, 1u } knockWinStart[19] */
/* ITEM { 2914u,    26u, 1u } knockWinStart[20] */
/* ITEM { 2915u,    27u, 1u } knockWinStart[21] */
/* ITEM { 2916u,    24u, 1u } knockWinStart[22] */
/* ITEM { 2917u,    24u, 1u } knockWinStart[23] */
/* ITEM { 2918u,    16u, 1u } knockWinStart[24] */
/* ITEM { 2919u,    26u, 1u } knockWinStart[25] */
/* ITEM { 2920u,    22u, 1u } knockWinStart[26] */
/* ITEM { 2921u,    23u, 1u } knockWinStart[27] */
/* ITEM { 2922u,    26u, 1u } knockWinStart[28] */
/* ITEM { 2923u,    27u, 1u } knockWinStart[29] */
/* ITEM { 2924u,    24u, 1u } knockWinStart[30] */
/* ITEM { 2925u,    24u, 1u } knockWinStart[31] */
/* ITEM { 2934u,    25u, 1u } knockWinLoadAx[0] */
/* ITEM { 2935u,    38u, 1u } knockWinLoadAx[1] */
/* ITEM { 2936u,    50u, 1u } knockWinLoadAx[2] */
/* ITEM { 2937u,    65u, 1u } knockWinLoadAx[3] */
/* ITEM { 2886u,    16u, 1u } knockRpmAx[0] */
/* ITEM { 2887u,    32u, 1u } knockRpmAx[1] */
/* ITEM { 2888u,    48u, 1u } knockRpmAx[2] */
/* ITEM { 2889u,    64u, 1u } knockRpmAx[3] */
/* ITEM { 2890u,    80u, 1u } knockRpmAx[4] */
/* ITEM { 2891u,    96u, 1u } knockRpmAx[5] */
/* ITEM { 2892u,   112u, 1u } knockRpmAx[6] */
/* ITEM { 2893u,   128u, 1u } knockRpmAx[7] */
/* ITEM { 2878u,     1u, 1u } knockSensor[0] */
/* ITEM { 2879u,     1u, 1u } knockSensor[1] */
/* ITEM { 2880u,     0u, 1u } knockSensor[2] */
/* ITEM { 2881u,     0u, 1u } knockSensor[3] */
/* ITEM { 2882u,     0u, 1u } knockSensor[4] */
/* ITEM { 2883u,     0u, 1u } knockSensor[5] */
/* ITEM { 2884u,     0u, 1u } knockSensor[6] */
/* ITEM { 2885u,     0u, 1u } knockSensor[7] */
/* ITEM { 2874u,     2u, 1u } knockGain[0] */
/* ITEM { 2875u,     2u, 1u } knockGain[1] */
/* ITEM { 2876u,     2u, 1u } knockGain[2] */
/* ITEM { 2877u,     2u, 1u } knockGain[3] */
/* ITEM { 2873u,     7u, 1u } knockBand */
/* ITEM { 1626u,   500u, 2u } pedalRpmAx[0] */
/* ITEM { 1628u,   950u, 2u } pedalRpmAx[1] */
/* ITEM { 1630u,  1400u, 2u } pedalRpmAx[2] */
/* ITEM { 1632u,  1850u, 2u } pedalRpmAx[3] */
/* ITEM { 1634u,  2300u, 2u } pedalRpmAx[4] */
/* ITEM { 1636u,  2750u, 2u } pedalRpmAx[5] */
/* ITEM { 1638u,  3200u, 2u } pedalRpmAx[6] */
/* ITEM { 1640u,  3650u, 2u } pedalRpmAx[7] */
/* ITEM { 1642u,  4100u, 2u } pedalRpmAx[8] */
/* ITEM { 1644u,  4550u, 2u } pedalRpmAx[9] */
/* ITEM { 1646u,  5000u, 2u } pedalRpmAx[10] */
/* ITEM { 1648u,  5450u, 2u } pedalRpmAx[11] */
/* ITEM { 1650u,  5900u, 2u } pedalRpmAx[12] */
/* ITEM { 1652u,  6350u, 2u } pedalRpmAx[13] */
/* ITEM { 1654u,  6800u, 2u } pedalRpmAx[14] */
/* ITEM { 1656u,  7250u, 2u } pedalRpmAx[15] */
/* ITEM { 1658u,     0u, 2u } pedalAx[0] */
/* ITEM { 1660u,    50u, 2u } pedalAx[1] */
/* ITEM { 1662u,   100u, 2u } pedalAx[2] */
/* ITEM { 1664u,   150u, 2u } pedalAx[3] */
/* ITEM { 1666u,   200u, 2u } pedalAx[4] */
/* ITEM { 1668u,   250u, 2u } pedalAx[5] */
/* ITEM { 1670u,   300u, 2u } pedalAx[6] */
/* ITEM { 1672u,   400u, 2u } pedalAx[7] */
/* ITEM { 1674u,   500u, 2u } pedalAx[8] */
/* ITEM { 1676u,   600u, 2u } pedalAx[9] */
/* ITEM { 1678u,   700u, 2u } pedalAx[10] */
/* ITEM { 1680u,   800u, 2u } pedalAx[11] */
/* ITEM { 1682u,   850u, 2u } pedalAx[12] */
/* ITEM { 1684u,   900u, 2u } pedalAx[13] */
/* ITEM { 1686u,   950u, 2u } pedalAx[14] */
/* ITEM { 1688u,  1000u, 2u } pedalAx[15] */
/* ITEM { 1370u,     0u, 1u } pedalMap[0] */
/* ITEM { 1371u,     0u, 1u } pedalMap[1] */
/* ITEM { 1372u,     0u, 1u } pedalMap[2] */
/* ITEM { 1373u,     0u, 1u } pedalMap[3] */
/* ITEM { 1374u,     0u, 1u } pedalMap[4] */
/* ITEM { 1375u,     0u, 1u } pedalMap[5] */
/* ITEM { 1376u,     0u, 1u } pedalMap[6] */
/* ITEM { 1377u,     0u, 1u } pedalMap[7] */
/* ITEM { 1378u,     0u, 1u } pedalMap[8] */
/* ITEM { 1379u,     0u, 1u } pedalMap[9] */
/* ITEM { 1380u,     0u, 1u } pedalMap[10] */
/* ITEM { 1381u,     0u, 1u } pedalMap[11] */
/* ITEM { 1382u,     0u, 1u } pedalMap[12] */
/* ITEM { 1383u,     0u, 1u } pedalMap[13] */
/* ITEM { 1384u,     0u, 1u } pedalMap[14] */
/* ITEM { 1385u,     0u, 1u } pedalMap[15] */
/* ITEM { 1386u,    12u, 1u } pedalMap[16] */
/* ITEM { 1387u,    12u, 1u } pedalMap[17] */
/* ITEM { 1388u,    12u, 1u } pedalMap[18] */
/* ITEM { 1389u,    12u, 1u } pedalMap[19] */
/* ITEM { 1390u,    12u, 1u } pedalMap[20] */
/* ITEM { 1391u,    12u, 1u } pedalMap[21] */
/* ITEM { 1392u,    12u, 1u } pedalMap[22] */
/* ITEM { 1393u,    12u, 1u } pedalMap[23] */
/* ITEM { 1394u,    12u, 1u } pedalMap[24] */
/* ITEM { 1395u,    12u, 1u } pedalMap[25] */
/* ITEM { 1396u,    12u, 1u } pedalMap[26] */
/* ITEM { 1397u,    12u, 1u } pedalMap[27] */
/* ITEM { 1398u,    12u, 1u } pedalMap[28] */
/* ITEM { 1399u,    12u, 1u } pedalMap[29] */
/* ITEM { 1400u,    12u, 1u } pedalMap[30] */
/* ITEM { 1401u,    12u, 1u } pedalMap[31] */
/* ITEM { 1402u,    16u, 1u } pedalMap[32] */
/* ITEM { 1403u,    16u, 1u } pedalMap[33] */
/* ITEM { 1404u,    16u, 1u } pedalMap[34] */
/* ITEM { 1405u,    16u, 1u } pedalMap[35] */
/* ITEM { 1406u,    16u, 1u } pedalMap[36] */
/* ITEM { 1407u,    16u, 1u } pedalMap[37] */
/* ITEM { 1408u,    16u, 1u } pedalMap[38] */
/* ITEM { 1409u,    16u, 1u } pedalMap[39] */
/* ITEM { 1410u,    16u, 1u } pedalMap[40] */
/* ITEM { 1411u,    16u, 1u } pedalMap[41] */
/* ITEM { 1412u,    16u, 1u } pedalMap[42] */
/* ITEM { 1413u,    16u, 1u } pedalMap[43] */
/* ITEM { 1414u,    16u, 1u } pedalMap[44] */
/* ITEM { 1415u,    16u, 1u } pedalMap[45] */
/* ITEM { 1416u,    16u, 1u } pedalMap[46] */
/* ITEM { 1417u,    16u, 1u } pedalMap[47] */
/* ITEM { 1418u,    21u, 1u } pedalMap[48] */
/* ITEM { 1419u,    21u, 1u } pedalMap[49] */
/* ITEM { 1420u,    21u, 1u } pedalMap[50] */
/* ITEM { 1421u,    21u, 1u } pedalMap[51] */
/* ITEM { 1422u,    21u, 1u } pedalMap[52] */
/* ITEM { 1423u,    21u, 1u } pedalMap[53] */
/* ITEM { 1424u,    21u, 1u } pedalMap[54] */
/* ITEM { 1425u,    21u, 1u } pedalMap[55] */
/* ITEM { 1426u,    21u, 1u } pedalMap[56] */
/* ITEM { 1427u,    21u, 1u } pedalMap[57] */
/* ITEM { 1428u,    21u, 1u } pedalMap[58] */
/* ITEM { 1429u,    21u, 1u } pedalMap[59] */
/* ITEM { 1430u,    21u, 1u } pedalMap[60] */
/* ITEM { 1431u,    21u, 1u } pedalMap[61] */
/* ITEM { 1432u,    21u, 1u } pedalMap[62] */
/* ITEM { 1433u,    21u, 1u } pedalMap[63] */
/* ITEM { 1434u,    27u, 1u } pedalMap[64] */
/* ITEM { 1435u,    27u, 1u } pedalMap[65] */
/* ITEM { 1436u,    27u, 1u } pedalMap[66] */
/* ITEM { 1437u,    27u, 1u } pedalMap[67] */
/* ITEM { 1438u,    27u, 1u } pedalMap[68] */
/* ITEM { 1439u,    27u, 1u } pedalMap[69] */
/* ITEM { 1440u,    27u, 1u } pedalMap[70] */
/* ITEM { 1441u,    27u, 1u } pedalMap[71] */
/* ITEM { 1442u,    27u, 1u } pedalMap[72] */
/* ITEM { 1443u,    27u, 1u } pedalMap[73] */
/* ITEM { 1444u,    27u, 1u } pedalMap[74] */
/* ITEM { 1445u,    27u, 1u } pedalMap[75] */
/* ITEM { 1446u,    27u, 1u } pedalMap[76] */
/* ITEM { 1447u,    27u, 1u } pedalMap[77] */
/* ITEM { 1448u,    27u, 1u } pedalMap[78] */
/* ITEM { 1449u,    27u, 1u } pedalMap[79] */
/* ITEM { 1450u,    33u, 1u } pedalMap[80] */
/* ITEM { 1451u,    33u, 1u } pedalMap[81] */
/* ITEM { 1452u,    33u, 1u } pedalMap[82] */
/* ITEM { 1453u,    33u, 1u } pedalMap[83] */
/* ITEM { 1454u,    33u, 1u } pedalMap[84] */
/* ITEM { 1455u,    33u, 1u } pedalMap[85] */
/* ITEM { 1456u,    33u, 1u } pedalMap[86] */
/* ITEM { 1457u,    33u, 1u } pedalMap[87] */
/* ITEM { 1458u,    33u, 1u } pedalMap[88] */
/* ITEM { 1459u,    33u, 1u } pedalMap[89] */
/* ITEM { 1460u,    33u, 1u } pedalMap[90] */
/* ITEM { 1461u,    33u, 1u } pedalMap[91] */
/* ITEM { 1462u,    33u, 1u } pedalMap[92] */
/* ITEM { 1463u,    33u, 1u } pedalMap[93] */
/* ITEM { 1464u,    33u, 1u } pedalMap[94] */
/* ITEM { 1465u,    33u, 1u } pedalMap[95] */
/* ITEM { 1466u,    40u, 1u } pedalMap[96] */
/* ITEM { 1467u,    40u, 1u } pedalMap[97] */
/* ITEM { 1468u,    40u, 1u } pedalMap[98] */
/* ITEM { 1469u,    40u, 1u } pedalMap[99] */
/* ITEM { 1470u,    40u, 1u } pedalMap[100] */
/* ITEM { 1471u,    40u, 1u } pedalMap[101] */
/* ITEM { 1472u,    40u, 1u } pedalMap[102] */
/* ITEM { 1473u,    40u, 1u } pedalMap[103] */
/* ITEM { 1474u,    40u, 1u } pedalMap[104] */
/* ITEM { 1475u,    40u, 1u } pedalMap[105] */
/* ITEM { 1476u,    40u, 1u } pedalMap[106] */
/* ITEM { 1477u,    40u, 1u } pedalMap[107] */
/* ITEM { 1478u,    40u, 1u } pedalMap[108] */
/* ITEM { 1479u,    40u, 1u } pedalMap[109] */
/* ITEM { 1480u,    40u, 1u } pedalMap[110] */
/* ITEM { 1481u,    40u, 1u } pedalMap[111] */
/* ITEM { 1482u,    56u, 1u } pedalMap[112] */
/* ITEM { 1483u,    56u, 1u } pedalMap[113] */
/* ITEM { 1484u,    56u, 1u } pedalMap[114] */
/* ITEM { 1485u,    56u, 1u } pedalMap[115] */
/* ITEM { 1486u,    56u, 1u } pedalMap[116] */
/* ITEM { 1487u,    56u, 1u } pedalMap[117] */
/* ITEM { 1488u,    56u, 1u } pedalMap[118] */
/* ITEM { 1489u,    56u, 1u } pedalMap[119] */
/* ITEM { 1490u,    56u, 1u } pedalMap[120] */
/* ITEM { 1491u,    56u, 1u } pedalMap[121] */
/* ITEM { 1492u,    56u, 1u } pedalMap[122] */
/* ITEM { 1493u,    56u, 1u } pedalMap[123] */
/* ITEM { 1494u,    56u, 1u } pedalMap[124] */
/* ITEM { 1495u,    56u, 1u } pedalMap[125] */
/* ITEM { 1496u,    56u, 1u } pedalMap[126] */
/* ITEM { 1497u,    56u, 1u } pedalMap[127] */
/* ITEM { 1498u,    74u, 1u } pedalMap[128] */
/* ITEM { 1499u,    74u, 1u } pedalMap[129] */
/* ITEM { 1500u,    74u, 1u } pedalMap[130] */
/* ITEM { 1501u,    74u, 1u } pedalMap[131] */
/* ITEM { 1502u,    74u, 1u } pedalMap[132] */
/* ITEM { 1503u,    74u, 1u } pedalMap[133] */
/* ITEM { 1504u,    74u, 1u } pedalMap[134] */
/* ITEM { 1505u,    74u, 1u } pedalMap[135] */
/* ITEM { 1506u,    74u, 1u } pedalMap[136] */
/* ITEM { 1507u,    74u, 1u } pedalMap[137] */
/* ITEM { 1508u,    74u, 1u } pedalMap[138] */
/* ITEM { 1509u,    74u, 1u } pedalMap[139] */
/* ITEM { 1510u,    74u, 1u } pedalMap[140] */
/* ITEM { 1511u,    74u, 1u } pedalMap[141] */
/* ITEM { 1512u,    74u, 1u } pedalMap[142] */
/* ITEM { 1513u,    74u, 1u } pedalMap[143] */
/* ITEM { 1514u,    94u, 1u } pedalMap[144] */
/* ITEM { 1515u,    94u, 1u } pedalMap[145] */
/* ITEM { 1516u,    94u, 1u } pedalMap[146] */
/* ITEM { 1517u,    94u, 1u } pedalMap[147] */
/* ITEM { 1518u,    94u, 1u } pedalMap[148] */
/* ITEM { 1519u,    94u, 1u } pedalMap[149] */
/* ITEM { 1520u,    94u, 1u } pedalMap[150] */
/* ITEM { 1521u,    94u, 1u } pedalMap[151] */
/* ITEM { 1522u,    94u, 1u } pedalMap[152] */
/* ITEM { 1523u,    94u, 1u } pedalMap[153] */
/* ITEM { 1524u,    94u, 1u } pedalMap[154] */
/* ITEM { 1525u,    94u, 1u } pedalMap[155] */
/* ITEM { 1526u,    94u, 1u } pedalMap[156] */
/* ITEM { 1527u,    94u, 1u } pedalMap[157] */
/* ITEM { 1528u,    94u, 1u } pedalMap[158] */
/* ITEM { 1529u,    94u, 1u } pedalMap[159] */
/* ITEM { 1530u,   116u, 1u } pedalMap[160] */
/* ITEM { 1531u,   116u, 1u } pedalMap[161] */
/* ITEM { 1532u,   116u, 1u } pedalMap[162] */
/* ITEM { 1533u,   116u, 1u } pedalMap[163] */
/* ITEM { 1534u,   116u, 1u } pedalMap[164] */
/* ITEM { 1535u,   116u, 1u } pedalMap[165] */
/* ITEM { 1536u,   116u, 1u } pedalMap[166] */
/* ITEM { 1537u,   116u, 1u } pedalMap[167] */
/* ITEM { 1538u,   116u, 1u } pedalMap[168] */
/* ITEM { 1539u,   116u, 1u } pedalMap[169] */
/* ITEM { 1540u,   116u, 1u } pedalMap[170] */
/* ITEM { 1541u,   116u, 1u } pedalMap[171] */
/* ITEM { 1542u,   116u, 1u } pedalMap[172] */
/* ITEM { 1543u,   116u, 1u } pedalMap[173] */
/* ITEM { 1544u,   116u, 1u } pedalMap[174] */
/* ITEM { 1545u,   116u, 1u } pedalMap[175] */
/* ITEM { 1546u,   140u, 1u } pedalMap[176] */
/* ITEM { 1547u,   140u, 1u } pedalMap[177] */
/* ITEM { 1548u,   140u, 1u } pedalMap[178] */
/* ITEM { 1549u,   140u, 1u } pedalMap[179] */
/* ITEM { 1550u,   140u, 1u } pedalMap[180] */
/* ITEM { 1551u,   140u, 1u } pedalMap[181] */
/* ITEM { 1552u,   140u, 1u } pedalMap[182] */
/* ITEM { 1553u,   140u, 1u } pedalMap[183] */
/* ITEM { 1554u,   140u, 1u } pedalMap[184] */
/* ITEM { 1555u,   140u, 1u } pedalMap[185] */
/* ITEM { 1556u,   140u, 1u } pedalMap[186] */
/* ITEM { 1557u,   140u, 1u } pedalMap[187] */
/* ITEM { 1558u,   140u, 1u } pedalMap[188] */
/* ITEM { 1559u,   140u, 1u } pedalMap[189] */
/* ITEM { 1560u,   140u, 1u } pedalMap[190] */
/* ITEM { 1561u,   140u, 1u } pedalMap[191] */
/* ITEM { 1562u,   153u, 1u } pedalMap[192] */
/* ITEM { 1563u,   153u, 1u } pedalMap[193] */
/* ITEM { 1564u,   153u, 1u } pedalMap[194] */
/* ITEM { 1565u,   153u, 1u } pedalMap[195] */
/* ITEM { 1566u,   153u, 1u } pedalMap[196] */
/* ITEM { 1567u,   153u, 1u } pedalMap[197] */
/* ITEM { 1568u,   153u, 1u } pedalMap[198] */
/* ITEM { 1569u,   153u, 1u } pedalMap[199] */
/* ITEM { 1570u,   153u, 1u } pedalMap[200] */
/* ITEM { 1571u,   153u, 1u } pedalMap[201] */
/* ITEM { 1572u,   153u, 1u } pedalMap[202] */
/* ITEM { 1573u,   153u, 1u } pedalMap[203] */
/* ITEM { 1574u,   153u, 1u } pedalMap[204] */
/* ITEM { 1575u,   153u, 1u } pedalMap[205] */
/* ITEM { 1576u,   153u, 1u } pedalMap[206] */
/* ITEM { 1577u,   153u, 1u } pedalMap[207] */
/* ITEM { 1578u,   167u, 1u } pedalMap[208] */
/* ITEM { 1579u,   167u, 1u } pedalMap[209] */
/* ITEM { 1580u,   167u, 1u } pedalMap[210] */
/* ITEM { 1581u,   167u, 1u } pedalMap[211] */
/* ITEM { 1582u,   167u, 1u } pedalMap[212] */
/* ITEM { 1583u,   167u, 1u } pedalMap[213] */
/* ITEM { 1584u,   167u, 1u } pedalMap[214] */
/* ITEM { 1585u,   167u, 1u } pedalMap[215] */
/* ITEM { 1586u,   167u, 1u } pedalMap[216] */
/* ITEM { 1587u,   167u, 1u } pedalMap[217] */
/* ITEM { 1588u,   167u, 1u } pedalMap[218] */
/* ITEM { 1589u,   167u, 1u } pedalMap[219] */
/* ITEM { 1590u,   167u, 1u } pedalMap[220] */
/* ITEM { 1591u,   167u, 1u } pedalMap[221] */
/* ITEM { 1592u,   167u, 1u } pedalMap[222] */
/* ITEM { 1593u,   167u, 1u } pedalMap[223] */
/* ITEM { 1594u,   183u, 1u } pedalMap[224] */
/* ITEM { 1595u,   183u, 1u } pedalMap[225] */
/* ITEM { 1596u,   183u, 1u } pedalMap[226] */
/* ITEM { 1597u,   183u, 1u } pedalMap[227] */
/* ITEM { 1598u,   183u, 1u } pedalMap[228] */
/* ITEM { 1599u,   183u, 1u } pedalMap[229] */
/* ITEM { 1600u,   183u, 1u } pedalMap[230] */
/* ITEM { 1601u,   183u, 1u } pedalMap[231] */
/* ITEM { 1602u,   183u, 1u } pedalMap[232] */
/* ITEM { 1603u,   183u, 1u } pedalMap[233] */
/* ITEM { 1604u,   183u, 1u } pedalMap[234] */
/* ITEM { 1605u,   183u, 1u } pedalMap[235] */
/* ITEM { 1606u,   183u, 1u } pedalMap[236] */
/* ITEM { 1607u,   183u, 1u } pedalMap[237] */
/* ITEM { 1608u,   183u, 1u } pedalMap[238] */
/* ITEM { 1609u,   183u, 1u } pedalMap[239] */
/* ITEM { 1610u,   200u, 1u } pedalMap[240] */
/* ITEM { 1611u,   200u, 1u } pedalMap[241] */
/* ITEM { 1612u,   200u, 1u } pedalMap[242] */
/* ITEM { 1613u,   200u, 1u } pedalMap[243] */
/* ITEM { 1614u,   200u, 1u } pedalMap[244] */
/* ITEM { 1615u,   200u, 1u } pedalMap[245] */
/* ITEM { 1616u,   200u, 1u } pedalMap[246] */
/* ITEM { 1617u,   200u, 1u } pedalMap[247] */
/* ITEM { 1618u,   200u, 1u } pedalMap[248] */
/* ITEM { 1619u,   200u, 1u } pedalMap[249] */
/* ITEM { 1620u,   200u, 1u } pedalMap[250] */
/* ITEM { 1621u,   200u, 1u } pedalMap[251] */
/* ITEM { 1622u,   200u, 1u } pedalMap[252] */
/* ITEM { 1623u,   200u, 1u } pedalMap[253] */
/* ITEM { 1624u,   200u, 1u } pedalMap[254] */
/* ITEM { 1625u,   200u, 1u } pedalMap[255] */
/* ITEM { 3548u,   100u, 1u } etbIdleRange */
/* ITEM { 2694u,     1u, 1u } camPhaseMode */
/* ITEM { 2695u,     1u, 1u } camPhaseLevel */
/* ITEM { 2696u,  1260u, 2u } camPhaseAngleX10 */
/* ITEM { 2698u,     2u, 1u } camPhaseConfirm */
/* ITEM { 2704u,    10u, 1u } camToothTol */
/* ITEM { 2700u,     3u, 1u } cam1Pattern */
/* ITEM { 2701u,     0u, 1u } cam2Pattern */
/* ITEM { 2684u,   800u, 2u } dbwMaxDutyX10 */
/* ITEM { 2726u,   140u, 2u } dbwFaultDebounceMs */
/* ITEM { 3746u,  2000u, 2u } dbwPwmHz */
/* ITEM { 3748u,    80u, 2u } dbwFrictionX10 */
/* ITEM { 2688u,     2u, 2u } dbwDeadbandX10 */
/* ITEM { 1320u,     1u, 2u } dbwSfMode */
/* ITEM { 2588u,   100u, 1u } pinLambda1 */
/* ITEM {   50u,  7000u, 2u } revLimit */
/* ITEM { 4429u,     1u, 1u } wallFilmModel */
/* ITEM { 4430u,     0u, 1u } wfLoadAx[0] */
/* ITEM { 4431u,     8u, 1u } wfLoadAx[1] */
/* ITEM { 4432u,    16u, 1u } wfLoadAx[2] */
/* ITEM { 4433u,    24u, 1u } wfLoadAx[3] */
/* ITEM { 4434u,    32u, 1u } wfLoadAx[4] */
/* ITEM { 4435u,    40u, 1u } wfLoadAx[5] */
/* ITEM { 4436u,    56u, 1u } wfLoadAx[6] */
/* ITEM { 4437u,    72u, 1u } wfLoadAx[7] */
/* ITEM { 4438u,    96u, 1u } wfLoadAx[8] */
/* ITEM { 4439u,   128u, 1u } wfLoadAx[9] */
/* ITEM { 4440u,   176u, 1u } wfLoadAx[10] */
/* ITEM { 4441u,   240u, 1u } wfLoadAx[11] */
/* ITEM { 4442u,    21u, 1u } wfFuel[0] */
/* ITEM { 4443u,    22u, 1u } wfFuel[1] */
/* ITEM { 4444u,    24u, 1u } wfFuel[2] */
/* ITEM { 4445u,    29u, 1u } wfFuel[3] */
/* ITEM { 4446u,    38u, 1u } wfFuel[4] */
/* ITEM { 4447u,    47u, 1u } wfFuel[5] */
/* ITEM { 4448u,    66u, 1u } wfFuel[6] */
/* ITEM { 4449u,    82u, 1u } wfFuel[7] */
/* ITEM { 4450u,   103u, 1u } wfFuel[8] */
/* ITEM { 4451u,   127u, 1u } wfFuel[9] */
/* ITEM { 4452u,   153u, 1u } wfFuel[10] */
/* ITEM { 4453u,   180u, 1u } wfFuel[11] */
/* ITEM { 4454u,    97u, 1u } wfAccFactor[0] */
/* ITEM { 4455u,    93u, 1u } wfAccFactor[1] */
/* ITEM { 4456u,    88u, 1u } wfAccFactor[2] */
/* ITEM { 4457u,    83u, 1u } wfAccFactor[3] */
/* ITEM { 4458u,    77u, 1u } wfAccFactor[4] */
/* ITEM { 4459u,    70u, 1u } wfAccFactor[5] */
/* ITEM { 4460u,    63u, 1u } wfAccFactor[6] */
/* ITEM { 4461u,    56u, 1u } wfAccFactor[7] */
/* ITEM { 4462u,    50u, 1u } wfAccFactor[8] */
/* ITEM { 4463u,    43u, 1u } wfAccFactor[9] */
/* ITEM { 4464u,    36u, 1u } wfAccFactor[10] */
/* ITEM { 4465u,    29u, 1u } wfAccFactor[11] */
/* ITEM { 4466u,    23u, 1u } wfAccFactor[12] */
/* ITEM { 4467u,    21u, 1u } wfAccFactor[13] */
/* ITEM { 4468u,    19u, 1u } wfAccFactor[14] */
/* ITEM { 4469u,    19u, 1u } wfAccFactor[15] */
/* ITEM { 4470u,    75u, 1u } wfDecPct */
/* ITEM { 4471u,    44u, 1u } wfFastAcc */
/* ITEM { 4472u,    36u, 1u } wfFastDec */
/* ITEM { 4473u,    25u, 1u } wfFastRelease */
/* ITEM { 4474u,    34u, 1u } wfSlowRelease */
/* ITEM { 4475u,     4u, 1u } wfFastMin */
/* ITEM { 4421u,   100u, 1u } lateShotPct */
/* ITEM { 4422u,    20u, 1u } lateShotMinUs */
/* ITEM { 4476u,    15u, 1u } coastRpm */
/* ITEM { 4477u,     8u, 1u } idleDAirX10 */
/* ITEM { 4478u,    44u, 1u } dfcoResumeLift */
/* ITEM { 4347u,     0u, 1u } canEnable */
/* ITEM { 4348u,     1u, 1u } canVag */
/* ITEM { 4349u,    10u, 1u } canVers */
/* ITEM { 4350u,    34u, 1u } canEngineCode */
/* ITEM { 4351u,    15u, 1u } canGearboxCode */
/* ITEM { 4352u,     4u, 1u } canEngineType */
/* ITEM { 4128u,   400u, 2u } canTorqueNorm */
/* ITEM { 4130u,   230u, 2u } canTorqueMax */
/* ITEM { 4132u,  2000u, 2u } canTorqueMaxRpm */
/* ITEM { 4134u,   780u, 2u } canConsumptionNorm */
/* ITEM { 4354u,     3u, 1u } canEpcSource */
/* ITEM { 4136u, 11200u, 2u } canHotClt */
/* ITEM { 4407u,     0u, 1u } purgeEnable */
/* ITEM { 4176u, 10700u, 2u } purgeCltMin */
/* ITEM { 4409u,    60u, 1u } purgeDelayS */
/* ITEM { 4410u,     5u, 1u } purgeRampS */
/* ITEM { 4408u,    15u, 1u } purgeFreqHz */
/* ITEM { 4411u,    20u, 1u } purgeLoadAx[0] */
/* ITEM { 4412u,    40u, 1u } purgeLoadAx[1] */
/* ITEM { 4413u,    60u, 1u } purgeLoadAx[2] */
/* ITEM { 4414u,    90u, 1u } purgeLoadAx[3] */
/* ITEM { 4415u,    30u, 1u } purgeDuty[0] */
/* ITEM { 4416u,    20u, 1u } purgeDuty[1] */
/* ITEM { 4417u,     8u, 1u } purgeDuty[2] */
/* ITEM { 4418u,     0u, 1u } purgeDuty[3] */
/* ITEM { 4158u,  4131u, 2u } vssPulsesPerKm */
/* ITEM { 4479u,    10u, 1u } knockBoostKpa */
/* ITEM { 4178u,    20u, 1u } etbDevCutPct */
/* ITEM { 4179u,    50u, 1u } etbDevCutTime */
/* ITEM { 4180u,     1u, 1u } etbPairAction */
/* ITEM { 4186u,    10u, 1u } idleIgnKi */
/* ITEM { 4187u,    30u, 1u } idleIgnFade */
/* ITEM { 4188u,    70u, 1u } idleCorrThr */
/* ITEM { 4189u,    20u, 1u } idleCorrPeriod */
/* ITEM { 4190u,     5u, 1u } idleCorrStep */
/* ITEM { 4191u,    30u, 1u } idleCorrMax */
/* ITEM { 4192u,     6u, 1u } idleKickDrop[0] */
/* ITEM { 4193u,    12u, 1u } idleKickDrop[1] */
/* ITEM { 4194u,    20u, 1u } idleKickDrop[2] */
/* ITEM { 4195u,     3u, 1u } idleKickStep[0] */
/* ITEM { 4196u,     6u, 1u } idleKickStep[1] */
/* ITEM { 4197u,    10u, 1u } idleKickStep[2] */
/* ITEM { 4198u,     5u, 1u } idleKickReset */
/* ITEM { 4199u,     1u, 1u } idleAdaptRate */
/* ITEM { 4200u,    20u, 1u } idleAdaptMax */
/* ITEM { 4096u, 10750u, 2u } idleAdaptClt */
/* ITEM { 4201u,    15u, 1u } stallRpm */
/* ITEM { 4202u,    20u, 1u } stallGain */
/* ITEM { 4203u,    50u, 1u } stallMax */
/* ITEM { 4212u,    30u, 1u } crankFuelHold */
/* ITEM { 4213u,    50u, 1u } crankFuelDecay */
/* ITEM { 4214u,    60u, 1u } crankFuelFloor */
/* ITEM { 4215u,    25u, 1u } firstRevsAdd */
/* ITEM { 4216u,     3u, 1u } firstRevsN */
/* ITEM { 4217u,    20u, 1u } aseHold */
/* ITEM { 4218u,     0u, 1u } wuLambdaEnable */
/* ITEM { 4098u,  9800u, 2u } wuLambdaClt[0] */
/* ITEM { 4100u, 10000u, 2u } wuLambdaClt[1] */
/* ITEM { 4102u, 10200u, 2u } wuLambdaClt[2] */
/* ITEM { 4104u, 10400u, 2u } wuLambdaClt[3] */
/* ITEM { 4106u, 10600u, 2u } wuLambdaClt[4] */
/* ITEM { 4108u, 10700u, 2u } wuLambdaClt[5] */
/* ITEM { 4219u,    30u, 1u } wuLambdaVal[0] */
/* ITEM { 4220u,    34u, 1u } wuLambdaVal[1] */
/* ITEM { 4221u,    40u, 1u } wuLambdaVal[2] */
/* ITEM { 4222u,    48u, 1u } wuLambdaVal[3] */
/* ITEM { 4223u,    56u, 1u } wuLambdaVal[4] */
/* ITEM { 4224u,    60u, 1u } wuLambdaVal[5] */
/* ITEM { 4227u,    20u, 1u } dfcoCutTime */
/* ITEM { 4228u,    20u, 1u } dfcoRestoreTime */
/* ITEM { 4229u,    10u, 1u } dfcoRestoreAdd */
/* ITEM { 4230u,    30u, 1u } o2SatLambda */
/* ITEM { 4231u,    10u, 1u } o2SatRecLambda */
/* ITEM { 4232u,    15u, 1u } o2SatRecTime */
/* ITEM { 4233u,    15u, 1u } o2SatTps */
/* ITEM { 4234u,    15u, 1u } stftLeanLock */
/* ITEM { 4235u,     0u, 1u } stftKp[0] */
/* ITEM { 4236u,     0u, 1u } stftKp[1] */
/* ITEM { 4237u,    10u, 1u } stftKp[2] */
/* ITEM { 4238u,    10u, 1u } stftKp[3] */
/* ITEM { 4239u,     0u, 1u } knockAmpEnable */
/* ITEM { 4240u,    20u, 1u } knockAmpRpmAx[0] */
/* ITEM { 4241u,    35u, 1u } knockAmpRpmAx[1] */
/* ITEM { 4242u,    50u, 1u } knockAmpRpmAx[2] */
/* ITEM { 4243u,    65u, 1u } knockAmpRpmAx[3] */
/* ITEM { 4244u,    15u, 1u } knockAmpAx[0] */
/* ITEM { 4245u,    20u, 1u } knockAmpAx[1] */
/* ITEM { 4246u,    30u, 1u } knockAmpAx[2] */
/* ITEM { 4247u,    40u, 1u } knockAmpAx[3] */
/* ITEM { 4248u,     6u, 1u } knockAmpMap[0] */
/* ITEM { 4249u,     6u, 1u } knockAmpMap[1] */
/* ITEM { 4250u,     6u, 1u } knockAmpMap[2] */
/* ITEM { 4251u,     6u, 1u } knockAmpMap[3] */
/* ITEM { 4252u,     8u, 1u } knockAmpMap[4] */
/* ITEM { 4253u,     8u, 1u } knockAmpMap[5] */
/* ITEM { 4254u,     8u, 1u } knockAmpMap[6] */
/* ITEM { 4255u,     8u, 1u } knockAmpMap[7] */
/* ITEM { 4256u,    10u, 1u } knockAmpMap[8] */
/* ITEM { 4257u,    10u, 1u } knockAmpMap[9] */
/* ITEM { 4258u,    10u, 1u } knockAmpMap[10] */
/* ITEM { 4259u,    10u, 1u } knockAmpMap[11] */
/* ITEM { 4260u,    14u, 1u } knockAmpMap[12] */
/* ITEM { 4261u,    14u, 1u } knockAmpMap[13] */
/* ITEM { 4262u,    12u, 1u } knockAmpMap[14] */
/* ITEM { 4263u,    12u, 1u } knockAmpMap[15] */
/* ITEM { 4264u,     0u, 1u } knockAdaptMode */
/* ITEM { 4265u,     2u, 1u } knockAdaptCyl */
/* ITEM { 4266u,    50u, 1u } knockAdaptAttack */
/* ITEM { 4267u,     5u, 1u } knockAdaptDecay */
/* ITEM { 4268u,    24u, 1u } knockAdaptMax */
/* ITEM { 4269u,    20u, 1u } knockAdaptLoadAx[0] */
/* ITEM { 4270u,    40u, 1u } knockAdaptLoadAx[1] */
/* ITEM { 4271u,    60u, 1u } knockAdaptLoadAx[2] */
/* ITEM { 4272u,    80u, 1u } knockAdaptLoadAx[3] */
/* ITEM { 4273u,    20u, 1u } boostIRpmAx[0] */
/* ITEM { 4274u,    30u, 1u } boostIRpmAx[1] */
/* ITEM { 4275u,    40u, 1u } boostIRpmAx[2] */
/* ITEM { 4276u,    50u, 1u } boostIRpmAx[3] */
/* ITEM { 4277u,    60u, 1u } boostIRpmAx[4] */
/* ITEM { 4278u,    70u, 1u } boostIRpmAx[5] */
/* ITEM { 4279u,    20u, 1u } boostIMin[0] */
/* ITEM { 4280u,    20u, 1u } boostIMin[1] */
/* ITEM { 4281u,    20u, 1u } boostIMin[2] */
/* ITEM { 4282u,    20u, 1u } boostIMin[3] */
/* ITEM { 4283u,    20u, 1u } boostIMin[4] */
/* ITEM { 4284u,    20u, 1u } boostIMin[5] */
/* ITEM { 4285u,    30u, 1u } boostIMax[0] */
/* ITEM { 4286u,    30u, 1u } boostIMax[1] */
/* ITEM { 4287u,    30u, 1u } boostIMax[2] */
/* ITEM { 4288u,    25u, 1u } boostIMax[3] */
/* ITEM { 4289u,    25u, 1u } boostIMax[4] */
/* ITEM { 4290u,    25u, 1u } boostIMax[5] */
/* ITEM { 4110u, 10400u, 2u } boostLimIatAx[0] */
/* ITEM { 4112u, 10600u, 2u } boostLimIatAx[1] */
/* ITEM { 4114u, 10800u, 2u } boostLimIatAx[2] */
/* ITEM { 4116u, 11000u, 2u } boostLimIatAx[3] */
/* ITEM { 4291u,   125u, 1u } boostLimIat[0] */
/* ITEM { 4292u,   120u, 1u } boostLimIat[1] */
/* ITEM { 4293u,   100u, 1u } boostLimIat[2] */
/* ITEM { 4294u,    80u, 1u } boostLimIat[3] */
/* ITEM { 4118u, 10000u, 2u } boostLimCltAx[0] */
/* ITEM { 4120u, 10600u, 2u } boostLimCltAx[1] */
/* ITEM { 4122u, 11050u, 2u } boostLimCltAx[2] */
/* ITEM { 4124u, 11150u, 2u } boostLimCltAx[3] */
/* ITEM { 4295u,    85u, 1u } boostLimClt[0] */
/* ITEM { 4296u,   125u, 1u } boostLimClt[1] */
/* ITEM { 4297u,   125u, 1u } boostLimClt[2] */
/* ITEM { 4298u,    80u, 1u } boostLimClt[3] */
/* ITEM { 4299u,     6u, 1u } limpEnable */
/* ITEM { 4300u,    30u, 1u } limpThrottle */
/* ITEM { 4301u,    15u, 1u } limpLean */
/* ITEM { 4302u,    50u, 1u } limpLeanTps */
/* ITEM { 4303u,    20u, 1u } limpLeanTime */
/* ITEM { 4304u,   130u, 1u } limpMap */
/* ITEM { 4305u,    10u, 1u } limpMapTime */
/* ITEM { 4126u, 11150u, 2u } limpClt */
/* ITEM { 4306u,    24u, 1u } limpKnock */
/* ITEM { 4307u,     3u, 1u } limpKnockCyl */
/* ITEM { 4324u,     3u, 1u } dbwSpeedAx[0] */
/* ITEM { 4325u,    10u, 1u } dbwSpeedAx[1] */
/* ITEM { 4326u,    50u, 1u } dbwSpeedAx[2] */
/* ITEM { 4327u,   100u, 1u } dbwSpeedAx[3] */
/* ITEM { 4332u,    10u, 1u } dbwSpeedClose[0] */
/* ITEM { 4333u,    30u, 1u } dbwSpeedClose[1] */
/* ITEM { 4334u,    60u, 1u } dbwSpeedClose[2] */
/* ITEM { 4335u,    60u, 1u } dbwSpeedClose[3] */
/* ITEM { 4336u,     8u, 1u } dbwOverrunRpmAx[0] */
/* ITEM { 4337u,    15u, 1u } dbwOverrunRpmAx[1] */
/* ITEM { 4338u,    25u, 1u } dbwOverrunRpmAx[2] */
/* ITEM { 4339u,    40u, 1u } dbwOverrunRpmAx[3] */
/* ITEM { 4340u,    70u, 1u } dbwOverrunMax[0] */
/* ITEM { 4341u,    45u, 1u } dbwOverrunMax[1] */
/* ITEM { 4342u,    30u, 1u } dbwOverrunMax[2] */
/* ITEM { 4343u,    30u, 1u } dbwOverrunMax[3] */
/* ITEM { 4345u,     5u, 1u } tcRetard */
/* ITEM { 4346u,    30u, 1u } tcCut */
/* ITEM { 4181u,    25u, 1u } tpsExpected[0] */
/* ITEM { 4182u,   233u, 1u } tpsExpected[1] */
/* ITEM { 4183u,   225u, 1u } tpsExpected[2] */
/* ITEM { 4184u,    17u, 1u } tpsExpected[3] */
/* ITEM { 4185u,    25u, 1u } tpsExpTol */
/* ITEM { 1072u,  9700u, 2u } crankPwAx[0] */
/* ITEM { 1074u,  9900u, 2u } crankPwAx[1] */
/* ITEM { 1076u, 10100u, 2u } crankPwAx[2] */
/* ITEM { 1078u, 10300u, 2u } crankPwAx[3] */
/* ITEM { 1080u, 10500u, 2u } crankPwAx[4] */
/* ITEM { 1082u, 10700u, 2u } crankPwAx[5] */
/* ITEM { 1084u, 10900u, 2u } crankPwAx[6] */
/* ITEM { 1086u, 11100u, 2u } crankPwAx[7] */
/* ITEM { 1088u,  1287u, 2u } crankPwVal[0] */
/* ITEM { 1090u,  1033u, 2u } crankPwVal[1] */
/* ITEM { 1092u,   536u, 2u } crankPwVal[2] */
/* ITEM { 1094u,   344u, 2u } crankPwVal[3] */
/* ITEM { 1096u,   264u, 2u } crankPwVal[4] */
/* ITEM { 1098u,   241u, 2u } crankPwVal[5] */
/* ITEM { 1100u,   232u, 2u } crankPwVal[6] */
/* ITEM { 1102u,   228u, 2u } crankPwVal[7] */
/* ITEM {   52u,   550u, 2u } crankRpmMax */
/* ITEM { 2428u,  9800u, 2u } idleTargetAx[0] */
/* ITEM { 2430u, 10000u, 2u } idleTargetAx[1] */
/* ITEM { 2432u, 10200u, 2u } idleTargetAx[2] */
/* ITEM { 2434u, 10400u, 2u } idleTargetAx[3] */
/* ITEM { 2436u, 10600u, 2u } idleTargetAx[4] */
/* ITEM { 2438u, 10800u, 2u } idleTargetAx[5] */
/* ITEM { 2440u, 11000u, 2u } idleTargetAx[6] */
/* ITEM { 2442u, 11200u, 2u } idleTargetAx[7] */
/* ITEM { 2444u,  1250u, 2u } idleTargetVal[0] */
/* ITEM { 2446u,  1200u, 2u } idleTargetVal[1] */
/* ITEM { 2448u,  1150u, 2u } idleTargetVal[2] */
/* ITEM { 2450u,  1050u, 2u } idleTargetVal[3] */
/* ITEM { 2452u,   900u, 2u } idleTargetVal[4] */
/* ITEM { 2454u,   850u, 2u } idleTargetVal[5] */
/* ITEM { 2456u,   850u, 2u } idleTargetVal[6] */
/* ITEM { 2458u,   850u, 2u } idleTargetVal[7] */
static const unsigned char HC_PRESET_MEM runs_vag_18t_me71_c4[] = {
    0x00u, 0x02u, 10u, /* offset 2 */
        0x04u, 0x04u, 0x00u, 0x00u, 0x15u, 0x18u, 0x07u, 0x08u, 0x0Eu, 0x10u,
    0x0Cu, 0xEAu, 1u, /* offset 3306 */
        0x01u,
    0x09u, 0xD4u, 4u, /* offset 2516 */
        0x01u, 0x01u, 0x01u, 0x01u,
    0x00u, 0x14u, 8u, /* offset 20 */
        0x00u, 0x3Cu, 0x02u, 0x00u, 0x00u, 0x19u, 0x02u, 0xC8u,
    0x09u, 0xEBu, 1u, /* offset 2539 */
        0x01u,
    0x00u, 0x20u, 1u, /* offset 32 */
        0x01u,
    0x09u, 0xEAu, 1u, /* offset 2538 */
        0x02u,
    0x00u, 0x1Cu, 4u, /* offset 28 */
        0x1Du, 0x4Cu, 0x00u, 0x50u,
    0x09u, 0xF7u, 24u, /* offset 2551 */
        0x60u, 0x59u, 0x61u, 0x58u, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu,
        0x66u, 0x5Fu, 0x67u, 0x5Eu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu, 0xFFu,
    0x00u, 0x22u, 4u, /* offset 34 */
        0x00u, 0x03u, 0x01u, 0x02u,
    0x00u, 0x2Au, 4u, /* offset 42 */
        0x00u, 0x03u, 0x01u, 0x02u,
    0x09u, 0xF4u, 3u, /* offset 2548 */
        0x52u, 0x56u, 0xFFu,
    0x0Au, 0x13u, 4u, /* offset 2579 */
        0x5Cu, 0x54u, 0x23u, 0x22u,
    0x0Au, 0x0Fu, 1u, /* offset 2575 */
        0x65u,
    0x0Au, 0x11u, 2u, /* offset 2577 */
        0x5Du, 0x55u,
    0x09u, 0xE8u, 2u, /* offset 2536 */
        0x00u, 0x01u,
    0x0Au, 0xAAu, 1u, /* offset 2730 */
        0x01u,
    0x00u, 0x3Au, 2u, /* offset 58 */
        0x11u, 0x30u,
    0x0Au, 0x46u, 2u, /* offset 2630 */
        0x02u, 0x01u,
    0x0Au, 0x42u, 2u, /* offset 2626 */
        0x00u, 0x0Fu,
    0x0Au, 0x49u, 1u, /* offset 2633 */
        0x00u,
    0x0Au, 0x1Fu, 1u, /* offset 2591 */
        0x41u,
    0x04u, 0x80u, 64u, /* offset 1152 */
        0x00u, 0x1Cu, 0x00u, 0x24u, 0x00u, 0x34u, 0x00u, 0x44u, 0x00u, 0x58u, 0x00u, 0x70u,
        0x00u, 0x94u, 0x00u, 0xBCu, 0x01u, 0x38u, 0x01u, 0x88u, 0x02u, 0xA4u, 0x02u, 0xF8u,
        0x03u, 0x3Cu, 0x03u, 0x6Cu, 0x03u, 0x88u, 0x03u, 0x98u, 0x2Cu, 0xA8u, 0x2Cu, 0x22u,
        0x2Bu, 0x5Eu, 0x2Au, 0xF6u, 0x2Au, 0x94u, 0x2Au, 0x32u, 0x29u, 0xCAu, 0x29u, 0x68u,
        0x28u, 0x9Eu, 0x28u, 0x3Cu, 0x27u, 0x10u, 0x26u, 0xAEu, 0x26u, 0x46u, 0x25u, 0xE4u,
        0x25u, 0x82u, 0x25u, 0x30u,
    0x04u, 0xE6u, 64u, /* offset 1254 */
        0x00u, 0x20u, 0x00u, 0x30u, 0x00u, 0x48u, 0x00u, 0x5Cu, 0x00u, 0x74u, 0x00u, 0x94u,
        0x00u, 0xC0u, 0x00u, 0xF4u, 0x01u, 0x34u, 0x01u, 0xB0u, 0x02u, 0x3Cu, 0x02u, 0x98u,
        0x02u, 0xE8u, 0x03u, 0x30u, 0x03u, 0x60u, 0x03u, 0x84u, 0x2Cu, 0x8Au, 0x2Bu, 0xC0u,
        0x2Au, 0xF6u, 0x2Au, 0x94u, 0x2Au, 0x32u, 0x29u, 0xCAu, 0x29u, 0x68u, 0x29u, 0x06u,
        0x28u, 0x9Eu, 0x28u, 0x08u, 0x27u, 0x72u, 0x27u, 0x10u, 0x26u, 0xAEu, 0x26u, 0x46u,
        0x25u, 0xE4u, 0x25u, 0x82u,
    0x0Au, 0x21u, 1u, /* offset 2593 */
        0x68u,
    0x09u, 0xCEu, 2u, /* offset 2510 */
        0x06u, 0xF5u,
    0x0Au, 0x4Eu, 4u, /* offset 2638 */
        0x01u, 0x2Du, 0x01u, 0x2Cu,
    0x0Eu, 0xF9u, 3u, /* offset 3833 */
        0x01u, 0x01u, 0x2Cu,
    0x04u, 0x70u, 16u, /* offset 1136 */
        0x07u, 0x55u, 0x07u, 0x3Au, 0x04u, 0x3Du, 0x02u, 0xADu, 0x02u, 0x2Du, 0x01u, 0xB5u,
        0x01u, 0x0Bu, 0x01u, 0x0Bu,
    0x04u, 0x60u, 16u, /* offset 1120 */
        0x03u, 0xE8u, 0x03u, 0x20u, 0x01u, 0xA4u, 0x01u, 0x40u, 0x01u, 0x22u, 0x01u, 0x0Eu,
        0x00u, 0xF0u, 0x00u, 0xC8u,
    0x04u, 0x50u, 16u, /* offset 1104 */
        0x02u, 0x56u, 0x03u, 0x23u, 0x03u, 0xE8u, 0x04u, 0xADu, 0x05u, 0x16u, 0x05u, 0x79u,
        0x06u, 0x3Eu, 0x07u, 0x03u,
    0x0Au, 0x52u, 2u, /* offset 2642 */
        0x00u, 0x00u,
    0x04u, 0xC0u, 4u, /* offset 1216 */
        0x00u, 0x00u, 0x0Au, 0x52u,
    0x04u, 0xD4u, 1u, /* offset 1236 */
        0x01u,
    0x0Eu, 0x7Eu, 2u, /* offset 3710 */
        0x00u, 0x02u,
    0x0Eu, 0x81u, 1u, /* offset 3713 */
        0x02u,
    0x02u, 0x80u, 64u, /* offset 640 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x0Au,
        0x00u, 0x14u, 0x00u, 0x1Eu, 0x00u, 0x28u, 0x00u, 0x37u, 0x00u, 0x46u, 0x00u, 0x64u,
        0x00u, 0x82u, 0x00u, 0xA0u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x03u, 0xE8u,
    0x00u, 0x80u, 254u, /* offset 128 */
        0x00u, 0x5Au, 0x00u, 0x30u, 0x00u, 0x20u, 0x00u, 0x18u, 0x00u, 0x14u, 0x00u, 0x10u,
        0x00u, 0x0Eu, 0x00u, 0x0Cu, 0x00u, 0x0Bu, 0x00u, 0x0Au, 0x00u, 0x09u, 0x00u, 0x08u,
        0x00u, 0x08u, 0x00u, 0x07u, 0x00u, 0x07u, 0x00u, 0x06u, 0x00u, 0xB5u, 0x00u, 0x5Fu,
        0x00u, 0x40u, 0x00u, 0x30u, 0x00u, 0x27u, 0x00u, 0x20u, 0x00u, 0x1Cu, 0x00u, 0x18u,
        0x00u, 0x16u, 0x00u, 0x14u, 0x00u, 0x12u, 0x00u, 0x10u, 0x00u, 0x0Fu, 0x00u, 0x0Eu,
        0x00u, 0x0Du, 0x00u, 0x0Cu, 0x01u, 0x2Du, 0x00u, 0x9Fu, 0x00u, 0x6Au, 0x00u, 0x4Fu,
        0x00u, 0x40u, 0x00u, 0x35u, 0x00u, 0x2Eu, 0x00u, 0x28u, 0x00u, 0x24u, 0x00u, 0x20u,
        0x00u, 0x1Du, 0x00u, 0x1Bu, 0x00u, 0x19u, 0x00u, 0x17u, 0x00u, 0x15u, 0x00u, 0x14u,
        0x01u, 0xBCu, 0x00u, 0xEAu, 0x00u, 0x9Du, 0x00u, 0x76u, 0x00u, 0x5Fu, 0x00u, 0x4Fu,
        0x00u, 0x44u, 0x00u, 0x3Cu, 0x00u, 0x35u, 0x00u, 0x30u, 0x00u, 0x2Cu, 0x00u, 0x28u,
        0x00u, 0x25u, 0x00u, 0x22u, 0x00u, 0x20u, 0x00u, 0x1Eu, 0x02u, 0x2Du, 0x01u, 0x35u,
        0x00u, 0xD1u, 0x00u, 0x9Du, 0x00u, 0x7Eu, 0x00u, 0x69u, 0x00u, 0x5Au, 0x00u, 0x4Fu,
        0x00u, 0x47u, 0x00u, 0x40u, 0x00u, 0x3Au, 0x00u, 0x35u, 0x00u, 0x31u, 0x00u, 0x2Eu,
        0x00u, 0x2Bu, 0x00u, 0x28u, 0x02u, 0xA8u, 0x01u, 0xC0u, 0x01u, 0x2Eu, 0x00u, 0xE2u,
        0x00u, 0xB5u, 0x00u, 0x98u, 0x00u, 0x82u, 0x00u, 0x71u, 0x00u, 0x64u, 0x00u, 0x5Au,
        0x00u, 0x53u, 0x00u, 0x4Cu, 0x00u, 0x46u, 0x00u, 0x41u, 0x00u, 0x3Du, 0x00u, 0x39u,
        0x02u, 0xE5u, 0x02u, 0x2Fu, 0x01u, 0x8Bu, 0x01u, 0x28u, 0x00u, 0xEDu, 0x00u, 0xC6u,
        0x00u, 0xA9u, 0x00u, 0x92u, 0x00u, 0x81u, 0x00u, 0x75u, 0x00u, 0x6Cu, 0x00u, 0x63u,
        0x00u, 0x5Bu, 0x00u, 0x55u, 0x00u, 0x4Fu, 0x00u, 0x4Au, 0x03u, 0x1Fu, 0x02u, 0xB7u,
        0x02u, 0x37u, 0x01u, 0xBCu, 0x01u, 0x66u, 0x01u, 0x2Eu, 0x01u, 0x04u, 0x00u, 0xE4u,
        0x00u, 0xCBu, 0x00u, 0xB5u, 0x00u, 0xA3u, 0x00u, 0x94u, 0x00u, 0x88u, 0x00u, 0x7Eu,
        0x00u, 0x75u,
    0x01u, 0x7Eu, 254u, /* offset 382 */
        0x00u, 0x6Eu, 0x03u, 0x34u, 0x02u, 0xF6u, 0x02u, 0x9Fu, 0x02u, 0x42u, 0x01u, 0xECu,
        0x01u, 0xA7u, 0x01u, 0x71u, 0x01u, 0x45u, 0x01u, 0x22u, 0x01u, 0x04u, 0x00u, 0xEBu,
        0x00u, 0xD4u, 0x00u, 0xC0u, 0x00u, 0xB2u, 0x00u, 0xA6u, 0x00u, 0x9Cu, 0x03u, 0x41u,
        0x03u, 0x1Fu, 0x02u, 0xE9u, 0x02u, 0xACu, 0x02u, 0x63u, 0x02u, 0x1Du, 0x01u, 0xDFu,
        0x01u, 0xACu, 0x01u, 0x83u, 0x01u, 0x5Fu, 0x01u, 0x42u, 0x01u, 0x23u, 0x01u, 0x08u,
        0x00u, 0xF4u, 0x00u, 0xE4u, 0x00u, 0xD6u, 0x03u, 0x49u, 0x03u, 0x3Au, 0x03u, 0x1Eu,
        0x02u, 0xFFu, 0x02u, 0xCEu, 0x02u, 0x99u, 0x02u, 0x65u, 0x02u, 0x31u, 0x02u, 0x02u,
        0x01u, 0xD9u, 0x01u, 0xB5u, 0x01u, 0x8Du, 0x01u, 0x6Bu, 0x01u, 0x51u, 0x01u, 0x3Bu,
        0x01u, 0x27u, 0x03u, 0x4Du, 0x03u, 0x49u, 0x03u, 0x3Du, 0x03u, 0x33u, 0x03u, 0x1Cu,
        0x03u, 0x05u, 0x02u, 0xEEu, 0x02u, 0xCBu, 0x02u, 0xA6u, 0x02u, 0x80u, 0x02u, 0x54u,
        0x02u, 0x27u, 0x01u, 0xFDu, 0x01u, 0xDAu, 0x01u, 0xBBu, 0x01u, 0xA0u, 0x03u, 0x4Fu,
        0x03u, 0x4Eu, 0x03u, 0x48u, 0x03u, 0x46u, 0x03u, 0x39u, 0x03u, 0x2Eu, 0x03u, 0x24u,
        0x03u, 0x0Au, 0x02u, 0xF0u, 0x02u, 0xDCu, 0x02u, 0xC4u, 0x02u, 0x9Du, 0x02u, 0x78u,
        0x02u, 0x57u, 0x02u, 0x39u, 0x02u, 0x1Cu, 0x03u, 0x50u, 0x03u, 0x54u, 0x03u, 0x53u,
        0x03u, 0x59u, 0x03u, 0x58u, 0x03u, 0x5Cu, 0x03u, 0x64u, 0x03u, 0x5Bu, 0x03u, 0x53u,
        0x03u, 0x56u, 0x03u, 0x56u, 0x03u, 0x3Au, 0x03u, 0x1Eu, 0x03u, 0x08u, 0x02u, 0xF3u,
        0x02u, 0xDEu, 0x03u, 0x51u, 0x03u, 0x55u, 0x03u, 0x56u, 0x03u, 0x5Fu, 0x03u, 0x60u,
        0x03u, 0x68u, 0x03u, 0x75u, 0x03u, 0x71u, 0x03u, 0x6Fu, 0x03u, 0x7Bu, 0x03u, 0x83u,
        0x03u, 0x6Cu, 0x03u, 0x55u, 0x03u, 0x44u, 0x03u, 0x36u, 0x03u, 0x26u, 0x03u, 0x52u,
        0x03u, 0x58u, 0x03u, 0x5Au, 0x03u, 0x65u, 0x03u, 0x6Au, 0x03u, 0x78u, 0x03u, 0x8Du,
        0x03u, 0x90u, 0x03u, 0x97u, 0x03u, 0xAFu, 0x03u, 0xC7u, 0x03u, 0xB8u, 0x03u, 0xAAu,
        0x03u, 0xA4u,
    0x02u, 0x7Cu, 4u, /* offset 636 */
        0x03u, 0xA1u, 0x03u, 0x9Eu,
    0x04u, 0xD8u, 1u, /* offset 1240 */
        0x00u,
    0x0Au, 0x4Cu, 2u, /* offset 2636 */
        0x05u, 0xBEu,
    0x04u, 0xDAu, 4u, /* offset 1242 */
        0x14u, 0x00u, 0xB7u, 0x98u,
    0x05u, 0x2Au, 2u, /* offset 1322 */
        0x44u, 0xC0u,
    0x05u, 0x34u, 32u, /* offset 1332 */
        0x00u, 0x00u, 0x00u, 0x0Au, 0x00u, 0x32u, 0x00u, 0x46u, 0x00u, 0x8Cu, 0x02u, 0x8Au,
        0x02u, 0x94u, 0x03u, 0xE8u, 0x03u, 0x52u, 0x03u, 0x52u, 0x03u, 0x84u, 0x03u, 0xE8u,
        0x04u, 0xA6u, 0x04u, 0xB0u, 0x04u, 0xECu, 0x05u, 0x00u,
    0x0Au, 0x3Cu, 2u, /* offset 2620 */
        0x01u, 0x01u,
    0x00u, 0x48u, 1u, /* offset 72 */
        0x01u,
    0x0Au, 0x78u, 1u, /* offset 2680 */
        0x01u,
    0x09u, 0xECu, 2u, /* offset 2540 */
        0xFCu, 0xF4u,
    0x02u, 0xC0u, 32u, /* offset 704 */
        0x01u, 0xF4u, 0x03u, 0x20u, 0x03u, 0xE8u, 0x04u, 0xE2u, 0x05u, 0xDCu, 0x06u, 0xD6u,
        0x07u, 0xD0u, 0x09u, 0xC4u, 0x0Bu, 0xB8u, 0x0Du, 0xACu, 0x0Fu, 0xA0u, 0x11u, 0x94u,
        0x13u, 0x88u, 0x15u, 0x7Cu, 0x17u, 0x70u, 0x1Au, 0x90u,
    0x0Cu, 0xECu, 1u, /* offset 3308 */
        0x03u,
    0x02u, 0xE0u, 32u, /* offset 736 */
        0x00u, 0x64u, 0x00u, 0x96u, 0x00u, 0xC8u, 0x01u, 0x0Eu, 0x01u, 0x5Eu, 0x01u, 0xC2u,
        0x02u, 0x26u, 0x02u, 0x8Au, 0x03u, 0x20u, 0x03u, 0x84u, 0x03u, 0xE8u, 0x04u, 0x4Cu,
        0x04u, 0xB0u, 0x05u, 0x14u, 0x05u, 0x78u, 0x06u, 0x40u,
    0x0Cu, 0xEEu, 64u, /* offset 3310 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x0Au,
        0x00u, 0x14u, 0x00u, 0x1Eu, 0x00u, 0x28u, 0x00u, 0x37u, 0x00u, 0x46u, 0x00u, 0x64u,
        0x00u, 0x82u, 0x00u, 0xA0u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x03u, 0xE8u,
    0x0Du, 0x3Eu, 16u, /* offset 3390 */
        0x00u, 0x00u, 0x00u, 0x32u, 0x00u, 0x64u, 0x00u, 0xC8u, 0x01u, 0x90u, 0x02u, 0x58u,
        0x03u, 0x20u, 0x03u, 0xE8u,
    0x0Du, 0x2Eu, 16u, /* offset 3374 */
        0x03u, 0x20u, 0x05u, 0xDCu, 0x07u, 0xD0u, 0x09u, 0xC4u, 0x0Bu, 0xB8u, 0x0Fu, 0xA0u,
        0x13u, 0x88u, 0x19u, 0x64u,
    0x0Du, 0x4Eu, 64u, /* offset 3406 */
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x69u, 0x73u, 0x7Du, 0x7Du, 0x78u, 0x73u,
        0x64u, 0x64u, 0x6Eu, 0x7Du, 0x8Cu, 0x8Cu, 0x87u, 0x7Du, 0x64u, 0x69u, 0x73u, 0x87u,
        0x96u, 0x96u, 0x91u, 0x87u,
    0x0Du, 0xA5u, 1u, /* offset 3493 */
        0x00u,
    0x0Du, 0xB2u, 8u, /* offset 3506 */
        0x0Au, 0x00u, 0x05u, 0x0Au, 0x0Au, 0x00u, 0x00u, 0x0Au,
    0x0Du, 0xACu, 2u, /* offset 3500 */
        0x02u, 0x28u,
    0x09u, 0x72u, 2u, /* offset 2418 */
        0x07u, 0xD0u,
    0x09u, 0x76u, 2u, /* offset 2422 */
        0x06u, 0x40u,
    0x09u, 0x74u, 2u, /* offset 2420 */
        0x00u, 0x14u,
    0x0Au, 0x6Eu, 2u, /* offset 2670 */
        0x2Bu, 0x8Eu,
    0x09u, 0x7Au, 1u, /* offset 2426 */
        0x01u,
    0x09u, 0xACu, 16u, /* offset 2476 */
        0x00u, 0x4Bu, 0x00u, 0x44u, 0x00u, 0x34u, 0x00u, 0x25u, 0x00u, 0x1Eu, 0x00u, 0x1Au,
        0x00u, 0x1Au, 0x00u, 0x1Au,
    0x09u, 0xC2u, 2u, /* offset 2498 */
        0x01u, 0x2Cu,
    0x09u, 0xC0u, 2u, /* offset 2496 */
        0x00u, 0x14u,
    0x09u, 0xBCu, 4u, /* offset 2492 */
        0x00u, 0x03u, 0x00u, 0x02u,
    0x0Au, 0x96u, 4u, /* offset 2710 */
        0x00u, 0x14u, 0x03u, 0xE8u,
    0x0Eu, 0xFEu, 255u, /* offset 3838 */
        0x40u, 0x40u, 0x40u, 0x40u, 0x42u, 0x48u, 0x50u, 0x5Fu, 0x61u, 0x61u, 0x60u, 0x60u,
        0x64u, 0x6Bu, 0x72u, 0x78u, 0x40u, 0x40u, 0x40u, 0x40u, 0x42u, 0x48u, 0x50u, 0x5Fu,
        0x61u, 0x61u, 0x60u, 0x60u, 0x64u, 0x6Bu, 0x72u, 0x78u, 0x40u, 0x40u, 0x40u, 0x40u,
        0x42u, 0x48u, 0x50u, 0x73u, 0x7Bu, 0x7Cu, 0x7Eu, 0x77u, 0x75u, 0x74u, 0x77u, 0x7Au,
        0x3Du, 0x40u, 0x40u, 0x40u, 0x42u, 0x48u, 0x50u, 0x70u, 0x77u, 0x79u, 0x7Au, 0x76u,
        0x73u, 0x72u, 0x75u, 0x79u, 0x36u, 0x40u, 0x40u, 0x40u, 0x42u, 0x48u, 0x50u, 0x6Bu,
        0x72u, 0x73u, 0x75u, 0x73u, 0x6Fu, 0x6Fu, 0x73u, 0x78u, 0x31u, 0x46u, 0x4Fu, 0x55u,
        0x57u, 0x5Cu, 0x5Eu, 0x66u, 0x6Cu, 0x6Du, 0x6Fu, 0x6Du, 0x6Au, 0x6Au, 0x6Eu, 0x73u,
        0x2Cu, 0x3Eu, 0x47u, 0x4Du, 0x50u, 0x54u, 0x58u, 0x61u, 0x66u, 0x68u, 0x6Au, 0x68u,
        0x66u, 0x66u, 0x6Au, 0x6Eu, 0x28u, 0x35u, 0x3Cu, 0x45u, 0x49u, 0x4Du, 0x51u, 0x5Cu,
        0x61u, 0x64u, 0x66u, 0x64u, 0x63u, 0x63u, 0x67u, 0x6Au, 0x28u, 0x2Du, 0x31u, 0x39u,
        0x3Du, 0x42u, 0x45u, 0x53u, 0x58u, 0x5Cu, 0x5Eu, 0x5Eu, 0x5Bu, 0x5Du, 0x63u, 0x66u,
        0x28u, 0x29u, 0x2Cu, 0x31u, 0x37u, 0x3Bu, 0x3Eu, 0x4Au, 0x52u, 0x58u, 0x58u, 0x58u,
        0x56u, 0x5Au, 0x60u, 0x62u, 0x28u, 0x28u, 0x2Au, 0x2Eu, 0x32u, 0x36u, 0x39u, 0x44u,
        0x4Cu, 0x51u, 0x4Fu, 0x51u, 0x52u, 0x55u, 0x5Au, 0x5Du, 0x28u, 0x28u, 0x28u, 0x28u,
        0x2Bu, 0x2Du, 0x30u, 0x3Du, 0x42u, 0x46u, 0x45u, 0x47u, 0x48u, 0x4Cu, 0x51u, 0x53u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x2Au, 0x2Cu, 0x38u, 0x3Cu, 0x40u, 0x40u, 0x42u,
        0x44u, 0x48u, 0x4Cu, 0x4Eu, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x33u,
        0x36u, 0x3Bu, 0x3Cu, 0x3Eu, 0x41u, 0x44u, 0x48u, 0x4Au, 0x28u, 0x28u, 0x28u, 0x28u,
        0x28u, 0x28u, 0x28u, 0x2Du, 0x30u, 0x36u, 0x39u, 0x3Bu, 0x3Cu, 0x40u, 0x44u, 0x47u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x2Au, 0x30u, 0x33u, 0x34u,
        0x36u, 0x3Au, 0x3Eu,
    0x0Fu, 0xFDu, 1u, /* offset 4093 */
        0x40u,
    0x03u, 0x00u, 255u, /* offset 768 */
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x81u, 0x81u, 0x79u, 0x79u,
        0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x81u, 0x81u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u,
        0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x81u, 0x81u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u,
        0x79u, 0x79u, 0x79u,
    0x03u, 0xFFu, 49u, /* offset 1023 */
        0x79u, 0x25u, 0xE4u, 0x26u, 0x48u, 0x26u, 0xACu, 0x27u, 0x10u, 0x27u, 0x74u, 0x27u,
        0xD8u, 0x28u, 0x3Cu, 0x28u, 0xA0u, 0x29u, 0x04u, 0x29u, 0x68u, 0x29u, 0xCCu, 0x2Au,
        0x30u, 0x2Au, 0x94u, 0x2Au, 0xF8u, 0x2Bu, 0x5Cu, 0x2Bu, 0xC0u, 0x96u, 0x8Fu, 0x88u,
        0x82u, 0x7Du, 0x78u, 0x73u, 0x6Eu, 0x6Au, 0x67u, 0x65u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u,
    0x0Au, 0xACu, 1u, /* offset 2732 */
        0x01u,
    0x0Au, 0xB0u, 48u, /* offset 2736 */
        0x46u, 0x46u, 0x46u, 0x45u, 0x44u, 0x43u, 0x42u, 0x41u, 0x40u, 0x3Fu, 0x3Eu, 0x3Cu,
        0x3Cu, 0x3Cu, 0x3Cu, 0x3Cu, 0x64u, 0x55u, 0x46u, 0x3Cu, 0x32u, 0x28u, 0x20u, 0x1Au,
        0x16u, 0x13u, 0x11u, 0x0Fu, 0x0Fu, 0x0Fu, 0x0Fu, 0x0Fu, 0x64u, 0x5Au, 0x4Bu, 0x37u,
        0x26u, 0x19u, 0x11u, 0x0Cu, 0x09u, 0x06u, 0x04u, 0x03u, 0x03u, 0x03u, 0x03u, 0x03u,
    0x0Au, 0xAEu, 2u, /* offset 2734 */
        0x3Au, 0x98u,
    0x0Au, 0xE0u, 65u, /* offset 2784 */
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0xFFu, 0xECu, 0xFFu, 0xCEu, 0x26u, 0x48u, 0x27u, 0x10u,
        0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u, 0x2Au, 0xF8u, 0x2Bu, 0xC0u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0xFFu, 0xF6u, 0xFFu, 0xE2u,
        0xFFu, 0xCEu, 0xFFu, 0xBAu, 0x01u,
    0x0Bu, 0x22u, 14u, /* offset 2850 */
        0x00u, 0x64u, 0xFFu, 0x9Cu, 0x00u, 0x64u, 0x03u, 0xE8u, 0x00u, 0x0Fu, 0x03u, 0xE8u,
        0x05u, 0xDCu,
    0x0Au, 0x9Cu, 2u, /* offset 2716 */
        0x0Bu, 0xB8u,
    0x0Au, 0x20u, 1u, /* offset 2592 */
        0x25u,
    0x0Bu, 0x31u, 1u, /* offset 2865 */
        0x2Fu,
    0x0Bu, 0x30u, 1u, /* offset 2864 */
        0x00u,
    0x0Bu, 0x32u, 1u, /* offset 2866 */
        0x01u,
    0x0Bu, 0x34u, 4u, /* offset 2868 */
        0x0Bu, 0xB8u, 0x03u, 0xE8u,
    0x0Bu, 0xA0u, 2u, /* offset 2976 */
        0x00u, 0x00u,
    0x0Au, 0x22u, 1u, /* offset 2594 */
        0x73u,
    0x0Bu, 0xA4u, 2u, /* offset 2980 */
        0x00u, 0xFAu,
    0x0Bu, 0x38u, 1u, /* offset 2872 */
        0x00u,
    0x0Bu, 0x9Fu, 1u, /* offset 2975 */
        0x64u,
    0x0Bu, 0x9Eu, 1u, /* offset 2974 */
        0x30u,
    0x0Bu, 0x9Du, 1u, /* offset 2973 */
        0x33u,
    0x0Bu, 0x9Cu, 1u, /* offset 2972 */
        0x0Cu,
    0x0Bu, 0x9Bu, 1u, /* offset 2971 */
        0x00u,
    0x0Bu, 0x9Au, 1u, /* offset 2970 */
        0x14u,
    0x0Bu, 0x98u, 2u, /* offset 2968 */
        0x03u, 0xE8u,
    0x0Bu, 0x96u, 2u, /* offset 2966 */
        0x00u, 0x05u,
    0x0Bu, 0x94u, 2u, /* offset 2964 */
        0x05u, 0xDCu,
    0x0Bu, 0x92u, 2u, /* offset 2962 */
        0x03u, 0xE8u,
    0x0Bu, 0x90u, 2u, /* offset 2960 */
        0x00u, 0xCCu,
    0x0Bu, 0x8Eu, 2u, /* offset 2958 */
        0x28u, 0x96u,
    0x0Bu, 0x8Cu, 2u, /* offset 2956 */
        0x01u, 0x90u,
    0x0Bu, 0x8Bu, 1u, /* offset 2955 */
        0x1Fu,
    0x0Bu, 0x8Au, 1u, /* offset 2954 */
        0x04u,
    0x0Bu, 0x89u, 1u, /* offset 2953 */
        0x10u,
    0x0Bu, 0x88u, 1u, /* offset 2952 */
        0x12u,
    0x0Bu, 0x82u, 6u, /* offset 2946 */
        0x32u, 0x32u, 0x2Eu, 0x28u, 0x24u, 0x22u,
    0x0Bu, 0x7Au, 6u, /* offset 2938 */
        0x14u, 0x28u, 0x3Cu, 0x50u, 0x64u, 0x78u,
    0x0Bu, 0x6Eu, 8u, /* offset 2926 */
        0x24u, 0x24u, 0x25u, 0x2Cu, 0x30u, 0x35u, 0x37u, 0x37u,
    0x0Bu, 0x4Eu, 32u, /* offset 2894 */
        0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u, 0x10u, 0x1Au, 0x16u, 0x17u,
        0x1Au, 0x1Bu, 0x18u, 0x18u, 0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u,
        0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u,
    0x0Bu, 0x76u, 4u, /* offset 2934 */
        0x19u, 0x26u, 0x32u, 0x41u,
    0x0Bu, 0x46u, 8u, /* offset 2886 */
        0x10u, 0x20u, 0x30u, 0x40u, 0x50u, 0x60u, 0x70u, 0x80u,
    0x0Bu, 0x3Eu, 8u, /* offset 2878 */
        0x01u, 0x01u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
    0x0Bu, 0x3Au, 4u, /* offset 2874 */
        0x02u, 0x02u, 0x02u, 0x02u,
    0x0Bu, 0x39u, 1u, /* offset 2873 */
        0x07u,
    0x06u, 0x5Au, 64u, /* offset 1626 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x32u,
        0x00u, 0x64u, 0x00u, 0x96u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x02u, 0x58u, 0x02u, 0xBCu, 0x03u, 0x20u, 0x03u, 0x52u, 0x03u, 0x84u,
        0x03u, 0xB6u, 0x03u, 0xE8u,
    0x05u, 0x5Au, 255u, /* offset 1370 */
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu,
        0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x10u, 0x10u, 0x10u, 0x10u,
        0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u,
        0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u,
        0x15u, 0x15u, 0x15u, 0x15u, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu,
        0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x21u, 0x21u, 0x21u, 0x21u,
        0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u,
        0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x4Au, 0x4Au, 0x4Au, 0x4Au,
        0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au,
        0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu,
        0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u,
        0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u,
        0x99u, 0x99u, 0x99u, 0x99u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u,
        0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u,
        0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u,
        0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u,
        0xC8u, 0xC8u, 0xC8u,
    0x06u, 0x59u, 1u, /* offset 1625 */
        0xC8u,
    0x0Du, 0xDCu, 1u, /* offset 3548 */
        0x64u,
    0x0Au, 0x86u, 5u, /* offset 2694 */
        0x01u, 0x01u, 0x04u, 0xECu, 0x02u,
    0x0Au, 0x90u, 1u, /* offset 2704 */
        0x0Au,
    0x0Au, 0x8Cu, 2u, /* offset 2700 */
        0x03u, 0x00u,
    0x0Au, 0x7Cu, 2u, /* offset 2684 */
        0x03u, 0x20u,
    0x0Au, 0xA6u, 2u, /* offset 2726 */
        0x00u, 0x8Cu,
    0x0Eu, 0xA2u, 4u, /* offset 3746 */
        0x07u, 0xD0u, 0x00u, 0x50u,
    0x0Au, 0x80u, 2u, /* offset 2688 */
        0x00u, 0x02u,
    0x05u, 0x28u, 2u, /* offset 1320 */
        0x00u, 0x01u,
    0x0Au, 0x1Cu, 1u, /* offset 2588 */
        0x64u,
    0x00u, 0x32u, 2u, /* offset 50 */
        0x1Bu, 0x58u,
    0x11u, 0x4Du, 47u, /* offset 4429 */
        0x01u, 0x00u, 0x08u, 0x10u, 0x18u, 0x20u, 0x28u, 0x38u, 0x48u, 0x60u, 0x80u, 0xB0u,
        0xF0u, 0x15u, 0x16u, 0x18u, 0x1Du, 0x26u, 0x2Fu, 0x42u, 0x52u, 0x67u, 0x7Fu, 0x99u,
        0xB4u, 0x61u, 0x5Du, 0x58u, 0x53u, 0x4Du, 0x46u, 0x3Fu, 0x38u, 0x32u, 0x2Bu, 0x24u,
        0x1Du, 0x17u, 0x15u, 0x13u, 0x13u, 0x4Bu, 0x2Cu, 0x24u, 0x19u, 0x22u, 0x04u,
    0x11u, 0x45u, 2u, /* offset 4421 */
        0x64u, 0x14u,
    0x11u, 0x7Cu, 3u, /* offset 4476 */
        0x0Fu, 0x08u, 0x2Cu,
    0x10u, 0xFBu, 6u, /* offset 4347 */
        0x00u, 0x01u, 0x0Au, 0x22u, 0x0Fu, 0x04u,
    0x10u, 0x20u, 8u, /* offset 4128 */
        0x01u, 0x90u, 0x00u, 0xE6u, 0x07u, 0xD0u, 0x03u, 0x0Cu,
    0x11u, 0x02u, 1u, /* offset 4354 */
        0x03u,
    0x10u, 0x28u, 2u, /* offset 4136 */
        0x2Bu, 0xC0u,
    0x11u, 0x37u, 1u, /* offset 4407 */
        0x00u,
    0x10u, 0x50u, 2u, /* offset 4176 */
        0x29u, 0xCCu,
    0x11u, 0x39u, 2u, /* offset 4409 */
        0x3Cu, 0x05u,
    0x11u, 0x38u, 1u, /* offset 4408 */
        0x0Fu,
    0x11u, 0x3Bu, 8u, /* offset 4411 */
        0x14u, 0x28u, 0x3Cu, 0x5Au, 0x1Eu, 0x14u, 0x08u, 0x00u,
    0x10u, 0x3Eu, 2u, /* offset 4158 */
        0x10u, 0x23u,
    0x11u, 0x7Fu, 1u, /* offset 4479 */
        0x0Au,
    0x10u, 0x52u, 3u, /* offset 4178 */
        0x14u, 0x32u, 0x01u,
    0x10u, 0x5Au, 15u, /* offset 4186 */
        0x0Au, 0x1Eu, 0x46u, 0x14u, 0x05u, 0x1Eu, 0x06u, 0x0Cu, 0x14u, 0x03u, 0x06u, 0x0Au,
        0x05u, 0x01u, 0x14u,
    0x10u, 0x00u, 2u, /* offset 4096 */
        0x29u, 0xFEu,
    0x10u, 0x69u, 3u, /* offset 4201 */
        0x0Fu, 0x14u, 0x32u,
    0x10u, 0x74u, 7u, /* offset 4212 */
        0x1Eu, 0x32u, 0x3Cu, 0x19u, 0x03u, 0x14u, 0x00u,
    0x10u, 0x02u, 12u, /* offset 4098 */
        0x26u, 0x48u, 0x27u, 0x10u, 0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x29u, 0xCCu,
    0x10u, 0x7Bu, 6u, /* offset 4219 */
        0x1Eu, 0x22u, 0x28u, 0x30u, 0x38u, 0x3Cu,
    0x10u, 0x83u, 64u, /* offset 4227 */
        0x14u, 0x14u, 0x0Au, 0x1Eu, 0x0Au, 0x0Fu, 0x0Fu, 0x0Fu, 0x00u, 0x00u, 0x0Au, 0x0Au,
        0x00u, 0x14u, 0x23u, 0x32u, 0x41u, 0x0Fu, 0x14u, 0x1Eu, 0x28u, 0x06u, 0x06u, 0x06u,
        0x06u, 0x08u, 0x08u, 0x08u, 0x08u, 0x0Au, 0x0Au, 0x0Au, 0x0Au, 0x0Eu, 0x0Eu, 0x0Cu,
        0x0Cu, 0x00u, 0x02u, 0x32u, 0x05u, 0x18u, 0x14u, 0x28u, 0x3Cu, 0x50u, 0x14u, 0x1Eu,
        0x28u, 0x32u, 0x3Cu, 0x46u, 0x14u, 0x14u, 0x14u, 0x14u, 0x14u, 0x14u, 0x1Eu, 0x1Eu,
        0x1Eu, 0x19u, 0x19u, 0x19u,
    0x10u, 0x0Eu, 8u, /* offset 4110 */
        0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u, 0x2Au, 0xF8u,
    0x10u, 0xC3u, 4u, /* offset 4291 */
        0x7Du, 0x78u, 0x64u, 0x50u,
    0x10u, 0x16u, 8u, /* offset 4118 */
        0x27u, 0x10u, 0x29u, 0x68u, 0x2Bu, 0x2Au, 0x2Bu, 0x8Eu,
    0x10u, 0xC7u, 11u, /* offset 4295 */
        0x55u, 0x7Du, 0x7Du, 0x50u, 0x06u, 0x1Eu, 0x0Fu, 0x32u, 0x14u, 0x82u, 0x0Au,
    0x10u, 0x1Eu, 2u, /* offset 4126 */
        0x2Bu, 0x8Eu,
    0x10u, 0xD2u, 2u, /* offset 4306 */
        0x18u, 0x03u,
    0x10u, 0xE4u, 4u, /* offset 4324 */
        0x03u, 0x0Au, 0x32u, 0x64u,
    0x10u, 0xECu, 12u, /* offset 4332 */
        0x0Au, 0x1Eu, 0x3Cu, 0x3Cu, 0x08u, 0x0Fu, 0x19u, 0x28u, 0x46u, 0x2Du, 0x1Eu, 0x1Eu,
    0x10u, 0xF9u, 2u, /* offset 4345 */
        0x05u, 0x1Eu,
    0x10u, 0x55u, 5u, /* offset 4181 */
        0x19u, 0xE9u, 0xE1u, 0x11u, 0x19u,
    0x04u, 0x30u, 32u, /* offset 1072 */
        0x25u, 0xE4u, 0x26u, 0xACu, 0x27u, 0x74u, 0x28u, 0x3Cu, 0x29u, 0x04u, 0x29u, 0xCCu,
        0x2Au, 0x94u, 0x2Bu, 0x5Cu, 0x05u, 0x07u, 0x04u, 0x09u, 0x02u, 0x18u, 0x01u, 0x58u,
        0x01u, 0x08u, 0x00u, 0xF1u, 0x00u, 0xE8u, 0x00u, 0xE4u,
    0x00u, 0x34u, 2u, /* offset 52 */
        0x02u, 0x26u,
    0x09u, 0x7Cu, 32u, /* offset 2428 */
        0x26u, 0x48u, 0x27u, 0x10u, 0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u,
        0x2Au, 0xF8u, 0x2Bu, 0xC0u, 0x04u, 0xE2u, 0x04u, 0xB0u, 0x04u, 0x7Eu, 0x04u, 0x1Au,
        0x03u, 0x84u, 0x03u, 0x52u, 0x03u, 0x52u, 0x03u, 0x52u,
};
#endif

/* Audi 2.7T biturbo V6 */
#if !HC_PRESET_C4
/* ITEM {    2u,     6u, 1u } cylinders */
/* ITEM {    3u,     4u, 1u } strokes */
/* ITEM {    4u,     0u, 2u } tdcCylDegX10[0] */
/* ITEM {    6u,  4800u, 2u } tdcCylDegX10[1] */
/* ITEM {    8u,  2400u, 2u } tdcCylDegX10[2] */
/* ITEM {   10u,  1200u, 2u } tdcCylDegX10[3] */
/* ITEM {   12u,  6000u, 2u } tdcCylDegX10[4] */
/* ITEM {   14u,  3600u, 2u } tdcCylDegX10[5] */
/* ITEM { 3306u,    27u, 1u } firingOrder */
/* ITEM { 2516u,     1u, 1u } cylBank[0] */
/* ITEM { 2517u,     1u, 1u } cylBank[1] */
/* ITEM { 2518u,     1u, 1u } cylBank[2] */
/* ITEM { 2519u,     2u, 1u } cylBank[3] */
/* ITEM { 2520u,     2u, 1u } cylBank[4] */
/* ITEM { 2521u,     2u, 1u } cylBank[5] */
/* ITEM {   20u,    60u, 2u } syTeeth */
/* ITEM {   22u,     2u, 1u } syGap */
/* ITEM {   23u,     0u, 1u } trigEdge */
/* ITEM {   24u,    25u, 2u } trigGapRatioX10 */
/* ITEM {   26u,     6u, 1u } trigMinTeeth */
/* ITEM {   27u,   200u, 1u } trigTimeoutMs */
/* ITEM { 2539u,     1u, 1u } trigDecoder */
/* ITEM {   32u,     0u, 1u } camEnable */
/* ITEM { 2538u,     1u, 1u } syncMode */
/* ITEM {   28u,  7500u, 2u } revMax */
/* ITEM {   30u,    80u, 2u } revMin */
/* ITEM { 2551u,    96u, 1u } injPin[0] */
/* ITEM { 2552u,   112u, 1u } injPin[1] */
/* ITEM { 2553u,    88u, 1u } injPin[2] */
/* ITEM { 2554u,    97u, 1u } injPin[3] */
/* ITEM { 2555u,   113u, 1u } injPin[4] */
/* ITEM { 2556u,    89u, 1u } injPin[5] */
/* ITEM { 2563u,   102u, 1u } ignPin[0] */
/* ITEM { 2564u,   110u, 1u } ignPin[1] */
/* ITEM { 2565u,    94u, 1u } ignPin[2] */
/* ITEM { 2566u,   103u, 1u } ignPin[3] */
/* ITEM { 2567u,   111u, 1u } ignPin[4] */
/* ITEM { 2568u,    95u, 1u } ignPin[5] */
/* ITEM {   34u,     0u, 1u } injChannel[0] */
/* ITEM {   35u,     4u, 1u } injChannel[1] */
/* ITEM {   36u,     2u, 1u } injChannel[2] */
/* ITEM {   37u,     1u, 1u } injChannel[3] */
/* ITEM {   38u,     5u, 1u } injChannel[4] */
/* ITEM {   39u,     3u, 1u } injChannel[5] */
/* ITEM {   42u,     0u, 1u } ignChannel[0] */
/* ITEM {   43u,     4u, 1u } ignChannel[1] */
/* ITEM {   44u,     2u, 1u } ignChannel[2] */
/* ITEM {   45u,     1u, 1u } ignChannel[3] */
/* ITEM {   46u,     5u, 1u } ignChannel[4] */
/* ITEM {   47u,     3u, 1u } ignChannel[5] */
/* ITEM { 2548u,    82u, 1u } pinCrank */
/* ITEM { 2549u,    86u, 1u } pinCam1 */
/* ITEM { 2550u,    87u, 1u } pinCam2 */
/* ITEM { 2579u,    92u, 1u } pinTps1 */
/* ITEM { 2580u,    84u, 1u } pinTps2 */
/* ITEM { 2581u,    35u, 1u } pinApp1 */
/* ITEM { 2582u,    34u, 1u } pinApp2 */
/* ITEM { 2575u,   101u, 1u } pinMap */
/* ITEM { 2577u,    93u, 1u } pinClt */
/* ITEM { 2578u,    26u, 1u } pinIat */
/* ITEM { 2536u,     1u, 1u } injStrategy */
/* ITEM { 2537u,     1u, 1u } ignStrategy */
/* ITEM { 2730u,     1u, 1u } injTimingMode */
/* ITEM {   58u,  4400u, 2u } injStartDegX10 */
/* ITEM { 2630u,     1u, 1u } lambda1Source */
/* ITEM { 2631u,     1u, 1u } lambda1Bank */
/* ITEM { 2626u,     7u, 2u } lambda1CylMask */
/* ITEM { 2633u,     0u, 1u } lambda2Source */
/* ITEM { 2591u,    65u, 1u } pinFuelPump */
/* ITEM { 1152u,   182u, 2u } cltSensAx[0] */
/* ITEM { 1154u,   238u, 2u } cltSensAx[1] */
/* ITEM { 1156u,   284u, 2u } cltSensAx[2] */
/* ITEM { 1158u,   337u, 2u } cltSensAx[3] */
/* ITEM { 1160u,   428u, 2u } cltSensAx[4] */
/* ITEM { 1162u,   533u, 2u } cltSensAx[5] */
/* ITEM { 1164u,   680u, 2u } cltSensAx[6] */
/* ITEM { 1166u,   751u, 2u } cltSensAx[7] */
/* ITEM { 1168u,   783u, 2u } cltSensAx[8] */
/* ITEM { 1170u,   812u, 2u } cltSensAx[9] */
/* ITEM { 1172u,   866u, 2u } cltSensAx[10] */
/* ITEM { 1174u,   908u, 2u } cltSensAx[11] */
/* ITEM { 1176u,   942u, 2u } cltSensAx[12] */
/* ITEM { 1178u,   967u, 2u } cltSensAx[13] */
/* ITEM { 1180u,   996u, 2u } cltSensAx[14] */
/* ITEM { 1182u,  1008u, 2u } cltSensAx[15] */
/* ITEM { 1184u, 11432u, 2u } cltSensVal[0] */
/* ITEM { 1186u, 11300u, 2u } cltSensVal[1] */
/* ITEM { 1188u, 11200u, 2u } cltSensVal[2] */
/* ITEM { 1190u, 11100u, 2u } cltSensVal[3] */
/* ITEM { 1192u, 10950u, 2u } cltSensVal[4] */
/* ITEM { 1194u, 10800u, 2u } cltSensVal[5] */
/* ITEM { 1196u, 10600u, 2u } cltSensVal[6] */
/* ITEM { 1198u, 10500u, 2u } cltSensVal[7] */
/* ITEM { 1200u, 10450u, 2u } cltSensVal[8] */
/* ITEM { 1202u, 10400u, 2u } cltSensVal[9] */
/* ITEM { 1204u, 10300u, 2u } cltSensVal[10] */
/* ITEM { 1206u, 10200u, 2u } cltSensVal[11] */
/* ITEM { 1208u, 10100u, 2u } cltSensVal[12] */
/* ITEM { 1210u, 10000u, 2u } cltSensVal[13] */
/* ITEM { 1212u,  9800u, 2u } cltSensVal[14] */
/* ITEM { 1214u,  9600u, 2u } cltSensVal[15] */
/* ITEM { 1254u,    28u, 2u } iatSensAx[0] */
/* ITEM { 1256u,    48u, 2u } iatSensAx[1] */
/* ITEM { 1258u,    64u, 2u } iatSensAx[2] */
/* ITEM { 1260u,    92u, 2u } iatSensAx[3] */
/* ITEM { 1262u,   116u, 2u } iatSensAx[4] */
/* ITEM { 1264u,   148u, 2u } iatSensAx[5] */
/* ITEM { 1266u,   192u, 2u } iatSensAx[6] */
/* ITEM { 1268u,   244u, 2u } iatSensAx[7] */
/* ITEM { 1270u,   308u, 2u } iatSensAx[8] */
/* ITEM { 1272u,   372u, 2u } iatSensAx[9] */
/* ITEM { 1274u,   432u, 2u } iatSensAx[10] */
/* ITEM { 1276u,   572u, 2u } iatSensAx[11] */
/* ITEM { 1278u,   664u, 2u } iatSensAx[12] */
/* ITEM { 1280u,   744u, 2u } iatSensAx[13] */
/* ITEM { 1282u,   864u, 2u } iatSensAx[14] */
/* ITEM { 1284u,   900u, 2u } iatSensAx[15] */
/* ITEM { 1286u, 11403u, 2u } iatSensVal[0] */
/* ITEM { 1288u, 11200u, 2u } iatSensVal[1] */
/* ITEM { 1290u, 11050u, 2u } iatSensVal[2] */
/* ITEM { 1292u, 10900u, 2u } iatSensVal[3] */
/* ITEM { 1294u, 10803u, 2u } iatSensVal[4] */
/* ITEM { 1296u, 10698u, 2u } iatSensVal[5] */
/* ITEM { 1298u, 10600u, 2u } iatSensVal[6] */
/* ITEM { 1300u, 10503u, 2u } iatSensVal[7] */
/* ITEM { 1302u, 10398u, 2u } iatSensVal[8] */
/* ITEM { 1304u, 10323u, 2u } iatSensVal[9] */
/* ITEM { 1306u, 10248u, 2u } iatSensVal[10] */
/* ITEM { 1308u, 10098u, 2u } iatSensVal[11] */
/* ITEM { 1310u, 10000u, 2u } iatSensVal[12] */
/* ITEM { 1312u,  9902u, 2u } iatSensVal[13] */
/* ITEM { 1314u,  9700u, 2u } iatSensVal[14] */
/* ITEM { 1316u,  9602u, 2u } iatSensVal[15] */
/* ITEM { 2593u,   104u, 1u } pinBoost */
/* ITEM { 2510u,  2671u, 2u } displacementCc */
/* ITEM { 2638u,   308u, 2u } injFlowCcMin */
/* ITEM { 2640u,   300u, 2u } injRefPressureKpa */
/* ITEM { 3833u,     1u, 1u } injPressMode */
/* ITEM { 3834u,   300u, 2u } fuelRegKpa */
/* ITEM { 1136u,  2000u, 2u } deadtimeVal[0] */
/* ITEM { 1138u,  1676u, 2u } deadtimeVal[1] */
/* ITEM { 1140u,  1030u, 2u } deadtimeVal[2] */
/* ITEM { 1142u,   807u, 2u } deadtimeVal[3] */
/* ITEM { 1144u,   754u, 2u } deadtimeVal[4] */
/* ITEM { 1146u,   707u, 2u } deadtimeVal[5] */
/* ITEM { 1148u,   656u, 2u } deadtimeVal[6] */
/* ITEM { 1150u,   608u, 2u } deadtimeVal[7] */
/* ITEM { 1120u,  1000u, 2u } dwellBattVal[0] */
/* ITEM { 1122u,   770u, 2u } dwellBattVal[1] */
/* ITEM { 1124u,   370u, 2u } dwellBattVal[2] */
/* ITEM { 1126u,   230u, 2u } dwellBattVal[3] */
/* ITEM { 1128u,   200u, 2u } dwellBattVal[4] */
/* ITEM { 1130u,   180u, 2u } dwellBattVal[5] */
/* ITEM { 1132u,   150u, 2u } dwellBattVal[6] */
/* ITEM { 1134u,   130u, 2u } dwellBattVal[7] */
/* ITEM { 1104u,   598u, 2u } dwellBattAx[0] */
/* ITEM { 1106u,   803u, 2u } dwellBattAx[1] */
/* ITEM { 1108u,  1000u, 2u } dwellBattAx[2] */
/* ITEM { 1110u,  1197u, 2u } dwellBattAx[3] */
/* ITEM { 1112u,  1302u, 2u } dwellBattAx[4] */
/* ITEM { 1114u,  1401u, 2u } dwellBattAx[5] */
/* ITEM { 1116u,  1598u, 2u } dwellBattAx[6] */
/* ITEM { 1118u,  1795u, 2u } dwellBattAx[7] */
/* ITEM { 2642u,     0u, 2u } crankingDwellMsX100 */
/* ITEM { 1216u,     0u, 2u } mapSensOff */
/* ITEM { 1218u,  2642u, 2u } mapSensGrd */
/* ITEM { 1236u,     1u, 1u } loadSource */
/* ITEM { 3710u,     0u, 1u } fuelModel */
/* ITEM { 3711u,     2u, 1u } pressureRole */
/* ITEM { 3713u,     2u, 1u } ambientSource */
/* ITEM {  640u,   500u, 2u } fuelRpmAx[0] */
/* ITEM {  642u,   950u, 2u } fuelRpmAx[1] */
/* ITEM {  644u,  1400u, 2u } fuelRpmAx[2] */
/* ITEM {  646u,  1850u, 2u } fuelRpmAx[3] */
/* ITEM {  648u,  2300u, 2u } fuelRpmAx[4] */
/* ITEM {  650u,  2750u, 2u } fuelRpmAx[5] */
/* ITEM {  652u,  3200u, 2u } fuelRpmAx[6] */
/* ITEM {  654u,  3650u, 2u } fuelRpmAx[7] */
/* ITEM {  656u,  4100u, 2u } fuelRpmAx[8] */
/* ITEM {  658u,  4550u, 2u } fuelRpmAx[9] */
/* ITEM {  660u,  5000u, 2u } fuelRpmAx[10] */
/* ITEM {  662u,  5450u, 2u } fuelRpmAx[11] */
/* ITEM {  664u,  5900u, 2u } fuelRpmAx[12] */
/* ITEM {  666u,  6350u, 2u } fuelRpmAx[13] */
/* ITEM {  668u,  6800u, 2u } fuelRpmAx[14] */
/* ITEM {  670u,  7250u, 2u } fuelRpmAx[15] */
/* ITEM {  672u,     0u, 2u } fuelLoadAx[0] */
/* ITEM {  674u,    10u, 2u } fuelLoadAx[1] */
/* ITEM {  676u,    20u, 2u } fuelLoadAx[2] */
/* ITEM {  678u,    30u, 2u } fuelLoadAx[3] */
/* ITEM {  680u,    40u, 2u } fuelLoadAx[4] */
/* ITEM {  682u,    55u, 2u } fuelLoadAx[5] */
/* ITEM {  684u,    70u, 2u } fuelLoadAx[6] */
/* ITEM {  686u,   100u, 2u } fuelLoadAx[7] */
/* ITEM {  688u,   130u, 2u } fuelLoadAx[8] */
/* ITEM {  690u,   160u, 2u } fuelLoadAx[9] */
/* ITEM {  692u,   200u, 2u } fuelLoadAx[10] */
/* ITEM {  694u,   250u, 2u } fuelLoadAx[11] */
/* ITEM {  696u,   300u, 2u } fuelLoadAx[12] */
/* ITEM {  698u,   400u, 2u } fuelLoadAx[13] */
/* ITEM {  700u,   500u, 2u } fuelLoadAx[14] */
/* ITEM {  702u,  1000u, 2u } fuelLoadAx[15] */
/* ITEM {  128u,    59u, 2u } veTable[0] */
/* ITEM {  130u,    31u, 2u } veTable[1] */
/* ITEM {  132u,    21u, 2u } veTable[2] */
/* ITEM {  134u,    16u, 2u } veTable[3] */
/* ITEM {  136u,    13u, 2u } veTable[4] */
/* ITEM {  138u,    11u, 2u } veTable[5] */
/* ITEM {  140u,     9u, 2u } veTable[6] */
/* ITEM {  142u,     8u, 2u } veTable[7] */
/* ITEM {  144u,     7u, 2u } veTable[8] */
/* ITEM {  146u,     7u, 2u } veTable[9] */
/* ITEM {  148u,     6u, 2u } veTable[10] */
/* ITEM {  150u,     5u, 2u } veTable[11] */
/* ITEM {  152u,     5u, 2u } veTable[12] */
/* ITEM {  154u,     5u, 2u } veTable[13] */
/* ITEM {  156u,     4u, 2u } veTable[14] */
/* ITEM {  158u,     4u, 2u } veTable[15] */
/* ITEM {  160u,   169u, 2u } veTable[16] */
/* ITEM {  162u,    89u, 2u } veTable[17] */
/* ITEM {  164u,    61u, 2u } veTable[18] */
/* ITEM {  166u,    46u, 2u } veTable[19] */
/* ITEM {  168u,    38u, 2u } veTable[20] */
/* ITEM {  170u,    32u, 2u } veTable[21] */
/* ITEM {  172u,    28u, 2u } veTable[22] */
/* ITEM {  174u,    24u, 2u } veTable[23] */
/* ITEM {  176u,    22u, 2u } veTable[24] */
/* ITEM {  178u,    19u, 2u } veTable[25] */
/* ITEM {  180u,    17u, 2u } veTable[26] */
/* ITEM {  182u,    15u, 2u } veTable[27] */
/* ITEM {  184u,    14u, 2u } veTable[28] */
/* ITEM {  186u,    13u, 2u } veTable[29] */
/* ITEM {  188u,    12u, 2u } veTable[30] */
/* ITEM {  190u,    12u, 2u } veTable[31] */
/* ITEM {  192u,   281u, 2u } veTable[32] */
/* ITEM {  194u,   148u, 2u } veTable[33] */
/* ITEM {  196u,   101u, 2u } veTable[34] */
/* ITEM {  198u,    77u, 2u } veTable[35] */
/* ITEM {  200u,    63u, 2u } veTable[36] */
/* ITEM {  202u,    53u, 2u } veTable[37] */
/* ITEM {  204u,    46u, 2u } veTable[38] */
/* ITEM {  206u,    41u, 2u } veTable[39] */
/* ITEM {  208u,    36u, 2u } veTable[40] */
/* ITEM {  210u,    32u, 2u } veTable[41] */
/* ITEM {  212u,    28u, 2u } veTable[42] */
/* ITEM {  214u,    26u, 2u } veTable[43] */
/* ITEM {  216u,    24u, 2u } veTable[44] */
/* ITEM {  218u,    22u, 2u } veTable[45] */
/* ITEM {  220u,    20u, 2u } veTable[46] */
/* ITEM {  222u,    19u, 2u } veTable[47] */
/* ITEM {  224u,   402u, 2u } veTable[48] */
/* ITEM {  226u,   211u, 2u } veTable[49] */
/* ITEM {  228u,   144u, 2u } veTable[50] */
/* ITEM {  230u,   110u, 2u } veTable[51] */
/* ITEM {  232u,    89u, 2u } veTable[52] */
/* ITEM {  234u,    75u, 2u } veTable[53] */
/* ITEM {  236u,    65u, 2u } veTable[54] */
/* ITEM {  238u,    57u, 2u } veTable[55] */
/* ITEM {  240u,    51u, 2u } veTable[56] */
/* ITEM {  242u,    45u, 2u } veTable[57] */
/* ITEM {  244u,    40u, 2u } veTable[58] */
/* ITEM {  246u,    37u, 2u } veTable[59] */
/* ITEM {  248u,    34u, 2u } veTable[60] */
/* ITEM {  250u,    32u, 2u } veTable[61] */
/* ITEM {  252u,    30u, 2u } veTable[62] */
/* ITEM {  254u,    28u, 2u } veTable[63] */
/* ITEM {  256u,   529u, 2u } veTable[64] */
/* ITEM {  258u,   284u, 2u } veTable[65] */
/* ITEM {  260u,   194u, 2u } veTable[66] */
/* ITEM {  262u,   149u, 2u } veTable[67] */
/* ITEM {  264u,   120u, 2u } veTable[68] */
/* ITEM {  266u,   100u, 2u } veTable[69] */
/* ITEM {  268u,    86u, 2u } veTable[70] */
/* ITEM {  270u,    76u, 2u } veTable[71] */
/* ITEM {  272u,    68u, 2u } veTable[72] */
/* ITEM {  274u,    61u, 2u } veTable[73] */
/* ITEM {  276u,    55u, 2u } veTable[74] */
/* ITEM {  278u,    50u, 2u } veTable[75] */
/* ITEM {  280u,    47u, 2u } veTable[76] */
/* ITEM {  282u,    43u, 2u } veTable[77] */
/* ITEM {  284u,    40u, 2u } veTable[78] */
/* ITEM {  286u,    38u, 2u } veTable[79] */
/* ITEM {  288u,   663u, 2u } veTable[80] */
/* ITEM {  290u,   392u, 2u } veTable[81] */
/* ITEM {  292u,   269u, 2u } veTable[82] */
/* ITEM {  294u,   207u, 2u } veTable[83] */
/* ITEM {  296u,   167u, 2u } veTable[84] */
/* ITEM {  298u,   139u, 2u } veTable[85] */
/* ITEM {  300u,   119u, 2u } veTable[86] */
/* ITEM {  302u,   104u, 2u } veTable[87] */
/* ITEM {  304u,    93u, 2u } veTable[88] */
/* ITEM {  306u,    84u, 2u } veTable[89] */
/* ITEM {  308u,    77u, 2u } veTable[90] */
/* ITEM {  310u,    70u, 2u } veTable[91] */
/* ITEM {  312u,    65u, 2u } veTable[92] */
/* ITEM {  314u,    60u, 2u } veTable[93] */
/* ITEM {  316u,    56u, 2u } veTable[94] */
/* ITEM {  318u,    53u, 2u } veTable[95] */
/* ITEM {  320u,   752u, 2u } veTable[96] */
/* ITEM {  322u,   507u, 2u } veTable[97] */
/* ITEM {  324u,   354u, 2u } veTable[98] */
/* ITEM {  326u,   274u, 2u } veTable[99] */
/* ITEM {  328u,   222u, 2u } veTable[100] */
/* ITEM {  330u,   185u, 2u } veTable[101] */
/* ITEM {  332u,   159u, 2u } veTable[102] */
/* ITEM {  334u,   139u, 2u } veTable[103] */
/* ITEM {  336u,   124u, 2u } veTable[104] */
/* ITEM {  338u,   111u, 2u } veTable[105] */
/* ITEM {  340u,   101u, 2u } veTable[106] */
/* ITEM {  342u,    93u, 2u } veTable[107] */
/* ITEM {  344u,    86u, 2u } veTable[108] */
/* ITEM {  346u,    79u, 2u } veTable[109] */
/* ITEM {  348u,    74u, 2u } veTable[110] */
/* ITEM {  350u,    70u, 2u } veTable[111] */
/* ITEM {  352u,   847u, 2u } veTable[112] */
/* ITEM {  354u,   685u, 2u } veTable[113] */
/* ITEM {  356u,   534u, 2u } veTable[114] */
/* ITEM {  358u,   416u, 2u } veTable[115] */
/* ITEM {  360u,   340u, 2u } veTable[116] */
/* ITEM {  362u,   287u, 2u } veTable[117] */
/* ITEM {  364u,   248u, 2u } veTable[118] */
/* ITEM {  366u,   218u, 2u } veTable[119] */
/* ITEM {  368u,   194u, 2u } veTable[120] */
/* ITEM {  370u,   173u, 2u } veTable[121] */
/* ITEM {  372u,   156u, 2u } veTable[122] */
/* ITEM {  374u,   143u, 2u } veTable[123] */
/* ITEM {  376u,   132u, 2u } veTable[124] */
/* ITEM {  378u,   122u, 2u } veTable[125] */
/* ITEM {  380u,   114u, 2u } veTable[126] */
/* ITEM {  382u,   107u, 2u } veTable[127] */
/* ITEM {  384u,   893u, 2u } veTable[128] */
/* ITEM {  386u,   800u, 2u } veTable[129] */
/* ITEM {  388u,   687u, 2u } veTable[130] */
/* ITEM {  390u,   561u, 2u } veTable[131] */
/* ITEM {  392u,   462u, 2u } veTable[132] */
/* ITEM {  394u,   394u, 2u } veTable[133] */
/* ITEM {  396u,   345u, 2u } veTable[134] */
/* ITEM {  398u,   306u, 2u } veTable[135] */
/* ITEM {  400u,   275u, 2u } veTable[136] */
/* ITEM {  402u,   246u, 2u } veTable[137] */
/* ITEM {  404u,   223u, 2u } veTable[138] */
/* ITEM {  406u,   204u, 2u } veTable[139] */
/* ITEM {  408u,   187u, 2u } veTable[140] */
/* ITEM {  410u,   174u, 2u } veTable[141] */
/* ITEM {  412u,   162u, 2u } veTable[142] */
/* ITEM {  414u,   152u, 2u } veTable[143] */
/* ITEM {  416u,   914u, 2u } veTable[144] */
/* ITEM {  418u,   863u, 2u } veTable[145] */
/* ITEM {  420u,   791u, 2u } veTable[146] */
/* ITEM {  422u,   682u, 2u } veTable[147] */
/* ITEM {  424u,   584u, 2u } veTable[148] */
/* ITEM {  426u,   507u, 2u } veTable[149] */
/* ITEM {  428u,   445u, 2u } veTable[150] */
/* ITEM {  430u,   399u, 2u } veTable[151] */
/* ITEM {  432u,   362u, 2u } veTable[152] */
/* ITEM {  434u,   327u, 2u } veTable[153] */
/* ITEM {  436u,   299u, 2u } veTable[154] */
/* ITEM {  438u,   272u, 2u } veTable[155] */
/* ITEM {  440u,   249u, 2u } veTable[156] */
/* ITEM {  442u,   231u, 2u } veTable[157] */
/* ITEM {  444u,   215u, 2u } veTable[158] */
/* ITEM {  446u,   202u, 2u } veTable[159] */
/* ITEM {  448u,   923u, 2u } veTable[160] */
/* ITEM {  450u,   891u, 2u } veTable[161] */
/* ITEM {  452u,   855u, 2u } veTable[162] */
/* ITEM {  454u,   788u, 2u } veTable[163] */
/* ITEM {  456u,   718u, 2u } veTable[164] */
/* ITEM {  458u,   658u, 2u } veTable[165] */
/* ITEM {  460u,   600u, 2u } veTable[166] */
/* ITEM {  462u,   542u, 2u } veTable[167] */
/* ITEM {  464u,   492u, 2u } veTable[168] */
/* ITEM {  466u,   453u, 2u } veTable[169] */
/* ITEM {  468u,   422u, 2u } veTable[170] */
/* ITEM {  470u,   384u, 2u } veTable[171] */
/* ITEM {  472u,   353u, 2u } veTable[172] */
/* ITEM {  474u,   327u, 2u } veTable[173] */
/* ITEM {  476u,   306u, 2u } veTable[174] */
/* ITEM {  478u,   287u, 2u } veTable[175] */
/* ITEM {  480u,   930u, 2u } veTable[176] */
/* ITEM {  482u,   914u, 2u } veTable[177] */
/* ITEM {  484u,   911u, 2u } veTable[178] */
/* ITEM {  486u,   885u, 2u } veTable[179] */
/* ITEM {  488u,   845u, 2u } veTable[180] */
/* ITEM {  490u,   806u, 2u } veTable[181] */
/* ITEM {  492u,   765u, 2u } veTable[182] */
/* ITEM {  494u,   714u, 2u } veTable[183] */
/* ITEM {  496u,   668u, 2u } veTable[184] */
/* ITEM {  498u,   630u, 2u } veTable[185] */
/* ITEM {  500u,   593u, 2u } veTable[186] */
/* ITEM {  502u,   550u, 2u } veTable[187] */
/* ITEM {  504u,   513u, 2u } veTable[188] */
/* ITEM {  506u,   478u, 2u } veTable[189] */
/* ITEM {  508u,   447u, 2u } veTable[190] */
/* ITEM {  510u,   419u, 2u } veTable[191] */
/* ITEM {  512u,   935u, 2u } veTable[192] */
/* ITEM {  514u,   933u, 2u } veTable[193] */
/* ITEM {  516u,   945u, 2u } veTable[194] */
/* ITEM {  518u,   933u, 2u } veTable[195] */
/* ITEM {  520u,   905u, 2u } veTable[196] */
/* ITEM {  522u,   878u, 2u } veTable[197] */
/* ITEM {  524u,   851u, 2u } veTable[198] */
/* ITEM {  526u,   815u, 2u } veTable[199] */
/* ITEM {  528u,   782u, 2u } veTable[200] */
/* ITEM {  530u,   755u, 2u } veTable[201] */
/* ITEM {  532u,   726u, 2u } veTable[202] */
/* ITEM {  534u,   683u, 2u } veTable[203] */
/* ITEM {  536u,   645u, 2u } veTable[204] */
/* ITEM {  538u,   612u, 2u } veTable[205] */
/* ITEM {  540u,   581u, 2u } veTable[206] */
/* ITEM {  542u,   551u, 2u } veTable[207] */
/* ITEM {  544u,   939u, 2u } veTable[208] */
/* ITEM {  546u,   947u, 2u } veTable[209] */
/* ITEM {  548u,   973u, 2u } veTable[210] */
/* ITEM {  550u,   973u, 2u } veTable[211] */
/* ITEM {  552u,   959u, 2u } veTable[212] */
/* ITEM {  554u,   946u, 2u } veTable[213] */
/* ITEM {  556u,   937u, 2u } veTable[214] */
/* ITEM {  558u,   920u, 2u } veTable[215] */
/* ITEM {  560u,   908u, 2u } veTable[216] */
/* ITEM {  562u,   900u, 2u } veTable[217] */
/* ITEM {  564u,   890u, 2u } veTable[218] */
/* ITEM {  566u,   850u, 2u } veTable[219] */
/* ITEM {  568u,   812u, 2u } veTable[220] */
/* ITEM {  570u,   788u, 2u } veTable[221] */
/* ITEM {  572u,   767u, 2u } veTable[222] */
/* ITEM {  574u,   746u, 2u } veTable[223] */
/* ITEM {  576u,   942u, 2u } veTable[224] */
/* ITEM {  578u,   951u, 2u } veTable[225] */
/* ITEM {  580u,   981u, 2u } veTable[226] */
/* ITEM {  582u,   986u, 2u } veTable[227] */
/* ITEM {  584u,   977u, 2u } veTable[228] */
/* ITEM {  586u,   973u, 2u } veTable[229] */
/* ITEM {  588u,   973u, 2u } veTable[230] */
/* ITEM {  590u,   968u, 2u } veTable[231] */
/* ITEM {  592u,   970u, 2u } veTable[232] */
/* ITEM {  594u,   974u, 2u } veTable[233] */
/* ITEM {  596u,   976u, 2u } veTable[234] */
/* ITEM {  598u,   938u, 2u } veTable[235] */
/* ITEM {  600u,   900u, 2u } veTable[236] */
/* ITEM {  602u,   884u, 2u } veTable[237] */
/* ITEM {  604u,   872u, 2u } veTable[238] */
/* ITEM {  606u,   860u, 2u } veTable[239] */
/* ITEM {  608u,   942u, 2u } veTable[240] */
/* ITEM {  610u,   953u, 2u } veTable[241] */
/* ITEM {  612u,   984u, 2u } veTable[242] */
/* ITEM {  614u,   992u, 2u } veTable[243] */
/* ITEM {  616u,   986u, 2u } veTable[244] */
/* ITEM {  618u,   985u, 2u } veTable[245] */
/* ITEM {  620u,   990u, 2u } veTable[246] */
/* ITEM {  622u,   990u, 2u } veTable[247] */
/* ITEM {  624u,   998u, 2u } veTable[248] */
/* ITEM {  626u,  1009u, 2u } veTable[249] */
/* ITEM {  628u,  1020u, 2u } veTable[250] */
/* ITEM {  630u,   985u, 2u } veTable[251] */
/* ITEM {  632u,   950u, 2u } veTable[252] */
/* ITEM {  634u,   940u, 2u } veTable[253] */
/* ITEM {  636u,   935u, 2u } veTable[254] */
/* ITEM {  638u,   931u, 2u } veTable[255] */
/* ITEM { 1240u,     0u, 1u } dbwEnable */
/* ITEM { 2636u,  1470u, 2u } stoichAfrX100 */
/* ITEM { 1242u,  5120u, 2u } dbwKp */
/* ITEM { 1244u, 47000u, 2u } dbwKi */
/* ITEM { 1322u, 17600u, 2u } dbwKd */
/* ITEM { 1332u,     0u, 2u } dbwBiasAx[0] */
/* ITEM { 1334u,    10u, 2u } dbwBiasAx[1] */
/* ITEM { 1336u,    50u, 2u } dbwBiasAx[2] */
/* ITEM { 1338u,    70u, 2u } dbwBiasAx[3] */
/* ITEM { 1340u,   140u, 2u } dbwBiasAx[4] */
/* ITEM { 1342u,   650u, 2u } dbwBiasAx[5] */
/* ITEM { 1344u,   660u, 2u } dbwBiasAx[6] */
/* ITEM { 1346u,  1000u, 2u } dbwBiasAx[7] */
/* ITEM { 1348u,   850u, 2u } dbwBiasVal[0] */
/* ITEM { 1350u,   850u, 2u } dbwBiasVal[1] */
/* ITEM { 1352u,   900u, 2u } dbwBiasVal[2] */
/* ITEM { 1354u,  1000u, 2u } dbwBiasVal[3] */
/* ITEM { 1356u,  1190u, 2u } dbwBiasVal[4] */
/* ITEM { 1358u,  1200u, 2u } dbwBiasVal[5] */
/* ITEM { 1360u,  1260u, 2u } dbwBiasVal[6] */
/* ITEM { 1362u,  1280u, 2u } dbwBiasVal[7] */
/* ITEM { 2620u,     1u, 1u } tpsCorrelation */
/* ITEM { 2621u,     1u, 1u } appCorrelation */
/* ITEM {   72u,     1u, 1u } trigSource */
/* ITEM { 2680u,     1u, 1u } fuelPumpMode */
/* ITEM { 2540u, 64756u, 2u } trigAngleX10 = -780 */
/* ITEM {  704u,   500u, 2u } ignRpmAx[0] */
/* ITEM {  706u,   800u, 2u } ignRpmAx[1] */
/* ITEM {  708u,  1000u, 2u } ignRpmAx[2] */
/* ITEM {  710u,  1250u, 2u } ignRpmAx[3] */
/* ITEM {  712u,  1500u, 2u } ignRpmAx[4] */
/* ITEM {  714u,  1750u, 2u } ignRpmAx[5] */
/* ITEM {  716u,  2000u, 2u } ignRpmAx[6] */
/* ITEM {  718u,  2500u, 2u } ignRpmAx[7] */
/* ITEM {  720u,  3000u, 2u } ignRpmAx[8] */
/* ITEM {  722u,  3500u, 2u } ignRpmAx[9] */
/* ITEM {  724u,  4000u, 2u } ignRpmAx[10] */
/* ITEM {  726u,  4500u, 2u } ignRpmAx[11] */
/* ITEM {  728u,  5000u, 2u } ignRpmAx[12] */
/* ITEM {  730u,  5500u, 2u } ignRpmAx[13] */
/* ITEM {  732u,  6000u, 2u } ignRpmAx[14] */
/* ITEM {  734u,  6800u, 2u } ignRpmAx[15] */
/* ITEM { 3308u,     3u, 1u } ignLoadMode */
/* ITEM {  736u,   100u, 2u } ignLoadAx[0] */
/* ITEM {  738u,   150u, 2u } ignLoadAx[1] */
/* ITEM {  740u,   200u, 2u } ignLoadAx[2] */
/* ITEM {  742u,   270u, 2u } ignLoadAx[3] */
/* ITEM {  744u,   350u, 2u } ignLoadAx[4] */
/* ITEM {  746u,   450u, 2u } ignLoadAx[5] */
/* ITEM {  748u,   550u, 2u } ignLoadAx[6] */
/* ITEM {  750u,   650u, 2u } ignLoadAx[7] */
/* ITEM {  752u,   800u, 2u } ignLoadAx[8] */
/* ITEM {  754u,  1000u, 2u } ignLoadAx[9] */
/* ITEM {  756u,  1200u, 2u } ignLoadAx[10] */
/* ITEM {  758u,  1400u, 2u } ignLoadAx[11] */
/* ITEM {  760u,  1600u, 2u } ignLoadAx[12] */
/* ITEM {  762u,  1800u, 2u } ignLoadAx[13] */
/* ITEM {  764u,  2000u, 2u } ignLoadAx[14] */
/* ITEM {  766u,  2200u, 2u } ignLoadAx[15] */
/* ITEM { 3310u,   500u, 2u } lambdaRpmAx[0] */
/* ITEM { 3312u,   950u, 2u } lambdaRpmAx[1] */
/* ITEM { 3314u,  1400u, 2u } lambdaRpmAx[2] */
/* ITEM { 3316u,  1850u, 2u } lambdaRpmAx[3] */
/* ITEM { 3318u,  2300u, 2u } lambdaRpmAx[4] */
/* ITEM { 3320u,  2750u, 2u } lambdaRpmAx[5] */
/* ITEM { 3322u,  3200u, 2u } lambdaRpmAx[6] */
/* ITEM { 3324u,  3650u, 2u } lambdaRpmAx[7] */
/* ITEM { 3326u,  4100u, 2u } lambdaRpmAx[8] */
/* ITEM { 3328u,  4550u, 2u } lambdaRpmAx[9] */
/* ITEM { 3330u,  5000u, 2u } lambdaRpmAx[10] */
/* ITEM { 3332u,  5450u, 2u } lambdaRpmAx[11] */
/* ITEM { 3334u,  5900u, 2u } lambdaRpmAx[12] */
/* ITEM { 3336u,  6350u, 2u } lambdaRpmAx[13] */
/* ITEM { 3338u,  6800u, 2u } lambdaRpmAx[14] */
/* ITEM { 3340u,  7250u, 2u } lambdaRpmAx[15] */
/* ITEM { 3342u,     0u, 2u } lambdaLoadAx[0] */
/* ITEM { 3344u,    10u, 2u } lambdaLoadAx[1] */
/* ITEM { 3346u,    20u, 2u } lambdaLoadAx[2] */
/* ITEM { 3348u,    30u, 2u } lambdaLoadAx[3] */
/* ITEM { 3350u,    40u, 2u } lambdaLoadAx[4] */
/* ITEM { 3352u,    55u, 2u } lambdaLoadAx[5] */
/* ITEM { 3354u,    70u, 2u } lambdaLoadAx[6] */
/* ITEM { 3356u,   100u, 2u } lambdaLoadAx[7] */
/* ITEM { 3358u,   130u, 2u } lambdaLoadAx[8] */
/* ITEM { 3360u,   160u, 2u } lambdaLoadAx[9] */
/* ITEM { 3362u,   200u, 2u } lambdaLoadAx[10] */
/* ITEM { 3364u,   250u, 2u } lambdaLoadAx[11] */
/* ITEM { 3366u,   300u, 2u } lambdaLoadAx[12] */
/* ITEM { 3368u,   400u, 2u } lambdaLoadAx[13] */
/* ITEM { 3370u,   500u, 2u } lambdaLoadAx[14] */
/* ITEM { 3372u,  1000u, 2u } lambdaLoadAx[15] */
/* ITEM { 3390u,     0u, 2u } mapEstTpsAx[0] */
/* ITEM { 3392u,    50u, 2u } mapEstTpsAx[1] */
/* ITEM { 3394u,   100u, 2u } mapEstTpsAx[2] */
/* ITEM { 3396u,   200u, 2u } mapEstTpsAx[3] */
/* ITEM { 3398u,   400u, 2u } mapEstTpsAx[4] */
/* ITEM { 3400u,   600u, 2u } mapEstTpsAx[5] */
/* ITEM { 3402u,   800u, 2u } mapEstTpsAx[6] */
/* ITEM { 3404u,  1000u, 2u } mapEstTpsAx[7] */
/* ITEM { 3374u,   800u, 2u } mapEstRpmAx[0] */
/* ITEM { 3376u,  1500u, 2u } mapEstRpmAx[1] */
/* ITEM { 3378u,  2000u, 2u } mapEstRpmAx[2] */
/* ITEM { 3380u,  2500u, 2u } mapEstRpmAx[3] */
/* ITEM { 3382u,  3000u, 2u } mapEstRpmAx[4] */
/* ITEM { 3384u,  4000u, 2u } mapEstRpmAx[5] */
/* ITEM { 3386u,  5000u, 2u } mapEstRpmAx[6] */
/* ITEM { 3388u,  6500u, 2u } mapEstRpmAx[7] */
/* ITEM { 3406u,   100u, 1u } mapEstimate[0] */
/* ITEM { 3407u,   100u, 1u } mapEstimate[1] */
/* ITEM { 3408u,   100u, 1u } mapEstimate[2] */
/* ITEM { 3409u,   100u, 1u } mapEstimate[3] */
/* ITEM { 3410u,   100u, 1u } mapEstimate[4] */
/* ITEM { 3411u,   100u, 1u } mapEstimate[5] */
/* ITEM { 3412u,   100u, 1u } mapEstimate[6] */
/* ITEM { 3413u,   100u, 1u } mapEstimate[7] */
/* ITEM { 3414u,   100u, 1u } mapEstimate[8] */
/* ITEM { 3415u,   100u, 1u } mapEstimate[9] */
/* ITEM { 3416u,   100u, 1u } mapEstimate[10] */
/* ITEM { 3417u,   100u, 1u } mapEstimate[11] */
/* ITEM { 3418u,   100u, 1u } mapEstimate[12] */
/* ITEM { 3419u,   100u, 1u } mapEstimate[13] */
/* ITEM { 3420u,   100u, 1u } mapEstimate[14] */
/* ITEM { 3421u,   100u, 1u } mapEstimate[15] */
/* ITEM { 3422u,   100u, 1u } mapEstimate[16] */
/* ITEM { 3423u,   100u, 1u } mapEstimate[17] */
/* ITEM { 3424u,   100u, 1u } mapEstimate[18] */
/* ITEM { 3425u,   100u, 1u } mapEstimate[19] */
/* ITEM { 3426u,   100u, 1u } mapEstimate[20] */
/* ITEM { 3427u,   100u, 1u } mapEstimate[21] */
/* ITEM { 3428u,   100u, 1u } mapEstimate[22] */
/* ITEM { 3429u,   100u, 1u } mapEstimate[23] */
/* ITEM { 3430u,   100u, 1u } mapEstimate[24] */
/* ITEM { 3431u,   100u, 1u } mapEstimate[25] */
/* ITEM { 3432u,   100u, 1u } mapEstimate[26] */
/* ITEM { 3433u,   100u, 1u } mapEstimate[27] */
/* ITEM { 3434u,   100u, 1u } mapEstimate[28] */
/* ITEM { 3435u,   100u, 1u } mapEstimate[29] */
/* ITEM { 3436u,   100u, 1u } mapEstimate[30] */
/* ITEM { 3437u,   100u, 1u } mapEstimate[31] */
/* ITEM { 3438u,   100u, 1u } mapEstimate[32] */
/* ITEM { 3439u,   100u, 1u } mapEstimate[33] */
/* ITEM { 3440u,   100u, 1u } mapEstimate[34] */
/* ITEM { 3441u,   100u, 1u } mapEstimate[35] */
/* ITEM { 3442u,   100u, 1u } mapEstimate[36] */
/* ITEM { 3443u,   100u, 1u } mapEstimate[37] */
/* ITEM { 3444u,   100u, 1u } mapEstimate[38] */
/* ITEM { 3445u,   100u, 1u } mapEstimate[39] */
/* ITEM { 3446u,   100u, 1u } mapEstimate[40] */
/* ITEM { 3447u,   100u, 1u } mapEstimate[41] */
/* ITEM { 3448u,   105u, 1u } mapEstimate[42] */
/* ITEM { 3449u,   115u, 1u } mapEstimate[43] */
/* ITEM { 3450u,   125u, 1u } mapEstimate[44] */
/* ITEM { 3451u,   125u, 1u } mapEstimate[45] */
/* ITEM { 3452u,   120u, 1u } mapEstimate[46] */
/* ITEM { 3453u,   115u, 1u } mapEstimate[47] */
/* ITEM { 3454u,   100u, 1u } mapEstimate[48] */
/* ITEM { 3455u,   100u, 1u } mapEstimate[49] */
/* ITEM { 3456u,   110u, 1u } mapEstimate[50] */
/* ITEM { 3457u,   125u, 1u } mapEstimate[51] */
/* ITEM { 3458u,   140u, 1u } mapEstimate[52] */
/* ITEM { 3459u,   140u, 1u } mapEstimate[53] */
/* ITEM { 3460u,   135u, 1u } mapEstimate[54] */
/* ITEM { 3461u,   125u, 1u } mapEstimate[55] */
/* ITEM { 3462u,   100u, 1u } mapEstimate[56] */
/* ITEM { 3463u,   105u, 1u } mapEstimate[57] */
/* ITEM { 3464u,   115u, 1u } mapEstimate[58] */
/* ITEM { 3465u,   135u, 1u } mapEstimate[59] */
/* ITEM { 3466u,   150u, 1u } mapEstimate[60] */
/* ITEM { 3467u,   150u, 1u } mapEstimate[61] */
/* ITEM { 3468u,   145u, 1u } mapEstimate[62] */
/* ITEM { 3469u,   135u, 1u } mapEstimate[63] */
/* ITEM { 3493u,     0u, 1u } stftEnable */
/* ITEM { 3506u,    10u, 1u } stftMaxAdd[0] */
/* ITEM { 3507u,     0u, 1u } stftMaxAdd[1] */
/* ITEM { 3508u,     5u, 1u } stftMaxAdd[2] */
/* ITEM { 3509u,    10u, 1u } stftMaxAdd[3] */
/* ITEM { 3510u,    10u, 1u } stftMaxRemove[0] */
/* ITEM { 3511u,     0u, 1u } stftMaxRemove[1] */
/* ITEM { 3512u,     0u, 1u } stftMaxRemove[2] */
/* ITEM { 3513u,    10u, 1u } stftMaxRemove[3] */
/* ITEM { 3500u,     2u, 1u } stftOverrunLoad */
/* ITEM { 3501u,    40u, 1u } stftPowerLoad */
/* ITEM { 2418u,  2000u, 2u } overrunRpm */
/* ITEM { 2422u,  1600u, 2u } overrunResume */
/* ITEM { 2420u,    20u, 2u } overrunTpsX10 */
/* ITEM { 2670u, 11150u, 2u } cltMaxDegX10 */
/* ITEM { 2426u,     1u, 1u } idleEnable */
/* ITEM { 2498u,   300u, 2u } idleRpmBand */
/* ITEM { 2496u,    20u, 2u } idleRangeX10 */
/* ITEM { 2492u,     3u, 2u } idleKp */
/* ITEM { 2494u,     2u, 2u } idleKi */
/* ITEM { 2710u,    20u, 2u } idlePedalX10 */
/* ITEM { 2712u,  1000u, 2u } idleStartMs */
/* ITEM { 3838u,    92u, 1u } ignMap[0] */
/* ITEM { 3839u,    98u, 1u } ignMap[1] */
/* ITEM { 3840u,   100u, 1u } ignMap[2] */
/* ITEM { 3841u,    98u, 1u } ignMap[3] */
/* ITEM { 3842u,    98u, 1u } ignMap[4] */
/* ITEM { 3843u,   104u, 1u } ignMap[5] */
/* ITEM { 3844u,   104u, 1u } ignMap[6] */
/* ITEM { 3845u,   120u, 1u } ignMap[7] */
/* ITEM { 3846u,   125u, 1u } ignMap[8] */
/* ITEM { 3847u,   123u, 1u } ignMap[9] */
/* ITEM { 3848u,   122u, 1u } ignMap[10] */
/* ITEM { 3849u,   122u, 1u } ignMap[11] */
/* ITEM { 3850u,   122u, 1u } ignMap[12] */
/* ITEM { 3851u,   122u, 1u } ignMap[13] */
/* ITEM { 3852u,   122u, 1u } ignMap[14] */
/* ITEM { 3853u,   122u, 1u } ignMap[15] */
/* ITEM { 3854u,    92u, 1u } ignMap[16] */
/* ITEM { 3855u,    98u, 1u } ignMap[17] */
/* ITEM { 3856u,   100u, 1u } ignMap[18] */
/* ITEM { 3857u,    98u, 1u } ignMap[19] */
/* ITEM { 3858u,    98u, 1u } ignMap[20] */
/* ITEM { 3859u,   104u, 1u } ignMap[21] */
/* ITEM { 3860u,   104u, 1u } ignMap[22] */
/* ITEM { 3861u,   119u, 1u } ignMap[23] */
/* ITEM { 3862u,   124u, 1u } ignMap[24] */
/* ITEM { 3863u,   122u, 1u } ignMap[25] */
/* ITEM { 3864u,   122u, 1u } ignMap[26] */
/* ITEM { 3865u,   120u, 1u } ignMap[27] */
/* ITEM { 3866u,   122u, 1u } ignMap[28] */
/* ITEM { 3867u,   122u, 1u } ignMap[29] */
/* ITEM { 3868u,   122u, 1u } ignMap[30] */
/* ITEM { 3869u,   122u, 1u } ignMap[31] */
/* ITEM { 3870u,    90u, 1u } ignMap[32] */
/* ITEM { 3871u,    96u, 1u } ignMap[33] */
/* ITEM { 3872u,    99u, 1u } ignMap[34] */
/* ITEM { 3873u,    98u, 1u } ignMap[35] */
/* ITEM { 3874u,    98u, 1u } ignMap[36] */
/* ITEM { 3875u,   103u, 1u } ignMap[37] */
/* ITEM { 3876u,   103u, 1u } ignMap[38] */
/* ITEM { 3877u,   116u, 1u } ignMap[39] */
/* ITEM { 3878u,   120u, 1u } ignMap[40] */
/* ITEM { 3879u,   119u, 1u } ignMap[41] */
/* ITEM { 3880u,   118u, 1u } ignMap[42] */
/* ITEM { 3881u,   116u, 1u } ignMap[43] */
/* ITEM { 3882u,   121u, 1u } ignMap[44] */
/* ITEM { 3883u,   121u, 1u } ignMap[45] */
/* ITEM { 3884u,   122u, 1u } ignMap[46] */
/* ITEM { 3885u,   122u, 1u } ignMap[47] */
/* ITEM { 3886u,    81u, 1u } ignMap[48] */
/* ITEM { 3887u,    89u, 1u } ignMap[49] */
/* ITEM { 3888u,    94u, 1u } ignMap[50] */
/* ITEM { 3889u,    97u, 1u } ignMap[51] */
/* ITEM { 3890u,    97u, 1u } ignMap[52] */
/* ITEM { 3891u,    97u, 1u } ignMap[53] */
/* ITEM { 3892u,    97u, 1u } ignMap[54] */
/* ITEM { 3893u,   107u, 1u } ignMap[55] */
/* ITEM { 3894u,   114u, 1u } ignMap[56] */
/* ITEM { 3895u,   114u, 1u } ignMap[57] */
/* ITEM { 3896u,   109u, 1u } ignMap[58] */
/* ITEM { 3897u,   108u, 1u } ignMap[59] */
/* ITEM { 3898u,   116u, 1u } ignMap[60] */
/* ITEM { 3899u,   118u, 1u } ignMap[61] */
/* ITEM { 3900u,   118u, 1u } ignMap[62] */
/* ITEM { 3901u,   120u, 1u } ignMap[63] */
/* ITEM { 3902u,    74u, 1u } ignMap[64] */
/* ITEM { 3903u,    82u, 1u } ignMap[65] */
/* ITEM { 3904u,    87u, 1u } ignMap[66] */
/* ITEM { 3905u,    91u, 1u } ignMap[67] */
/* ITEM { 3906u,    93u, 1u } ignMap[68] */
/* ITEM { 3907u,    93u, 1u } ignMap[69] */
/* ITEM { 3908u,    95u, 1u } ignMap[70] */
/* ITEM { 3909u,   102u, 1u } ignMap[71] */
/* ITEM { 3910u,   108u, 1u } ignMap[72] */
/* ITEM { 3911u,   110u, 1u } ignMap[73] */
/* ITEM { 3912u,   105u, 1u } ignMap[74] */
/* ITEM { 3913u,   105u, 1u } ignMap[75] */
/* ITEM { 3914u,   112u, 1u } ignMap[76] */
/* ITEM { 3915u,   112u, 1u } ignMap[77] */
/* ITEM { 3916u,   115u, 1u } ignMap[78] */
/* ITEM { 3917u,   116u, 1u } ignMap[79] */
/* ITEM { 3918u,    69u, 1u } ignMap[80] */
/* ITEM { 3919u,    75u, 1u } ignMap[81] */
/* ITEM { 3920u,    80u, 1u } ignMap[82] */
/* ITEM { 3921u,    84u, 1u } ignMap[83] */
/* ITEM { 3922u,    87u, 1u } ignMap[84] */
/* ITEM { 3923u,    88u, 1u } ignMap[85] */
/* ITEM { 3924u,    92u, 1u } ignMap[86] */
/* ITEM { 3925u,    97u, 1u } ignMap[87] */
/* ITEM { 3926u,   102u, 1u } ignMap[88] */
/* ITEM { 3927u,   106u, 1u } ignMap[89] */
/* ITEM { 3928u,   101u, 1u } ignMap[90] */
/* ITEM { 3929u,   103u, 1u } ignMap[91] */
/* ITEM { 3930u,   106u, 1u } ignMap[92] */
/* ITEM { 3931u,   106u, 1u } ignMap[93] */
/* ITEM { 3932u,   109u, 1u } ignMap[94] */
/* ITEM { 3933u,   110u, 1u } ignMap[95] */
/* ITEM { 3934u,    61u, 1u } ignMap[96] */
/* ITEM { 3935u,    66u, 1u } ignMap[97] */
/* ITEM { 3936u,    70u, 1u } ignMap[98] */
/* ITEM { 3937u,    77u, 1u } ignMap[99] */
/* ITEM { 3938u,    81u, 1u } ignMap[100] */
/* ITEM { 3939u,    84u, 1u } ignMap[101] */
/* ITEM { 3940u,    88u, 1u } ignMap[102] */
/* ITEM { 3941u,    93u, 1u } ignMap[103] */
/* ITEM { 3942u,    96u, 1u } ignMap[104] */
/* ITEM { 3943u,    99u, 1u } ignMap[105] */
/* ITEM { 3944u,    98u, 1u } ignMap[106] */
/* ITEM { 3945u,    97u, 1u } ignMap[107] */
/* ITEM { 3946u,    97u, 1u } ignMap[108] */
/* ITEM { 3947u,    98u, 1u } ignMap[109] */
/* ITEM { 3948u,   102u, 1u } ignMap[110] */
/* ITEM { 3949u,   106u, 1u } ignMap[111] */
/* ITEM { 3950u,    48u, 1u } ignMap[112] */
/* ITEM { 3951u,    54u, 1u } ignMap[113] */
/* ITEM { 3952u,    60u, 1u } ignMap[114] */
/* ITEM { 3953u,    69u, 1u } ignMap[115] */
/* ITEM { 3954u,    76u, 1u } ignMap[116] */
/* ITEM { 3955u,    80u, 1u } ignMap[117] */
/* ITEM { 3956u,    83u, 1u } ignMap[118] */
/* ITEM { 3957u,    89u, 1u } ignMap[119] */
/* ITEM { 3958u,    91u, 1u } ignMap[120] */
/* ITEM { 3959u,    91u, 1u } ignMap[121] */
/* ITEM { 3960u,    92u, 1u } ignMap[122] */
/* ITEM { 3961u,    89u, 1u } ignMap[123] */
/* ITEM { 3962u,    86u, 1u } ignMap[124] */
/* ITEM { 3963u,    87u, 1u } ignMap[125] */
/* ITEM { 3964u,    96u, 1u } ignMap[126] */
/* ITEM { 3965u,   101u, 1u } ignMap[127] */
/* ITEM { 3966u,    33u, 1u } ignMap[128] */
/* ITEM { 3967u,    43u, 1u } ignMap[129] */
/* ITEM { 3968u,    53u, 1u } ignMap[130] */
/* ITEM { 3969u,    61u, 1u } ignMap[131] */
/* ITEM { 3970u,    67u, 1u } ignMap[132] */
/* ITEM { 3971u,    70u, 1u } ignMap[133] */
/* ITEM { 3972u,    72u, 1u } ignMap[134] */
/* ITEM { 3973u,    79u, 1u } ignMap[135] */
/* ITEM { 3974u,    81u, 1u } ignMap[136] */
/* ITEM { 3975u,    83u, 1u } ignMap[137] */
/* ITEM { 3976u,    82u, 1u } ignMap[138] */
/* ITEM { 3977u,    78u, 1u } ignMap[139] */
/* ITEM { 3978u,    78u, 1u } ignMap[140] */
/* ITEM { 3979u,    79u, 1u } ignMap[141] */
/* ITEM { 3980u,    85u, 1u } ignMap[142] */
/* ITEM { 3981u,    92u, 1u } ignMap[143] */
/* ITEM { 3982u,    25u, 1u } ignMap[144] */
/* ITEM { 3983u,    39u, 1u } ignMap[145] */
/* ITEM { 3984u,    46u, 1u } ignMap[146] */
/* ITEM { 3985u,    53u, 1u } ignMap[147] */
/* ITEM { 3986u,    58u, 1u } ignMap[148] */
/* ITEM { 3987u,    61u, 1u } ignMap[149] */
/* ITEM { 3988u,    64u, 1u } ignMap[150] */
/* ITEM { 3989u,    70u, 1u } ignMap[151] */
/* ITEM { 3990u,    69u, 1u } ignMap[152] */
/* ITEM { 3991u,    73u, 1u } ignMap[153] */
/* ITEM { 3992u,    71u, 1u } ignMap[154] */
/* ITEM { 3993u,    69u, 1u } ignMap[155] */
/* ITEM { 3994u,    69u, 1u } ignMap[156] */
/* ITEM { 3995u,    72u, 1u } ignMap[157] */
/* ITEM { 3996u,    77u, 1u } ignMap[158] */
/* ITEM { 3997u,    84u, 1u } ignMap[159] */
/* ITEM { 3998u,    12u, 1u } ignMap[160] */
/* ITEM { 3999u,    23u, 1u } ignMap[161] */
/* ITEM { 4000u,    28u, 1u } ignMap[162] */
/* ITEM { 4001u,    35u, 1u } ignMap[163] */
/* ITEM { 4002u,    43u, 1u } ignMap[164] */
/* ITEM { 4003u,    48u, 1u } ignMap[165] */
/* ITEM { 4004u,    51u, 1u } ignMap[166] */
/* ITEM { 4005u,    54u, 1u } ignMap[167] */
/* ITEM { 4006u,    56u, 1u } ignMap[168] */
/* ITEM { 4007u,    57u, 1u } ignMap[169] */
/* ITEM { 4008u,    60u, 1u } ignMap[170] */
/* ITEM { 4009u,    60u, 1u } ignMap[171] */
/* ITEM { 4010u,    59u, 1u } ignMap[172] */
/* ITEM { 4011u,    63u, 1u } ignMap[173] */
/* ITEM { 4012u,    69u, 1u } ignMap[174] */
/* ITEM { 4013u,    74u, 1u } ignMap[175] */
/* ITEM { 4014u,    10u, 1u } ignMap[176] */
/* ITEM { 4015u,    17u, 1u } ignMap[177] */
/* ITEM { 4016u,    20u, 1u } ignMap[178] */
/* ITEM { 4017u,    24u, 1u } ignMap[179] */
/* ITEM { 4018u,    28u, 1u } ignMap[180] */
/* ITEM { 4019u,    37u, 1u } ignMap[181] */
/* ITEM { 4020u,    45u, 1u } ignMap[182] */
/* ITEM { 4021u,    48u, 1u } ignMap[183] */
/* ITEM { 4022u,    52u, 1u } ignMap[184] */
/* ITEM { 4023u,    52u, 1u } ignMap[185] */
/* ITEM { 4024u,    54u, 1u } ignMap[186] */
/* ITEM { 4025u,    56u, 1u } ignMap[187] */
/* ITEM { 4026u,    56u, 1u } ignMap[188] */
/* ITEM { 4027u,    58u, 1u } ignMap[189] */
/* ITEM { 4028u,    58u, 1u } ignMap[190] */
/* ITEM { 4029u,    61u, 1u } ignMap[191] */
/* ITEM { 4030u,    10u, 1u } ignMap[192] */
/* ITEM { 4031u,    11u, 1u } ignMap[193] */
/* ITEM { 4032u,    14u, 1u } ignMap[194] */
/* ITEM { 4033u,    15u, 1u } ignMap[195] */
/* ITEM { 4034u,    19u, 1u } ignMap[196] */
/* ITEM { 4035u,    26u, 1u } ignMap[197] */
/* ITEM { 4036u,    36u, 1u } ignMap[198] */
/* ITEM { 4037u,    38u, 1u } ignMap[199] */
/* ITEM { 4038u,    41u, 1u } ignMap[200] */
/* ITEM { 4039u,    41u, 1u } ignMap[201] */
/* ITEM { 4040u,    43u, 1u } ignMap[202] */
/* ITEM { 4041u,    45u, 1u } ignMap[203] */
/* ITEM { 4042u,    44u, 1u } ignMap[204] */
/* ITEM { 4043u,    44u, 1u } ignMap[205] */
/* ITEM { 4044u,    45u, 1u } ignMap[206] */
/* ITEM { 4045u,    47u, 1u } ignMap[207] */
/* ITEM { 4046u,    10u, 1u } ignMap[208] */
/* ITEM { 4047u,    10u, 1u } ignMap[209] */
/* ITEM { 4048u,    11u, 1u } ignMap[210] */
/* ITEM { 4049u,    11u, 1u } ignMap[211] */
/* ITEM { 4050u,    12u, 1u } ignMap[212] */
/* ITEM { 4051u,    17u, 1u } ignMap[213] */
/* ITEM { 4052u,    25u, 1u } ignMap[214] */
/* ITEM { 4053u,    27u, 1u } ignMap[215] */
/* ITEM { 4054u,    30u, 1u } ignMap[216] */
/* ITEM { 4055u,    31u, 1u } ignMap[217] */
/* ITEM { 4056u,    31u, 1u } ignMap[218] */
/* ITEM { 4057u,    32u, 1u } ignMap[219] */
/* ITEM { 4058u,    31u, 1u } ignMap[220] */
/* ITEM { 4059u,    31u, 1u } ignMap[221] */
/* ITEM { 4060u,    32u, 1u } ignMap[222] */
/* ITEM { 4061u,    37u, 1u } ignMap[223] */
/* ITEM { 4062u,    10u, 1u } ignMap[224] */
/* ITEM { 4063u,    10u, 1u } ignMap[225] */
/* ITEM { 4064u,    10u, 1u } ignMap[226] */
/* ITEM { 4065u,    10u, 1u } ignMap[227] */
/* ITEM { 4066u,    10u, 1u } ignMap[228] */
/* ITEM { 4067u,    10u, 1u } ignMap[229] */
/* ITEM { 4068u,    18u, 1u } ignMap[230] */
/* ITEM { 4069u,    19u, 1u } ignMap[231] */
/* ITEM { 4070u,    22u, 1u } ignMap[232] */
/* ITEM { 4071u,    24u, 1u } ignMap[233] */
/* ITEM { 4072u,    24u, 1u } ignMap[234] */
/* ITEM { 4073u,    24u, 1u } ignMap[235] */
/* ITEM { 4074u,    22u, 1u } ignMap[236] */
/* ITEM { 4075u,    22u, 1u } ignMap[237] */
/* ITEM { 4076u,    24u, 1u } ignMap[238] */
/* ITEM { 4077u,    31u, 1u } ignMap[239] */
/* ITEM { 4078u,    10u, 1u } ignMap[240] */
/* ITEM { 4079u,    10u, 1u } ignMap[241] */
/* ITEM { 4080u,    10u, 1u } ignMap[242] */
/* ITEM { 4081u,    10u, 1u } ignMap[243] */
/* ITEM { 4082u,    10u, 1u } ignMap[244] */
/* ITEM { 4083u,    10u, 1u } ignMap[245] */
/* ITEM { 4084u,    14u, 1u } ignMap[246] */
/* ITEM { 4085u,    15u, 1u } ignMap[247] */
/* ITEM { 4086u,    18u, 1u } ignMap[248] */
/* ITEM { 4087u,    19u, 1u } ignMap[249] */
/* ITEM { 4088u,    20u, 1u } ignMap[250] */
/* ITEM { 4089u,    20u, 1u } ignMap[251] */
/* ITEM { 4090u,    18u, 1u } ignMap[252] */
/* ITEM { 4091u,    18u, 1u } ignMap[253] */
/* ITEM { 4092u,    20u, 1u } ignMap[254] */
/* ITEM { 4093u,    27u, 1u } ignMap[255] */
/* ITEM {  768u,   147u, 1u } afrMap[0] */
/* ITEM {  769u,   147u, 1u } afrMap[1] */
/* ITEM {  770u,   147u, 1u } afrMap[2] */
/* ITEM {  771u,   147u, 1u } afrMap[3] */
/* ITEM {  772u,   147u, 1u } afrMap[4] */
/* ITEM {  773u,   147u, 1u } afrMap[5] */
/* ITEM {  774u,   147u, 1u } afrMap[6] */
/* ITEM {  775u,   147u, 1u } afrMap[7] */
/* ITEM {  776u,   147u, 1u } afrMap[8] */
/* ITEM {  777u,   147u, 1u } afrMap[9] */
/* ITEM {  778u,   147u, 1u } afrMap[10] */
/* ITEM {  779u,   147u, 1u } afrMap[11] */
/* ITEM {  780u,   147u, 1u } afrMap[12] */
/* ITEM {  781u,   147u, 1u } afrMap[13] */
/* ITEM {  782u,   147u, 1u } afrMap[14] */
/* ITEM {  783u,   147u, 1u } afrMap[15] */
/* ITEM {  784u,   147u, 1u } afrMap[16] */
/* ITEM {  785u,   147u, 1u } afrMap[17] */
/* ITEM {  786u,   147u, 1u } afrMap[18] */
/* ITEM {  787u,   147u, 1u } afrMap[19] */
/* ITEM {  788u,   147u, 1u } afrMap[20] */
/* ITEM {  789u,   147u, 1u } afrMap[21] */
/* ITEM {  790u,   147u, 1u } afrMap[22] */
/* ITEM {  791u,   147u, 1u } afrMap[23] */
/* ITEM {  792u,   147u, 1u } afrMap[24] */
/* ITEM {  793u,   147u, 1u } afrMap[25] */
/* ITEM {  794u,   147u, 1u } afrMap[26] */
/* ITEM {  795u,   147u, 1u } afrMap[27] */
/* ITEM {  796u,   147u, 1u } afrMap[28] */
/* ITEM {  797u,   147u, 1u } afrMap[29] */
/* ITEM {  798u,   147u, 1u } afrMap[30] */
/* ITEM {  799u,   147u, 1u } afrMap[31] */
/* ITEM {  800u,   147u, 1u } afrMap[32] */
/* ITEM {  801u,   147u, 1u } afrMap[33] */
/* ITEM {  802u,   147u, 1u } afrMap[34] */
/* ITEM {  803u,   147u, 1u } afrMap[35] */
/* ITEM {  804u,   147u, 1u } afrMap[36] */
/* ITEM {  805u,   147u, 1u } afrMap[37] */
/* ITEM {  806u,   147u, 1u } afrMap[38] */
/* ITEM {  807u,   147u, 1u } afrMap[39] */
/* ITEM {  808u,   147u, 1u } afrMap[40] */
/* ITEM {  809u,   147u, 1u } afrMap[41] */
/* ITEM {  810u,   147u, 1u } afrMap[42] */
/* ITEM {  811u,   147u, 1u } afrMap[43] */
/* ITEM {  812u,   147u, 1u } afrMap[44] */
/* ITEM {  813u,   147u, 1u } afrMap[45] */
/* ITEM {  814u,   147u, 1u } afrMap[46] */
/* ITEM {  815u,   147u, 1u } afrMap[47] */
/* ITEM {  816u,   147u, 1u } afrMap[48] */
/* ITEM {  817u,   147u, 1u } afrMap[49] */
/* ITEM {  818u,   147u, 1u } afrMap[50] */
/* ITEM {  819u,   147u, 1u } afrMap[51] */
/* ITEM {  820u,   147u, 1u } afrMap[52] */
/* ITEM {  821u,   147u, 1u } afrMap[53] */
/* ITEM {  822u,   147u, 1u } afrMap[54] */
/* ITEM {  823u,   147u, 1u } afrMap[55] */
/* ITEM {  824u,   147u, 1u } afrMap[56] */
/* ITEM {  825u,   147u, 1u } afrMap[57] */
/* ITEM {  826u,   147u, 1u } afrMap[58] */
/* ITEM {  827u,   147u, 1u } afrMap[59] */
/* ITEM {  828u,   147u, 1u } afrMap[60] */
/* ITEM {  829u,   147u, 1u } afrMap[61] */
/* ITEM {  830u,   147u, 1u } afrMap[62] */
/* ITEM {  831u,   147u, 1u } afrMap[63] */
/* ITEM {  832u,   147u, 1u } afrMap[64] */
/* ITEM {  833u,   147u, 1u } afrMap[65] */
/* ITEM {  834u,   147u, 1u } afrMap[66] */
/* ITEM {  835u,   147u, 1u } afrMap[67] */
/* ITEM {  836u,   147u, 1u } afrMap[68] */
/* ITEM {  837u,   147u, 1u } afrMap[69] */
/* ITEM {  838u,   147u, 1u } afrMap[70] */
/* ITEM {  839u,   147u, 1u } afrMap[71] */
/* ITEM {  840u,   147u, 1u } afrMap[72] */
/* ITEM {  841u,   147u, 1u } afrMap[73] */
/* ITEM {  842u,   147u, 1u } afrMap[74] */
/* ITEM {  843u,   147u, 1u } afrMap[75] */
/* ITEM {  844u,   147u, 1u } afrMap[76] */
/* ITEM {  845u,   147u, 1u } afrMap[77] */
/* ITEM {  846u,   147u, 1u } afrMap[78] */
/* ITEM {  847u,   147u, 1u } afrMap[79] */
/* ITEM {  848u,   147u, 1u } afrMap[80] */
/* ITEM {  849u,   147u, 1u } afrMap[81] */
/* ITEM {  850u,   147u, 1u } afrMap[82] */
/* ITEM {  851u,   147u, 1u } afrMap[83] */
/* ITEM {  852u,   147u, 1u } afrMap[84] */
/* ITEM {  853u,   147u, 1u } afrMap[85] */
/* ITEM {  854u,   147u, 1u } afrMap[86] */
/* ITEM {  855u,   147u, 1u } afrMap[87] */
/* ITEM {  856u,   147u, 1u } afrMap[88] */
/* ITEM {  857u,   147u, 1u } afrMap[89] */
/* ITEM {  858u,   147u, 1u } afrMap[90] */
/* ITEM {  859u,   147u, 1u } afrMap[91] */
/* ITEM {  860u,   147u, 1u } afrMap[92] */
/* ITEM {  861u,   147u, 1u } afrMap[93] */
/* ITEM {  862u,   147u, 1u } afrMap[94] */
/* ITEM {  863u,   147u, 1u } afrMap[95] */
/* ITEM {  864u,   147u, 1u } afrMap[96] */
/* ITEM {  865u,   147u, 1u } afrMap[97] */
/* ITEM {  866u,   147u, 1u } afrMap[98] */
/* ITEM {  867u,   147u, 1u } afrMap[99] */
/* ITEM {  868u,   147u, 1u } afrMap[100] */
/* ITEM {  869u,   147u, 1u } afrMap[101] */
/* ITEM {  870u,   147u, 1u } afrMap[102] */
/* ITEM {  871u,   147u, 1u } afrMap[103] */
/* ITEM {  872u,   147u, 1u } afrMap[104] */
/* ITEM {  873u,   147u, 1u } afrMap[105] */
/* ITEM {  874u,   147u, 1u } afrMap[106] */
/* ITEM {  875u,   147u, 1u } afrMap[107] */
/* ITEM {  876u,   147u, 1u } afrMap[108] */
/* ITEM {  877u,   147u, 1u } afrMap[109] */
/* ITEM {  878u,   147u, 1u } afrMap[110] */
/* ITEM {  879u,   147u, 1u } afrMap[111] */
/* ITEM {  880u,   147u, 1u } afrMap[112] */
/* ITEM {  881u,   147u, 1u } afrMap[113] */
/* ITEM {  882u,   147u, 1u } afrMap[114] */
/* ITEM {  883u,   147u, 1u } afrMap[115] */
/* ITEM {  884u,   147u, 1u } afrMap[116] */
/* ITEM {  885u,   147u, 1u } afrMap[117] */
/* ITEM {  886u,   147u, 1u } afrMap[118] */
/* ITEM {  887u,   147u, 1u } afrMap[119] */
/* ITEM {  888u,   147u, 1u } afrMap[120] */
/* ITEM {  889u,   147u, 1u } afrMap[121] */
/* ITEM {  890u,   147u, 1u } afrMap[122] */
/* ITEM {  891u,   147u, 1u } afrMap[123] */
/* ITEM {  892u,   147u, 1u } afrMap[124] */
/* ITEM {  893u,   147u, 1u } afrMap[125] */
/* ITEM {  894u,   147u, 1u } afrMap[126] */
/* ITEM {  895u,   147u, 1u } afrMap[127] */
/* ITEM {  896u,   147u, 1u } afrMap[128] */
/* ITEM {  897u,   147u, 1u } afrMap[129] */
/* ITEM {  898u,   147u, 1u } afrMap[130] */
/* ITEM {  899u,   147u, 1u } afrMap[131] */
/* ITEM {  900u,   147u, 1u } afrMap[132] */
/* ITEM {  901u,   147u, 1u } afrMap[133] */
/* ITEM {  902u,   147u, 1u } afrMap[134] */
/* ITEM {  903u,   147u, 1u } afrMap[135] */
/* ITEM {  904u,   147u, 1u } afrMap[136] */
/* ITEM {  905u,   147u, 1u } afrMap[137] */
/* ITEM {  906u,   147u, 1u } afrMap[138] */
/* ITEM {  907u,   147u, 1u } afrMap[139] */
/* ITEM {  908u,   147u, 1u } afrMap[140] */
/* ITEM {  909u,   147u, 1u } afrMap[141] */
/* ITEM {  910u,   147u, 1u } afrMap[142] */
/* ITEM {  911u,   147u, 1u } afrMap[143] */
/* ITEM {  912u,   147u, 1u } afrMap[144] */
/* ITEM {  913u,   147u, 1u } afrMap[145] */
/* ITEM {  914u,   147u, 1u } afrMap[146] */
/* ITEM {  915u,   147u, 1u } afrMap[147] */
/* ITEM {  916u,   147u, 1u } afrMap[148] */
/* ITEM {  917u,   147u, 1u } afrMap[149] */
/* ITEM {  918u,   147u, 1u } afrMap[150] */
/* ITEM {  919u,   147u, 1u } afrMap[151] */
/* ITEM {  920u,   147u, 1u } afrMap[152] */
/* ITEM {  921u,   147u, 1u } afrMap[153] */
/* ITEM {  922u,   147u, 1u } afrMap[154] */
/* ITEM {  923u,   147u, 1u } afrMap[155] */
/* ITEM {  924u,   147u, 1u } afrMap[156] */
/* ITEM {  925u,   147u, 1u } afrMap[157] */
/* ITEM {  926u,   147u, 1u } afrMap[158] */
/* ITEM {  927u,   147u, 1u } afrMap[159] */
/* ITEM {  928u,   147u, 1u } afrMap[160] */
/* ITEM {  929u,   147u, 1u } afrMap[161] */
/* ITEM {  930u,   147u, 1u } afrMap[162] */
/* ITEM {  931u,   147u, 1u } afrMap[163] */
/* ITEM {  932u,   147u, 1u } afrMap[164] */
/* ITEM {  933u,   147u, 1u } afrMap[165] */
/* ITEM {  934u,   147u, 1u } afrMap[166] */
/* ITEM {  935u,   147u, 1u } afrMap[167] */
/* ITEM {  936u,   147u, 1u } afrMap[168] */
/* ITEM {  937u,   147u, 1u } afrMap[169] */
/* ITEM {  938u,   147u, 1u } afrMap[170] */
/* ITEM {  939u,   147u, 1u } afrMap[171] */
/* ITEM {  940u,   147u, 1u } afrMap[172] */
/* ITEM {  941u,   147u, 1u } afrMap[173] */
/* ITEM {  942u,   147u, 1u } afrMap[174] */
/* ITEM {  943u,   147u, 1u } afrMap[175] */
/* ITEM {  944u,   147u, 1u } afrMap[176] */
/* ITEM {  945u,   147u, 1u } afrMap[177] */
/* ITEM {  946u,   147u, 1u } afrMap[178] */
/* ITEM {  947u,   147u, 1u } afrMap[179] */
/* ITEM {  948u,   147u, 1u } afrMap[180] */
/* ITEM {  949u,   147u, 1u } afrMap[181] */
/* ITEM {  950u,   147u, 1u } afrMap[182] */
/* ITEM {  951u,   147u, 1u } afrMap[183] */
/* ITEM {  952u,   147u, 1u } afrMap[184] */
/* ITEM {  953u,   147u, 1u } afrMap[185] */
/* ITEM {  954u,   147u, 1u } afrMap[186] */
/* ITEM {  955u,   147u, 1u } afrMap[187] */
/* ITEM {  956u,   147u, 1u } afrMap[188] */
/* ITEM {  957u,   147u, 1u } afrMap[189] */
/* ITEM {  958u,   147u, 1u } afrMap[190] */
/* ITEM {  959u,   147u, 1u } afrMap[191] */
/* ITEM {  960u,   147u, 1u } afrMap[192] */
/* ITEM {  961u,   147u, 1u } afrMap[193] */
/* ITEM {  962u,   147u, 1u } afrMap[194] */
/* ITEM {  963u,   147u, 1u } afrMap[195] */
/* ITEM {  964u,   147u, 1u } afrMap[196] */
/* ITEM {  965u,   147u, 1u } afrMap[197] */
/* ITEM {  966u,   147u, 1u } afrMap[198] */
/* ITEM {  967u,   147u, 1u } afrMap[199] */
/* ITEM {  968u,   147u, 1u } afrMap[200] */
/* ITEM {  969u,   147u, 1u } afrMap[201] */
/* ITEM {  970u,   147u, 1u } afrMap[202] */
/* ITEM {  971u,   147u, 1u } afrMap[203] */
/* ITEM {  972u,   147u, 1u } afrMap[204] */
/* ITEM {  973u,   147u, 1u } afrMap[205] */
/* ITEM {  974u,   147u, 1u } afrMap[206] */
/* ITEM {  975u,   147u, 1u } afrMap[207] */
/* ITEM {  976u,   140u, 1u } afrMap[208] */
/* ITEM {  977u,   140u, 1u } afrMap[209] */
/* ITEM {  978u,   140u, 1u } afrMap[210] */
/* ITEM {  979u,   140u, 1u } afrMap[211] */
/* ITEM {  980u,   129u, 1u } afrMap[212] */
/* ITEM {  981u,   129u, 1u } afrMap[213] */
/* ITEM {  982u,   121u, 1u } afrMap[214] */
/* ITEM {  983u,   121u, 1u } afrMap[215] */
/* ITEM {  984u,   121u, 1u } afrMap[216] */
/* ITEM {  985u,   121u, 1u } afrMap[217] */
/* ITEM {  986u,   121u, 1u } afrMap[218] */
/* ITEM {  987u,   121u, 1u } afrMap[219] */
/* ITEM {  988u,   121u, 1u } afrMap[220] */
/* ITEM {  989u,   121u, 1u } afrMap[221] */
/* ITEM {  990u,   121u, 1u } afrMap[222] */
/* ITEM {  991u,   121u, 1u } afrMap[223] */
/* ITEM {  992u,   140u, 1u } afrMap[224] */
/* ITEM {  993u,   140u, 1u } afrMap[225] */
/* ITEM {  994u,   140u, 1u } afrMap[226] */
/* ITEM {  995u,   140u, 1u } afrMap[227] */
/* ITEM {  996u,   129u, 1u } afrMap[228] */
/* ITEM {  997u,   129u, 1u } afrMap[229] */
/* ITEM {  998u,   121u, 1u } afrMap[230] */
/* ITEM {  999u,   121u, 1u } afrMap[231] */
/* ITEM { 1000u,   121u, 1u } afrMap[232] */
/* ITEM { 1001u,   121u, 1u } afrMap[233] */
/* ITEM { 1002u,   121u, 1u } afrMap[234] */
/* ITEM { 1003u,   121u, 1u } afrMap[235] */
/* ITEM { 1004u,   121u, 1u } afrMap[236] */
/* ITEM { 1005u,   121u, 1u } afrMap[237] */
/* ITEM { 1006u,   121u, 1u } afrMap[238] */
/* ITEM { 1007u,   121u, 1u } afrMap[239] */
/* ITEM { 1008u,   140u, 1u } afrMap[240] */
/* ITEM { 1009u,   140u, 1u } afrMap[241] */
/* ITEM { 1010u,   140u, 1u } afrMap[242] */
/* ITEM { 1011u,   140u, 1u } afrMap[243] */
/* ITEM { 1012u,   129u, 1u } afrMap[244] */
/* ITEM { 1013u,   129u, 1u } afrMap[245] */
/* ITEM { 1014u,   121u, 1u } afrMap[246] */
/* ITEM { 1015u,   121u, 1u } afrMap[247] */
/* ITEM { 1016u,   121u, 1u } afrMap[248] */
/* ITEM { 1017u,   121u, 1u } afrMap[249] */
/* ITEM { 1018u,   121u, 1u } afrMap[250] */
/* ITEM { 1019u,   121u, 1u } afrMap[251] */
/* ITEM { 1020u,   121u, 1u } afrMap[252] */
/* ITEM { 1021u,   121u, 1u } afrMap[253] */
/* ITEM { 1022u,   121u, 1u } afrMap[254] */
/* ITEM { 1023u,   121u, 1u } afrMap[255] */
/* ITEM { 1024u,  9700u, 2u } cltEnrAx[0] */
/* ITEM { 1026u,  9800u, 2u } cltEnrAx[1] */
/* ITEM { 1028u,  9900u, 2u } cltEnrAx[2] */
/* ITEM { 1030u, 10000u, 2u } cltEnrAx[3] */
/* ITEM { 1032u, 10100u, 2u } cltEnrAx[4] */
/* ITEM { 1034u, 10200u, 2u } cltEnrAx[5] */
/* ITEM { 1036u, 10300u, 2u } cltEnrAx[6] */
/* ITEM { 1038u, 10400u, 2u } cltEnrAx[7] */
/* ITEM { 1040u, 10500u, 2u } cltEnrAx[8] */
/* ITEM { 1042u, 10600u, 2u } cltEnrAx[9] */
/* ITEM { 1044u, 10700u, 2u } cltEnrAx[10] */
/* ITEM { 1046u, 10800u, 2u } cltEnrAx[11] */
/* ITEM { 1048u, 10900u, 2u } cltEnrAx[12] */
/* ITEM { 1050u, 11000u, 2u } cltEnrAx[13] */
/* ITEM { 1052u, 11100u, 2u } cltEnrAx[14] */
/* ITEM { 1054u, 11200u, 2u } cltEnrAx[15] */
/* ITEM { 1056u,   170u, 1u } cltEnrVal[0] */
/* ITEM { 1057u,   160u, 1u } cltEnrVal[1] */
/* ITEM { 1058u,   150u, 1u } cltEnrVal[2] */
/* ITEM { 1059u,   140u, 1u } cltEnrVal[3] */
/* ITEM { 1060u,   131u, 1u } cltEnrVal[4] */
/* ITEM { 1061u,   122u, 1u } cltEnrVal[5] */
/* ITEM { 1062u,   116u, 1u } cltEnrVal[6] */
/* ITEM { 1063u,   111u, 1u } cltEnrVal[7] */
/* ITEM { 1064u,   107u, 1u } cltEnrVal[8] */
/* ITEM { 1065u,   104u, 1u } cltEnrVal[9] */
/* ITEM { 1066u,   102u, 1u } cltEnrVal[10] */
/* ITEM { 1067u,   100u, 1u } cltEnrVal[11] */
/* ITEM { 1068u,   100u, 1u } cltEnrVal[12] */
/* ITEM { 1069u,   100u, 1u } cltEnrVal[13] */
/* ITEM { 1070u,   100u, 1u } cltEnrVal[14] */
/* ITEM { 1071u,   100u, 1u } cltEnrVal[15] */
/* ITEM { 2732u,     1u, 1u } transEnable */
/* ITEM { 2736u,    70u, 1u } wwXPct[0] */
/* ITEM { 2737u,    70u, 1u } wwXPct[1] */
/* ITEM { 2738u,    70u, 1u } wwXPct[2] */
/* ITEM { 2739u,    69u, 1u } wwXPct[3] */
/* ITEM { 2740u,    68u, 1u } wwXPct[4] */
/* ITEM { 2741u,    67u, 1u } wwXPct[5] */
/* ITEM { 2742u,    66u, 1u } wwXPct[6] */
/* ITEM { 2743u,    65u, 1u } wwXPct[7] */
/* ITEM { 2744u,    64u, 1u } wwXPct[8] */
/* ITEM { 2745u,    63u, 1u } wwXPct[9] */
/* ITEM { 2746u,    62u, 1u } wwXPct[10] */
/* ITEM { 2747u,    60u, 1u } wwXPct[11] */
/* ITEM { 2748u,    60u, 1u } wwXPct[12] */
/* ITEM { 2749u,    60u, 1u } wwXPct[13] */
/* ITEM { 2750u,    60u, 1u } wwXPct[14] */
/* ITEM { 2751u,    60u, 1u } wwXPct[15] */
/* ITEM { 2752u,   100u, 1u } wwTau[0] */
/* ITEM { 2753u,    85u, 1u } wwTau[1] */
/* ITEM { 2754u,    70u, 1u } wwTau[2] */
/* ITEM { 2755u,    60u, 1u } wwTau[3] */
/* ITEM { 2756u,    50u, 1u } wwTau[4] */
/* ITEM { 2757u,    40u, 1u } wwTau[5] */
/* ITEM { 2758u,    32u, 1u } wwTau[6] */
/* ITEM { 2759u,    26u, 1u } wwTau[7] */
/* ITEM { 2760u,    22u, 1u } wwTau[8] */
/* ITEM { 2761u,    19u, 1u } wwTau[9] */
/* ITEM { 2762u,    17u, 1u } wwTau[10] */
/* ITEM { 2763u,    15u, 1u } wwTau[11] */
/* ITEM { 2764u,    15u, 1u } wwTau[12] */
/* ITEM { 2765u,    15u, 1u } wwTau[13] */
/* ITEM { 2766u,    15u, 1u } wwTau[14] */
/* ITEM { 2767u,    15u, 1u } wwTau[15] */
/* ITEM { 2768u,    60u, 1u } asPct[0] */
/* ITEM { 2769u,    50u, 1u } asPct[1] */
/* ITEM { 2770u,    42u, 1u } asPct[2] */
/* ITEM { 2771u,    35u, 1u } asPct[3] */
/* ITEM { 2772u,    28u, 1u } asPct[4] */
/* ITEM { 2773u,    22u, 1u } asPct[5] */
/* ITEM { 2774u,    18u, 1u } asPct[6] */
/* ITEM { 2775u,    14u, 1u } asPct[7] */
/* ITEM { 2776u,    11u, 1u } asPct[8] */
/* ITEM { 2777u,     9u, 1u } asPct[9] */
/* ITEM { 2778u,     7u, 1u } asPct[10] */
/* ITEM { 2779u,     5u, 1u } asPct[11] */
/* ITEM { 2780u,     4u, 1u } asPct[12] */
/* ITEM { 2781u,     4u, 1u } asPct[13] */
/* ITEM { 2782u,     4u, 1u } asPct[14] */
/* ITEM { 2783u,     4u, 1u } asPct[15] */
/* ITEM { 2734u,  5000u, 2u } asDecayMs */
/* ITEM { 2784u,     0u, 2u } ignCltCorr[0] */
/* ITEM { 2786u,     0u, 2u } ignCltCorr[1] */
/* ITEM { 2788u,     0u, 2u } ignCltCorr[2] */
/* ITEM { 2790u,     0u, 2u } ignCltCorr[3] */
/* ITEM { 2792u,     0u, 2u } ignCltCorr[4] */
/* ITEM { 2794u,     0u, 2u } ignCltCorr[5] */
/* ITEM { 2796u,     0u, 2u } ignCltCorr[6] */
/* ITEM { 2798u,     0u, 2u } ignCltCorr[7] */
/* ITEM { 2800u,     0u, 2u } ignCltCorr[8] */
/* ITEM { 2802u,     0u, 2u } ignCltCorr[9] */
/* ITEM { 2804u,     0u, 2u } ignCltCorr[10] */
/* ITEM { 2806u,     0u, 2u } ignCltCorr[11] */
/* ITEM { 2808u,     0u, 2u } ignCltCorr[12] */
/* ITEM { 2810u,     0u, 2u } ignCltCorr[13] */
/* ITEM { 2812u,     0u, 2u } ignCltCorr[14] */
/* ITEM { 2814u,     0u, 2u } ignCltCorr[15] */
/* ITEM { 2816u,  9800u, 2u } ignIatAx[0] */
/* ITEM { 2818u, 10000u, 2u } ignIatAx[1] */
/* ITEM { 2820u, 10200u, 2u } ignIatAx[2] */
/* ITEM { 2822u, 10400u, 2u } ignIatAx[3] */
/* ITEM { 2824u, 10600u, 2u } ignIatAx[4] */
/* ITEM { 2826u, 10800u, 2u } ignIatAx[5] */
/* ITEM { 2828u, 11000u, 2u } ignIatAx[6] */
/* ITEM { 2830u, 11200u, 2u } ignIatAx[7] */
/* ITEM { 2832u,     0u, 2u } ignIatCorr[0] */
/* ITEM { 2834u,     0u, 2u } ignIatCorr[1] */
/* ITEM { 2836u,     0u, 2u } ignIatCorr[2] */
/* ITEM { 2838u,     0u, 2u } ignIatCorr[3] */
/* ITEM { 2840u,     0u, 2u } ignIatCorr[4] */
/* ITEM { 2842u,     0u, 2u } ignIatCorr[5] */
/* ITEM { 2844u,     0u, 2u } ignIatCorr[6] */
/* ITEM { 2846u,     0u, 2u } ignIatCorr[7] */
/* ITEM { 2848u,     1u, 1u } idleTimingEnable */
/* ITEM { 2850u,   100u, 2u } idleTimingKp */
/* ITEM { 2852u, 65436u, 2u } idleTimingMinX10 = -100 */
/* ITEM { 2854u,   100u, 2u } idleTimingMaxX10 */
/* ITEM { 2856u,  1000u, 2u } idleTimingSoftMs */
/* ITEM { 2858u,    15u, 2u } idleDashX10 */
/* ITEM { 2860u,  1000u, 2u } idleDashHoldMs */
/* ITEM { 2862u,  1500u, 2u } idleDashDecayMs */
/* ITEM { 2716u,  3000u, 2u } etbLimpRpm */
/* ITEM { 2592u,    37u, 1u } pinTacho */
/* ITEM { 2865u,    47u, 1u } pinMil */
/* ITEM { 2864u,     1u, 1u } celEnable */
/* ITEM { 2866u,     1u, 1u } celTestEnable */
/* ITEM { 2868u,  3000u, 2u } celTestOnMs */
/* ITEM { 2870u,  1000u, 2u } celTestGapMs */
/* ITEM { 2976u,     0u, 1u } vvtMode[0] */
/* ITEM { 2977u,     0u, 1u } vvtMode[1] */
/* ITEM { 2594u,   115u, 1u } pinCam1Sol */
/* ITEM { 2980u,   250u, 2u } vvtFreqHz */
/* ITEM { 2872u,     0u, 1u } knockMode */
/* ITEM { 2975u,   100u, 1u } knockDiagN */
/* ITEM { 2974u,    48u, 1u } knockSafeQ */
/* ITEM { 2973u,    51u, 1u } knockMaxQ */
/* ITEM { 2972u,    12u, 1u } knockStepQ */
/* ITEM { 2971u,     0u, 1u } knockStopN */
/* ITEM { 2970u,    20u, 1u } knockLearn */
/* ITEM { 2968u,  1000u, 2u } knockRefMax */
/* ITEM { 2966u,     5u, 2u } knockRefMin */
/* ITEM { 2964u,  1500u, 2u } knockDiagRpm */
/* ITEM { 2962u,  1000u, 2u } knockReapplyMs */
/* ITEM { 2960u,   204u, 2u } knockRefInit */
/* ITEM { 2958u, 10390u, 2u } knockCltMin */
/* ITEM { 2956u,   400u, 2u } knockRpmMin */
/* ITEM { 2955u,    31u, 1u } knockLoadMin */
/* ITEM { 2954u,     4u, 1u } knockTpDyn */
/* ITEM { 2953u,    16u, 1u } knockTp */
/* ITEM { 2952u,    18u, 1u } knockKefDyn */
/* ITEM { 2946u,    50u, 1u } knockKef[0] */
/* ITEM { 2947u,    50u, 1u } knockKef[1] */
/* ITEM { 2948u,    46u, 1u } knockKef[2] */
/* ITEM { 2949u,    40u, 1u } knockKef[3] */
/* ITEM { 2950u,    36u, 1u } knockKef[4] */
/* ITEM { 2951u,    34u, 1u } knockKef[5] */
/* ITEM { 2938u,    20u, 1u } knockKefRpm[0] */
/* ITEM { 2939u,    40u, 1u } knockKefRpm[1] */
/* ITEM { 2940u,    60u, 1u } knockKefRpm[2] */
/* ITEM { 2941u,    80u, 1u } knockKefRpm[3] */
/* ITEM { 2942u,   100u, 1u } knockKefRpm[4] */
/* ITEM { 2943u,   120u, 1u } knockKefRpm[5] */
/* ITEM { 2926u,    36u, 1u } knockWinLen[0] */
/* ITEM { 2927u,    36u, 1u } knockWinLen[1] */
/* ITEM { 2928u,    37u, 1u } knockWinLen[2] */
/* ITEM { 2929u,    44u, 1u } knockWinLen[3] */
/* ITEM { 2930u,    48u, 1u } knockWinLen[4] */
/* ITEM { 2931u,    53u, 1u } knockWinLen[5] */
/* ITEM { 2932u,    55u, 1u } knockWinLen[6] */
/* ITEM { 2933u,    55u, 1u } knockWinLen[7] */
/* ITEM { 2894u,    16u, 1u } knockWinStart[0] */
/* ITEM { 2895u,    26u, 1u } knockWinStart[1] */
/* ITEM { 2896u,    22u, 1u } knockWinStart[2] */
/* ITEM { 2897u,    23u, 1u } knockWinStart[3] */
/* ITEM { 2898u,    26u, 1u } knockWinStart[4] */
/* ITEM { 2899u,    27u, 1u } knockWinStart[5] */
/* ITEM { 2900u,    24u, 1u } knockWinStart[6] */
/* ITEM { 2901u,    24u, 1u } knockWinStart[7] */
/* ITEM { 2902u,    16u, 1u } knockWinStart[8] */
/* ITEM { 2903u,    26u, 1u } knockWinStart[9] */
/* ITEM { 2904u,    22u, 1u } knockWinStart[10] */
/* ITEM { 2905u,    23u, 1u } knockWinStart[11] */
/* ITEM { 2906u,    26u, 1u } knockWinStart[12] */
/* ITEM { 2907u,    27u, 1u } knockWinStart[13] */
/* ITEM { 2908u,    24u, 1u } knockWinStart[14] */
/* ITEM { 2909u,    24u, 1u } knockWinStart[15] */
/* ITEM { 2910u,    16u, 1u } knockWinStart[16] */
/* ITEM { 2911u,    26u, 1u } knockWinStart[17] */
/* ITEM { 2912u,    22u, 1u } knockWinStart[18] */
/* ITEM { 2913u,    23u, 1u } knockWinStart[19] */
/* ITEM { 2914u,    26u, 1u } knockWinStart[20] */
/* ITEM { 2915u,    27u, 1u } knockWinStart[21] */
/* ITEM { 2916u,    24u, 1u } knockWinStart[22] */
/* ITEM { 2917u,    24u, 1u } knockWinStart[23] */
/* ITEM { 2918u,    16u, 1u } knockWinStart[24] */
/* ITEM { 2919u,    26u, 1u } knockWinStart[25] */
/* ITEM { 2920u,    22u, 1u } knockWinStart[26] */
/* ITEM { 2921u,    23u, 1u } knockWinStart[27] */
/* ITEM { 2922u,    26u, 1u } knockWinStart[28] */
/* ITEM { 2923u,    27u, 1u } knockWinStart[29] */
/* ITEM { 2924u,    24u, 1u } knockWinStart[30] */
/* ITEM { 2925u,    24u, 1u } knockWinStart[31] */
/* ITEM { 2934u,    25u, 1u } knockWinLoadAx[0] */
/* ITEM { 2935u,    38u, 1u } knockWinLoadAx[1] */
/* ITEM { 2936u,    50u, 1u } knockWinLoadAx[2] */
/* ITEM { 2937u,    65u, 1u } knockWinLoadAx[3] */
/* ITEM { 2886u,    16u, 1u } knockRpmAx[0] */
/* ITEM { 2887u,    32u, 1u } knockRpmAx[1] */
/* ITEM { 2888u,    48u, 1u } knockRpmAx[2] */
/* ITEM { 2889u,    64u, 1u } knockRpmAx[3] */
/* ITEM { 2890u,    80u, 1u } knockRpmAx[4] */
/* ITEM { 2891u,    96u, 1u } knockRpmAx[5] */
/* ITEM { 2892u,   112u, 1u } knockRpmAx[6] */
/* ITEM { 2893u,   128u, 1u } knockRpmAx[7] */
/* ITEM { 2878u,     1u, 1u } knockSensor[0] */
/* ITEM { 2879u,     1u, 1u } knockSensor[1] */
/* ITEM { 2880u,     0u, 1u } knockSensor[2] */
/* ITEM { 2881u,     0u, 1u } knockSensor[3] */
/* ITEM { 2882u,     0u, 1u } knockSensor[4] */
/* ITEM { 2883u,     0u, 1u } knockSensor[5] */
/* ITEM { 2884u,     0u, 1u } knockSensor[6] */
/* ITEM { 2885u,     0u, 1u } knockSensor[7] */
/* ITEM { 2874u,     2u, 1u } knockGain[0] */
/* ITEM { 2875u,     2u, 1u } knockGain[1] */
/* ITEM { 2876u,     2u, 1u } knockGain[2] */
/* ITEM { 2877u,     2u, 1u } knockGain[3] */
/* ITEM { 2873u,     7u, 1u } knockBand */
/* ITEM { 1626u,   500u, 2u } pedalRpmAx[0] */
/* ITEM { 1628u,   950u, 2u } pedalRpmAx[1] */
/* ITEM { 1630u,  1400u, 2u } pedalRpmAx[2] */
/* ITEM { 1632u,  1850u, 2u } pedalRpmAx[3] */
/* ITEM { 1634u,  2300u, 2u } pedalRpmAx[4] */
/* ITEM { 1636u,  2750u, 2u } pedalRpmAx[5] */
/* ITEM { 1638u,  3200u, 2u } pedalRpmAx[6] */
/* ITEM { 1640u,  3650u, 2u } pedalRpmAx[7] */
/* ITEM { 1642u,  4100u, 2u } pedalRpmAx[8] */
/* ITEM { 1644u,  4550u, 2u } pedalRpmAx[9] */
/* ITEM { 1646u,  5000u, 2u } pedalRpmAx[10] */
/* ITEM { 1648u,  5450u, 2u } pedalRpmAx[11] */
/* ITEM { 1650u,  5900u, 2u } pedalRpmAx[12] */
/* ITEM { 1652u,  6350u, 2u } pedalRpmAx[13] */
/* ITEM { 1654u,  6800u, 2u } pedalRpmAx[14] */
/* ITEM { 1656u,  7250u, 2u } pedalRpmAx[15] */
/* ITEM { 1658u,     0u, 2u } pedalAx[0] */
/* ITEM { 1660u,    50u, 2u } pedalAx[1] */
/* ITEM { 1662u,   100u, 2u } pedalAx[2] */
/* ITEM { 1664u,   150u, 2u } pedalAx[3] */
/* ITEM { 1666u,   200u, 2u } pedalAx[4] */
/* ITEM { 1668u,   250u, 2u } pedalAx[5] */
/* ITEM { 1670u,   300u, 2u } pedalAx[6] */
/* ITEM { 1672u,   400u, 2u } pedalAx[7] */
/* ITEM { 1674u,   500u, 2u } pedalAx[8] */
/* ITEM { 1676u,   600u, 2u } pedalAx[9] */
/* ITEM { 1678u,   700u, 2u } pedalAx[10] */
/* ITEM { 1680u,   800u, 2u } pedalAx[11] */
/* ITEM { 1682u,   850u, 2u } pedalAx[12] */
/* ITEM { 1684u,   900u, 2u } pedalAx[13] */
/* ITEM { 1686u,   950u, 2u } pedalAx[14] */
/* ITEM { 1688u,  1000u, 2u } pedalAx[15] */
/* ITEM { 1370u,     0u, 1u } pedalMap[0] */
/* ITEM { 1371u,     0u, 1u } pedalMap[1] */
/* ITEM { 1372u,     0u, 1u } pedalMap[2] */
/* ITEM { 1373u,     0u, 1u } pedalMap[3] */
/* ITEM { 1374u,     0u, 1u } pedalMap[4] */
/* ITEM { 1375u,     0u, 1u } pedalMap[5] */
/* ITEM { 1376u,     0u, 1u } pedalMap[6] */
/* ITEM { 1377u,     0u, 1u } pedalMap[7] */
/* ITEM { 1378u,     0u, 1u } pedalMap[8] */
/* ITEM { 1379u,     0u, 1u } pedalMap[9] */
/* ITEM { 1380u,     0u, 1u } pedalMap[10] */
/* ITEM { 1381u,     0u, 1u } pedalMap[11] */
/* ITEM { 1382u,     0u, 1u } pedalMap[12] */
/* ITEM { 1383u,     0u, 1u } pedalMap[13] */
/* ITEM { 1384u,     0u, 1u } pedalMap[14] */
/* ITEM { 1385u,     0u, 1u } pedalMap[15] */
/* ITEM { 1386u,    12u, 1u } pedalMap[16] */
/* ITEM { 1387u,    12u, 1u } pedalMap[17] */
/* ITEM { 1388u,    12u, 1u } pedalMap[18] */
/* ITEM { 1389u,    12u, 1u } pedalMap[19] */
/* ITEM { 1390u,    12u, 1u } pedalMap[20] */
/* ITEM { 1391u,    12u, 1u } pedalMap[21] */
/* ITEM { 1392u,    12u, 1u } pedalMap[22] */
/* ITEM { 1393u,    12u, 1u } pedalMap[23] */
/* ITEM { 1394u,    12u, 1u } pedalMap[24] */
/* ITEM { 1395u,    12u, 1u } pedalMap[25] */
/* ITEM { 1396u,    12u, 1u } pedalMap[26] */
/* ITEM { 1397u,    12u, 1u } pedalMap[27] */
/* ITEM { 1398u,    12u, 1u } pedalMap[28] */
/* ITEM { 1399u,    12u, 1u } pedalMap[29] */
/* ITEM { 1400u,    12u, 1u } pedalMap[30] */
/* ITEM { 1401u,    12u, 1u } pedalMap[31] */
/* ITEM { 1402u,    16u, 1u } pedalMap[32] */
/* ITEM { 1403u,    16u, 1u } pedalMap[33] */
/* ITEM { 1404u,    16u, 1u } pedalMap[34] */
/* ITEM { 1405u,    16u, 1u } pedalMap[35] */
/* ITEM { 1406u,    16u, 1u } pedalMap[36] */
/* ITEM { 1407u,    16u, 1u } pedalMap[37] */
/* ITEM { 1408u,    16u, 1u } pedalMap[38] */
/* ITEM { 1409u,    16u, 1u } pedalMap[39] */
/* ITEM { 1410u,    16u, 1u } pedalMap[40] */
/* ITEM { 1411u,    16u, 1u } pedalMap[41] */
/* ITEM { 1412u,    16u, 1u } pedalMap[42] */
/* ITEM { 1413u,    16u, 1u } pedalMap[43] */
/* ITEM { 1414u,    16u, 1u } pedalMap[44] */
/* ITEM { 1415u,    16u, 1u } pedalMap[45] */
/* ITEM { 1416u,    16u, 1u } pedalMap[46] */
/* ITEM { 1417u,    16u, 1u } pedalMap[47] */
/* ITEM { 1418u,    21u, 1u } pedalMap[48] */
/* ITEM { 1419u,    21u, 1u } pedalMap[49] */
/* ITEM { 1420u,    21u, 1u } pedalMap[50] */
/* ITEM { 1421u,    21u, 1u } pedalMap[51] */
/* ITEM { 1422u,    21u, 1u } pedalMap[52] */
/* ITEM { 1423u,    21u, 1u } pedalMap[53] */
/* ITEM { 1424u,    21u, 1u } pedalMap[54] */
/* ITEM { 1425u,    21u, 1u } pedalMap[55] */
/* ITEM { 1426u,    21u, 1u } pedalMap[56] */
/* ITEM { 1427u,    21u, 1u } pedalMap[57] */
/* ITEM { 1428u,    21u, 1u } pedalMap[58] */
/* ITEM { 1429u,    21u, 1u } pedalMap[59] */
/* ITEM { 1430u,    21u, 1u } pedalMap[60] */
/* ITEM { 1431u,    21u, 1u } pedalMap[61] */
/* ITEM { 1432u,    21u, 1u } pedalMap[62] */
/* ITEM { 1433u,    21u, 1u } pedalMap[63] */
/* ITEM { 1434u,    27u, 1u } pedalMap[64] */
/* ITEM { 1435u,    27u, 1u } pedalMap[65] */
/* ITEM { 1436u,    27u, 1u } pedalMap[66] */
/* ITEM { 1437u,    27u, 1u } pedalMap[67] */
/* ITEM { 1438u,    27u, 1u } pedalMap[68] */
/* ITEM { 1439u,    27u, 1u } pedalMap[69] */
/* ITEM { 1440u,    27u, 1u } pedalMap[70] */
/* ITEM { 1441u,    27u, 1u } pedalMap[71] */
/* ITEM { 1442u,    27u, 1u } pedalMap[72] */
/* ITEM { 1443u,    27u, 1u } pedalMap[73] */
/* ITEM { 1444u,    27u, 1u } pedalMap[74] */
/* ITEM { 1445u,    27u, 1u } pedalMap[75] */
/* ITEM { 1446u,    27u, 1u } pedalMap[76] */
/* ITEM { 1447u,    27u, 1u } pedalMap[77] */
/* ITEM { 1448u,    27u, 1u } pedalMap[78] */
/* ITEM { 1449u,    27u, 1u } pedalMap[79] */
/* ITEM { 1450u,    33u, 1u } pedalMap[80] */
/* ITEM { 1451u,    33u, 1u } pedalMap[81] */
/* ITEM { 1452u,    33u, 1u } pedalMap[82] */
/* ITEM { 1453u,    33u, 1u } pedalMap[83] */
/* ITEM { 1454u,    33u, 1u } pedalMap[84] */
/* ITEM { 1455u,    33u, 1u } pedalMap[85] */
/* ITEM { 1456u,    33u, 1u } pedalMap[86] */
/* ITEM { 1457u,    33u, 1u } pedalMap[87] */
/* ITEM { 1458u,    33u, 1u } pedalMap[88] */
/* ITEM { 1459u,    33u, 1u } pedalMap[89] */
/* ITEM { 1460u,    33u, 1u } pedalMap[90] */
/* ITEM { 1461u,    33u, 1u } pedalMap[91] */
/* ITEM { 1462u,    33u, 1u } pedalMap[92] */
/* ITEM { 1463u,    33u, 1u } pedalMap[93] */
/* ITEM { 1464u,    33u, 1u } pedalMap[94] */
/* ITEM { 1465u,    33u, 1u } pedalMap[95] */
/* ITEM { 1466u,    40u, 1u } pedalMap[96] */
/* ITEM { 1467u,    40u, 1u } pedalMap[97] */
/* ITEM { 1468u,    40u, 1u } pedalMap[98] */
/* ITEM { 1469u,    40u, 1u } pedalMap[99] */
/* ITEM { 1470u,    40u, 1u } pedalMap[100] */
/* ITEM { 1471u,    40u, 1u } pedalMap[101] */
/* ITEM { 1472u,    40u, 1u } pedalMap[102] */
/* ITEM { 1473u,    40u, 1u } pedalMap[103] */
/* ITEM { 1474u,    40u, 1u } pedalMap[104] */
/* ITEM { 1475u,    40u, 1u } pedalMap[105] */
/* ITEM { 1476u,    40u, 1u } pedalMap[106] */
/* ITEM { 1477u,    40u, 1u } pedalMap[107] */
/* ITEM { 1478u,    40u, 1u } pedalMap[108] */
/* ITEM { 1479u,    40u, 1u } pedalMap[109] */
/* ITEM { 1480u,    40u, 1u } pedalMap[110] */
/* ITEM { 1481u,    40u, 1u } pedalMap[111] */
/* ITEM { 1482u,    56u, 1u } pedalMap[112] */
/* ITEM { 1483u,    56u, 1u } pedalMap[113] */
/* ITEM { 1484u,    56u, 1u } pedalMap[114] */
/* ITEM { 1485u,    56u, 1u } pedalMap[115] */
/* ITEM { 1486u,    56u, 1u } pedalMap[116] */
/* ITEM { 1487u,    56u, 1u } pedalMap[117] */
/* ITEM { 1488u,    56u, 1u } pedalMap[118] */
/* ITEM { 1489u,    56u, 1u } pedalMap[119] */
/* ITEM { 1490u,    56u, 1u } pedalMap[120] */
/* ITEM { 1491u,    56u, 1u } pedalMap[121] */
/* ITEM { 1492u,    56u, 1u } pedalMap[122] */
/* ITEM { 1493u,    56u, 1u } pedalMap[123] */
/* ITEM { 1494u,    56u, 1u } pedalMap[124] */
/* ITEM { 1495u,    56u, 1u } pedalMap[125] */
/* ITEM { 1496u,    56u, 1u } pedalMap[126] */
/* ITEM { 1497u,    56u, 1u } pedalMap[127] */
/* ITEM { 1498u,    74u, 1u } pedalMap[128] */
/* ITEM { 1499u,    74u, 1u } pedalMap[129] */
/* ITEM { 1500u,    74u, 1u } pedalMap[130] */
/* ITEM { 1501u,    74u, 1u } pedalMap[131] */
/* ITEM { 1502u,    74u, 1u } pedalMap[132] */
/* ITEM { 1503u,    74u, 1u } pedalMap[133] */
/* ITEM { 1504u,    74u, 1u } pedalMap[134] */
/* ITEM { 1505u,    74u, 1u } pedalMap[135] */
/* ITEM { 1506u,    74u, 1u } pedalMap[136] */
/* ITEM { 1507u,    74u, 1u } pedalMap[137] */
/* ITEM { 1508u,    74u, 1u } pedalMap[138] */
/* ITEM { 1509u,    74u, 1u } pedalMap[139] */
/* ITEM { 1510u,    74u, 1u } pedalMap[140] */
/* ITEM { 1511u,    74u, 1u } pedalMap[141] */
/* ITEM { 1512u,    74u, 1u } pedalMap[142] */
/* ITEM { 1513u,    74u, 1u } pedalMap[143] */
/* ITEM { 1514u,    94u, 1u } pedalMap[144] */
/* ITEM { 1515u,    94u, 1u } pedalMap[145] */
/* ITEM { 1516u,    94u, 1u } pedalMap[146] */
/* ITEM { 1517u,    94u, 1u } pedalMap[147] */
/* ITEM { 1518u,    94u, 1u } pedalMap[148] */
/* ITEM { 1519u,    94u, 1u } pedalMap[149] */
/* ITEM { 1520u,    94u, 1u } pedalMap[150] */
/* ITEM { 1521u,    94u, 1u } pedalMap[151] */
/* ITEM { 1522u,    94u, 1u } pedalMap[152] */
/* ITEM { 1523u,    94u, 1u } pedalMap[153] */
/* ITEM { 1524u,    94u, 1u } pedalMap[154] */
/* ITEM { 1525u,    94u, 1u } pedalMap[155] */
/* ITEM { 1526u,    94u, 1u } pedalMap[156] */
/* ITEM { 1527u,    94u, 1u } pedalMap[157] */
/* ITEM { 1528u,    94u, 1u } pedalMap[158] */
/* ITEM { 1529u,    94u, 1u } pedalMap[159] */
/* ITEM { 1530u,   116u, 1u } pedalMap[160] */
/* ITEM { 1531u,   116u, 1u } pedalMap[161] */
/* ITEM { 1532u,   116u, 1u } pedalMap[162] */
/* ITEM { 1533u,   116u, 1u } pedalMap[163] */
/* ITEM { 1534u,   116u, 1u } pedalMap[164] */
/* ITEM { 1535u,   116u, 1u } pedalMap[165] */
/* ITEM { 1536u,   116u, 1u } pedalMap[166] */
/* ITEM { 1537u,   116u, 1u } pedalMap[167] */
/* ITEM { 1538u,   116u, 1u } pedalMap[168] */
/* ITEM { 1539u,   116u, 1u } pedalMap[169] */
/* ITEM { 1540u,   116u, 1u } pedalMap[170] */
/* ITEM { 1541u,   116u, 1u } pedalMap[171] */
/* ITEM { 1542u,   116u, 1u } pedalMap[172] */
/* ITEM { 1543u,   116u, 1u } pedalMap[173] */
/* ITEM { 1544u,   116u, 1u } pedalMap[174] */
/* ITEM { 1545u,   116u, 1u } pedalMap[175] */
/* ITEM { 1546u,   140u, 1u } pedalMap[176] */
/* ITEM { 1547u,   140u, 1u } pedalMap[177] */
/* ITEM { 1548u,   140u, 1u } pedalMap[178] */
/* ITEM { 1549u,   140u, 1u } pedalMap[179] */
/* ITEM { 1550u,   140u, 1u } pedalMap[180] */
/* ITEM { 1551u,   140u, 1u } pedalMap[181] */
/* ITEM { 1552u,   140u, 1u } pedalMap[182] */
/* ITEM { 1553u,   140u, 1u } pedalMap[183] */
/* ITEM { 1554u,   140u, 1u } pedalMap[184] */
/* ITEM { 1555u,   140u, 1u } pedalMap[185] */
/* ITEM { 1556u,   140u, 1u } pedalMap[186] */
/* ITEM { 1557u,   140u, 1u } pedalMap[187] */
/* ITEM { 1558u,   140u, 1u } pedalMap[188] */
/* ITEM { 1559u,   140u, 1u } pedalMap[189] */
/* ITEM { 1560u,   140u, 1u } pedalMap[190] */
/* ITEM { 1561u,   140u, 1u } pedalMap[191] */
/* ITEM { 1562u,   153u, 1u } pedalMap[192] */
/* ITEM { 1563u,   153u, 1u } pedalMap[193] */
/* ITEM { 1564u,   153u, 1u } pedalMap[194] */
/* ITEM { 1565u,   153u, 1u } pedalMap[195] */
/* ITEM { 1566u,   153u, 1u } pedalMap[196] */
/* ITEM { 1567u,   153u, 1u } pedalMap[197] */
/* ITEM { 1568u,   153u, 1u } pedalMap[198] */
/* ITEM { 1569u,   153u, 1u } pedalMap[199] */
/* ITEM { 1570u,   153u, 1u } pedalMap[200] */
/* ITEM { 1571u,   153u, 1u } pedalMap[201] */
/* ITEM { 1572u,   153u, 1u } pedalMap[202] */
/* ITEM { 1573u,   153u, 1u } pedalMap[203] */
/* ITEM { 1574u,   153u, 1u } pedalMap[204] */
/* ITEM { 1575u,   153u, 1u } pedalMap[205] */
/* ITEM { 1576u,   153u, 1u } pedalMap[206] */
/* ITEM { 1577u,   153u, 1u } pedalMap[207] */
/* ITEM { 1578u,   167u, 1u } pedalMap[208] */
/* ITEM { 1579u,   167u, 1u } pedalMap[209] */
/* ITEM { 1580u,   167u, 1u } pedalMap[210] */
/* ITEM { 1581u,   167u, 1u } pedalMap[211] */
/* ITEM { 1582u,   167u, 1u } pedalMap[212] */
/* ITEM { 1583u,   167u, 1u } pedalMap[213] */
/* ITEM { 1584u,   167u, 1u } pedalMap[214] */
/* ITEM { 1585u,   167u, 1u } pedalMap[215] */
/* ITEM { 1586u,   167u, 1u } pedalMap[216] */
/* ITEM { 1587u,   167u, 1u } pedalMap[217] */
/* ITEM { 1588u,   167u, 1u } pedalMap[218] */
/* ITEM { 1589u,   167u, 1u } pedalMap[219] */
/* ITEM { 1590u,   167u, 1u } pedalMap[220] */
/* ITEM { 1591u,   167u, 1u } pedalMap[221] */
/* ITEM { 1592u,   167u, 1u } pedalMap[222] */
/* ITEM { 1593u,   167u, 1u } pedalMap[223] */
/* ITEM { 1594u,   183u, 1u } pedalMap[224] */
/* ITEM { 1595u,   183u, 1u } pedalMap[225] */
/* ITEM { 1596u,   183u, 1u } pedalMap[226] */
/* ITEM { 1597u,   183u, 1u } pedalMap[227] */
/* ITEM { 1598u,   183u, 1u } pedalMap[228] */
/* ITEM { 1599u,   183u, 1u } pedalMap[229] */
/* ITEM { 1600u,   183u, 1u } pedalMap[230] */
/* ITEM { 1601u,   183u, 1u } pedalMap[231] */
/* ITEM { 1602u,   183u, 1u } pedalMap[232] */
/* ITEM { 1603u,   183u, 1u } pedalMap[233] */
/* ITEM { 1604u,   183u, 1u } pedalMap[234] */
/* ITEM { 1605u,   183u, 1u } pedalMap[235] */
/* ITEM { 1606u,   183u, 1u } pedalMap[236] */
/* ITEM { 1607u,   183u, 1u } pedalMap[237] */
/* ITEM { 1608u,   183u, 1u } pedalMap[238] */
/* ITEM { 1609u,   183u, 1u } pedalMap[239] */
/* ITEM { 1610u,   200u, 1u } pedalMap[240] */
/* ITEM { 1611u,   200u, 1u } pedalMap[241] */
/* ITEM { 1612u,   200u, 1u } pedalMap[242] */
/* ITEM { 1613u,   200u, 1u } pedalMap[243] */
/* ITEM { 1614u,   200u, 1u } pedalMap[244] */
/* ITEM { 1615u,   200u, 1u } pedalMap[245] */
/* ITEM { 1616u,   200u, 1u } pedalMap[246] */
/* ITEM { 1617u,   200u, 1u } pedalMap[247] */
/* ITEM { 1618u,   200u, 1u } pedalMap[248] */
/* ITEM { 1619u,   200u, 1u } pedalMap[249] */
/* ITEM { 1620u,   200u, 1u } pedalMap[250] */
/* ITEM { 1621u,   200u, 1u } pedalMap[251] */
/* ITEM { 1622u,   200u, 1u } pedalMap[252] */
/* ITEM { 1623u,   200u, 1u } pedalMap[253] */
/* ITEM { 1624u,   200u, 1u } pedalMap[254] */
/* ITEM { 1625u,   200u, 1u } pedalMap[255] */
/* ITEM { 3548u,   100u, 1u } etbIdleRange */
/* ITEM { 2684u,   800u, 2u } dbwMaxDutyX10 */
/* ITEM { 2726u,   140u, 2u } dbwFaultDebounceMs */
/* ITEM { 3746u,  2000u, 2u } dbwPwmHz */
/* ITEM { 3748u,    80u, 2u } dbwFrictionX10 */
/* ITEM { 2688u,     2u, 2u } dbwDeadbandX10 */
/* ITEM { 1320u,     1u, 2u } dbwSfMode */
/* ITEM {   50u,  6800u, 2u } revLimit */
/* ITEM { 2681u,     1u, 1u } lambdaHeatPolicy */
/* ITEM { 2590u,    23u, 1u } pinMainRelay */
/* ITEM {   73u,     2u, 1u } mainRelayModeCfg */
/* ITEM { 4479u,    10u, 1u } knockBoostKpa */
/* ITEM { 4178u,    20u, 1u } etbDevCutPct */
/* ITEM { 4179u,    50u, 1u } etbDevCutTime */
/* ITEM { 4180u,     1u, 1u } etbPairAction */
/* ITEM { 4186u,    10u, 1u } idleIgnKi */
/* ITEM { 4187u,    30u, 1u } idleIgnFade */
/* ITEM { 4188u,    70u, 1u } idleCorrThr */
/* ITEM { 4189u,    20u, 1u } idleCorrPeriod */
/* ITEM { 4190u,     5u, 1u } idleCorrStep */
/* ITEM { 4191u,    30u, 1u } idleCorrMax */
/* ITEM { 4192u,     6u, 1u } idleKickDrop[0] */
/* ITEM { 4193u,    12u, 1u } idleKickDrop[1] */
/* ITEM { 4194u,    20u, 1u } idleKickDrop[2] */
/* ITEM { 4195u,     3u, 1u } idleKickStep[0] */
/* ITEM { 4196u,     6u, 1u } idleKickStep[1] */
/* ITEM { 4197u,    10u, 1u } idleKickStep[2] */
/* ITEM { 4198u,     5u, 1u } idleKickReset */
/* ITEM { 4199u,     1u, 1u } idleAdaptRate */
/* ITEM { 4200u,    20u, 1u } idleAdaptMax */
/* ITEM { 4096u, 10750u, 2u } idleAdaptClt */
/* ITEM { 4201u,    15u, 1u } stallRpm */
/* ITEM { 4202u,    20u, 1u } stallGain */
/* ITEM { 4203u,    50u, 1u } stallMax */
/* ITEM { 4212u,    30u, 1u } crankFuelHold */
/* ITEM { 4213u,    50u, 1u } crankFuelDecay */
/* ITEM { 4214u,    60u, 1u } crankFuelFloor */
/* ITEM { 4215u,    25u, 1u } firstRevsAdd */
/* ITEM { 4216u,     3u, 1u } firstRevsN */
/* ITEM { 4217u,    10u, 1u } aseHold */
/* ITEM { 4218u,     0u, 1u } wuLambdaEnable */
/* ITEM { 4098u,  9800u, 2u } wuLambdaClt[0] */
/* ITEM { 4100u, 10000u, 2u } wuLambdaClt[1] */
/* ITEM { 4102u, 10200u, 2u } wuLambdaClt[2] */
/* ITEM { 4104u, 10400u, 2u } wuLambdaClt[3] */
/* ITEM { 4106u, 10600u, 2u } wuLambdaClt[4] */
/* ITEM { 4108u, 10700u, 2u } wuLambdaClt[5] */
/* ITEM { 4219u,    30u, 1u } wuLambdaVal[0] */
/* ITEM { 4220u,    34u, 1u } wuLambdaVal[1] */
/* ITEM { 4221u,    40u, 1u } wuLambdaVal[2] */
/* ITEM { 4222u,    48u, 1u } wuLambdaVal[3] */
/* ITEM { 4223u,    56u, 1u } wuLambdaVal[4] */
/* ITEM { 4224u,    60u, 1u } wuLambdaVal[5] */
/* ITEM { 4227u,    20u, 1u } dfcoCutTime */
/* ITEM { 4228u,    20u, 1u } dfcoRestoreTime */
/* ITEM { 4229u,    10u, 1u } dfcoRestoreAdd */
/* ITEM { 4230u,    30u, 1u } o2SatLambda */
/* ITEM { 4231u,    10u, 1u } o2SatRecLambda */
/* ITEM { 4232u,    15u, 1u } o2SatRecTime */
/* ITEM { 4233u,    15u, 1u } o2SatTps */
/* ITEM { 4234u,    15u, 1u } stftLeanLock */
/* ITEM { 4235u,     0u, 1u } stftKp[0] */
/* ITEM { 4236u,     0u, 1u } stftKp[1] */
/* ITEM { 4237u,    10u, 1u } stftKp[2] */
/* ITEM { 4238u,    10u, 1u } stftKp[3] */
/* ITEM { 4239u,     0u, 1u } knockAmpEnable */
/* ITEM { 4240u,    20u, 1u } knockAmpRpmAx[0] */
/* ITEM { 4241u,    35u, 1u } knockAmpRpmAx[1] */
/* ITEM { 4242u,    50u, 1u } knockAmpRpmAx[2] */
/* ITEM { 4243u,    65u, 1u } knockAmpRpmAx[3] */
/* ITEM { 4244u,    15u, 1u } knockAmpAx[0] */
/* ITEM { 4245u,    20u, 1u } knockAmpAx[1] */
/* ITEM { 4246u,    30u, 1u } knockAmpAx[2] */
/* ITEM { 4247u,    40u, 1u } knockAmpAx[3] */
/* ITEM { 4248u,     6u, 1u } knockAmpMap[0] */
/* ITEM { 4249u,     6u, 1u } knockAmpMap[1] */
/* ITEM { 4250u,     6u, 1u } knockAmpMap[2] */
/* ITEM { 4251u,     6u, 1u } knockAmpMap[3] */
/* ITEM { 4252u,     8u, 1u } knockAmpMap[4] */
/* ITEM { 4253u,     8u, 1u } knockAmpMap[5] */
/* ITEM { 4254u,     8u, 1u } knockAmpMap[6] */
/* ITEM { 4255u,     8u, 1u } knockAmpMap[7] */
/* ITEM { 4256u,    10u, 1u } knockAmpMap[8] */
/* ITEM { 4257u,    10u, 1u } knockAmpMap[9] */
/* ITEM { 4258u,    10u, 1u } knockAmpMap[10] */
/* ITEM { 4259u,    10u, 1u } knockAmpMap[11] */
/* ITEM { 4260u,    14u, 1u } knockAmpMap[12] */
/* ITEM { 4261u,    14u, 1u } knockAmpMap[13] */
/* ITEM { 4262u,    12u, 1u } knockAmpMap[14] */
/* ITEM { 4263u,    12u, 1u } knockAmpMap[15] */
/* ITEM { 4264u,     0u, 1u } knockAdaptMode */
/* ITEM { 4265u,     2u, 1u } knockAdaptCyl */
/* ITEM { 4266u,    50u, 1u } knockAdaptAttack */
/* ITEM { 4267u,     5u, 1u } knockAdaptDecay */
/* ITEM { 4268u,    24u, 1u } knockAdaptMax */
/* ITEM { 4269u,    20u, 1u } knockAdaptLoadAx[0] */
/* ITEM { 4270u,    40u, 1u } knockAdaptLoadAx[1] */
/* ITEM { 4271u,    60u, 1u } knockAdaptLoadAx[2] */
/* ITEM { 4272u,    80u, 1u } knockAdaptLoadAx[3] */
/* ITEM { 4273u,    20u, 1u } boostIRpmAx[0] */
/* ITEM { 4274u,    30u, 1u } boostIRpmAx[1] */
/* ITEM { 4275u,    40u, 1u } boostIRpmAx[2] */
/* ITEM { 4276u,    50u, 1u } boostIRpmAx[3] */
/* ITEM { 4277u,    60u, 1u } boostIRpmAx[4] */
/* ITEM { 4278u,    70u, 1u } boostIRpmAx[5] */
/* ITEM { 4279u,    20u, 1u } boostIMin[0] */
/* ITEM { 4280u,    20u, 1u } boostIMin[1] */
/* ITEM { 4281u,    20u, 1u } boostIMin[2] */
/* ITEM { 4282u,    20u, 1u } boostIMin[3] */
/* ITEM { 4283u,    20u, 1u } boostIMin[4] */
/* ITEM { 4284u,    20u, 1u } boostIMin[5] */
/* ITEM { 4285u,    30u, 1u } boostIMax[0] */
/* ITEM { 4286u,    30u, 1u } boostIMax[1] */
/* ITEM { 4287u,    30u, 1u } boostIMax[2] */
/* ITEM { 4288u,    25u, 1u } boostIMax[3] */
/* ITEM { 4289u,    25u, 1u } boostIMax[4] */
/* ITEM { 4290u,    25u, 1u } boostIMax[5] */
/* ITEM { 4110u, 10400u, 2u } boostLimIatAx[0] */
/* ITEM { 4112u, 10600u, 2u } boostLimIatAx[1] */
/* ITEM { 4114u, 10800u, 2u } boostLimIatAx[2] */
/* ITEM { 4116u, 11000u, 2u } boostLimIatAx[3] */
/* ITEM { 4291u,   125u, 1u } boostLimIat[0] */
/* ITEM { 4292u,   120u, 1u } boostLimIat[1] */
/* ITEM { 4293u,   100u, 1u } boostLimIat[2] */
/* ITEM { 4294u,    80u, 1u } boostLimIat[3] */
/* ITEM { 4118u, 10000u, 2u } boostLimCltAx[0] */
/* ITEM { 4120u, 10600u, 2u } boostLimCltAx[1] */
/* ITEM { 4122u, 11050u, 2u } boostLimCltAx[2] */
/* ITEM { 4124u, 11150u, 2u } boostLimCltAx[3] */
/* ITEM { 4295u,    85u, 1u } boostLimClt[0] */
/* ITEM { 4296u,   125u, 1u } boostLimClt[1] */
/* ITEM { 4297u,   125u, 1u } boostLimClt[2] */
/* ITEM { 4298u,    80u, 1u } boostLimClt[3] */
/* ITEM { 4299u,     6u, 1u } limpEnable */
/* ITEM { 4300u,    30u, 1u } limpThrottle */
/* ITEM { 4301u,    15u, 1u } limpLean */
/* ITEM { 4302u,    50u, 1u } limpLeanTps */
/* ITEM { 4303u,    20u, 1u } limpLeanTime */
/* ITEM { 4304u,   130u, 1u } limpMap */
/* ITEM { 4305u,    10u, 1u } limpMapTime */
/* ITEM { 4126u, 11150u, 2u } limpClt */
/* ITEM { 4306u,    24u, 1u } limpKnock */
/* ITEM { 4307u,     3u, 1u } limpKnockCyl */
/* ITEM { 4324u,     3u, 1u } dbwSpeedAx[0] */
/* ITEM { 4325u,    10u, 1u } dbwSpeedAx[1] */
/* ITEM { 4326u,    50u, 1u } dbwSpeedAx[2] */
/* ITEM { 4327u,   100u, 1u } dbwSpeedAx[3] */
/* ITEM { 4332u,    10u, 1u } dbwSpeedClose[0] */
/* ITEM { 4333u,    30u, 1u } dbwSpeedClose[1] */
/* ITEM { 4334u,    60u, 1u } dbwSpeedClose[2] */
/* ITEM { 4335u,    60u, 1u } dbwSpeedClose[3] */
/* ITEM { 4336u,     8u, 1u } dbwOverrunRpmAx[0] */
/* ITEM { 4337u,    15u, 1u } dbwOverrunRpmAx[1] */
/* ITEM { 4338u,    25u, 1u } dbwOverrunRpmAx[2] */
/* ITEM { 4339u,    40u, 1u } dbwOverrunRpmAx[3] */
/* ITEM { 4340u,    70u, 1u } dbwOverrunMax[0] */
/* ITEM { 4341u,    45u, 1u } dbwOverrunMax[1] */
/* ITEM { 4342u,    30u, 1u } dbwOverrunMax[2] */
/* ITEM { 4343u,    30u, 1u } dbwOverrunMax[3] */
/* ITEM { 4345u,     5u, 1u } tcRetard */
/* ITEM { 4346u,    30u, 1u } tcCut */
static const unsigned char HC_PRESET_MEM runs_audi_27t_me711[] = {
    0x00u, 0x02u, 14u, /* offset 2 */
        0x06u, 0x04u, 0x00u, 0x00u, 0x12u, 0xC0u, 0x09u, 0x60u, 0x04u, 0xB0u, 0x17u, 0x70u,
        0x0Eu, 0x10u,
    0x0Cu, 0xEAu, 1u, /* offset 3306 */
        0x1Bu,
    0x09u, 0xD4u, 6u, /* offset 2516 */
        0x01u, 0x01u, 0x01u, 0x02u, 0x02u, 0x02u,
    0x00u, 0x14u, 8u, /* offset 20 */
        0x00u, 0x3Cu, 0x02u, 0x00u, 0x00u, 0x19u, 0x06u, 0xC8u,
    0x09u, 0xEBu, 1u, /* offset 2539 */
        0x01u,
    0x00u, 0x20u, 1u, /* offset 32 */
        0x00u,
    0x09u, 0xEAu, 1u, /* offset 2538 */
        0x01u,
    0x00u, 0x1Cu, 4u, /* offset 28 */
        0x1Du, 0x4Cu, 0x00u, 0x50u,
    0x09u, 0xF7u, 6u, /* offset 2551 */
        0x60u, 0x70u, 0x58u, 0x61u, 0x71u, 0x59u,
    0x0Au, 0x03u, 6u, /* offset 2563 */
        0x66u, 0x6Eu, 0x5Eu, 0x67u, 0x6Fu, 0x5Fu,
    0x00u, 0x22u, 6u, /* offset 34 */
        0x00u, 0x04u, 0x02u, 0x01u, 0x05u, 0x03u,
    0x00u, 0x2Au, 6u, /* offset 42 */
        0x00u, 0x04u, 0x02u, 0x01u, 0x05u, 0x03u,
    0x09u, 0xF4u, 3u, /* offset 2548 */
        0x52u, 0x56u, 0x57u,
    0x0Au, 0x13u, 4u, /* offset 2579 */
        0x5Cu, 0x54u, 0x23u, 0x22u,
    0x0Au, 0x0Fu, 1u, /* offset 2575 */
        0x65u,
    0x0Au, 0x11u, 2u, /* offset 2577 */
        0x5Du, 0x1Au,
    0x09u, 0xE8u, 2u, /* offset 2536 */
        0x01u, 0x01u,
    0x0Au, 0xAAu, 1u, /* offset 2730 */
        0x01u,
    0x00u, 0x3Au, 2u, /* offset 58 */
        0x11u, 0x30u,
    0x0Au, 0x46u, 2u, /* offset 2630 */
        0x01u, 0x01u,
    0x0Au, 0x42u, 2u, /* offset 2626 */
        0x00u, 0x07u,
    0x0Au, 0x49u, 1u, /* offset 2633 */
        0x00u,
    0x0Au, 0x1Fu, 1u, /* offset 2591 */
        0x41u,
    0x04u, 0x80u, 64u, /* offset 1152 */
        0x00u, 0xB6u, 0x00u, 0xEEu, 0x01u, 0x1Cu, 0x01u, 0x51u, 0x01u, 0xACu, 0x02u, 0x15u,
        0x02u, 0xA8u, 0x02u, 0xEFu, 0x03u, 0x0Fu, 0x03u, 0x2Cu, 0x03u, 0x62u, 0x03u, 0x8Cu,
        0x03u, 0xAEu, 0x03u, 0xC7u, 0x03u, 0xE4u, 0x03u, 0xF0u, 0x2Cu, 0xA8u, 0x2Cu, 0x24u,
        0x2Bu, 0xC0u, 0x2Bu, 0x5Cu, 0x2Au, 0xC6u, 0x2Au, 0x30u, 0x29u, 0x68u, 0x29u, 0x04u,
        0x28u, 0xD2u, 0x28u, 0xA0u, 0x28u, 0x3Cu, 0x27u, 0xD8u, 0x27u, 0x74u, 0x27u, 0x10u,
        0x26u, 0x48u, 0x25u, 0x80u,
    0x04u, 0xE6u, 64u, /* offset 1254 */
        0x00u, 0x1Cu, 0x00u, 0x30u, 0x00u, 0x40u, 0x00u, 0x5Cu, 0x00u, 0x74u, 0x00u, 0x94u,
        0x00u, 0xC0u, 0x00u, 0xF4u, 0x01u, 0x34u, 0x01u, 0x74u, 0x01u, 0xB0u, 0x02u, 0x3Cu,
        0x02u, 0x98u, 0x02u, 0xE8u, 0x03u, 0x60u, 0x03u, 0x84u, 0x2Cu, 0x8Bu, 0x2Bu, 0xC0u,
        0x2Bu, 0x2Au, 0x2Au, 0x94u, 0x2Au, 0x33u, 0x29u, 0xCAu, 0x29u, 0x68u, 0x29u, 0x07u,
        0x28u, 0x9Eu, 0x28u, 0x53u, 0x28u, 0x08u, 0x27u, 0x72u, 0x27u, 0x10u, 0x26u, 0xAEu,
        0x25u, 0xE4u, 0x25u, 0x82u,
    0x0Au, 0x21u, 1u, /* offset 2593 */
        0x68u,
    0x09u, 0xCEu, 2u, /* offset 2510 */
        0x0Au, 0x6Fu,
    0x0Au, 0x4Eu, 4u, /* offset 2638 */
        0x01u, 0x34u, 0x01u, 0x2Cu,
    0x0Eu, 0xF9u, 3u, /* offset 3833 */
        0x01u, 0x01u, 0x2Cu,
    0x04u, 0x70u, 16u, /* offset 1136 */
        0x07u, 0xD0u, 0x06u, 0x8Cu, 0x04u, 0x06u, 0x03u, 0x27u, 0x02u, 0xF2u, 0x02u, 0xC3u,
        0x02u, 0x90u, 0x02u, 0x60u,
    0x04u, 0x60u, 16u, /* offset 1120 */
        0x03u, 0xE8u, 0x03u, 0x02u, 0x01u, 0x72u, 0x00u, 0xE6u, 0x00u, 0xC8u, 0x00u, 0xB4u,
        0x00u, 0x96u, 0x00u, 0x82u,
    0x04u, 0x50u, 16u, /* offset 1104 */
        0x02u, 0x56u, 0x03u, 0x23u, 0x03u, 0xE8u, 0x04u, 0xADu, 0x05u, 0x16u, 0x05u, 0x79u,
        0x06u, 0x3Eu, 0x07u, 0x03u,
    0x0Au, 0x52u, 2u, /* offset 2642 */
        0x00u, 0x00u,
    0x04u, 0xC0u, 4u, /* offset 1216 */
        0x00u, 0x00u, 0x0Au, 0x52u,
    0x04u, 0xD4u, 1u, /* offset 1236 */
        0x01u,
    0x0Eu, 0x7Eu, 2u, /* offset 3710 */
        0x00u, 0x02u,
    0x0Eu, 0x81u, 1u, /* offset 3713 */
        0x02u,
    0x02u, 0x80u, 64u, /* offset 640 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x0Au,
        0x00u, 0x14u, 0x00u, 0x1Eu, 0x00u, 0x28u, 0x00u, 0x37u, 0x00u, 0x46u, 0x00u, 0x64u,
        0x00u, 0x82u, 0x00u, 0xA0u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x03u, 0xE8u,
    0x00u, 0x80u, 254u, /* offset 128 */
        0x00u, 0x3Bu, 0x00u, 0x1Fu, 0x00u, 0x15u, 0x00u, 0x10u, 0x00u, 0x0Du, 0x00u, 0x0Bu,
        0x00u, 0x09u, 0x00u, 0x08u, 0x00u, 0x07u, 0x00u, 0x07u, 0x00u, 0x06u, 0x00u, 0x05u,
        0x00u, 0x05u, 0x00u, 0x05u, 0x00u, 0x04u, 0x00u, 0x04u, 0x00u, 0xA9u, 0x00u, 0x59u,
        0x00u, 0x3Du, 0x00u, 0x2Eu, 0x00u, 0x26u, 0x00u, 0x20u, 0x00u, 0x1Cu, 0x00u, 0x18u,
        0x00u, 0x16u, 0x00u, 0x13u, 0x00u, 0x11u, 0x00u, 0x0Fu, 0x00u, 0x0Eu, 0x00u, 0x0Du,
        0x00u, 0x0Cu, 0x00u, 0x0Cu, 0x01u, 0x19u, 0x00u, 0x94u, 0x00u, 0x65u, 0x00u, 0x4Du,
        0x00u, 0x3Fu, 0x00u, 0x35u, 0x00u, 0x2Eu, 0x00u, 0x29u, 0x00u, 0x24u, 0x00u, 0x20u,
        0x00u, 0x1Cu, 0x00u, 0x1Au, 0x00u, 0x18u, 0x00u, 0x16u, 0x00u, 0x14u, 0x00u, 0x13u,
        0x01u, 0x92u, 0x00u, 0xD3u, 0x00u, 0x90u, 0x00u, 0x6Eu, 0x00u, 0x59u, 0x00u, 0x4Bu,
        0x00u, 0x41u, 0x00u, 0x39u, 0x00u, 0x33u, 0x00u, 0x2Du, 0x00u, 0x28u, 0x00u, 0x25u,
        0x00u, 0x22u, 0x00u, 0x20u, 0x00u, 0x1Eu, 0x00u, 0x1Cu, 0x02u, 0x11u, 0x01u, 0x1Cu,
        0x00u, 0xC2u, 0x00u, 0x95u, 0x00u, 0x78u, 0x00u, 0x64u, 0x00u, 0x56u, 0x00u, 0x4Cu,
        0x00u, 0x44u, 0x00u, 0x3Du, 0x00u, 0x37u, 0x00u, 0x32u, 0x00u, 0x2Fu, 0x00u, 0x2Bu,
        0x00u, 0x28u, 0x00u, 0x26u, 0x02u, 0x97u, 0x01u, 0x88u, 0x01u, 0x0Du, 0x00u, 0xCFu,
        0x00u, 0xA7u, 0x00u, 0x8Bu, 0x00u, 0x77u, 0x00u, 0x68u, 0x00u, 0x5Du, 0x00u, 0x54u,
        0x00u, 0x4Du, 0x00u, 0x46u, 0x00u, 0x41u, 0x00u, 0x3Cu, 0x00u, 0x38u, 0x00u, 0x35u,
        0x02u, 0xF0u, 0x01u, 0xFBu, 0x01u, 0x62u, 0x01u, 0x12u, 0x00u, 0xDEu, 0x00u, 0xB9u,
        0x00u, 0x9Fu, 0x00u, 0x8Bu, 0x00u, 0x7Cu, 0x00u, 0x6Fu, 0x00u, 0x65u, 0x00u, 0x5Du,
        0x00u, 0x56u, 0x00u, 0x4Fu, 0x00u, 0x4Au, 0x00u, 0x46u, 0x03u, 0x4Fu, 0x02u, 0xADu,
        0x02u, 0x16u, 0x01u, 0xA0u, 0x01u, 0x54u, 0x01u, 0x1Fu, 0x00u, 0xF8u, 0x00u, 0xDAu,
        0x00u, 0xC2u, 0x00u, 0xADu, 0x00u, 0x9Cu, 0x00u, 0x8Fu, 0x00u, 0x84u, 0x00u, 0x7Au,
        0x00u, 0x72u,
    0x01u, 0x7Eu, 254u, /* offset 382 */
        0x00u, 0x6Bu, 0x03u, 0x7Du, 0x03u, 0x20u, 0x02u, 0xAFu, 0x02u, 0x31u, 0x01u, 0xCEu,
        0x01u, 0x8Au, 0x01u, 0x59u, 0x01u, 0x32u, 0x01u, 0x13u, 0x00u, 0xF6u, 0x00u, 0xDFu,
        0x00u, 0xCCu, 0x00u, 0xBBu, 0x00u, 0xAEu, 0x00u, 0xA2u, 0x00u, 0x98u, 0x03u, 0x92u,
        0x03u, 0x5Fu, 0x03u, 0x17u, 0x02u, 0xAAu, 0x02u, 0x48u, 0x01u, 0xFBu, 0x01u, 0xBDu,
        0x01u, 0x8Fu, 0x01u, 0x6Au, 0x01u, 0x47u, 0x01u, 0x2Bu, 0x01u, 0x10u, 0x00u, 0xF9u,
        0x00u, 0xE7u, 0x00u, 0xD7u, 0x00u, 0xCAu, 0x03u, 0x9Bu, 0x03u, 0x7Bu, 0x03u, 0x57u,
        0x03u, 0x14u, 0x02u, 0xCEu, 0x02u, 0x92u, 0x02u, 0x58u, 0x02u, 0x1Eu, 0x01u, 0xECu,
        0x01u, 0xC5u, 0x01u, 0xA6u, 0x01u, 0x80u, 0x01u, 0x61u, 0x01u, 0x47u, 0x01u, 0x32u,
        0x01u, 0x1Fu, 0x03u, 0xA2u, 0x03u, 0x92u, 0x03u, 0x8Fu, 0x03u, 0x75u, 0x03u, 0x4Du,
        0x03u, 0x26u, 0x02u, 0xFDu, 0x02u, 0xCAu, 0x02u, 0x9Cu, 0x02u, 0x76u, 0x02u, 0x51u,
        0x02u, 0x26u, 0x02u, 0x01u, 0x01u, 0xDEu, 0x01u, 0xBFu, 0x01u, 0xA3u, 0x03u, 0xA7u,
        0x03u, 0xA5u, 0x03u, 0xB1u, 0x03u, 0xA5u, 0x03u, 0x89u, 0x03u, 0x6Eu, 0x03u, 0x53u,
        0x03u, 0x2Fu, 0x03u, 0x0Eu, 0x02u, 0xF3u, 0x02u, 0xD6u, 0x02u, 0xABu, 0x02u, 0x85u,
        0x02u, 0x64u, 0x02u, 0x45u, 0x02u, 0x27u, 0x03u, 0xABu, 0x03u, 0xB3u, 0x03u, 0xCDu,
        0x03u, 0xCDu, 0x03u, 0xBFu, 0x03u, 0xB2u, 0x03u, 0xA9u, 0x03u, 0x98u, 0x03u, 0x8Cu,
        0x03u, 0x84u, 0x03u, 0x7Au, 0x03u, 0x52u, 0x03u, 0x2Cu, 0x03u, 0x14u, 0x02u, 0xFFu,
        0x02u, 0xEAu, 0x03u, 0xAEu, 0x03u, 0xB7u, 0x03u, 0xD5u, 0x03u, 0xDAu, 0x03u, 0xD1u,
        0x03u, 0xCDu, 0x03u, 0xCDu, 0x03u, 0xC8u, 0x03u, 0xCAu, 0x03u, 0xCEu, 0x03u, 0xD0u,
        0x03u, 0xAAu, 0x03u, 0x84u, 0x03u, 0x74u, 0x03u, 0x68u, 0x03u, 0x5Cu, 0x03u, 0xAEu,
        0x03u, 0xB9u, 0x03u, 0xD8u, 0x03u, 0xE0u, 0x03u, 0xDAu, 0x03u, 0xD9u, 0x03u, 0xDEu,
        0x03u, 0xDEu, 0x03u, 0xE6u, 0x03u, 0xF1u, 0x03u, 0xFCu, 0x03u, 0xD9u, 0x03u, 0xB6u,
        0x03u, 0xACu,
    0x02u, 0x7Cu, 4u, /* offset 636 */
        0x03u, 0xA7u, 0x03u, 0xA3u,
    0x04u, 0xD8u, 1u, /* offset 1240 */
        0x00u,
    0x0Au, 0x4Cu, 2u, /* offset 2636 */
        0x05u, 0xBEu,
    0x04u, 0xDAu, 4u, /* offset 1242 */
        0x14u, 0x00u, 0xB7u, 0x98u,
    0x05u, 0x2Au, 2u, /* offset 1322 */
        0x44u, 0xC0u,
    0x05u, 0x34u, 32u, /* offset 1332 */
        0x00u, 0x00u, 0x00u, 0x0Au, 0x00u, 0x32u, 0x00u, 0x46u, 0x00u, 0x8Cu, 0x02u, 0x8Au,
        0x02u, 0x94u, 0x03u, 0xE8u, 0x03u, 0x52u, 0x03u, 0x52u, 0x03u, 0x84u, 0x03u, 0xE8u,
        0x04u, 0xA6u, 0x04u, 0xB0u, 0x04u, 0xECu, 0x05u, 0x00u,
    0x0Au, 0x3Cu, 2u, /* offset 2620 */
        0x01u, 0x01u,
    0x00u, 0x48u, 1u, /* offset 72 */
        0x01u,
    0x0Au, 0x78u, 1u, /* offset 2680 */
        0x01u,
    0x09u, 0xECu, 2u, /* offset 2540 */
        0xFCu, 0xF4u,
    0x02u, 0xC0u, 32u, /* offset 704 */
        0x01u, 0xF4u, 0x03u, 0x20u, 0x03u, 0xE8u, 0x04u, 0xE2u, 0x05u, 0xDCu, 0x06u, 0xD6u,
        0x07u, 0xD0u, 0x09u, 0xC4u, 0x0Bu, 0xB8u, 0x0Du, 0xACu, 0x0Fu, 0xA0u, 0x11u, 0x94u,
        0x13u, 0x88u, 0x15u, 0x7Cu, 0x17u, 0x70u, 0x1Au, 0x90u,
    0x0Cu, 0xECu, 1u, /* offset 3308 */
        0x03u,
    0x02u, 0xE0u, 32u, /* offset 736 */
        0x00u, 0x64u, 0x00u, 0x96u, 0x00u, 0xC8u, 0x01u, 0x0Eu, 0x01u, 0x5Eu, 0x01u, 0xC2u,
        0x02u, 0x26u, 0x02u, 0x8Au, 0x03u, 0x20u, 0x03u, 0xE8u, 0x04u, 0xB0u, 0x05u, 0x78u,
        0x06u, 0x40u, 0x07u, 0x08u, 0x07u, 0xD0u, 0x08u, 0x98u,
    0x0Cu, 0xEEu, 64u, /* offset 3310 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x0Au,
        0x00u, 0x14u, 0x00u, 0x1Eu, 0x00u, 0x28u, 0x00u, 0x37u, 0x00u, 0x46u, 0x00u, 0x64u,
        0x00u, 0x82u, 0x00u, 0xA0u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x03u, 0xE8u,
    0x0Du, 0x3Eu, 16u, /* offset 3390 */
        0x00u, 0x00u, 0x00u, 0x32u, 0x00u, 0x64u, 0x00u, 0xC8u, 0x01u, 0x90u, 0x02u, 0x58u,
        0x03u, 0x20u, 0x03u, 0xE8u,
    0x0Du, 0x2Eu, 16u, /* offset 3374 */
        0x03u, 0x20u, 0x05u, 0xDCu, 0x07u, 0xD0u, 0x09u, 0xC4u, 0x0Bu, 0xB8u, 0x0Fu, 0xA0u,
        0x13u, 0x88u, 0x19u, 0x64u,
    0x0Du, 0x4Eu, 64u, /* offset 3406 */
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x64u, 0x69u, 0x73u, 0x7Du, 0x7Du, 0x78u, 0x73u,
        0x64u, 0x64u, 0x6Eu, 0x7Du, 0x8Cu, 0x8Cu, 0x87u, 0x7Du, 0x64u, 0x69u, 0x73u, 0x87u,
        0x96u, 0x96u, 0x91u, 0x87u,
    0x0Du, 0xA5u, 1u, /* offset 3493 */
        0x00u,
    0x0Du, 0xB2u, 8u, /* offset 3506 */
        0x0Au, 0x00u, 0x05u, 0x0Au, 0x0Au, 0x00u, 0x00u, 0x0Au,
    0x0Du, 0xACu, 2u, /* offset 3500 */
        0x02u, 0x28u,
    0x09u, 0x72u, 2u, /* offset 2418 */
        0x07u, 0xD0u,
    0x09u, 0x76u, 2u, /* offset 2422 */
        0x06u, 0x40u,
    0x09u, 0x74u, 2u, /* offset 2420 */
        0x00u, 0x14u,
    0x0Au, 0x6Eu, 2u, /* offset 2670 */
        0x2Bu, 0x8Eu,
    0x09u, 0x7Au, 1u, /* offset 2426 */
        0x01u,
    0x09u, 0xC2u, 2u, /* offset 2498 */
        0x01u, 0x2Cu,
    0x09u, 0xC0u, 2u, /* offset 2496 */
        0x00u, 0x14u,
    0x09u, 0xBCu, 4u, /* offset 2492 */
        0x00u, 0x03u, 0x00u, 0x02u,
    0x0Au, 0x96u, 4u, /* offset 2710 */
        0x00u, 0x14u, 0x03u, 0xE8u,
    0x0Eu, 0xFEu, 255u, /* offset 3838 */
        0x5Cu, 0x62u, 0x64u, 0x62u, 0x62u, 0x68u, 0x68u, 0x78u, 0x7Du, 0x7Bu, 0x7Au, 0x7Au,
        0x7Au, 0x7Au, 0x7Au, 0x7Au, 0x5Cu, 0x62u, 0x64u, 0x62u, 0x62u, 0x68u, 0x68u, 0x77u,
        0x7Cu, 0x7Au, 0x7Au, 0x78u, 0x7Au, 0x7Au, 0x7Au, 0x7Au, 0x5Au, 0x60u, 0x63u, 0x62u,
        0x62u, 0x67u, 0x67u, 0x74u, 0x78u, 0x77u, 0x76u, 0x74u, 0x79u, 0x79u, 0x7Au, 0x7Au,
        0x51u, 0x59u, 0x5Eu, 0x61u, 0x61u, 0x61u, 0x61u, 0x6Bu, 0x72u, 0x72u, 0x6Du, 0x6Cu,
        0x74u, 0x76u, 0x76u, 0x78u, 0x4Au, 0x52u, 0x57u, 0x5Bu, 0x5Du, 0x5Du, 0x5Fu, 0x66u,
        0x6Cu, 0x6Eu, 0x69u, 0x69u, 0x70u, 0x70u, 0x73u, 0x74u, 0x45u, 0x4Bu, 0x50u, 0x54u,
        0x57u, 0x58u, 0x5Cu, 0x61u, 0x66u, 0x6Au, 0x65u, 0x67u, 0x6Au, 0x6Au, 0x6Du, 0x6Eu,
        0x3Du, 0x42u, 0x46u, 0x4Du, 0x51u, 0x54u, 0x58u, 0x5Du, 0x60u, 0x63u, 0x62u, 0x61u,
        0x61u, 0x62u, 0x66u, 0x6Au, 0x30u, 0x36u, 0x3Cu, 0x45u, 0x4Cu, 0x50u, 0x53u, 0x59u,
        0x5Bu, 0x5Bu, 0x5Cu, 0x59u, 0x56u, 0x57u, 0x60u, 0x65u, 0x21u, 0x2Bu, 0x35u, 0x3Du,
        0x43u, 0x46u, 0x48u, 0x4Fu, 0x51u, 0x53u, 0x52u, 0x4Eu, 0x4Eu, 0x4Fu, 0x55u, 0x5Cu,
        0x19u, 0x27u, 0x2Eu, 0x35u, 0x3Au, 0x3Du, 0x40u, 0x46u, 0x45u, 0x49u, 0x47u, 0x45u,
        0x45u, 0x48u, 0x4Du, 0x54u, 0x0Cu, 0x17u, 0x1Cu, 0x23u, 0x2Bu, 0x30u, 0x33u, 0x36u,
        0x38u, 0x39u, 0x3Cu, 0x3Cu, 0x3Bu, 0x3Fu, 0x45u, 0x4Au, 0x0Au, 0x11u, 0x14u, 0x18u,
        0x1Cu, 0x25u, 0x2Du, 0x30u, 0x34u, 0x34u, 0x36u, 0x38u, 0x38u, 0x3Au, 0x3Au, 0x3Du,
        0x0Au, 0x0Bu, 0x0Eu, 0x0Fu, 0x13u, 0x1Au, 0x24u, 0x26u, 0x29u, 0x29u, 0x2Bu, 0x2Du,
        0x2Cu, 0x2Cu, 0x2Du, 0x2Fu, 0x0Au, 0x0Au, 0x0Bu, 0x0Bu, 0x0Cu, 0x11u, 0x19u, 0x1Bu,
        0x1Eu, 0x1Fu, 0x1Fu, 0x20u, 0x1Fu, 0x1Fu, 0x20u, 0x25u, 0x0Au, 0x0Au, 0x0Au, 0x0Au,
        0x0Au, 0x0Au, 0x12u, 0x13u, 0x16u, 0x18u, 0x18u, 0x18u, 0x16u, 0x16u, 0x18u, 0x1Fu,
        0x0Au, 0x0Au, 0x0Au, 0x0Au, 0x0Au, 0x0Au, 0x0Eu, 0x0Fu, 0x12u, 0x13u, 0x14u, 0x14u,
        0x12u, 0x12u, 0x14u,
    0x0Fu, 0xFDu, 1u, /* offset 4093 */
        0x1Bu,
    0x03u, 0x00u, 255u, /* offset 768 */
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u, 0x93u,
        0x93u, 0x93u, 0x93u, 0x93u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x81u, 0x81u, 0x79u, 0x79u,
        0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x81u, 0x81u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u,
        0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x81u, 0x81u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u, 0x79u,
        0x79u, 0x79u, 0x79u,
    0x03u, 0xFFu, 49u, /* offset 1023 */
        0x79u, 0x25u, 0xE4u, 0x26u, 0x48u, 0x26u, 0xACu, 0x27u, 0x10u, 0x27u, 0x74u, 0x27u,
        0xD8u, 0x28u, 0x3Cu, 0x28u, 0xA0u, 0x29u, 0x04u, 0x29u, 0x68u, 0x29u, 0xCCu, 0x2Au,
        0x30u, 0x2Au, 0x94u, 0x2Au, 0xF8u, 0x2Bu, 0x5Cu, 0x2Bu, 0xC0u, 0xAAu, 0xA0u, 0x96u,
        0x8Cu, 0x83u, 0x7Au, 0x74u, 0x6Fu, 0x6Bu, 0x68u, 0x66u, 0x64u, 0x64u, 0x64u, 0x64u,
        0x64u,
    0x0Au, 0xACu, 1u, /* offset 2732 */
        0x01u,
    0x0Au, 0xB0u, 48u, /* offset 2736 */
        0x46u, 0x46u, 0x46u, 0x45u, 0x44u, 0x43u, 0x42u, 0x41u, 0x40u, 0x3Fu, 0x3Eu, 0x3Cu,
        0x3Cu, 0x3Cu, 0x3Cu, 0x3Cu, 0x64u, 0x55u, 0x46u, 0x3Cu, 0x32u, 0x28u, 0x20u, 0x1Au,
        0x16u, 0x13u, 0x11u, 0x0Fu, 0x0Fu, 0x0Fu, 0x0Fu, 0x0Fu, 0x3Cu, 0x32u, 0x2Au, 0x23u,
        0x1Cu, 0x16u, 0x12u, 0x0Eu, 0x0Bu, 0x09u, 0x07u, 0x05u, 0x04u, 0x04u, 0x04u, 0x04u,
    0x0Au, 0xAEu, 2u, /* offset 2734 */
        0x13u, 0x88u,
    0x0Au, 0xE0u, 65u, /* offset 2784 */
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x26u, 0x48u, 0x27u, 0x10u,
        0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u, 0x2Au, 0xF8u, 0x2Bu, 0xC0u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x01u,
    0x0Bu, 0x22u, 14u, /* offset 2850 */
        0x00u, 0x64u, 0xFFu, 0x9Cu, 0x00u, 0x64u, 0x03u, 0xE8u, 0x00u, 0x0Fu, 0x03u, 0xE8u,
        0x05u, 0xDCu,
    0x0Au, 0x9Cu, 2u, /* offset 2716 */
        0x0Bu, 0xB8u,
    0x0Au, 0x20u, 1u, /* offset 2592 */
        0x25u,
    0x0Bu, 0x31u, 1u, /* offset 2865 */
        0x2Fu,
    0x0Bu, 0x30u, 1u, /* offset 2864 */
        0x01u,
    0x0Bu, 0x32u, 1u, /* offset 2866 */
        0x01u,
    0x0Bu, 0x34u, 4u, /* offset 2868 */
        0x0Bu, 0xB8u, 0x03u, 0xE8u,
    0x0Bu, 0xA0u, 2u, /* offset 2976 */
        0x00u, 0x00u,
    0x0Au, 0x22u, 1u, /* offset 2594 */
        0x73u,
    0x0Bu, 0xA4u, 2u, /* offset 2980 */
        0x00u, 0xFAu,
    0x0Bu, 0x38u, 1u, /* offset 2872 */
        0x00u,
    0x0Bu, 0x9Fu, 1u, /* offset 2975 */
        0x64u,
    0x0Bu, 0x9Eu, 1u, /* offset 2974 */
        0x30u,
    0x0Bu, 0x9Du, 1u, /* offset 2973 */
        0x33u,
    0x0Bu, 0x9Cu, 1u, /* offset 2972 */
        0x0Cu,
    0x0Bu, 0x9Bu, 1u, /* offset 2971 */
        0x00u,
    0x0Bu, 0x9Au, 1u, /* offset 2970 */
        0x14u,
    0x0Bu, 0x98u, 2u, /* offset 2968 */
        0x03u, 0xE8u,
    0x0Bu, 0x96u, 2u, /* offset 2966 */
        0x00u, 0x05u,
    0x0Bu, 0x94u, 2u, /* offset 2964 */
        0x05u, 0xDCu,
    0x0Bu, 0x92u, 2u, /* offset 2962 */
        0x03u, 0xE8u,
    0x0Bu, 0x90u, 2u, /* offset 2960 */
        0x00u, 0xCCu,
    0x0Bu, 0x8Eu, 2u, /* offset 2958 */
        0x28u, 0x96u,
    0x0Bu, 0x8Cu, 2u, /* offset 2956 */
        0x01u, 0x90u,
    0x0Bu, 0x8Bu, 1u, /* offset 2955 */
        0x1Fu,
    0x0Bu, 0x8Au, 1u, /* offset 2954 */
        0x04u,
    0x0Bu, 0x89u, 1u, /* offset 2953 */
        0x10u,
    0x0Bu, 0x88u, 1u, /* offset 2952 */
        0x12u,
    0x0Bu, 0x82u, 6u, /* offset 2946 */
        0x32u, 0x32u, 0x2Eu, 0x28u, 0x24u, 0x22u,
    0x0Bu, 0x7Au, 6u, /* offset 2938 */
        0x14u, 0x28u, 0x3Cu, 0x50u, 0x64u, 0x78u,
    0x0Bu, 0x6Eu, 8u, /* offset 2926 */
        0x24u, 0x24u, 0x25u, 0x2Cu, 0x30u, 0x35u, 0x37u, 0x37u,
    0x0Bu, 0x4Eu, 32u, /* offset 2894 */
        0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u, 0x10u, 0x1Au, 0x16u, 0x17u,
        0x1Au, 0x1Bu, 0x18u, 0x18u, 0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u,
        0x10u, 0x1Au, 0x16u, 0x17u, 0x1Au, 0x1Bu, 0x18u, 0x18u,
    0x0Bu, 0x76u, 4u, /* offset 2934 */
        0x19u, 0x26u, 0x32u, 0x41u,
    0x0Bu, 0x46u, 8u, /* offset 2886 */
        0x10u, 0x20u, 0x30u, 0x40u, 0x50u, 0x60u, 0x70u, 0x80u,
    0x0Bu, 0x3Eu, 8u, /* offset 2878 */
        0x01u, 0x01u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
    0x0Bu, 0x3Au, 4u, /* offset 2874 */
        0x02u, 0x02u, 0x02u, 0x02u,
    0x0Bu, 0x39u, 1u, /* offset 2873 */
        0x07u,
    0x06u, 0x5Au, 64u, /* offset 1626 */
        0x01u, 0xF4u, 0x03u, 0xB6u, 0x05u, 0x78u, 0x07u, 0x3Au, 0x08u, 0xFCu, 0x0Au, 0xBEu,
        0x0Cu, 0x80u, 0x0Eu, 0x42u, 0x10u, 0x04u, 0x11u, 0xC6u, 0x13u, 0x88u, 0x15u, 0x4Au,
        0x17u, 0x0Cu, 0x18u, 0xCEu, 0x1Au, 0x90u, 0x1Cu, 0x52u, 0x00u, 0x00u, 0x00u, 0x32u,
        0x00u, 0x64u, 0x00u, 0x96u, 0x00u, 0xC8u, 0x00u, 0xFAu, 0x01u, 0x2Cu, 0x01u, 0x90u,
        0x01u, 0xF4u, 0x02u, 0x58u, 0x02u, 0xBCu, 0x03u, 0x20u, 0x03u, 0x52u, 0x03u, 0x84u,
        0x03u, 0xB6u, 0x03u, 0xE8u,
    0x05u, 0x5Au, 255u, /* offset 1370 */
        0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u, 0x00u,
        0x00u, 0x00u, 0x00u, 0x00u, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu,
        0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x0Cu, 0x10u, 0x10u, 0x10u, 0x10u,
        0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u, 0x10u,
        0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u, 0x15u,
        0x15u, 0x15u, 0x15u, 0x15u, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu,
        0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x1Bu, 0x21u, 0x21u, 0x21u, 0x21u,
        0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u, 0x21u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u, 0x28u,
        0x28u, 0x28u, 0x28u, 0x28u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u,
        0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x38u, 0x4Au, 0x4Au, 0x4Au, 0x4Au,
        0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au, 0x4Au,
        0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu,
        0x5Eu, 0x5Eu, 0x5Eu, 0x5Eu, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u,
        0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x74u, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu, 0x8Cu,
        0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u, 0x99u,
        0x99u, 0x99u, 0x99u, 0x99u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u,
        0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xA7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u,
        0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u, 0xB7u,
        0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u, 0xC8u,
        0xC8u, 0xC8u, 0xC8u,
    0x06u, 0x59u, 1u, /* offset 1625 */
        0xC8u,
    0x0Du, 0xDCu, 1u, /* offset 3548 */
        0x64u,
    0x0Au, 0x7Cu, 2u, /* offset 2684 */
        0x03u, 0x20u,
    0x0Au, 0xA6u, 2u, /* offset 2726 */
        0x00u, 0x8Cu,
    0x0Eu, 0xA2u, 4u, /* offset 3746 */
        0x07u, 0xD0u, 0x00u, 0x50u,
    0x0Au, 0x80u, 2u, /* offset 2688 */
        0x00u, 0x02u,
    0x05u, 0x28u, 2u, /* offset 1320 */
        0x00u, 0x01u,
    0x00u, 0x32u, 2u, /* offset 50 */
        0x1Au, 0x90u,
    0x0Au, 0x79u, 1u, /* offset 2681 */
        0x01u,
    0x0Au, 0x1Eu, 1u, /* offset 2590 */
        0x17u,
    0x00u, 0x49u, 1u, /* offset 73 */
        0x02u,
    0x11u, 0x7Fu, 1u, /* offset 4479 */
        0x0Au,
    0x10u, 0x52u, 3u, /* offset 4178 */
        0x14u, 0x32u, 0x01u,
    0x10u, 0x5Au, 15u, /* offset 4186 */
        0x0Au, 0x1Eu, 0x46u, 0x14u, 0x05u, 0x1Eu, 0x06u, 0x0Cu, 0x14u, 0x03u, 0x06u, 0x0Au,
        0x05u, 0x01u, 0x14u,
    0x10u, 0x00u, 2u, /* offset 4096 */
        0x29u, 0xFEu,
    0x10u, 0x69u, 3u, /* offset 4201 */
        0x0Fu, 0x14u, 0x32u,
    0x10u, 0x74u, 7u, /* offset 4212 */
        0x1Eu, 0x32u, 0x3Cu, 0x19u, 0x03u, 0x0Au, 0x00u,
    0x10u, 0x02u, 12u, /* offset 4098 */
        0x26u, 0x48u, 0x27u, 0x10u, 0x27u, 0xD8u, 0x28u, 0xA0u, 0x29u, 0x68u, 0x29u, 0xCCu,
    0x10u, 0x7Bu, 6u, /* offset 4219 */
        0x1Eu, 0x22u, 0x28u, 0x30u, 0x38u, 0x3Cu,
    0x10u, 0x83u, 64u, /* offset 4227 */
        0x14u, 0x14u, 0x0Au, 0x1Eu, 0x0Au, 0x0Fu, 0x0Fu, 0x0Fu, 0x00u, 0x00u, 0x0Au, 0x0Au,
        0x00u, 0x14u, 0x23u, 0x32u, 0x41u, 0x0Fu, 0x14u, 0x1Eu, 0x28u, 0x06u, 0x06u, 0x06u,
        0x06u, 0x08u, 0x08u, 0x08u, 0x08u, 0x0Au, 0x0Au, 0x0Au, 0x0Au, 0x0Eu, 0x0Eu, 0x0Cu,
        0x0Cu, 0x00u, 0x02u, 0x32u, 0x05u, 0x18u, 0x14u, 0x28u, 0x3Cu, 0x50u, 0x14u, 0x1Eu,
        0x28u, 0x32u, 0x3Cu, 0x46u, 0x14u, 0x14u, 0x14u, 0x14u, 0x14u, 0x14u, 0x1Eu, 0x1Eu,
        0x1Eu, 0x19u, 0x19u, 0x19u,
    0x10u, 0x0Eu, 8u, /* offset 4110 */
        0x28u, 0xA0u, 0x29u, 0x68u, 0x2Au, 0x30u, 0x2Au, 0xF8u,
    0x10u, 0xC3u, 4u, /* offset 4291 */
        0x7Du, 0x78u, 0x64u, 0x50u,
    0x10u, 0x16u, 8u, /* offset 4118 */
        0x27u, 0x10u, 0x29u, 0x68u, 0x2Bu, 0x2Au, 0x2Bu, 0x8Eu,
    0x10u, 0xC7u, 11u, /* offset 4295 */
        0x55u, 0x7Du, 0x7Du, 0x50u, 0x06u, 0x1Eu, 0x0Fu, 0x32u, 0x14u, 0x82u, 0x0Au,
    0x10u, 0x1Eu, 2u, /* offset 4126 */
        0x2Bu, 0x8Eu,
    0x10u, 0xD2u, 2u, /* offset 4306 */
        0x18u, 0x03u,
    0x10u, 0xE4u, 4u, /* offset 4324 */
        0x03u, 0x0Au, 0x32u, 0x64u,
    0x10u, 0xECu, 12u, /* offset 4332 */
        0x0Au, 0x1Eu, 0x3Cu, 0x3Cu, 0x08u, 0x0Fu, 0x19u, 0x28u, 0x46u, 0x2Du, 0x1Eu, 0x1Eu,
    0x10u, 0xF9u, 2u, /* offset 4345 */
        0x05u, 0x1Eu,
};
#endif

const hc_preset_t hc_engine_presets[] = {
    { 0u, 0, 0u, 0u, 0u, 0u }, /* Custom / user defined - populates nothing by design */
#if 0 /* hanicore_presets.NOT_COMPILED */
    { 1u, runs_vag_18t_me75_awt, 1991u, 0x03C2u, 0u, 3186u }, /* VAG 1.8T DBW */
#endif
#if !HC_PRESET_C4
    { 4u, runs_bosch_me711_board, 18u, 0x02F9u, 1u, 57u }, /* Board defaults - routing only, no engine - BOARD DEFAULT */
#endif
#if !HC_PRESET_C4
    { 3u, runs_vag_18t_me711, 1983u, 0x02F9u, 0u, 3167u }, /* VAG 1.8T DBW */
#endif
#if HC_PRESET_C4 && !HC_PRESET_DC
    { 5u, runs_vag_me71_c4_board, 83u, 0x030Du, 1u, 191u }, /* Board defaults - routing only, no engine - BOARD DEFAULT */
#endif
#if 0 /* hanicore_presets.NOT_COMPILED */
    { 6u, runs_audi_27t_me71, 1838u, 0x030Du, 0u, 2895u }, /* Audi 2.7T biturbo V6 */
#endif
#if HC_PRESET_DC
    { 7u, runs_me75_dc_board, 135u, 0x03C2u, 1u, 252u }, /* Board defaults - routing only, no engine - BOARD DEFAULT */
#endif
#if HC_PRESET_BFB
    { 10u, runs_vag_18t_me75_bfb, 1974u, 0x03C2u, 0u, 3141u }, /* VAG 1.8T BFB (Audi A4 B7) */
#endif
#if 0 /* hanicore_presets.NOT_COMPILED */
    { 9u, runs_vag_18t_me71_c4, 1973u, 0x030Du, 0u, 3137u }, /* VAG 1.8T DBW */
#endif
#if !HC_PRESET_C4
    { 8u, runs_audi_27t_me711, 1840u, 0x02F9u, 0u, 2903u }, /* Audi 2.7T biturbo V6 */
#endif
};

#if HC_PRESET_BFB
const unsigned char hc_engine_preset_count = 3u;
#elif HC_PRESET_DC
const unsigned char hc_engine_preset_count = 2u;
#elif HC_PRESET_C4
const unsigned char hc_engine_preset_count = 2u;
#else
const unsigned char hc_engine_preset_count = 4u;
#endif


static unsigned char HC_COLD preset_flagged(unsigned char flag)
{
    unsigned char i;

    for (i = 0u; i < hc_engine_preset_count; i++) {
        if (hc_engine_presets[i].board_default == flag
            && hc_engine_presets[i].target_id == hc_pin_target_id) {
            return hc_engine_presets[i].id;
        }
    }
    return 0u;
}

unsigned char HC_COLD hc_preset_fresh_tune_id(void)
{
    return preset_flagged(2u);
}

unsigned char HC_COLD hc_preset_board_default_id(void)
{
    unsigned char i;

    for (i = 0u; i < hc_engine_preset_count; i++) {
        if (hc_engine_presets[i].board_default == 1u
            && hc_engine_presets[i].target_id == hc_pin_target_id) {
            return hc_engine_presets[i].id;
        }
    }
    return 0u;
}

static const hc_preset_t *preset_for(unsigned char id)
{
    unsigned char i;

    for (i = 0u; i < hc_engine_preset_count; i++) {
        if (hc_engine_presets[i].id == id) {
            return &hc_engine_presets[i];
        }
    }
    return 0;
}

unsigned char HC_COLD hc_preset_apply_engine_active(unsigned char id)
{
    unsigned int k;
    const hc_preset_t *p = preset_for(id);

    if (p == 0) {
        return 1u;
    }
    if (p->target_id != 0u && p->target_id != hc_pin_target_id) {
        return 2u;
    }
    for (k = 0u; k < p->n_bytes; ) {
        unsigned int off = ((unsigned int)p->runs[k] << 8) | p->runs[k + 1u];
        unsigned char n = p->runs[k + 2u];
        k += 3u;
        while (n--) {
            hc_cal_set_u8(off++, p->runs[k++]);
        }
    }
    hc_cal_set_u8(CFG_U_ENGINE_PRESET, id);
    return 0u;
}

unsigned char HC_COLD hc_preset_apply_engine(unsigned char id, unsigned int rpm)
{
    unsigned int k;
    const hc_preset_t *p = preset_for(id);

    if (p == 0) {
        return HC_PRESET_NO_SUCH;
    }
    if (p->target_id != 0u && p->target_id != hc_pin_target_id) {
        /* The preset names physical connector pins, and a connector pin means
           nothing until you say which ECU it is on. Applying an ME7.5 preset
           to a Bosch board would route injectors by number onto whatever
           those numbers happen to be over there. */
        return HC_PRESET_WRONG_BOARD;
    }
    if (rpm != 0u) {
        return HC_PRESET_NOT_STOPPED;
    }
    /* ONE TRANSACTION (V86). Every value is staged into DESIRED with its old
       byte logged; the WHOLE resulting page is validated; a refusal puts
       every staged byte back, so nothing - not DESIRED, not ACTIVE, not a
       LIVE calibration field - is left half-applied. Only a page that
       validates goes through the ordinary per-field apply policy. Never a
       Burn: that stays the tuner's own action. */
    hc_cfg_mgr_txn_begin();
    for (k = 0u; k < p->n_bytes; ) {
        unsigned int off = ((unsigned int)p->runs[k] << 8) | p->runs[k + 1u];
        unsigned char n = p->runs[k + 2u];
        k += 3u;
        while (n--) {
            hc_cfg_mgr_txn_put_u8(off++, p->runs[k++]);
        }
    }
    /* The preset id is itself a configuration field, so a page tells you what
       it was seeded from. Nothing reads it back except the user interface. */
    hc_cfg_mgr_txn_put_u8(CFG_U_ENGINE_PRESET, id);
    if (hc_cfg_mgr_txn_commit(rpm) != HC_VAL_OK) {
        return HC_PRESET_PAGE_INVALID;
    }
    return HC_PRESET_APPLIED;
}

