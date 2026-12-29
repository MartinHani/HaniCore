#!/usr/bin/env python3
r"""
hanicore_presets.py - engine and component presets, WITH PROVENANCE.

    py tools\config_source\hanicore_presets.py         list them
    py tools\config_source\hanicore_presets.py --gaps  list what was removed

A PRESET IS ONLY A FUNCTION THAT FILLS IN ORDINARY CONFIGURATION FIELDS.
No runtime code may branch on which preset was applied. Every value a preset
writes stays editable afterwards, and every value it writes has to come from
somewhere in this repository.

WHAT WAS REMOVED, AND WHY. The first version of this data shipped:

  * injector dead-time curves [1900, 1720, 1540, 1360, 1180, 1000, 820, 640]
    and [1750, 1580, 1410, 1240, 1070, 900, 730, 560] for two named Bosch part
    numbers, marked VERIFIED. Both are arithmetic sequences - constant -180 and
    constant -170 per step. Injector dead time against battery voltage is not
    linear; a straight line is what you draw when you do not have the data.
  * coil dwell curves for two named VAG part numbers, one of them also a
    perfect arithmetic sequence (-52 per step), marked VERIFIED.
  * MAP sensor transfer functions for three named Bosch part numbers, marked
    VERIFIED, with no datasheet anywhere in the tree.
  * a Bosch V8 preset routing injectors 5..8 to connector pins 15/14/13/12
    and coils 5..8 to 51/52/53/54. Bosch's own connector sheet makes those the
    four LSU lambda-2 wires, and a lambda wire, a lambda wire, the 5 V sensor
    supply and the road-speed input. See tools/config_source/data/me71_connector_121.csv.
  * mainRelayPin 21 and secRelayPin 121 on every preset. Connector pin 21 is
    ZAS2_S, "Zylinderabschaltung 2"; connector pin 121 carries no signal at
    all in Bosch's maximum-scope sheet.

None of that is here now. A preset that cannot prove a number leaves the field
unassigned, and `GAPS` below says so out loud. An empty field is a tuner's
five minutes; a fabricated dead-time curve is a lean cylinder.
"""
from __future__ import annotations

import sys
from dataclasses import dataclass, field as dc_field
from pathlib import Path

sys.path.insert(0, str(Path(__file__).resolve().parents[2] / "tools" / "lib"))
import hcpaths  # noqa: F401,E402  (puts every tools/ and tests/ module on sys.path)

from hanicore_config_schema import EvidenceClass  # noqa: E402

PIN_NONE = 255


@dataclass
class Value:
    """One preset value and the reason it is allowed to exist."""
    value: object
    evidence: EvidenceClass
    source: str


@dataclass
class Preset:
    ident: int
    key: str
    name: str
    target: str                      # the hardware descriptor it assumes, or ""
    values: dict[str, Value] = dc_field(default_factory=dict)
    gaps: dict[str, str] = dc_field(default_factory=dict)
    board_default: bool = False
    """THE BOARD'S OWN DEFAULT ROUTING, applied to a FRESH page.

    Exactly one preset per `target` may set this. It is the answer to "what
    is this ECU, with nothing configured yet" - and it is the difference
    between a fresh page that validates and one whose crank pin reads 0xFF
    until somebody types 82 into TunerStudio.

    IT IS STILL ONLY A PRESET. Every value it writes stays editable, no
    runtime code branches on it, and it may not contain a number this
    repository cannot source - the rules above do not relax because this one
    is applied automatically. What it buys is that the seed no longer has to
    choose between "invent a pin" and "ship a page that cannot run"."""
    fresh_tune: bool = False
    """THE BOARD'S ENGINE BASE TUNE ON A FRESH PAGE (owner, 2026-11-02:
    "the 2.7T ECU should default to the 2.7T preset, the 018DC and the
    Porsche to the 1.8T"). Applied right after the board_default routing,
    so a fresh or fallen-back page is that engine's tune. At most one per
    `target`; the 4F image (which shares the Porsche's presets) skips it -
    no engine is assumed on the 4F. Every base tune leaves dbwEnable 0."""


V = EvidenceClass.VERIFIED
P = EvidenceClass.PROBABLE

# --------------------------------------------------------------------------
# Sources, written once.
# --------------------------------------------------------------------------
S_IOMAP75 = "ME7.5-archive/HANICORE_ENGINE_IO_MAP.md"
S_HCCFG = "firmware/config/hcconfig.c hc_cfg_defaults() - the shipping " \
          "firmware defaults, themselves sourced from reference/pinouts/Pinout.xlsx " \
          "driver sheets (30344 / 30397)"
S_CONN = "tools/config_source/data/me71_connector_121.csv <- Bosch Steckerb. ME7.1.XLS"
S_PORTMAP = "tools/config_source/data/me711_iomap.csv <- Bosch me7_port.xls, the " \
            "OEM ME7.1.1's own column"
S_TRIGEV = "ME7.1.1 trigger evidence (OEM firmware trigger setup, bench captures)"
# The stock AWT-family ME7.5 image (restored 2026-10-10 at the owner's
# request: the AWT preset carries the stock engine's own values again).
S_BIN = ("EXACT TARGET BINARY reference/ME7Sum/bins/4B0906018DC.bin (stock "
         "'4B0906018DC 1.8L R4/5VT', SW 4016.31): ")
S_HCTARGET711 = "firmware/targets/me711/hctarget.h"


ENGINE_PRESETS: list[Preset] = [
    Preset(0, "CUSTOM", "Custom / user defined", "",
           values={},
           gaps={"everything": "By design. Nothing is populated."}),

    Preset(1, "VAG_18T_ME75_AWT", "VAG 1.8T AWT (ME7.5 image only)",
           "ME75_4B0906018DC",
           values={
               # Engine description
               "cylinders": Value(4, V, S_HCCFG),
               "strokes": Value(4, V, S_HCCFG),
               "tdcCylDegX10": Value([0, 5400, 1800, 3600], V,
                                     S_HCCFG + " - awt_tdc[], firing order 1-3-4-2"),
               "cylBank": Value([1, 1, 1, 1], V,
                                "an inline four has one bank; no evidence needed "
                                "beyond the cylinder count"),
               # Crank trigger
               "syTeeth": Value(60, V, S_HCCFG),
               "syGap": Value(2, V, S_HCCFG),
               "trigEdge": Value(0, V, S_HCCFG),
               "trigGapRatioX10": Value(25, V, S_HCCFG),
               "trigMinTeeth": Value(6, V, S_HCCFG),
               "trigTimeoutMs": Value(200, V, S_HCCFG),
               "trigDecoder": Value(1, V,
                                    "60-2 is a missing-tooth wheel; SY_TEETH/SY_GAP "
                                    "in " + S_HCCFG),
               "camEnable": Value(1, V, S_HCCFG),
               # Speeds
               "revMax": Value(7500, V, S_HCCFG),
               "revMin": Value(80, V, S_HCCFG),
               # Legacy channel indices, in CYLINDER order
               "injChannel": Value([0, 3, 1, 2], V,
                                   S_HCCFG + " - awt_chan[]; the board's output "
                                   "channels are numbered in FIRING order"),
               "ignChannel": Value([0, 3, 1, 2], V, S_HCCFG + " - awt_chan[]"),
               # Physical connector pins, in CYLINDER order.
               # EVn/ZUEn are firing-order indices: EV1=N30=cyl1, EV2=N32=cyl3,
               # EV3=N33=cyl4, EV4=N31=cyl2, so cylinder order is 96/89/97/88.
               "injPin": Value([96, 89, 97, 88], V,
                               S_IOMAP75 + " injection table: CJ920 E1..E4 -> "
                               "pins 96/97/88/89 = N30/N32/N33/N31 = cylinders "
                               "1/3/4/2"),
               "ignPin": Value([102, 95, 103, 94], V,
                               S_IOMAP75 + " ignition table: CK110 E1..E4 -> "
                               "pins 102/103/94/95 = N70/N291/N292/N127 = "
                               "cylinders 1/3/4/2"),
               # Sensors
               "pinCrank": Value(82, V, S_IOMAP75 + " G28+ = pin 82 -> P2.15/CC15"),
               "pinCam1": Value(86, V, S_IOMAP75 + " G40 = pin 86 -> P2.8/CC8"),
               "pinMap": Value(101, V, S_IOMAP75 + " G31 charge air = pin 101 -> AN14"),
               "pinClt": Value(93, V, S_IOMAP75 + " G62 = pin 93 -> AN10"),
               "pinTps1": Value(92, V, S_IOMAP75 + " J338 p1 = pin 92 -> AN1"),
               "pinTps2": Value(84, V, S_IOMAP75 + " J338 p4 = pin 84 -> AN3"),
               "pinApp1": Value(35, V, S_IOMAP75 + " G79 = pin 35 -> AN8"),
               "pinApp2": Value(34, V, S_IOMAP75 + " G185 = pin 34 -> AN9"),
               "pinVbat": Value(26, V, S_IOMAP75 + " battery = pin 26 -> AN5"),
               "pinFuelPump": Value(65, V, S_IOMAP75 + " fuel pump relay = pin 65"),
               "pinBoost": Value(104, V, S_IOMAP75 + " LDR/SU = pin 104 -> P7.1"),
               "pinMaf": Value(29, P, S_IOMAP75 + " G70 = pin 29, but WHETHER it "
                                     "is analog AN0 or a frequency on CC17 is "
                                     "unresolved and that document says so"),
               # Correlation: this pair really is opposite, and it is stated.
               "tpsCorrelation": Value(0, V,
                                       S_IOMAP75 + " 'Throttle position 2 ... "
                                       "opposing slope'"),
               "appCorrelation": Value(0, P,
                                       S_IOMAP75 + " 'Two tracks each for "
                                       "throttle and pedal, with opposing "
                                       "slopes' - stated for the pair, measured "
                                       "for the throttle"),
               "stoichAfrX100": Value(1470, V,
                                      "gasoline stoichiometry, a fuel property "
                                      "and not a hardware claim"),
           },
           gaps={
               "pinIat": "G42 intake air is on the CG650 ASIC (PXAN1), not a "
                         "C167 ADC channel. " + S_IOMAP75 + " gives connector "
                         "pin 17 / AN13 as the place to MOVE it to, which is a "
                         "wiring change, not a default.",
               "pinMainRelay": "J271 is driven through the ASIC/KL15 path, not "
                               "a freely assignable CPU pin.",
               "displacementCc": "1781 cc is common knowledge about the engine "
                                 "but is not stated anywhere in this repository, "
                                 "and a preset may not import facts from outside "
                                 "it.",
               "injFlowCcMin / injRefPressureKpa": "no injector part number or "
                                                   "flow figure exists in the tree.",
               "dwell curves / deadtime curves": "no component datasheet in the "
                                                 "tree. The firmware's own "
                                                 "defaults stay in force.",
           }),

    # ======================================================================
    # THE BOARD DEFAULT - ROUTING AND BOARD FACTS, AND NO ENGINE AT ALL
    # ======================================================================
    #
    # WHY THIS IS SEPARATE FROM AN ENGINE PRESET, which is the thing that had
    # to be learned. Preset 2 was the V8 DONOR ENGINE (removed 2026-10-31,
    # owner) and it legitimately declares
    # cylinders = 8; it also, legitimately, CANNOT declare tdcCylDegX10,
    # because the M48 firing order is in no document in this repository and
    # the project rules forbid inventing one. Seeding preset 2 into a fresh
    # page therefore produced eight cylinders whose TDC angles were all zero,
    # and hc_validate() refused it with FAULT_TDC - "two cylinders at the same
    # angle is a configuration in which one of them never fires", which is
    # exactly right and exactly what should happen.
    #
    # The mistake was asking an ENGINE preset to be a BOARD default. A board
    # default's job is the part that is true of this ECU whatever is bolted to
    # it: which cavity the crank arrives on, which cavity each sensor arrives
    # on, and where the ASIC analog window sits. Engine geometry belongs to
    # whichever engine preset the tuner picks, and hcconfig.c's core defaults
    # already leave a VALID four-cylinder geometry behind - real, distinct TDC
    # angles - so a page seeded with routing alone validates and runs.
    #
    # Nothing here is an engine claim. No cylinder count, no stroke count, no
    # TDC table, no injector or coil routing, no displacement.
    Preset(4, "BOSCH_ME711_BOARD",
           "Board defaults - routing only, no engine",
           "BOSCH_ME711", board_default=True,
           values={
               # The one number this whole milestone turned on.
               "pinCrank": Value(82, P,
                                 S_CONN + " pin 82 = DZG+_S, and " + S_PORTMAP +
                                 " MAIN P2.15/CC15 = KWDG. PHYSICALLY EXERCISED "
                                 "on this ECU: crank sync at 199 and ~1984 rpm "
                                 "with sync loss count 0. The cavity is rated "
                                 "PROBABLE by " + S_TRIGEV + " until continuity "
                                 "is measured - but it is the cavity that works."),
               "pinCam1": Value(86, P, S_CONN + " pin 86 = PHA1_S "
                                       "Phasensignal1 (Nockenwelle); " +
                                       S_PORTMAP + " MAIN P2.8/CC8 = NWDG. NOT "
                                       "physically exercised - no cam is wired "
                                       "to this ECU."),
               "pinCam2": Value(87, P, S_CONN + " pin 87 = PHA2_S; " + S_PORTMAP +
                                      " MAIN P2.9/CC9 = NWDG2. NOT physically "
                                      "exercised."),
               # SYNC_CRANK_ONLY, and it is a SAFE DEFAULT rather than an engine
               # claim: it is the only mode that runs with no cam wired, and the
               # V8 donor's four equally spaced cam references cannot resolve a
               # 720 degree cycle in any case.
               "syncMode": Value(1, V,
                                 "SYNC_CRANK_ONLY - the only sync mode runnable "
                                 "with no cam wired, and the mode V60's real "
                                 "TunerStudio acceptance ran in."),
               "pinTps1": Value(92, P, S_CONN + " pin 92 = IP1_S; " + S_PORTMAP +
                                      " MAIN P5.1/AN1 = IP1S, both ME7.1.1 "
                                      "columns agree"),
               "pinTps2": Value(84, P, S_CONN + " pin 84 = IP2_S; " + S_PORTMAP +
                                      " MAIN P5.3/AN3 = IP2S"),
               "pinApp1": Value(35, P, S_CONN + " pin 35 = SP1_S; " + S_PORTMAP +
                                      " MAIN P5.8/AN8 = SPS1/DKG"),
               "pinApp2": Value(34, P, S_CONN + " pin 34 = SP2_S; " + S_PORTMAP +
                                      " MAIN P5.9/AN9 = SPS2"),
               "pinFuelPump": Value(65, V,
                                    S_CONN + " pin 65 = EKPR, and " + S_PORTMAP +
                                    " row 68 MAIN P2.12/CC12IO = EKP, both "
                                    "ME7.1.1 columns agreeing, into a CJ920 "
                                    "low-side driver. the project rules "
                                    "records cavity 65 as the VERIFIED DEFAULT "
                                    "for the logical FUEL_PUMP."),
               # THE AMBIENT-PRESSURE WINDOW, AND IT IS A MEASUREMENT.
               #
               # Never seeded, so it read 0 - and 0 is not "unset", it is a
               # legal window position four words early. hchal_me711.c picks 4
               # at init and hcmain_me711.c lets the PAGE override it, so every
               # boot pulled the window off the ADDAT block and slot 8 - which
               # the .ini reads as the ambient sender - carried ADC channel 4.
               #
               # MEASURED ON THIS ECU 2026-09-16, both directions, no reflash:
               #   base 0 -> s5500Idx 0x0000, slot 8 = ch 4, raw 1023 -> 1264 hPa
               #   base 4 -> s5500Idx 0xFFFF, slot 8 = ch 8, raw  806 ->  996 hPa
               # 1264 hPa is exactly the figure that was reported as wrong.
               "s5500WindowBase": Value(4, V,
                                        "hchal_me711.c S5500_BASE_DEFAULT, and "
                                        "PHYSICALLY MEASURED on this ECU: base "
                                        "4 is the only position where all "
                                        "sixteen window slots decode as ADDAT "
                                        "channels 0..15, s5500Idx = 0xFFFF. "
                                        "bench measurements"
                                        "01_BARO_ROOT_CAUSE/"),
               # 2026-09-29: the lamp stage is a board fact (not yet on a meter), so
               # the board default names it and carries the lamp test timing
               # - but leaves the lamp OFF until an engine preset turns it on
               "pinMil": Value(47, P, "me711.pdf W12 sheet: LUES2_PX70 -> CJ920 -> cavity 47 A_S_LUES2/A_S_SPOEKUE/A_S_MIL (SAME-GENERATION); family table 47 = MIL_S"),
               "celEnable": Value(0, V, "off on the bare board"),
               "celTestEnable": Value(1, V, "project decision: ON 3 s, OFF 1 s"),
               "celTestOnMs": Value(3000, V, "project decision: 3.0 s"),
               "celTestGapMs": Value(1000, V, "project decision: 1.0 s"),
               # 2026-09-29: the OEM's cam-valve PWM frequency - a board fact
               "vvtFreqHz": Value(250, V, "OEM key-on PWM init [BIN 0x8C0D78] "
                                  "PP 0x09C3 at fCPU/64 = 250 Hz"),
           },
           gaps={
               "pinVbat": "NO CONNECTOR CAVITY ON THIS BOARD. This preset "
                   "carried cavity 26, which is correct for the ME7.5 board and "
                   "wrong for the ME7.1.1: me711.pdf draws cavity 26 as "
                   "E_A_TANS into TANS_PXA51, the PERIPHERAL ASIC, while the "
                   "main CPU analog block reads UBAT_PA55 on AN5 - an INTERNAL "
                   "RAIL with no cavity at all. The family workbook lists "
                   "cavity 26 as TAN_S|UBE_S and the descriptor generator "
                   "resolved the UBE variant to AN5, which is the wrong variant "
                   "for this board. Battery sense belongs to the HAL's "
                   "TGT_ADC_BATT_CH and needs no routing field. Caught by "
                   "me711_preset_routing_proof once the ME7.1.1 sheet layer "
                   "landed.",
               "cylinders / strokes / tdcCylDegX10": "DELIBERATELY ABSENT. A "
                   "board default is not an engine. hcconfig.c's core defaults "
                   "leave a valid four-cylinder geometry with real distinct TDC "
                   "angles, and an engine preset or the tuner replaces it. "
                   "Seeding the V8 donor's cylinders = 8 here is what produced "
                   "eight cylinders at TDC 0 and a FAULT_TDC refusal.",
               "injPin / ignPin": "Not board facts - they are per cylinder, and "
                   "the cylinder-to-cavity map needs a firing order. The donor "
                   "V8's is unknown (preset 2's gaps say why); the 1.8T's is in "
                   "preset 3. Note also that only SIX cavities on this board "
                   "carry INJ_OUT - 88, 89, 96, 97, 112, 113 - because EV7 and "
                   "EV8 (cavities 24 and 23) are inside the LOCKED 18..24 "
                   "block, so a fresh eight-cylinder page could not route all "
                   "eight injectors even with a firing order.",
               "pinMap / pinClt / pinIat": "Not routable to this CPU converter. "
                   "TMOT and TANS are on the peripheral ASIC and reach the CPU "
                   "only inside the S5500 frame; and AN14's two ME7.1.1 columns "
                   "disagree (TAGR vs DSS), so no manifold-pressure cavity is "
                   "established either.",
               "pinMainRelay": "Cavity 21 is KL15, a power input. Cavity 23 is "
                   "the real main-relay drive and THE MAIN CPU DOES NOT OWN IT "
                   "- the project rules. Left unset deliberately.",
               "pinBoost": "LDR is the peripheral ASIC P7.2/POUT2, which is "
                   "also the DBW bridge IN1, and the two ME7.1.1 columns "
                   "disagree (LDR vs HYLUE). No HaniCore write path exists.",
           }),

    # 2026-09-26 NAMING: a preset name describes the ENGINE/VEHICLE, never the ECU -
    # the hardware target is fixed (operator, 2026-09-26). "(AWT)" because the
    # routing below is the AWT harness after its connector adaptation (IAT
    # 85 -> 26, relay drive 21 -> 23) and the firing-order tables are awt_*.
    Preset(3, "VAG_18T_ME711", "VAG 1.8T DBW",
           "BOSCH_ME711",
           values={
               # THE FIRST REAL ENGINE. A VW/Audi 1.8T in a Porsche ME7.1.1
               # ECU: the engine description comes from the 1.8T, the pin
               # numbers from Bosch's ME7.1.1 connector sheet, and nothing is
               # imported from outside this repository.
               #
               # WHY THIS PRESET CAN WRITE injPin/ignPin WHEN THE V8 ONE
               # CANNOT: the V8's blocking gap is the M48 firing order, which
               # is not stated anywhere in the tree. The 1.8T's IS - the
               # shipping firmware defaults carry awt_tdc[] and awt_chan[] for
               # firing order 1-3-4-2 - so the cylinder-to-cavity map can be
               # written down without inventing it.
               "cylinders": Value(4, V, S_HCCFG),
               "strokes": Value(4, V, S_HCCFG),
               "tdcCylDegX10": Value([0, 5400, 1800, 3600], V,
                                     S_HCCFG + " - awt_tdc[], firing order "
                                     "1-3-4-2"),
               # 2026-10-01: the NAMED order computes the TDCs above (rusEFI
               # FO_1_3_4_2 = 1); the angles stay for CUSTOM
               "firingOrder": Value(1, V, "1-3-4-2, VAG inline four"),
               "cylBank": Value([1, 1, 1, 1], V,
                                "an inline four has one bank"),

               # ---- crank trigger: the 1.8T wheel ----------------------
               "syTeeth": Value(60, V, S_HCCFG),
               "syGap": Value(2, V, S_HCCFG),
               "trigEdge": Value(0, V, S_HCCFG),
               "trigGapRatioX10": Value(25, V, S_HCCFG),
               "trigMinTeeth": Value(6, V, S_HCCFG),
               "trigTimeoutMs": Value(200, V, S_HCCFG),
               "trigDecoder": Value(1, V,
                                    "TRIGDEC_MISSING_TOOTH. The wheel is 60-2 "
                                    "and the generic rule describes it. The "
                                    "recovered ME7.1.1 two-history decoder "
                                    "(3) also runs on this board and stays "
                                    "selectable - this is a default, not a "
                                    "restriction."),
               "camEnable": Value(1, V,
                                  "the 1.8T has a cam sensor and this board "
                                  "captures NWDG on CC8"),
               # SYNC_CRANK_ONLY, AND IT USED TO BE SYNC_CAM1_CYCLE (2).
               #
               # A cam cycle mode is where this engine ENDS UP, and it is the
               # case cam cycle sync exists for - an inline four with one cam
               # sensor. But 2026-09-16 made hc_validate() ask the runtime's question
               # in the runtime's terms: a cam cycle mode now
               # requires camEnable AND an ODD, non-zero CFG_U_CAM_REFS,
               # because an even equally spaced set maps onto itself under a
               # 360-degree shift and resolves nothing.
               #
               # camRefX10 is BLOCKED ON A MEASUREMENT - no cam edge has ever
               # reached this ECU (bench) - so the gap below stands and the number
               # must not be invented.
               #
               # DECLARING MODE 2 ANYWAY MADE THE PRESET UNAPPLIABLE. Measured
               # on 2026-09-16: applying preset 3 and calling hc_validate() returns
               # 0x0010 FAULT_SYNC naming CFG_U_CAM_REFS - and 12M/3's rule is
               # that "a page hc_validate() refused can never reach a motor,
               # however it is armed". A factory preset for the FIRST ENGINE
               # that cannot be applied is the same defect 12K/3 found when
               # this preset routed the main relay into a power input.
               #
               # the project rules: "an incomplete preset with a named gap is
               # correct". Crank-only is what this configuration can actually
               # run TODAY - both strategies here are batch/wasted, and 12M/2
               # records that neither needs to know which revolution it is in.
               # The cam pin and camEnable stay, so the hardware is still
               # described; only the claim about what is RESOLVED steps back.
               # 2026-09-29: CYCLE SYNC FROM THE CAM, SEQUENTIAL WITH A FALLBACK. The
               # quick-start wheel's LEVEL at camPhaseAngleX10 decides the half
               # (camPhaseMode 1 below; alternation measured on the car, 2026-09-27:
               # 194/194). Until the cycle is confirmed the sequential
               # strategies run their fallback (wasted COP + two half pulses),
               # which needs crank sync only - so this page starts exactly as
               # the 2026-09-27..2026-09-28 batch/wasted page did (the maintainer's design notes).
               "syncMode": Value(2, P,
                                 "SYNC_CAM1_CYCLE - the quick-start cam on 86 "
                                 "(LEVEL method); docs/firmware/design/ME711_CAM_QUALIFICATION.md"),
               "revMax": Value(7500, V, S_HCCFG),
               "revMin": Value(80, V, S_HCCFG),

               # ---- outputs, in CYLINDER order -------------------------
               # EVn / ZUEn are FIRING-ORDER indices. With 1-3-4-2:
               #   cyl1 = EV1 = cavity 96      cyl2 = EV4 = cavity 89
               #   cyl3 = EV2 = cavity 97      cyl4 = EV3 = cavity 88
               # 2026-09-26: slots 5..12 are written NONE. A four-cylinder preset
               # applied over a page that routed more must not leave a live
               # fifth injector behind; "no cylinder 5" needs no evidence.
               "injPin": Value([96, 89, 97, 88] + [PIN_NONE] * 8, P,
                               S_CONN + " EV1..EV4 = 96/97/88/89, mapped "
                               "through firing order 1-3-4-2. Cavity numbers "
                               "PROBABLE until continuity is measured on a "
                               "Porsche board - the sheet is a VW ME7.1."),
               "ignPin": Value([102, 95, 103, 94] + [PIN_NONE] * 8, P,
                               S_CONN + " ZUE1..ZUE4 = 102/103/94/95, same "
                               "mapping. NOTE these are 'Zuendendstufe "
                               "extern': the ignition output stages are "
                               "OUTSIDE this ECU, so the cavity carries a "
                               "trigger and not coil current."),
               "injChannel": Value([0, 3, 1, 2], V,
                                   S_HCCFG + " - awt_chan[]; output channels "
                                   "are numbered in FIRING order"),
               "ignChannel": Value([0, 3, 1, 2], V, S_HCCFG + " - awt_chan[]"),

               # ---- position and analog --------------------------------
               "pinCrank": Value(82, P, S_CONN + " pin 82 = DZG+_S; " +
                                 S_PORTMAP + " MAIN P2.15/CC15 = KWDG"),
               "pinCam1": Value(86, P, S_CONN + " pin 86 = PHA1_S; " +
                                S_PORTMAP + " MAIN P2.8/CC8 = NWDG"),
               # 2026-10-01: the AWT has ONE camshaft sensor (G40, on 86). The
               # board default's second-cam route to 87 is not this
               # engine, and it claimed the one free switch input.
               "pinCam2": Value(255, V, "AWT: one cam sensor (G40) on 86; "
                                "cavity 87 stays free for a switch input"),
               "pinTps1": Value(92, P, S_CONN + " pin 92 = IP1_S; " +
                                S_PORTMAP + " MAIN AN1 = IP1S"),
               "pinTps2": Value(84, P, S_CONN + " pin 84 = IP2_S; " +
                                S_PORTMAP + " MAIN AN3 = IP2S"),
               "pinApp1": Value(35, P, S_CONN + " pin 35 = SP1_S; " +
                                S_PORTMAP + " MAIN AN8 = SPS1/DKG"),
               "pinApp2": Value(34, P, S_CONN + " pin 34 = SP2_S; " +
                                S_PORTMAP + " MAIN AN9 = SPS2"),

               # 2026-09-25. THE MAP CAVITY IS RESOLVED BY THE ME7.1.1 SHEET, which the
               # gap note below predated. The port map's two columns disagree
               # on AN14; the ME7.1.1 schematic does not.
               "pinMap": Value(101, P,
                               "reference/schematics/ME711/me711.pdf at 330 dpi "
                               ": cavity 101 "
                               "is drawn E_A_PLADE with E_A_DSS(PSR) beneath, "
                               "into DSS_PA514 = MAIN AN14 - a PRESSURE input. "
                               "The AWT harness brings G31 charge pressure on "
                               "cavity 101 (preset 1). WHICH pressure the "
                               "installed sensor measures is the installation's; "
                               "its transfer function is a pressure-sensor "
                               "component preset, not this."),
               # ---- 2026-09-26: the S5500 temperatures are ROUTED, not left NONE --
               # Cavity 93 E_A_TMOT -> TMOT_PXA50 = ASIC AN0 and cavity 26
               # E_A_TANS -> TANS_PXA51 = ASIC AN1 (the ME7.1.1 schematic, read twice;
               # bench measurements). The
               # HAL has read both since 2026-09-25, accepting a sample only when the
               # ADC's own channel tag matches. Until 2026-09-26 the descriptor gave
               # them NO resource, so the validator refused 93/26 and the page
               # had to say NONE while the ECU read them anyway - a routing
               # field that did not describe the routing. The AWT IAT wire
               # moves 85 -> 26 in the connector adaptation (85 is E_A_DSBKV).
               "pinClt": Value(93, P, "me711.pdf: cavity 93 E_A_TMOT -> "
                               "TMOT_PXA50, ASIC AN0 (S5500 window w00, "
                               "tag-checked in hchal_me711.c s5500_sample)"),
               "pinIat": Value(26, P, "me711.pdf: cavity 26 E_A_TANS -> "
                               "TANS_PXA51, ASIC AN1 (w01). AWT harness IAT "
                               "wire moved 85 -> 26"),
               # ---- 2026-09-26: the execution strategy is PART of the preset -----
               # Until 2026-09-26 the preset left these to whatever the page held, so
               # applying it over a page set to sequential produced a page the
               # validator refuses (sequential needs a cycle; this preset is
               # crank-only). Both below need NO cycle position.
               # 2026-09-29: TRUE SEQUENTIAL, REACHED AUTOMATICALLY. Before cycle
               # sync each cylinder gets two half pulses and a wasted spark
               # (the 2026-09-27..2026-09-28 fuel mass per cylinder, per cycle, and the same
               # sparks); once the cam confirms the cycle each cylinder
               # switches at its own twin event. If the camPhaseLevel
               # assignment is inverted the engine stalls seconds after
               # cycleSync: flip camPhaseLevel (operator card).
               # 2026-10-10: THE FIRST START IS CRANK-ONLY. Which cam LEVEL
               # marks cylinder 1's compression is still unmeasured
               # (ME711_CAM_QUALIFICATION.md step 5): a wrong level puts
               # every sequential spark on the exhaust stroke. Wasted COP
               # and semi-sequential fire on both revolutions and need no
               # cam. Select 2 / 2 once the car shows the cam phase right.
               # 2026-10-11 CAR: sequential with camPhaseLevel 1 ran (rpm sd
               # 1.4 %, lambda 1.00, seqActive 1); level 0 cranked and did not
               # start. Sequential falls back to two halves / wasted COP by
               # itself until the cam has given the cycle (2026-09-29).
               "injStrategy": Value(2, P, "INJ_SEQUENTIAL: car 2026-10-11 "
                                    "ran with camPhaseLevel 1 (wasted "
                                    "fallback until the cycle is known)"),
               "ignStrategy": Value(2, P, "IGN_SEQUENTIAL_COP: car 2026-10-11 "
                                    "(wasted fallback until the cycle)"),
               "injTimingMode": Value(1, P,
                                    "END of injection (Bosch ME7 KFWEE, "
                                    "rusEFI's usual mode)"),
               "injStartDegX10": Value(4400, P,
                                    "JUDGEMENT: injection ends 440 deg BTDC "
                                    "compression = 80 deg before gas-exchange "
                                    "TDC (closed-valve port injection). The "
                                    "AWT image's KFWEE (72..264 deg KW, "
                                    "reference TDC not decodable here) is "
                                    "consistent if referenced to gas-exchange "
                                    "TDC; tune on the car."),
               # ---- 2026-09-29: lambda 1 = the on-board CJ120, bank 1 ------------
               # The AWT G39 plugs straight into the bank-1 cavities (70/51/
               # 71/52, heater low side 5 - the project rules, the ME7.5 C2-2 sheet
               # uses the same cavities). The heater drive polarity is
               # PHYSICAL (2026-09-28 r2, CJ120 heater diagnosis); the envelope is
               # rusEFI's (dew wait, 2 V preheat, 7->12 V ramp, PI on Ri) and
               # lambda reads 0 unless the sensor is READY. Heating a FITTED
               # sensor is the car's first test (physical qualification is
               # not an implementation blocker). DISPLAY
               # AND LOG ONLY: no fuel path reads lambda.
               "lambda1Source": Value(1, P, "LAMBDA_INTERNAL_LSU - AWT G39 "
                                      "on the bank-1 CJ120 (cavities 70/51/71/"
                                      "52, heater 5)"),
               # 2026-10-03: LAMBDA_HEAT_IGNITION - the heater runs on key-on so
               # the LSU is a measurement BEFORE the first crank. rusEFI
               # heater_control.cpp GetNextState() permits heating on supply
               # voltage alone; 2026-10-02 required the engine to be turning, and on
               # this car that meant lambda never became READY at all (~40 s
               # needed, runs were 18..42 s).
               "lambdaHeatPolicy": Value(1, P, "LAMBDA_HEAT_IGNITION - warm "
                                         "the G39 with the key on, as rusEFI "
                                         "does; the car proved the sensor "
                                         "healthy (Ri to 81 ohm) but never "
                                         "ran long enough in one stretch"),
               "lambda1Bank": Value(1, V, "BANK_1 - one bank (inline 4)"),
               "lambda1CylMask": Value(0x000F, V, "cylinders 1..4"),
               "lambda2Source": Value(0, V, "LAMBDA_OFF - one bank"),
               # ---- the two routed auxiliary outputs -------------------
               "pinFuelPump": Value(65, P,
                                    S_CONN + " pin 65 = EKPR; " + S_PORTMAP +
                                    " MAIN P2.12/CC12 = EKP, through a CJ920 "
                                    "0.6 A low-side stage. PROBABLE: polarity "
                                    "and cavity unmeasured. "
                                    "docs/firmware/design/ME711_FUEL_PUMP.md."),

               # ---- 2026-09-25: the S5500 temperatures and the ASIC's N75 -----
               # THE OEM'S OWN CONVERSIONS, read out of this ECU's code. CLT:
               # [BIN 0x88C97A] CALLS 0x833DB8 on the 20-point word curve at
               # 0x81F9C8 (the default of the two the OEM selects between; the
               # other, 0x81F976, is the switched hot-range pull-up). IAT:
               # [BIN 0x88C5CE] CALLS 0x833D44 on the byte curve at 0x819739,
               # axis = raw >> 2. Values are ME7 byte temperatures, x*0.75-48 C,
               # resampled to 16 points (4 dropped where the curve is densest).
               # PROBABLE for the 1.8T: the OEM calibrated them for ITS sensors
               # on THIS board's pull-ups; the G62/G42 are the same Bosch NTC
               # family. The resistor test (CLT_IAT_TEST.md) confirms.
               # 2026-09-27: THE CLT CURVE FOR THE PULL-UP THE BOARD ACTUALLY HAS.
               # the ME7.1.1 schematic: TMOT (cavity 93) has R1120 2.61k up / R1121 38.3k
               # down like TANS, PLUS T1120 BSP171 switching R1123||R1124
               # (681||681 = 340 R) onto it, gated by the ASIC's TMOT_UM_PX212.
               # PHYSICAL: open CLT reads 1015 = 1023*38.3/(38.3+0.301) - the
               # 340 R stage is ON (off would read 958, exactly what open TANS
               # reads). The OEM's second curve [BIN 0x81F976] is the one for
               # that state; 2026-09-26..2026-09-27 used the default [BIN 0x81F9C8], so the
               # AWT's G62 at ~15 C (raw 923) read -40 C. Resampled 20 -> 16
               # (dropped 397/607/462/366, max 0.22 C).
               "cltSensAx": Value([182, 238, 284, 337, 428, 533, 680, 751,
                                   783, 812, 866, 908, 942, 967, 996, 1008], P,
                                  "[BIN 0x81F976] OEM CLT curve, switched "
                                  "340 R pull-up ON, raw counts"),
               "cltSensVal": Value([11432, 11300, 11200, 11100, 10950, 10800,
                                    10600, 10500, 10450, 10400, 10300, 10200,
                                    10100, 10000, 9800, 9600], P,
                                   "[BIN 0x81F976] 143.25..-40 C, 10*C+10000"),
               "iatSensAx": Value([28, 48, 64, 92, 116, 148, 192, 244, 308,
                                   372, 432, 572, 664, 744, 864, 900], P,
                                  "[BIN 0x819739] OEM IAT axis (bytes x4)"),
               "iatSensVal": Value([11403, 11200, 11050, 10900, 10803, 10698,
                                    10600, 10503, 10398, 10323, 10248, 10098,
                                    10000, 9902, 9700, 9602], P,
                                   "[BIN 0x819739] 140.25..-39.75 C"),
               "pinBoost": Value(104, P,
                                 "V79: cavity 104 = LDR, ASIC P7.2, driven "
                                 "through the S5500 frame's P7 image "
                                 "(hcio711.c). The AWT N75 is on 104 too - no "
                                 "reroute. Open loop only on ME7.1.1."),
               # ---- the NATIVE main relay (2026-09-25) -------------------
               "pinMainRelay": Value(23, P,
                                     "Porsche service pinout + me711.pdf: "
                                     "cavity 23 = A_S_HR <- CJ910 pin 16, "
                                     "DME main relay terminal 85. "
                                     "CJ911_Product_Info.pdf (sibling): MR is "
                                     "a low-side stage enabled only by EN1 = "
                                     "KL15 and /EN2 = run-on, so it is a "
                                     "HARDWARE function (MAIN_RELAY_HW). The "
                                     "AWT J271 coil wire (AWT cavity 21) must "
                                     "land here - the internal reroute list. "
                                     "PROBABLE: cavity 23 not yet measured."),
               "mainRelayModeCfg": Value(2, V,
                                         "AUTO - the only mode the native "
                                         "stage can honour; hc_validate "
                                         "refuses OFF/ON on it"),
               # ---- STOCK AWT ENGINE DATA (restored 2026-10-10) -----------------
               # Injector, coil, pressure-sensor, base maps and knock monitor
               # come from the stock AWT ECU's own image (S_BIN). Removed on
               # 2026-10-09; the car then cranked with injector flow 0 = NO
               # FUEL (VEHICLE_CAPTURE_20261010T154357Z). Every value stays an
               # ordinary editable field after APPLY.
               "displacementCc": Value(1781, V, S_BIN +
                   "KUMSRL @0x810E33 = 88/128000 (kg/h)/(rpm*%) = "
                   "30*VH*1.293/100 -> VH 1.762..1.782 L (byte quantisation); "
                   "AWT 81.0 x 86.4 mm = 1781 cc"),
               "injFlowCcMin": Value(301, P, S_BIN +
                   "KRKTE 0.104889 ms/% -> Qstat 213.4 g/min (FR RKTI 11.40) "
                   "-> 300.7 cc/min petrol at HaniCore's 0.745 g/cc. FKKVS "
                   "(+-9 %) is not representable"),
               "injRefPressureKpa": Value(300, P,
                   "FR RKTI 11.40: Qstat is measured at pdr_evmes, 'meist "
                   "3000hPa'; the AWT regulator is manifold-referenced "
                   "(FRLFSDP = 1)"),
               "injPressMode": Value(1, P, "AWT: manifold-referenced 3 bar "
                                     "regulator (FRLFSDP = 1)"),
               "fuelRegKpa": Value(300, P, "3 bar across the injector = the "
                                   "test pressure: factor 1.0"),
               # 0 = the dwell-vs-battery curve decides while cranking too.
               "deadtimeVal": Value([1877, 1850, 1085, 685, 557, 437, 267, 267],
                                    V, S_BIN + "TVUB @0x813EB0 (tinjection_sy "
                                    "/375): 1.877/1.085/0.685/0.437/0.267 ms at "
                                    "7.96/10.00/11.97/14.01/15.98 V"),
               "dwellBattVal": Value([1000, 800, 420, 320, 290, 270, 240, 200],
                                     V, S_BIN + "KFSZT 10.0/8.0/4.2/3.2/2.9/"
                                     "2.7/2.4/2.0 ms at 5.98..17.95 V"),
               "dwellBattAx": Value([598, 803, 1000, 1197, 1302, 1401, 1598,
                                     1795], V,
                   S_BIN + "KFSZT @0x81A6DC ub axis 85..255 x 0.0704 V"),
               "crankingDwellMsX100": Value(0, V,
                   "FR ZUESZ: dwell in start is KFSZT(ub) - the curve above"),
               # ---- LOAD SOURCE: ALPHA-N x INLET PRESSURE -----------------------
               # The AWT's only pressure sensor (cavity 101) measures the
               # pressure BEFORE the throttle, so speed density cannot see
               # throttling. Load is throttle %, and the air is scaled by the
               # measured inlet pressure (ambient, or boost) - Speeduino's
               # alpha-N + multiplyMAP. A failed sensor uses the MAP estimate
               # table (rpm x throttle).
               "mapSensOff": Value(0, P, S_BIN +
                   "DSLOFS -16.4 hPa; the field is unsigned, 0 = +1.6 kPa"),
               "mapSensGrd": Value(2642, P, S_BIN +
                   "DSLGRAD 541.0 hPa/V at 5 V/1024 counts. PROBABLE: cavity "
                   "101's front end on this board is not measured"),
               "loadSource": Value(1, V, "CAL_LOAD_TPS: alpha-N x inlet "
                                   "pressure - the AWT sensor is upstream of "
                                   "the throttle"),
               # THE FUEL MODEL STAYS LEGACY COMPATIBILITY, deliberately.
               # Boosted Alpha-N with measured density equals this with every
               # sensor valid, but not on a fault: Legacy fuels from the
               # pressure estimate table on a pressure-sensor fault, counts a
               # stale reading as valid, and takes 0 C on an IAT fault; the
               # modern model delivers no air without the pressure and takes
               # 20 C. Those are this calibration's fault semantics.
               "fuelModel": Value(0, V, "Choose by load model: keeps the "
                                  "pressure-estimate and IAT fault fallbacks "
                                  "this calibration was made with"),
               # The hardware truth, explicit (a page migrated from the
               # previous layout carries role 0). Neither changes the Legacy
               # arithmetic: the role only feeds the optional pressure-loss
               # cut (off) and the engine-stopped capture; the ambient value
               # only feeds the modern models and the readout.
               "pressureRole": Value(2, V, "cavity 101 is the charge-pressure "
                                     "sensor before the throttle (pvdkdsl_w)"),
               "ambientSource": Value(2, V, "the ECU's onboard barometric "
                                      "sensor, this ECU's own factory "
                                      "transfer (me711_ambient_pressure.py)"),
               "fuelRpmAx": Value([500 + 450 * i for i in range(16)], V,
                                  "HaniCore's default rpm grid, set "
                                  "explicitly"),
               "fuelLoadAx": Value([0, 10, 20, 30, 40, 55, 70, 100, 130, 160,
                                    200, 250, 300, 400, 500, 1000], V,
                                   "throttle %, 0.1 %: dense below 10 % where "
                                   "idle and part load live"),
               # 2026-09-29: EVERY 2-D TABLE BELOW IS [load][rpm] - one LINE per
               # throttle-% row (fuelLoadAx / ignLoadAx / pedalAx), one
               # COLUMN per rpm - exactly as TunerStudio shows it
               # (generate_config.TABLE_ORDER). Until 2026-09-29 they were written
               # [rpm][load] and TunerStudio displayed them transposed.
               # ---- DBW ------------------------------------------------
               "veTable": Value([
                      90,   48,   32,   24,   20,   16,   14,   12,   11,   10,    9,    8,    8,    7,    7,    6,
                     181,   95,   64,   48,   39,   32,   28,   24,   22,   20,   18,   16,   15,   14,   13,   12,
                     301,  159,  106,   79,   64,   53,   46,   40,   36,   32,   29,   27,   25,   23,   21,   20,
                     444,  234,  157,  118,   95,   79,   68,   60,   53,   48,   44,   40,   37,   34,   32,   30,
                     557,  309,  209,  157,  126,  105,   90,   79,   71,   64,   58,   53,   49,   46,   43,   40,
                     680,  448,  302,  226,  181,  152,  130,  113,  100,   90,   83,   76,   70,   65,   61,   57,
                     741,  559,  395,  296,  237,  198,  169,  146,  129,  117,  108,   99,   91,   85,   79,   74,
                     799,  695,  567,  444,  358,  302,  260,  228,  203,  181,  163,  148,  136,  126,  117,  110,
                     820,  758,  671,  578,  492,  423,  369,  325,  290,  260,  235,  212,  192,  178,  166,  156,
                     833,  799,  745,  684,  611,  541,  479,  428,  387,  351,  322,  291,  264,  244,  228,  214,
                     841,  826,  798,  767,  718,  665,  613,  561,  514,  473,  437,  397,  363,  337,  315,  295,
                     845,  841,  829,  819,  796,  773,  750,  715,  678,  640,  596,  551,  509,  474,  443,  416,
                     847,  846,  840,  838,  825,  814,  804,  778,  752,  732,  708,  669,  632,  599,  569,  540,
                     848,  852,  851,  857,  856,  860,  868,  859,  851,  854,  854,  826,  798,  776,  755,  734,
                     849,  853,  854,  863,  864,  872,  885,  881,  879,  891,  899,  876,  853,  836,  822,  806,
                     850,  856,  858,  869,  874,  888,  909,  912,  919,  943,  967,  952,  938,  932,  929,  926,
               ], P, S_BIN + "0.1 % counts (V98r2 u16): stock throttle model "
                  "KFMSNWDK/KLAF/KFURL/KFPRG/KUMSRL solved at 1013 hPa 20 C "
                  "(FR BGMSZS/BGSRM; me711_awt_base_calibration.ve_model); "
                  "MSLG from X505P"),
               "dbwEnable": Value(0, V,
                                  "DELIBERATELY OFF. The throttle body has "
                                  "never been driven, no calibration below is "
                                  "measured, and a preset must not arm a "
                                  "motor. A tuner turns this on after the "
                                  "bench procedure in "
                                  "docs/firmware/design/ME711_DBW_PATH.md section 4."),
               "stoichAfrX100": Value(1470, V,
                                      "gasoline stoichiometry, a fuel property"),
               # 2026-09-25: A STARTING POINT FOR THE BOSCH VAG THROTTLE, FROM THE
               # REFERENCE, NOT INVENTED. rusEFI electronic_throttle.cpp
               # setBoschVAGETB() (P 5.12, I 47, D 0.088 at a 500 Hz loop) and
               # the Bosch bias curve (bins 0 1 5 7 14 65 66 100 % -> -15 -15
               # -10 0 19 20 26 28 %, "default position of about 7 % open"),
               # converted to hc_dbw.c's 5 ms raster and 0.1 % units. SOFTWARE
               # REFERENCE IMPLEMENTATION: tune on the body, dbwEnable stays 0.
               "dbwKp": Value(5120, P, "rusEFI setBoschVAGETB pFactor 5.12"),
               "dbwKi": Value(47000, P, "rusEFI setBoschVAGETB iFactor 47 /s"),
               "dbwKd": Value(17600, P, "rusEFI setBoschVAGETB dFactor 0.088 s"),
               "dbwBiasAx": Value([0, 10, 50, 70, 140, 650, 660, 1000], P,
                                  "rusEFI boschBiasBins, 0.1 % units"),
               "dbwBiasVal": Value([850, 850, 900, 1000, 1190, 1200, 1260,
                                    1280], P,
                                   "rusEFI boschBiasValues, +1000 offset, "
                                   "0.1 % duty"),
               # THE GRAB STORES closed -> min AND open -> max, so after it both
               # tracks of both sensors read 0 closed / 1000 open whichever way
               # their voltage runs (hc_dbw_normalise, 2026-09-25): SAME.
               "tpsCorrelation": Value(1, V, "SAME after a Grab calibration"),
               "appCorrelation": Value(1, V, "SAME after a Grab calibration"),

               # ---- 2026-09-27: FIRST-START COMPLETENESS (AWT test 2026-09-26) ------
               # A fresh page + APPLY differed from the car's working page in
               # exactly these: the car only had them from an older bench page.
               # After a full-image flash (blank store) APPLY must be enough.
               "trigSource": Value(1, V,
                   "TRIG_SRC_REAL - the vehicle's own crank/cam; 0 is the "
                   "bench generator only (a fresh page's default)"),
               "fuelPumpMode": Value(1, V,
                   "Auto - prime, crank, run, stop with the engine. 0 is "
                   "'never commanded' (a fresh page's default); the AWT pump "
                   "ran in Auto on the car, 2026-09-26"),
               # 2026-09-27: THE CRANK REFERENCE IS THE EMPIRICAL START VALUE, AND IT
               # IS NOT PROVEN. 2026-09-27: 268.0 cranked ~10 synchronised
               # revolutions with fuel and spark and never fired; 358.0 started
               # the engine within ~4 revolutions twice and idled it. Every
               # geometry reference disagrees with 358 by ~80 deg: rusEFI VAG
               # 90..93, the operator's aftermarket 78, and the car's own
               # cranking tooth-speed ripple (TDC ~55-100
               # deg after the gap-end tooth).
               # 358 is kept because it is the only value that has run the
               # engine; it must be resolved (2026-09-27 tooth profile '!K', bench
               # coil-vs-crank capture) BEFORE ANY LOAD OR BOOST - if the
               # geometry references are right it is ~80 deg over-advanced.
               #
               # (2026-09-26..2026-09-27 text, the geometry chain:) rusEFI VAG 60-2 (vw.cpp setVwAba 93,
               # vw_b6.cpp 90; rusefi_config.txt: globalTriggerAngleOffset =
               # "angle between TDC and the first trigger event, positive =
               # sync point BEFORE TDC"; the 60-2 shape's zero is the first
               # tooth after the gap, trigger_universal.cpp). HaniCore's zero
               # is the same tooth (hctrig_me711.c: the edge ending the gap is
               # physical 0, the next is slot 1 = 6.0 deg) and engine angle =
               # physical + offset with TDC#1 at engine 0, so TDC at physical
               # +92 needs offset -92 = 3600 - 920. Operator's baseline 92.
               # A starting value: the final number is a timing-light
               # calibration with timingModeCfg FIXED (fixedTimingX10 10.0).
               # 2026-09-29: THE PHYSICAL CONVENTION (the maintainer's design notes).
               # trigAngleX10 = where tooth #1 - the first tooth after the
               # gap, the edge that ENDS it - is, in deg after cylinder-1 TDC.
               # The AWT's is -78.0. Evidence: rusEFI's Quick-Start phase with the
               # B6 cam offset -74..-80; the car's compression stalls and
               # tooth ripple put TDC 70..100 deg after tooth #1.
               # THE CAR'S OWN PAGE RAN ON -2.0 (= the old internal 358.0):
               # 76 deg away, which no software coordinate explains
               # (me711_trigger_angle_proof) - it is kept on the car page by
               # the migration and resolved by the tooth profile and the
               # coil-to-cylinder check, not by this preset. -78 fails SAFE:
               # correct, or retarded - never 76 deg over-advanced.
               "trigAngleX10": Value(-780, P,
                   "78.0 deg BTDC: stock AWT grundwert 72 + the 6 deg tooth "
                   "WNWRPS puts the reference mark on; cam/stall/ripple agree. "
                   "The car page's -2.0 (old 358.0) contradicts it - "
                   "docs/firmware/design/ME711_CRANK_REFERENCE.md"),
               # THE PEDAL, MEASURED ON THIS CAR (VEHICLE_CAPTURE_20260926T
               # 183642Z, sweep): G79 150 released / 849 floored, G185 75 /
               # 424 - both rise, G185 exactly half. Grab refines them.
               "pedal1Min": Value(150, V, "AWT capture 2026-09-26: APP1 released 150"),
               "pedal1Max": Value(849, V, "AWT capture 2026-09-26: APP1 floored 849"),
               "pedal2Min": Value(75, V, "AWT capture 2026-09-26: APP2 released 75"),
               "pedal2Max": Value(424, V, "AWT capture 2026-09-26: APP2 floored 424"),
               # THE THROTTLE BODY, FROM rusEFI's BOSCH VAG ETB. setBoschVAGETB():
               # primary 890 closed -> 70 open (falls), secondary 102 -> 891
               # (rises). The AWT read 155 on cavity 92 and 866 on cavity 84 at
               # the unpowered limp opening (capture above): 92 is the rising
               # track, 84 the falling one - both ~3..7 % open on these
               # endpoints, inside the 10 % pair tolerance. Grab Closed/Open or
               # Auto Calibrate ETB replace them on the car.
               # 2026-09-27: THE CAR'S OWN BODY, grabbed 2026-09-27 (Grab Closed /
               # Grab Open, both tracks): TPS1 102 -> 954 (852 counts), TPS2
               # 919 -> 71 (848). rusEFI setBoschVAGETB (102/891, 890/70) is
               # the same shape and was the 2026-09-26..2026-09-27 value.
               "tps1Min": Value(102, V, "AWT Grab 2026-09-27 closed (rising track = cavity 92)"),
               "tps1Max": Value(954, V, "AWT Grab 2026-09-27 open"),
               "tps2Min": Value(919, V, "AWT Grab 2026-09-27 closed (falling track = cavity 84)"),
               "tps2Max": Value(71, V, "AWT Grab 2026-09-27 open"),
               # ---- IGNITION (stock KFZW via the throttle model) + JUDGEMENT ----
               # Ignition: stock AWT KFZW/KFZW2 through the stock throttle
               # model (tools/calibration/me711_awt_base_calibration.py). The
               # target-lambda, warm-up and pedal maps are stated judgement.
               "ignRpmAx": Value([
                    500, 800, 1000, 1250, 1500, 1750, 2000, 2500, 3000, 3500, 4000, 4500, 5000, 5500, 6000, 6800,
                   ], V,
                   "me711_awt_base_calibration.py: KFZW rpm range"),
               # 2026-10-16 (owner-approved): ignition on CYLINDER FILLING (rl, ME7's
               # own KFZW axis) - rl rises with boost, so the timing sees boost
               "ignLoadMode": Value(3, P, "Cylinder filling (%): the stock KFZW axis"),
               "ignLoadAx": Value([
                    100, 150, 200, 270, 350, 450, 550, 650, 800, 900, 1000, 1100, 1200, 1300, 1400, 1600,
                   ], P,
                   "rl %, 0.1 %: the stock KFZW range 15..140 % + 10 / 160"),
               # 2026-10-01: the target lambda table has its own axes; the AWT keeps
               # the ones it was written against (= the ignition axes)
               "lambdaRpmAx": Value([500 + 450 * i for i in range(16)], V, "= ignRpmAx (the afrMap columns below)"),
               "lambdaLoadAx": Value([
                      0,  10,  20,  30,  40,  55,  70, 100, 130, 160, 200, 250, 300, 400, 500, 1000,
                   ], V, "= ignLoadAx, throttle %"),
               # THE INLET PRESSURE A FAILED SENSOR IS REPLACED BY (rusEFI
               # mapEstimateTable). This page's load is alpha-N x the
               # pressure BEFORE the throttle, so the board default - a
               # manifold-pressure shape, ~35 kPa at light throttle - would
               # cut the fuel to ~40 % on a sensor fault. Atmospheric is the
               # inlet pressure without boost. Under boost it reads low (lean
               # by the boost ratio); boost control already drops the valve
               # on a pressure fault, leaving only wastegate-spring boost.
               "mapEstTpsAx": Value([0, 50, 100, 200, 400, 600, 800, 1000],
                                    V, "throttle %, 0.1 %"),
               "mapEstRpmAx": Value([800, 1500, 2000, 2500, 3000, 4000,
                                     5000, 6500], V, "rpm"),
               "mapEstimate": Value([
                    100, 100, 100, 100, 100, 100, 100, 100,
                    100, 100, 100, 100, 100, 100, 100, 100,
                    100, 100, 100, 100, 100, 100, 100, 100,
                    100, 100, 100, 100, 100, 100, 100, 100,
                    100, 100, 100, 100, 100, 100, 100, 100,
                    100, 100, 105, 115, 125, 125, 120, 115,
                    100, 100, 110, 125, 140, 140, 135, 125,
                    100, 105, 115, 135, 150, 150, 145, 135,
                   ], P, "judgement from the stock AWT boost targets "
                   "(LDRXN ~1.5 bar abs); rich side, NOT measured"),
               # 2026-10-01: closed-loop fuel ON - it acts only while lambda 1
               # reads READY (CJ120 heater closed loop, pump on, DIAG clean)
               # and the engine is warm. Regions [idle, overrun, power,
               # cruise]: overrun 0 (fuel is cut there), power ADDS only.
               "stftEnable": Value(1, P, "rusEFI fuelClosedLoopCorrection"),
               "stftMaxAdd": Value([10, 0, 5, 10], P, "%, conservative"),
               "stftMaxRemove": Value([10, 0, 0, 10], P,
                                      "%, never lean a full-load cell"),
               # 2026-10-02: THE REGION LOADS ARE IN THE FUEL LOAD'S UNITS - here
               # THROTTLE %. The board default's 35 / 85 are rusEFI's kPa
               # (maxOverrunLoad / minPowerLoad): on this alpha-N page every
               # cell below 35 % throttle - all normal driving - was
               # "overrun" (no trim), and 40..85 % under boost, where the
               # lambda map already enriches, could lose 10 % fuel.
               "stftOverrunLoad": Value(2, P, "throttle %: closed = coasting"),
               "stftPowerLoad": Value(40, P, "throttle %: where the lambda "
                                      "map enriches"),
               # 2026-10-02: DFCO ON - rusEFI coastingFuelCutRpmHigh/Low 1500/
               # 1300, TPS 2 %; the driver's intent is the PEDAL once DBW is
               # on (with DBW off the limp throttle sits at ~6 % and DFCO
               # never arms). Warm only (dfcoMinClt 60 C), never with a
               # failed pedal/TPS/coolant sensor (2026-10-01 B4).
               # 2026-10-11 CAR: a cut released at 1300 rpm in neutral left the
               # engine at 1151 rpm (lambda 1.79) before the fuel caught up -
               # resume 300 rpm higher, cut from 2000.
               "overrunRpm": Value(2000, P, "car 2026-10-11 (rusEFI 1500)"),
               "overrunResume": Value(1600, P, "car 2026-10-11: 1300 dipped to 1151"),
               "overrunTpsX10": Value(20, P, "rusEFI coastingFuelCutTps 2 %"),
               # 2026-10-02: coolant protection ON at 115 C (fuel cut above the
               # coolant rev limit, 0 = 3000 rpm; a failed sensor is not
               # judged). The AWT thermostat opens ~87 C, the fan ~100 C.
               "cltMaxDegX10": Value(11150, P, "115 C (10*C + 10000)"),
               # 2026-10-02: IDLE CONTROL ON - it acts only through the ETB (a
               # throttle floor: base(CLT) + bounded PI toward target(CLT),
               # the maintainer's design notes), so nothing moves while dbwEnable is 0.
               # Base 9..6.5 % / target 1300..800 rpm are the board's
               # defaults; the 2026-09-27 car idled ~1000 rpm on the 6.4 % limp
               # opening, which brackets them.
               "idleEnable": Value(1, P, "throttle floor + PI, ETB only"),
               # 2026-10-11 CAR (DBW on, warm 70-80 C): a 4.0-4.4 % plate held
               # 1400-1500 rpm with 25-33 deg idle timing - above target +
               # band, where the loop holds (in-gear coasting must not close
               # the throttle). Base 0.5 % lower than the owner's car page,
               # band 600 so a high idle is inside the loop, timing 12 deg.
               # 2026-10-16 (car 2026-10-15 logs, the maintainer's records
               # TUNE_NOTES.md): warm idle = 2.6 % throttle at 852 rpm (221
               # rows); the owner's colder points; gains in the new units
               # (Kp % per 100 rpm, Ki %/s per 100 rpm) - the old ones swung
               # the trim between its limits / ran the engine to the limiter
               "idleBaseVal": Value([52, 47, 42, 37, 32, 26, 26, 26], P,
                                    "owner's 2026-10-15 curve, 2.6 % warm (measured)"),
               "idleRpmBand": Value(300, P, "closed loop near idle only (1500 "
                                    "fought every blip)"),
               "idleRangeX10": Value(20, P, "+-2 % throttle = ~+-600 rpm at idle"),
               "idleKp": Value(3, P, "0.3 % per 100 rpm (~300 rpm/% plant)"),
               "idleKi": Value(2, P, "1.0 %/s per 100 rpm"),
               "idlePedalX10": Value(20, P, "rusEFI 2 %: a foot on = not idling"),
               "idleStartMs": Value(1000, P, "1 s on the base after cranking"),
               "ignMap": Value([
                     64,  64,  64,  64,  66,  72,  80,  95,  97,  97,  96,  96, 100, 107, 114, 120,
                     64,  64,  64,  64,  66,  72,  80,  95,  97,  97,  96,  96, 100, 107, 114, 120,
                     64,  64,  64,  64,  66,  72,  80, 115, 123, 124, 126, 119, 117, 116, 119, 122,
                     61,  64,  64,  64,  66,  72,  80, 112, 119, 121, 122, 118, 115, 114, 117, 121,
                     54,  64,  64,  64,  66,  72,  80, 107, 114, 115, 117, 115, 111, 111, 115, 120,
                     49,  70,  79,  85,  87,  92,  94, 102, 108, 109, 111, 109, 106, 106, 110, 115,
                     44,  62,  71,  77,  80,  84,  88,  97, 102, 104, 106, 104, 102, 102, 106, 110,
                     40,  53,  60,  69,  73,  77,  81,  92,  97, 100, 102, 100,  99,  99, 103, 106,
                     40,  45,  49,  57,  61,  66,  69,  83,  88,  92,  94,  94,  91,  93,  99, 102,
                     40,  41,  44,  49,  55,  59,  62,  74,  82,  88,  88,  88,  86,  90,  96,  98,
                     40,  40,  42,  46,  50,  54,  57,  68,  76,  81,  79,  81,  82,  85,  90,  93,
                     40,  40,  40,  40,  43,  45,  48,  61,  66,  70,  69,  71,  72,  76,  81,  83,
                     40,  40,  40,  40,  40,  42,  44,  56,  60,  64,  64,  66,  68,  72,  76,  78,
                     40,  40,  40,  40,  40,  40,  40,  51,  54,  59,  60,  62,  65,  68,  72,  74,
                     40,  40,  40,  40,  40,  40,  40,  45,  48,  54,  57,  59,  60,  64,  68,  71,
                     40,  40,  40,  40,  40,  40,  40,  40,  42,  48,  51,  52,  54,  58,  62,  64,
                   ], P,
                   "stock AWT min(KFZW, KFZW2) ON ITS OWN rl AXIS - "
                   "me711_awt_base_calibration.py --rl (2026-10-16), -2 deg "
                   "above rl 100 %, held and -3 deg more by rl 160 %; the "
                   "idle rule unchanged: rl <= 35 % up to 2000 rpm is "
                   "min(stock, 12 deg blending to 20 deg at 2000 rpm) - the "
                   "stock ME7 idles retarded from KFZW (torque reserve), "
                   "owner spec 10-15 deg. Only ever retarded from stock"),
               "afrMap": Value([
                    147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
                    147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
                    147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
                    147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
                    147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
                    147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
                    147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
                    147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
                    147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
                    147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
                    147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
                    147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
                    147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147, 147,
                    140, 140, 140, 140, 129, 129, 121, 121, 121, 121, 121, 121, 121, 121, 121, 121,
                    140, 140, 140, 140, 129, 129, 121, 121, 121, 121, 121, 121, 121, 121, 121, 121,
                    140, 140, 140, 140, 129, 129, 121, 121, 121, 121, 121, 121, 121, 121, 121, 121,
                   ], V,
                   "lambda 1.00 part throttle; TPS>=40 %: 0.95 <2000, 0.88 "
                   "<3000, 0.82 above (open-loop start, not an optimum)"),
               # 2026-09-28: IN THE FIELD'S OWN CONVENTION, 10*C + 10000 (the model
               # declares raw 9500..12000 = -50..200 C, and eng_clt_dc is
               # compared against it raw). 2026-09-27 wrote 700..2200 (10*C + 1000):
               # the lookup always landed on the last cell and warm-up was
               # 100 % on the car at 17 C instead of 122 %.
               "cltEnrAx": Value([
                    9700, 9800, 9900, 10000, 10100, 10200, 10300, 10400, 10500, 10600, 10700, 10800, 10900, 11000, 11100, 11200,
                   ], V, "-30..120 C as 10*C+10000"),
               "cltEnrVal": Value([
                    170, 160, 150, 140, 131, 122, 116, 111, 107, 104, 102, 100, 100, 100, 100, 100,
                   ], V,
                   "warm-up 170 % at -30 C .. 122 % at 20 C .. 100 % at 80 C"),
               # 2026-09-29: TRANSIENT FUEL - the X-tau wall film + after-start
               # (firmware/engine/hctrans.c), on the same -30..120 C axis. STATED
               # JUDGEMENT, rusEFI-like starting points (wwaeBeta/wwaeTau
               # class values, more film and a slower one when cold); no
               # AWT wall-film calibration is in this repository. Tune with a
               # wideband on tip-ins (the maintainer's design notes).
               "transEnable": Value(1, P, "wall film + after-start on"),
               "wwXPct": Value([70, 70, 70, 69, 68, 67, 66, 65, 64, 63, 62,
                                60, 60, 60, 60, 60], P,
                               "car 2026-10-15: 30 % warm tipped in lean, 70 % "
                               "rich in / starved out - 70 cold -> 60 warm"),
               "wwTau": Value([100, 85, 70, 60, 50, 40, 32, 26, 22, 19, 17,
                               15, 15, 15, 15, 15], P,
                              "JUDGEMENT: 2.0 s at -30 C -> 0.3 s from 80 C "
                              "(20 ms units)"),
               "asPct": Value([60, 50, 42, 35, 28, 22, 18, 14, 11, 9, 7, 5,
                               4, 4, 4, 4], P,
                              "JUDGEMENT: +60 % at -30 C -> +5 % at 80 C"),
               "asDecayMs": Value(5000, P, "JUDGEMENT: after-start over 5 s"),
               # 2026-09-29: ignition corrections vs coolant / intake air. No AWT
               # correction map is shipped, so the curves are 0 (off) - never
               # a fabricated number. The IAT
               # axis is a plain -20..120 C grid so the curve is editable.
               "ignCltCorr": Value([0] * 16, V, "0 = off (no AWT map shipped)"),
               "ignIatAx": Value([9800, 10000, 10200, 10400, 10600, 10800,
                                  11000, 11200], V, "-20..120 C as 10*C+10000"),
               "ignIatCorr": Value([0] * 8, V, "0 = off (no extracted AWT map)"),
               # 2026-09-29: idle ignition timing - rusEFI setDefaultIdleParameters
               # (P 0.1 deg/rpm, +-10 deg, I 0) and canam's 1 s soft entry;
               # OFF like idleEnable (no AWT idle calibration located:
               # the maintainer's design notes)
               "idleTimingEnable": Value(1, P, "rusEFI idle timing PID: spark "
                                         "holds the idle (12 deg base)"),
               "idleTimingKp": Value(100, P, "rusEFI default 0.1 deg/rpm"),
               "idleTimingMinX10": Value(-100, P, "rusEFI default -10 deg"),
               "idleTimingMaxX10": Value(100, P, "rusEFI default +10 deg"),
               "idleTimingSoftMs": Value(1000, P, "rusEFI canam 1 s"),
               # 2026-09-29: the dashpot - OFF: rusEFI's adder is in idle-VALVE %,
               # which says nothing about this throttle body; tune on the car
               "idleDashX10": Value(15, P, "1.5 %: every 2026-10-15 blip landed "
                                    "575..720 rpm (throttle closed to 0.3 %)"),
               "idleDashHoldMs": Value(1000, P, "1 s"),
               "idleDashDecayMs": Value(1500, P, "1.5 s"),
               # 2026-09-29: the check-engine lamp on the AWT's own MIL wire - the
               # AWT ME7.5 map puts the MIL lamp on cavity 47 (the harness
               # plugs it onto this ECU's ASIC P7.0 low side)
               # 2026-10-11: the cluster's rev counter. Porsche cavity 37
               # A_T_TN <- CJ920 <- P2.13 (the ME7.1.1 schematic W12 sheet, SAME-
               # GENERATION); the VAG 121-pin harness has the tach on 37 too
               # (rusEFI hellen121vag "37 - TACH", SOFTWARE REFERENCE), so
               # no terminal moves. Frequency = rpm x cylinders / 120. NOT
               # physically qualified: a logic analyser on 37 at the bench.
               # 2026-10-11 CAR: on its spring this warm engine idles 2000-2500
               # rpm; a 1500 rpm throttle-fault limit cut the fuel every
               # ~0.8 s (1200..1530 rpm) instead of limping.
               "etbLimpRpm": Value(3000, P, "car 2026-10-11: spring idle "
                                   "2000-2500 rpm warm"),
               "pinTacho": Value(37, P, "me711.pdf W12 sheet: TN_P213 -> CJ920 S6500 -> cavity 37 A_T_TN (SAME-GENERATION); Bosch ME7.1.1 port map P2.13 = TN (SAME-FAMILY); rusEFI hellen121vag 37 = Tach Out on the VAG harness (SOFTWARE REFERENCE)"),
               "pinMil": Value(47, P, "docs/HANICORE_ENGINE_IO_MAP.md: AWT MIL "
                               "lamp 47; me711.pdf W12 sheet: LUES2_PX70 -> CJ920 -> cavity 47 A_S_LUES2/A_S_SPOEKUE/A_S_MIL (SAME-GENERATION); family table 47 = MIL_S"),
               # 2026-10-02: ON (project decision; the car page already ran
               # it). The lamp bit is still the W12 sheet's (LUES2_PX70 =
               # ASIC P7.0); this binary actuator-tests BOTH P7.0
               # [0x08F8C6] and P7.1 [0x08F6C8]. First key-on at the car:
               # the AWT cluster's MIL must do the 3 s test - if it does
               # not, the bit is P7.1 (hcio711.c ch_bit[], the maintainer's design notes).
               "celEnable": Value(1, P, "ON (project decision); lamp bit "
                                  "P7.0 from the W12 sheet - confirm with "
                                  "the key-on test at the car"),
               "celTestEnable": Value(1, V, "project decision: ON 3 s, OFF 1 s"),
               "celTestOnMs": Value(3000, V, "project decision: 3.0 s"),
               "celTestGapMs": Value(1000, V, "project decision: 1.0 s"),
               # 2026-09-29: VVT OFF (project decision: the AWT preset does not use
               # cam control). The AWT's own N205 (on/off intake cam
               # adjuster) is on cavity 115 = this ECU's POUT0 stage, so the
               # route is recorded - nothing is driven while the mode is Off.
               "vvtMode": Value([0, 0], V, "OFF by instruction"),
               "pinCam1Sol": Value(115, P, "docs/HANICORE_ENGINE_IO_MAP.md: "
                                   "AWT N205 cam adjust valve on 115"),
               "vvtFreqHz": Value(250, V, "OEM 250 Hz [BIN 0x8C0D78]"),
               # 2026-10-16: THE AWT'S OWN KR CALIBRATION, read from 4B0906018DC at
               # the X505P A2L address - 0x199 (seven independent code matches,
               # the maintainer's records); ACTIVE = retard only
               "knockMode": Value(1, P, "MONITOR (owner 2026-12-01: a base tune "
                                  "monitors, the tuner turns retard on after "
                                  "calibrating; was ACTIVE 2026-10-16)"),
               "knockDiagN": Value(100, P, "JUDGEMENT: 100 windows"),
               "knockSafeQ": Value(48, P, "AWT KRDWSN 8.25..12 deg -> 12"),
               "knockMaxQ": Value(51, P, "AWT KRMXN 11.25..12.75 deg -> 12.75"),
               "knockStepQ": Value(12, P, "AWT KRFKN 3.0 deg"),
               "knockStopN": Value(0, P, "off (sibling DKRAMX 255 = never)"),
               "knockLearn": Value(20, P, "JUDGEMENT: 20 quiet windows"),
               "knockRefMax": Value(1000, P, "JUDGEMENT: below saturation"),
               "knockRefMin": Value(5, P, "JUDGEMENT: an open sensor reads ~0"),
               "knockDiagRpm": Value(1500, P, "JUDGEMENT: above idle"),
               "knockReapplyMs": Value(1000, P, "AWT KRVFN 41..126 ignitions "
                                       "per 0.75 deg step = 2.5..3.8 s"),
               "knockRefInit": Value(204, P, "sibling REFINI 0.996 V"),
               "knockCltMin": Value(10390, P, "sibling TMKR 39 C"),
               "knockRpmMin": Value(400, P, "sibling NKRF"),
               "knockLoadMin": Value(31, P, "AWT LKRN 31 % rl (low rpm)"),
               "knockTpDyn": Value(4, P, "sibling KRFTP2/3"),
               "knockTp": Value(16, P, "sibling KRFTP1"),
               "knockKefDyn": Value(18, P, "sibling FKENDY/FKELDY 1.125"),
               "knockKef": Value([50, 50, 46, 40, 36, 34], P,
                                 "AWT KFKEF1..4, rl 120 % column, the lowest "
                                 "cylinder (x16): 3.125 .. 2.125"),
               "knockKefRpm": Value([20, 40, 60, 80, 100, 120], P,
                                    "sibling KFKEF1 rpm points (x50 rpm)"),
               "knockWinLen": Value([36, 36, 37, 44, 48, 53, 55, 55],
                                    P, "sibling KEMLN (SAME-FAMILY), x0.75 deg"),
               "knockWinStart": Value([16, 26, 22, 23, 26, 27, 24, 24] * 4, P,
                                      "Porsche ME7.1.1 sibling KFMAKR at rl "
                                      "99.75 % (tools/analysis/me711_knock_evidence.py, "
                                      "SAME-FAMILY, not the AWT's) on every load "
                                      "row, x0.75 deg"),
               "knockWinLoadAx": Value([25, 38, 50, 65], P,
                                       "Bosch SRL04KRUB 50/75/100/130 % rl (x2)"),
               "knockRpmAx": Value([16, 32, 48, 64, 80, 96, 112, 128], P,
                                   "the sibling's KR rpm grid (x50 rpm)"),
               "knockSensor": Value([1, 1, 0, 0, 0, 0, 0, 0], P,
                                    "INFERENCE: AWT G61 (AWT cavity 107 = "
                                    "Porsche KS2, sensor 2) sits between "
                                    "cylinders 1/2, G66 (106 = KS1, sensor 1) "
                                    "between 3/4 - verify from a MONITOR log "
                                    "(each cylinder's reference)"),
               "knockGain": Value([2, 2, 2, 2], P, "x8: the OEM's initial "
                                  "gain step [BIN 0x81136F = 2]; the AWT's own "
                                  "start value is not located - tune from "
                                  "knockRef in a MONITOR log"),
               "knockBand": Value(7, V, "14 kHz: the stock AWT 4B0906018DC "
                                  "FMFKRB0..3 = 14 [0x8195C6..C9], located by "
                                  "the band-switch code signature (0x07447A, "
                                  "same code and code table as this ECU)"),
               "pedalRpmAx": Value([500 + 450 * i for i in range(16)], V, "= ignRpmAx"),
               "pedalAx": Value([
                      0,  50, 100, 150, 200, 250, 300, 400, 500, 600, 700, 800, 850, 900, 950, 1000,
                   ], V, "pedal %, 0.1 %"),
               "pedalMap": Value([
                        0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,   0,
                       12,  12,  12,  12,  12,  12,  12,  12,  12,  12,  12,  12,  12,  12,  12,  12,
                       16,  16,  16,  16,  16,  16,  16,  16,  16,  16,  16,  16,  16,  16,  16,  16,
                       21,  21,  21,  21,  21,  21,  21,  21,  21,  21,  21,  21,  21,  21,  21,  21,
                       27,  27,  27,  27,  27,  27,  27,  27,  27,  27,  27,  27,  27,  27,  27,  27,
                       33,  33,  33,  33,  33,  33,  33,  33,  33,  33,  33,  33,  33,  33,  33,  33,
                       40,  40,  40,  40,  40,  40,  40,  40,  40,  40,  40,  40,  40,  40,  40,  40,
                       56,  56,  56,  56,  56,  56,  56,  56,  56,  56,  56,  56,  56,  56,  56,  56,
                       74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,  74,
                       94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,  94,
                      116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116, 116,
                      140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140, 140,
                      153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153, 153,
                      167, 167, 167, 167, 167, 167, 167, 167, 167, 167, 167, 167, 167, 167, 167, 167,
                      183, 183, 183, 183, 183, 183, 183, 183, 183, 183, 183, 183, 183, 183, 183, 183,
                      200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200, 200,
                   ], V,
                   "0 at a released pedal - the idle controller owns the "
                   "idle air (rusEFI convention, 2026-10-14) - progressive "
                   "to 100 %, rpm-independent"),
               "etbIdleRange": Value(100, P, "rusEFI etbIdleThrottleRange at "
                                     "100 %: the idle position is throttle %"),
               # ---- 2026-09-27: THE QUICK-START CAM, OBSERVED, NOT DECIDING ----
               # bench measurements. LEVEL method: at physical
               # 204 after the gap-end tooth (engine 126.0 with tooth #1 at
               # -78.0; it was 202.0 on the 358 page) the cam pin is LOW in the revolution that holds TDC#1
               # compression per rusEFI's quick-start phase rule (its sync
               # edge ends the W sector that begins at physical 114). syncMode
               # stays CRANK ONLY: the batch/wasted strategies need no phase,
               # and the mapping inherits the unresolved crank offset. The
               # next capture shows camPhaseStatus / camLow/HighWidthX10.
               "camPhaseMode": Value(1, V, "LEVEL - Bosch quick-start wheel"),
               "camPhaseLevel": Value(1, V,
                   "PHYSICAL, car 2026-10-11: sequential ran with level 1 "
                   "(rpm sd 1.4 %, lambda 1.00, seqActive 1), level 0 did "
                   "not start"),
               "camPhaseAngleX10": Value(1260, V,
                   "engine 126.0 = physical 204 after tooth #1 at trigger "
                   "angle -78.0 (mid-sector, 50 deg margin either way); the "
                   "car page's -2.0 needs 202.0 for the same crank point"),
               "camPhaseConfirm": Value(2, V, "two alternating, consistent checks"),
               # 2026-10-02: inside the field's own 2..40 deg (it was never set:
               # 0 made every PATTERN wheel unusable - selecting the Bosch
               # quick-start wheel and Burning was refused). The QS wheel's
               # closest edges are 80 deg apart, so 10 leaves room for noise.
               "camToothTol": Value(10, V, "half of 80 deg minus margin"),
               # the AWT's wheel (the expected setup), read only by the
               # PATTERN method (camPhaseMode 2, which also needs camEdge =
               # the CPU-rising edges and camRefX10 from a car log); the
               # LEVEL method above ignores it
               "cam1Pattern": Value(3, V, "Bosch quick-start (VAG 1.8T 20V)"),
               "cam2Pattern": Value(0, V, "none: the AWT has one cam"),
               # hc_dbw.c cfg_bad() refuses max duty 0 - the 2026-09-26 page could
               # never have run DBW whatever the enable said.
               # 80 %: the duty limit the bench DBW qualification ran with
               # (autocal, autotune, commissioning, slams). Battery
               # compensation (13.5 V) is the page default.
               "dbwMaxDutyX10": Value(800, P,
                   "Bosch DLRPIDMAX 80 % (AWT 4B0906018DC @0x813B52)"),
               # MEASURED, not a reference value: at 0 (the value every page
               # carried until now) the integrator winds 3.5 % duty/s on the
               # irreducible one-count position quantum and never settles, so
               # the plate is held by a ramp instead of by the bias curve.
               # bench measurements; hcdefaults711.c says why 2.
               "dbwFaultDebounceMs": Value(140, P,
                   "Bosch TVPWDK12 0.14 s (AWT 4B0906018DC @0x810C3F)"),
               "dbwPwmHz": Value(2000, V,
                   "the OEM ME7.1.1 bridge frequency (PP2 = 19999 at f_CPU, "
                   "4B0906018DC-era port init @0xC0D96); 20 kHz was refuted "
                   "on this car in V92"),
               "dbwFrictionX10": Value(80, V,
                   "MEASURED on the VAG bench body (2026-10-05, 12.5 V, 2 kHz): "
                   "break-away band 31-40 %; 8.0 % cut hold error 0.35 -> "
                   "0.15 %, kept the integrator off its clamp and did not add "
                   "overshoot; 12.0 % overshot. bench measurements"),
               "dbwDeadbandX10": Value(2, V,
                   "0.2 % of travel: the 0.1 % position quantum plus one count "
                   "of noise, 84 % of the bench run's settled samples"),
               "dbwSfMode": Value(1, P,
                   "Low means faulted: CJ220 SF is open drain pulled to "
                   "VCC_OUT by R8100 (hctarget.h, bosch_cj220.pdf); judged "
                   "only while the bridge is enabled (hc_dbw.c)"),
           },
           gaps={
               # THE PRESET NO LONGER ASKS FOR 720-DEGREE SYNC, AND THIS
               # NOTE IS WHY IT USED TO AND WHAT CHANGED.
               #
               # UPDATED AT 2026-09-16. Everything below was written against a preset
               # that declared syncMode = SYNC_CAM1_CYCLE, and it correctly
               # predicted what would happen once the validator was fixed:
               # "The fix belongs in the validator and is recorded for the
               # release after 2026-09-16". 2026-09-16 made it. From 2026-09-16 to 2026-09-16 this preset
               # was therefore REFUSED - measured, 0x0010 FAULT_SYNC naming
               # CFG_U_CAM_REFS - and a page hc_validate() refuses can never
               # arm an output (12M/3). syncMode is now SYNC_CRANK_ONLY, which
               # is what this page can actually run; the gap below is unchanged
               # and is still the thing that blocks the upgrade.
               #
               # syncMode above is SYNC_CAM1_CYCLE, which is right for an
               # inline four with one cam sensor. But the runtime needs
               # GEOMETRY as well as a mode: geometry_read() sets g_sync_bank
               # to 0 whenever CFG_U_CAM_REFS is 0, so cam_edge() never
               # promotes TRG_SYNC_CRANK to TRG_SYNC_FULL and the engine holds
               # at 360-degree sync for ever, silently.
               #
               # hc_validate() DID NOT catch this when the line above was
               # written: it checked only that a cam cycle mode NAMES a cam
               # pin, and has_cycle_position() was a pure function of syncMode,
               # so the configuration validated clean AND was accepted for
               # sequential injection and sequential COP - neither of which can
               # run without a resolved cycle.
               #
               # IT CATCHES IT NOW. 2026-09-16 added the rule this note asked for
               # (12M/5): a cam cycle mode requires camEnable and an ODD,
               # non-zero CFG_U_CAM_REFS, and the fault NAMES that field rather
               # than the pin so a tuner does not go looking at the wiring.
               # The consequence was that this preset became UNAPPLIABLE from
               # 2026-09-16 to 2026-09-16 - measured, rc 0x0010 on CFG_U_CAM_REFS - which is
               # why syncMode above stepped back to SYNC_CRANK_ONLY.
               #
               # AND THE NUMBER CANNOT BE INVENTED. camRefX10 is the engine
               # angle at which this engine's cam edge actually falls, and no
               # cam edge has ever reached this ECU. It is
               # MEASURED, by turning the crank and reading cam1ObservedAngle
               # with camRefs at 0, which is exactly what stage 4a of
               # scratchpad/v62_full_qual.py does.
               "camRefs / camRefX10 / camWindowX10":
                   "NOT USED BY THIS ENGINE (V92). The 2026-09-27 capture shows "
                   "the AWT cam on cavity 86: four equidistant edges per cycle "
                   "at physical 114/294 - the Bosch quick-start wheel, which "
                   "the REFS method can never resolve. The preset uses the "
                   "LEVEL method (camPhase*) instead, observing only.",
               "camPhase* (cycle sync)": "OBSERVED, NOT DECIDING. syncMode "
                   "stays CRANK ONLY; the LEVEL check angle and level follow "
                   "rusEFI's quick-start phase rule and inherit the unresolved "
                   "crank offset. To decide: resolve trigAngleX10, confirm "
                   "on a capture that camPhaseStatus alternates and matches "
                   "(bits 1+2) and camLow/HighWidthX10 show the W/N sectors, "
                   "then syncMode 2 (cam 1 cycle).",
               "pinVbat": "NO CONNECTOR CAVITY ON THIS BOARD. This preset "
                   "carried cavity 26, which is correct for the ME7.5 board and "
                   "wrong for the ME7.1.1: me711.pdf draws cavity 26 as "
                   "E_A_TANS into TANS_PXA51, the PERIPHERAL ASIC, while the "
                   "main CPU analog block reads UBAT_PA55 on AN5 - an INTERNAL "
                   "RAIL with no cavity at all. The family workbook lists "
                   "cavity 26 as TAN_S|UBE_S and the descriptor generator "
                   "resolved the UBE variant to AN5, which is the wrong variant "
                   "for this board. Battery sense belongs to the HAL's "
                   "TGT_ADC_BATT_CH and needs no routing field. Caught by "
                   "me711_preset_routing_proof once the ME7.1.1 sheet layer "
                   "landed.",
               "pinMainRelay (history)": "This preset once routed the main "
                   "relay into cavity 21, which is KL15 - a power input - "
                   "and was refused by hc_validate (me711_preset_routing_"
                   "proof now gates it). Since 2026-09-25 it routes to the "
                   "NATIVE stage, cavity 23 - see the value's note.",
               "displacementCc (history)": "unset until V88; now 1781, "
                                 "checked against KUMSRL in the stock binary.",
               "TPS and APP calibration": "CAL_TPS1_MIN/MAX, CAL_TPS2_MIN/MAX, "
                                          "CAL_PEDAL1_MIN/MAX, "
                                          "CAL_PEDAL2_MIN/MAX are properties "
                                          "of the actual throttle body and "
                                          "pedal on the car. They come from a "
                                          "sweep with the parts connected, "
                                          "never from a preset.",
               "tpsCorrelation / appCorrelation (history)": "until V83 left "
                                                  "unset: the ME7.5 pair is "
                                                  "electrically OPPOSITE. "
                                                  "Since V83 the normalisation "
                                                  "carries direction, so a "
                                                  "Grab-calibrated pair is SAME.",
               "dbwMotorDir": "which DVE2 level opens the plate is a property "
                              "of the motor's wiring. MEASURED in "
                              "docs/firmware/design/ME711_DBW_PATH.md stage A, never guessed - "
                              "getting it wrong makes the controller drive "
                              "away from its target.",
               "dbwMaxDutyX10 / dbwRateX10 / dbwDeadbandX10": "controller "
                                 "limits for a specific throttle body; the "
                                 "board defaults stand. The gains and bias "
                                 "curve ARE seeded since V83, from rusEFI's "
                                 "setBoschVAGETB (a reference, not a "
                                 "measurement) - tune them on the body.",
               "FKKVS / FSZTM / TEMIN": "stock fuel-system correction "
                                 "(nmot x te, +-9 %), coil copper-temperature "
                                 "dwell factor (x1.25 below 50 C) and minimum "
                                 "te have no HaniCore field.",
               "injector part number": "NOT in the binary. KRKTE fixes the "
                                 "flow class (Qstat 213 g/min n-heptane); the "
                                 "part number on the car is the operator's.",
               "cranking fuel": "ME7.5 start fuel is a start-rk/wall-film "
                                 "model, not a mass-vs-CLT curve; crankPwVal "
                                 "(mg per cylinder per cycle since V98) "
                                 "stays the board default.",
               "closed loop fuel": "STFT is ON, gated by the sensor's own "
                                 "READY state; limits are conservative and "
                                 "the power region never removes fuel. Not "
                                 "yet qualified on the car.",
               "PRESSURE SENSOR LOCATION": "the AWT sensor on 101 measures "
                                 "the pressure BEFORE the throttle. Speed "
                                 "density wants MANIFOLD pressure; at part "
                                 "throttle this reads ~ambient.",
               "pinClt / pinIat (history)": "Left UNROUTED until V86: the "
                                  "descriptor gave cavities 93/26 no resource "
                                  "because they reach the ASIC, not a main-CPU "
                                  "ADC. V86 names that resource (ASIC AN0/AN1) "
                                  "and the preset routes them.",
               "CLT / IAT transfer": "the curves above characterise THIS "
                                  "ECU's input stages (cavity 93 with its "
                                  "switched 340 R pull-up, cavity 26) with the "
                                  "usual VAG/Bosch NTCs; read from this ECU's "
                                  "own flash, confirmed at one point on the car "
                                  "(raw 923 = 15.6 C). Hardware data, not "
                                  "engine calibration.",
               "pinMap": "ROUTED since V77 (101 -> AN14, PROBABLE, from the "
                         "ME7.1.1 sheet). STILL OPEN: no pressure has been "
                         "applied to cavity 101 on this board, and the sensor "
                         "transfer function must match the sensor fitted.",
           }),
]



# --------------------------------------------------------------------------
# THE AUDI 2.7T ME7.1 "C4" BOARD (2026-10-24, docs/firmware/design/
# ME71_27T_PORT_PLAN.md). Its connector is tools/config_source/data/
# me71_c4_connector.csv (Bosch SSB column 140, BOM 345;02 V6T) and its port
# map me71_c4_iomap.csv (me7_port.xls "ME7.1 C4" columns) - the board the
# owner's 4B0907551F / 0261206378 is.
# --------------------------------------------------------------------------
S_C4CONN = ("tools/config_source/data/me71_c4_connector.csv <- Bosch "
            "Vari_ME75X.xls SSB column 140 (ME7.1 V6 2,7l 5V T, BOM 345;02)")
S_C4PORT = ("tools/config_source/data/me71_c4_iomap.csv <- Bosch me7_port.xls "
            "column 'Belegung ME7.1 (VW) fuer C3 und C4 Muster'")
S_C4BOM = ("reference/schematics/ME71/Stuecklisten.xls sheet '345;02 V6T': "
           "R1120 2.61k / R1121 38.3k / R1122 10k, no R1123/R1124/T1120 - "
           "TMOT has NO switched pull-up on this board")
S_27T = ("EXACT ENGINE-FAMILY BINARY reference/ME7Sum/bins/8D0907551M-0002.bin "
         "(stock Audi S4 B5 2.7T, ME7.1/5/6005.01) via "
         "tools/calibration/me71_27t_base_calibration.py: ")
S_551F = ("EXACT TARGET BINARY reference/ME7Sum/bins/4B0907551F.bin (the "
          "owner's test ECU): ")
# the 2.7T's own intake-air curve [551F 0x1918F = 551M 0x19305, 20 points,
# byte-identical]; 0 / 1020 (the rails) and 36 / 56 (the densest) dropped.
# The board's TMOT input has the same front end (S_C4BOM); 551F carries no
# other word or byte NTC curve, so until 2026-10-31 it was the coolant curve
# too - superseded by the stock G62 coolant curve below (_DC_CLT_*).
_C4_NTC_AX = [32, 48, 72, 92, 116, 148, 192, 244, 308, 432, 572, 664, 744,
              816, 864, 900]
_C4_NTC_VAL = [11402, 11200, 10998, 10900, 10802, 10698, 10600, 10502, 10398,
               10248, 10098, 10000, 9902, 9798, 9700, 9602]
_C4_NTC_SRC = (S_551F + "IAT byte curve 0x1918F (raw >> 2 axis, x0.75-48 C), "
               "143..-48 C, resampled 20 -> 16")

# THE VAG G62 COOLANT CURVE (2026-10-31). The 1.8T and the 2.7T use the same
# coolant and intake-air sensors (owner), on the same 2.61 k / 38.3 k front
# end (S_C4BOM R1120/R1121; the DC fit: 2.63 k / 38.3 k within 4 counts). The
# 2.7T binary carries one NTC curve - its IAT's - and until now the 2.7T's
# coolant read that: up to 4.9 C off the stock coolant curve. The DC's own
# TMOTELI is that coolant curve:
_DC_CLT_AX = [28, 36, 52, 68, 88, 112, 148, 188, 312, 392, 676, 760, 828, 876,
              904, 920]
_DC_CLT_VAL = [11432, 11298, 11102, 10998, 10900, 10802, 10698, 10600, 10398,
               10300, 10000, 9902, 9798, 9700, 9602, 9520]
_DC_CLT_SRC = (S_BIN + "TMOTELI 0x81D3FA (axis 10-bit counts, value high byte "
               "x0.75-48 C), 143..-48 C, resampled 20 -> 16 (<= 0.6 C)")
_DC_IAT_SRC = (S_BIN + "TANSELI 0x8194E8 (byte axis x4 = the CC650 reg 0x1E "
               "read, x0.75-48 C) = the 2.7T curve within 0.05 C")

_C27_VE = [
    59, 31, 21, 16, 13, 11, 9, 8, 7, 7, 6, 5, 5, 5, 4, 4,
    169, 89, 61, 46, 38, 32, 28, 24, 22, 19, 17, 15, 14, 13, 12, 12,
    281, 148, 101, 77, 63, 53, 46, 41, 36, 32, 28, 26, 24, 22, 20, 19,
    402, 211, 144, 110, 89, 75, 65, 57, 51, 45, 40, 37, 34, 32, 30, 28,
    529, 284, 194, 149, 120, 100, 86, 76, 68, 61, 55, 50, 47, 43, 40, 38,
    663, 392, 269, 207, 167, 139, 119, 104, 93, 84, 77, 70, 65, 60, 56, 53,
    752, 507, 354, 274, 222, 185, 159, 139, 124, 111, 101, 93, 86, 79, 74, 70,
    847, 685, 534, 416, 340, 287, 248, 218, 194, 173, 156, 143, 132, 122, 114, 107,
    893, 800, 687, 561, 462, 394, 345, 306, 275, 246, 223, 204, 187, 174, 162, 152,
    914, 863, 791, 682, 584, 507, 445, 399, 362, 327, 299, 272, 249, 231, 215, 202,
    923, 891, 855, 788, 718, 658, 600, 542, 492, 453, 422, 384, 353, 327, 306, 287,
    930, 914, 911, 885, 845, 806, 765, 714, 668, 630, 593, 550, 513, 478, 447, 419,
    935, 933, 945, 933, 905, 878, 851, 815, 782, 755, 726, 683, 645, 612, 581, 551,
    939, 947, 973, 973, 959, 946, 937, 920, 908, 900, 890, 850, 812, 788, 767, 746,
    942, 951, 981, 986, 977, 973, 973, 968, 970, 974, 976, 938, 900, 884, 872, 860,
    942, 953, 984, 992, 986, 985, 990, 990, 998, 1009, 1020, 985, 950, 940, 935, 931,
]
_C27_IGN = [
    92, 98, 100, 98, 98, 104, 104, 120, 125, 123, 122, 122, 122, 122, 122, 122,
    92, 98, 100, 98, 98, 104, 104, 119, 124, 122, 122, 120, 122, 122, 122, 122,
    90, 96, 99, 98, 98, 103, 103, 116, 120, 119, 118, 116, 121, 121, 122, 122,
    81, 89, 94, 97, 97, 97, 97, 107, 114, 114, 109, 108, 116, 118, 118, 120,
    74, 82, 87, 91, 93, 93, 95, 102, 108, 110, 105, 105, 112, 112, 115, 116,
    69, 75, 80, 84, 87, 88, 92, 97, 102, 106, 101, 103, 106, 106, 109, 110,
    61, 66, 70, 77, 81, 84, 88, 93, 96, 99, 98, 97, 97, 98, 102, 106,
    48, 54, 60, 69, 76, 80, 83, 89, 91, 91, 92, 89, 86, 87, 96, 101,
    33, 43, 53, 61, 67, 70, 72, 79, 81, 83, 82, 78, 78, 79, 85, 92,
    25, 39, 46, 53, 58, 61, 64, 70, 69, 73, 71, 69, 69, 72, 77, 84,
    12, 23, 28, 35, 43, 48, 51, 54, 56, 57, 60, 60, 59, 63, 69, 74,
    10, 17, 20, 24, 28, 37, 45, 48, 52, 52, 54, 56, 56, 58, 58, 61,
    10, 11, 14, 15, 19, 26, 36, 38, 41, 41, 43, 45, 44, 44, 45, 47,
    10, 10, 11, 11, 12, 17, 25, 27, 30, 31, 31, 32, 31, 31, 32, 37,
    10, 10, 10, 10, 10, 10, 18, 19, 22, 24, 24, 24, 22, 22, 24, 31,
    10, 10, 10, 10, 10, 10, 14, 15, 18, 19, 20, 20, 18, 18, 20, 27,
]

ENGINE_PRESETS.append(Preset(
    5, "VAG_ME71_C4_BOARD", "Board defaults - routing only, no engine",
    "VAG_ME71_C4", board_default=True,
    values={
        "pinCrank": Value(82, P, S_C4CONN + " 82 = DZG+_S; " + S_C4PORT +
                          " CC15IO = NBM (the Porsche's crank pin)"),
        "pinCam1": Value(86, P, S_C4CONN + " 86 = PHA1_S; " + S_C4PORT +
                         " CC8IO = NWDG"),
        "pinCam2": Value(87, P, S_C4CONN + " 87 = PHA2_S; " + S_C4PORT +
                         " CC9IO = NWDG2"),
        "syncMode": Value(1, V, "SYNC_CRANK_ONLY - runnable with no cam wired"),
        "pinTps1": Value(92, P, S_C4CONN + " 92 = IP1_S; AN1 = IP1S"),
        "pinTps2": Value(84, P, S_C4CONN + " 84 = IP2_S; AN3 = IP2S"),
        "pinApp1": Value(35, P, S_C4CONN + " 35 = SP1_S; AN8 = SPS1"),
        "pinApp2": Value(34, P, S_C4CONN + " 34 = SP2_S; AN9 = SPS2"),
        "pinFuelPump": Value(65, P, S_C4CONN + " 65 = EKPR; " + S_C4PORT +
                             " MAIN pin 89 A20 = P4.4 = EKP"),
        "pinClt": Value(93, P, S_C4CONN + " 93 = TMOT_S; ASIC AN0 = TMOT"),
        "pinIat": Value(85, P, S_C4CONN + " 85 = TAN_S (26 is bridged to it "
                        "on this board); ASIC AN1 = TANS"),
        "cltSensAx": Value(_DC_CLT_AX, P, _DC_CLT_SRC + "; the same G62 "
                          "and front end as the 2.7T (owner; " + S_C4BOM + ")"),
        "cltSensVal": Value(_DC_CLT_VAL, P, _DC_CLT_SRC + "; the same G62 "
                           "and front end as the 2.7T (owner; " + S_C4BOM + ")"),
        "iatSensAx": Value(_C4_NTC_AX, P, _C4_NTC_SRC),
        "iatSensVal": Value(_C4_NTC_VAL, P, _C4_NTC_SRC),
        "s5500WindowBase": Value(4, P, "the ME7.1 frame carries the ME7.1.1 "
                                 "window at the same words (ME71_27T_PORT_PLAN "
                                 "S5500 section); measured on the Porsche only"),
        "pinMil": Value(47, P, S_C4CONN + " 47 = MIL_S; ASIC P1L.2 (hcio711.c)"),
        "celEnable": Value(0, V, "off on the bare board"),
        "celTestEnable": Value(1, V, "project decision: ON 3 s, OFF 1 s"),
        "celTestOnMs": Value(3000, V, "project decision: 3.0 s"),
        "celTestGapMs": Value(1000, V, "project decision: 1.0 s"),
    },
    gaps={
        "pinMainRelay": "NO MAIN-RELAY DRIVE ON THIS BOARD. Cavity 3 is KL15 "
            "and the ECU keeps itself alive internally ('Nachlauf intern'); "
            "cavities 21/23 are not drawn on SSB column 140.",
        "pinMap": "101 is the board's pressure input (Lade- oder "
            "Saugrohrdrucksensor) - an engine choice, set by the engine "
            "preset.",
        "lambda": "No CJ120 on this board (BOM 345;02): an external 0-5 V "
            "wideband controller is the only lambda source.",
    }))


def _awt_values():
    return dict([p for p in ENGINE_PRESETS if p.key == "VAG_18T_ME711"][0].values)


def _c27_values():
    """The AWT preset's universal choices (the same 5-valve 81 x 86.4 mm
    cylinder, Bosch DV-E5 throttle, VAG pedal and K-line) with every
    engine- and board-specific value replaced."""
    v = _awt_values()
    for k in ("pinMainRelay", "mainRelayModeCfg",           # no relay drive
              "pedal1Min", "pedal1Max", "pedal2Min", "pedal2Max",
              "tps1Min", "tps1Max", "tps2Min", "tps2Max",    # the AWT car's
              "lambdaHeatPolicy", "camPhaseMode", "camPhaseLevel",
              "camPhaseAngleX10", "camPhaseConfirm", "camToothTol",
              "cam1Pattern", "cam2Pattern", "idleBaseVal"):
        v.pop(k, None)
    E = S_27T
    v.update({
        "cylinders": Value(6, V, "Audi 2.7T biturbo V6"),
        "firingOrder": Value(27, V, "FO_1_4_3_6_2_5 - rusEFI "
                             "setHellen121Vag_v6_cyl (reference/rusefi "
                             "firmware/config/engines/vw.cpp)"),
        "tdcCylDegX10": Value([0, 4800, 2400, 1200, 6000, 3600], V,
                              "1-4-3-6-2-5 every 120 deg: cylinder n at 120 x "
                              "its firing position"),
        "cylBank": Value([1, 1, 1, 2, 2, 2], P, "VAG V6: cylinders 1-3 bank 1, "
                         "4-6 bank 2"),
        # Bosch numbers EVn / ZUEn by FIRING position - PHYSICAL on the AWT
        # (EV2 = cylinder 3 ran sequential on the car, 2026-10-11): EV1..EV6
        # = cylinders 1/4/3/6/2/5.
        "injChannel": Value([0, 4, 2, 1, 5, 3], P,
                            "board channels in FIRING order, as awt_chan[]"),
        "ignChannel": Value([0, 4, 2, 1, 5, 3], P,
                            "board channels in FIRING order, as awt_chan[]"),
        "injPin": Value([96, 112, 88, 97, 113, 89], P,
                        S_C4CONN + " EV1..EV6 = 96/97/88/89/112/113 in firing "
                        "order 1-4-3-6-2-5 -> cylinders 1..6 (the AWT's "
                        "physically proven EVn-by-firing-position rule)"),
        "ignPin": Value([102, 110, 94, 103, 111, 95], P,
                        S_C4CONN + " ZUE1..ZUE6 = 102/103/94/95/110/111 "
                        "('Zuendendstufe extern': coils with their own "
                        "stage) in firing order -> cylinders 1..6"),
        "pinCam2": Value(87, P, S_C4CONN + " 87 = PHA2_S (rusEFI hellen121vag "
                         "V6: cam 2 on 87); unused while camEnable is 0"),
        "camEnable": Value(0, V, "FIRST START CRANK-ONLY: the 2.7T cam wheel "
                           "has not been captured - see gaps"),
        "syncMode": Value(1, V, "SYNC_CRANK_ONLY: semi-sequential fuel and "
                          "wasted COP need no cam"),
        # BATCH, not semi-sequential (2026-10-24, measured): one bank event
        # twice a cycle instead of twelve per-cylinder events. At 24 MHz the
        # six-cylinder planner is the CPU's largest consumer (stress rig,
        # 4500 rpm, TunerStudio at 57600: main loop 7.7 % batch vs 1.1 %
        # semi-sequential). Same fuel per cycle, two half pulses either way.
        "injStrategy": Value(0, V, "INJ_BATCH - crank sync is enough; the "
                             "lighter plan at 24 MHz (see the comment)"),
        "ignStrategy": Value(1, V, "IGN_WASTED_COP - crank sync is enough"),
        "trigAngleX10": Value(-780, P,
                              "8D0907551M 0x0006C4 MOVB RL4,#72 -> 0x8982 is "
                              "the AWT's 'MOVB grundwert,#72' (4B0906018DC "
                              "0x2222E) instruction for instruction: TDC 72 deg "
                              "after the gap-confirming tooth = tooth #1 at "
                              "-78.0, the AWT chain "
                              "(docs/firmware/design/ME711_CRANK_REFERENCE.md "
                              "S5). Confirm with a timing light"),
        "pinIat": Value(85, P, S_C4CONN + " 85 = TAN_S, the 2.7T harness's IAT"),
        "cltSensAx": Value(_DC_CLT_AX, P, _DC_CLT_SRC + "; the same G62 "
                          "and front end as the 2.7T (owner; " + S_C4BOM + ")"),
        "cltSensVal": Value(_DC_CLT_VAL, P, _DC_CLT_SRC + "; the same G62 "
                           "and front end as the 2.7T (owner; " + S_C4BOM + ")"),
        "iatSensAx": Value(_C4_NTC_AX, P, _C4_NTC_SRC),
        "iatSensVal": Value(_C4_NTC_VAL, P, _C4_NTC_SRC),
        "lambda1Source": Value(2, V, "LAMBDA_EXTERNAL_ANALOG - no CJ120 on "
                               "this board; 0 V = 0.680, 5 V = 1.360 "
                               "(hcio711.c lam_ext)"),
        "pinLambda1": Value(100, P, S_C4CONN + " 100 = AGRPOT_S, the EGR "
                            "position input (AN11, 0..5 V): free on a 2.7T, "
                            "which has no EGR"),
        "lambda1Bank": Value(1, V, "the sensor in bank 1 (cylinders 1-3)"),
        "lambda1CylMask": Value(7, V, "cylinders 1..3"),
        "lambda2Source": Value(0, V, "one external controller"),
        "stftEnable": Value(0, V, "OFF for remote first starts: an external "
                            "controller's scale is the tester's wiring"),
        "displacementCc": Value(2671, V, "81.0 x 86.4 mm x 6 (the AWT's "
                                "cylinder); 8D0907551M KUMSRL raw 134 -> "
                                "2.70 L within byte quantisation"),
        "injFlowCcMin": Value(308, P, E + "KRKTE raw 880 vs the AWT's 945 at "
                              "213.4 g/min for the same cylinder -> 229.2 "
                              "g/min -> 308 cc/min at 3 bar"),
        "deadtimeVal": Value([2000, 1676, 1030, 807, 754, 707, 656, 608], P,
                             E + "TVUB 2.000/1.008/0.800/0.704/0.608 ms at "
                             "7.04/10.07/12.04/14.08/17.88 V on the dwell axis"),
        "dwellBattAx": Value([598, 803, 1000, 1197, 1302, 1401, 1598, 1795], P,
                             E + "KFSZT voltage axis 5.98..17.95 V"),
        "dwellBattVal": Value([1000, 770, 370, 230, 200, 180, 150, 130], P,
                              E + "KFSZT 480 rpm column 12.5(->10.0)/7.7/3.7/"
                              "2.3/2.0/1.8/1.5/1.3 ms"),
        "veTable": Value(_C27_VE, P, E + "0.1 % counts: the stock throttle "
                         "model KFMSNWDK / KLAF / KFURL / KFPRG / KUMSRL solved "
                         "at 1013 hPa 20 C (FR BGMSZS/BGSRM), MSLG 3.0 kg/h "
                         "(X505P, PROBABLE) - on the AWT's rpm x throttle axes"),
        "ignRpmAx": Value([500, 800, 1000, 1250, 1500, 1750, 2000, 2500, 3000,
                           3500, 4000, 4500, 5000, 5500, 6000, 6800], V,
                          "the AWT preset's ignition rpm grid"),
        "ignLoadAx": Value([100, 150, 200, 270, 350, 450, 550, 650, 800, 1000,
                            1200, 1400, 1600, 1800, 2000, 2200], V,
                           "rl %, 0.1 %: the stock KFZW range 9.75..191 % + "
                           "200/220"),
        "ignMap": Value(_C27_IGN, P, E + "min(KFZW, KFZW2) on rl (ignLoadMode "
                        "3), -2 deg above 100 % rl, held + -3 deg by 220 % "
                        "past the stock axis, bounded -15..45 deg"),
        # THE 24 MHz CPU BUDGET, not the engine's (stress rig, batch fuel,
        # TunerStudio polling at 57600; ME71_27T_PORT_PLAN.md section 16,
        # 2026-10-25): after the scheduler rework every runtime budget holds
        # to 6000 rpm (throttle control step <= 17 ms, watchdog <= 16 ms,
        # budgets 20 / 20); at 6500 they are 21.0 / 20.6 ms and at 6800
        # 23-25 / 20 ms. Stock NMAX is 6800 (8D0907551M). Until 2026-10-25
        # this was 4000 (the CPU before the rework).
        "revLimit": Value(6000, V, "the 24 MHz CPU budget (stock "
                          + E + "NMAX 6800 rpm)"),
        "knockMode": Value(0, V, "OFF: the knock path is unverified on this "
                           "board and the windows are another engine's"),
        "celEnable": Value(0, V, "the C4 lamp bit (ASIC P1L.2) is unmeasured"),
    })
    return v


ENGINE_PRESETS.append(Preset(
    6, "AUDI_27T_ME71", "Audi 2.7T biturbo V6", "VAG_ME71_C4",
    values=_c27_values(),
    gaps={
        "cam / sequential": "The 2.7T's cam wheels (86 / 87) are not "
            "captured. The preset starts crank-only (semi-sequential, wasted "
            "COP), which needs no cam. A tooth log (TunerStudio composite "
            "logger) decides the cam pattern before syncMode 2.",
        "pedal / TPS endpoints": "measured on each car - Grab / AutoCal ETB.",
        "idle base": "the AWT's measured throttle floor is not carried; the "
            "board default and the idle PI start the idle.",
        "MAF": "the 2.7T's HFM (29) is not used: alpha-N x the pressure "
            "before the throttle (101), as the AWT.",
        "injector part": "KRKTE fixes the flow class only; A6 2.7T and S4 "
            "variants must check their own image's KRKTE.",
    }))


# THE ME7.5 DC BOARD DEFAULT (2026-10-31). Until now the DC had none: a fresh
# DC page had no crank, sensor or curve set up, unlike every other board.
# Routes from the DC's own connector (hw_descriptors._ME75_ROWS, rebuilt from
# the DC reverse engineering .scratch/me75-reverse/IO_MAP.md). Curves:
#   IAT - the DC's TANSELI (S_BIN 0x8194E8, 20 bytes, axis x4, x0.75-48 C)
#         equals the 2.7T's to 0.05 C at every 2.7T point: the same VAG G42
#         sensor and front end (owner: the 2.7T uses the 1.8T's sensors), so
#         it IS _C4_NTC.
#   CLT - the DC's own TMOTELI (S_BIN 0x81D3FA, 20 words, value high byte
#         x0.75-48 C; TMELIPU1 0x81D44C is identical, so the switched pull-up
#         need not be driven). It differs from the 2.7T's by up to 4.9 C (its
#         own AN10 input stage), so it is not shared. Resampled 20 -> 16 by
#         dropping 44 / 484 / 580 / 244 counts: every stock point within 0.6 C.
S_DCMAP = "hw_descriptors._ME75_ROWS (DC I/O map)"

ENGINE_PRESETS.append(Preset(
    7, "ME75_DC_BOARD", "Board defaults - routing only, no engine",
    "ME75_4B0906018DC", board_default=True,
    values={
        "pinCrank": Value(82, V, S_DCMAP + ": 82 = G28+, P2.15/CC15"),
        "pinCam1": Value(86, V, S_DCMAP + ": 86 = G40, P2.8/CC8"),
        "syncMode": Value(1, V, "SYNC_CRANK_ONLY - runnable with no cam wired"),
        "pinTps1": Value(92, V, S_DCMAP + ": 92 = throttle 1, AN1"),
        "pinTps2": Value(84, V, S_DCMAP + ": 84 = throttle 2, AN3"),
        "pinApp1": Value(35, V, S_DCMAP + ": 35 = pedal 1, AN8"),
        "pinApp2": Value(34, V, S_DCMAP + ": 34 = pedal 2, AN9"),
        "pinFuelPump": Value(65, V, S_DCMAP + ": 65 = fuel pump relay, P3.7"),
        "pinClt": Value(93, V, S_DCMAP + ": 93 = G62, AN10"),
        "pinIat": Value(85, V, S_DCMAP + ": 85 = G42, CC650 reg 0x1E (the "
                        "window's IAT tag, hcasicstart_dc.inc)"),
        "cltSensAx": Value(_DC_CLT_AX, V, _DC_CLT_SRC),
        "cltSensVal": Value(_DC_CLT_VAL, V, _DC_CLT_SRC),
        "iatSensAx": Value(_C4_NTC_AX, V, _DC_IAT_SRC),
        "iatSensVal": Value(_C4_NTC_VAL, V, _DC_IAT_SRC),
        "s5500WindowBase": Value(4, V, "hcasicstart_dc.inc window_fill writes "
                                 "the CC650 bytes at this base, as the C4"),
        "pinMil": Value(47, V, S_DCMAP + ": 47 = MIL, CC650 reg 0x3A bit 3"),
        "pinVss": Value(54, V, S_DCMAP + ": 54 = VFZG road speed, P2.14/CC14"),
        "celEnable": Value(0, V, "off on the bare board"),
        "celTestEnable": Value(1, V, "project decision: ON 3 s, OFF 1 s"),
        "celTestOnMs": Value(3000, V, "project decision: 3.0 s"),
        "celTestGapMs": Value(1000, V, "project decision: 1.0 s"),
    },
    gaps={
        "pinMainRelay": "The DC's main relay (21) is the CJ910-class stage "
            "behind KL15 with run-on through the CC650 (reg 0x44 bit 2) - "
            "not a CPU-driven route.",
        "pinMap": "101 is the board's pressure input (G31) - an engine "
            "choice, set by the engine preset.",
        "lambda": "The CJ110 wideband is the engine preset's choice.",
    }))

# THE ENGINE TUNES ON EVERY BOARD (owner, 2026-10-31): the 1.8T on all four
# ECUs, the 2.7T on its own and on the Porsche / 4F. An engine tune keeps its
# ENGINE values; what is the BOARD's - the input stage a sensor curve was
# measured through, the lambda hardware, the relay stage, the CPU budget - is
# that board's, taken from the board's own native tune. Injector and coil
# cavities are the same numbers on all three connectors (EV1..EV6 = 96 / 97 /
# 88 / 89 / 112 / 113, ZUE1..ZUE6 = 102 / 103 / 94 / 95 / 110 / 111: Porsche
# port map, 2.7T SSB column 140, DC I/O map). Endpoints a car measured (pedal,
# TPS) never travel: Grab / AutoCal ETB on the car.
_CAR_MEASURED = ("pedal1Min", "pedal1Max", "pedal2Min", "pedal2Max",
                 "tps1Min", "tps1Max", "tps2Min", "tps2Max")
_BOARD_ONLY = ("pinMainRelay", "mainRelayModeCfg", "pinLambda1",
               "lambdaHeatPolicy", "pinVbat")


def _on_board(engine, board):
    v = dict(engine)
    for k in _CAR_MEASURED + _BOARD_ONLY:
        v.pop(k, None)
    v.update(board)
    return v


def _values_of(key):
    return dict([p for p in ENGINE_PRESETS if p.key == key][0].values)


_A, _C, _D = (_values_of("VAG_18T_ME711"), _values_of("AUDI_27T_ME71"),
              _values_of("ME75_DC_BOARD"))
_SENSE = ("pinIat", "cltSensAx", "cltSensVal", "iatSensAx", "iatSensVal")
# the Porsche board: as the 1.8T runs on it (on-board CJ120, the CJ910 relay
# stage on 23, IAT moved to 26 in the harness, the FET-on coolant curve)
_PORSCHE_BOARD = {k: _A[k] for k in _SENSE + (
    "lambda1Source", "lambdaHeatPolicy", "lambda2Source", "pinMainRelay",
    "mainRelayModeCfg", "celEnable")}
# the 24 MHz boards: the 2.7T's own choices for its CPU (batch + wasted COP,
# 6000 rpm - measured with six cylinders; four cost less, not measured)
_CPU24 = {k: _C[k] for k in ("injStrategy", "ignStrategy", "revLimit")}
_C4_BOARD = dict({k: _C[k] for k in _SENSE + (
    "lambda1Source", "pinLambda1", "lambda2Source", "stftEnable",
    "celEnable", "knockMode")}, **_CPU24)
_DC_BOARD = dict({k: _D[k] for k in _SENSE}, **_CPU24)
_DC_BOARD.update({
    "pinVbat": [p for p in ENGINE_PRESETS if p.ident == 1][0].values["pinVbat"],
    "lambda1Source": Value(1, V, "LAMBDA_INTERNAL_LSU = the DC's CJ110 "
                           "(hcio711.c TGT_HAS_CJ110)"),
    "lambdaHeatPolicy": _A["lambdaHeatPolicy"],
    "lambda2Source": Value(0, V, "one wideband on this board"),
    "stftEnable": Value(0, V, "OFF: the CJ110 path has never read a sensor "
                        "on an ECU"),
    "celEnable": Value(0, V, "the DC lamp (CC650 reg 0x3A bit 3) is "
                       "unmeasured"),
    "knockMode": Value(0, V, "OFF: the DC knock path (CC650 band) is "
                       "unverified"),
})

# the 1.8T on the ME7.5: replaces the archived pin-and-trigger set preset 1
# carried (2026-08), with the tune that has run the car
for _p in ENGINE_PRESETS:
    if _p.ident == 1:
        _p.name = "VAG 1.8T DBW"
        _p.values = _on_board(_A, _DC_BOARD)
        _p.gaps = {"bench": "The ME7.5 image has never run on an ECU. The "
                   "1.8T's values are the car-run Porsche-board tune; the "
                   "sensor curves, lambda (CJ110) and the 24 MHz CPU choices "
                   "are this board's."}

# THE 1.8T IN THE AUDI A4 B7 (BFB, 8E0909518AQ / 0261208524), 2026-11-02: the
# same 1.8T engine preset as the AWT's, with the BFB stock read's own injector
# dead-time curve. Checked against the BFB stock read (the maintainer's design notes):
# KUMSRL raw 88 (the AWT's), KFSZT dwell 10.0/8.0/4.2/3.2/2.9/2.7/2.4/2.0 ms
# (identical), DLRPIDMAX 80 %, TVPWDK12 0.14 s, DSLGRAD 541.0 / DSLOFS -16.4
# hPa (identical); the injector flow class holds (the BFB's own car logs give
# te/rk 0.100-0.106 ms/% against the AWT's KRKTE 0.1049). Only TVUB differs.
S_BFB = ("BFB stock read audi-a4-b7-1.8t-bfb-163hp.ori.bin (8E0909518AQ, SW "
         "1037372505): ")
_bfb_values = dict([_p for _p in ENGINE_PRESETS if _p.ident == 1][0].values)
_bfb_values["deadtimeVal"] = Value(
    [1405, 1395, 877, 608, 527, 446, 331, 331], P, S_BFB +
    "TVUB @0x14E00 raw 527/329/229/167/124 at 7.96/10.00/11.97/14.01/15.98 V "
    "(file 0x14DFB axis x 0.0704 V), scaled /375 ms as the AWT's TVUB was. "
    "UNIT QUESTION - PROBABLE, NOT MEASURED: the /375 scaling comes from the "
    "AWT's 24 MHz ECU (its TVUB tick); this stock ECU runs at 32 MHz, so its "
    "TVUB tick may differ by 4/3 (dead times 4/3 too long or right). Check "
    "short-term trim at idle on the car before trusting it. The 8 points are "
    "the AWT preset's axis 6/8/10/12/13/14/16/18 V")
ENGINE_PRESETS.append(Preset(
    10, "VAG_18T_ME75_BFB", "VAG 1.8T BFB (Audi A4 B7)", "ME75_4B0906018DC",
    values=_bfb_values,
    gaps={"bench": "Never run on an ECU. Dead time is the BFB's own but its "
                   "time unit is PROBABLE, not measured: check short-term trim "
                   "at idle.",
          "knock / CAN": "Knock control is off; there is no CAN, so the B7 "
                         "cluster and ESP will not see the engine."}))

ENGINE_PRESETS.append(Preset(
    9, "VAG_18T_ME71_C4", "VAG 1.8T DBW", "VAG_ME71_C4",
    values=_on_board(_A, _C4_BOARD),
    gaps={"lambda": "No CJ120 on this board: an external 0-5 V controller "
                    "on 100 (the 1.8T's G39 needs one).",
          "harness": "A 1.8T harness on the 2.7T ECU: check KL15 / relay "
                     "cavities against the 2.7T connector before power."}))

_P27 = _on_board(_C, _PORSCHE_BOARD)
_P27.update({
    "revLimit": Value(6800, P, S_27T + "NMAX 6800 rpm: the Porsche's 40 MHz "
                      "CPU has the budget the 24 MHz 2.7T board lacks"),
    "injStrategy": Value(1, V, "INJ_SEMI_SEQ - crank sync is enough; batch "
                         "was the 24 MHz board's CPU choice"),
})
ENGINE_PRESETS.append(Preset(
    8, "AUDI_27T_ME711", "Audi 2.7T biturbo V6", "BOSCH_ME711",
    values=_P27,
    gaps=dict([p for p in ENGINE_PRESETS if p.ident == 6][0].gaps,
              harness="The 2.7T loom on the Porsche ECU: the same power "
                      "terminal moves as the AWT (KL15 3->21, feed 121->3, "
                      "relay drive 21->23) and IAT 85->26 - "
                      "docs/hardware/AWT_HARNESS_ADAPTATION.md.")))

# THE FRESH-PAGE ENGINE TUNE PER BOARD (owner, 2026-11-02): the 2.7T board
# starts as the 2.7T, the Porsche (and so its preset set) and the ME7.5 DC
# as the 1.8T. hc_config_manager.c skips it on the 4F image.
# NOT ENABLED YET (owner, 2026-11-02: ship the release without it): a fresh
# engine tune makes a freshly flashed ECU fire injectors and coils at the
# first crank signal - me711_output_safety_test and the fresh-page gates
# (config_state, preset_apply, preset_validates, target_isolation, dbw_audit,
# idle_valve) must be brought along first. Then set the flags here:
# OWNER 2026-12-13: NO ENGINE BASE TUNE IN THE 2.7T / 018DC IMAGES for now -
# the space goes to code headroom (the updater image did not fit FCODE);
# base tunes ship as .msq files. The values stay here: the board defaults
# and the other presets derive from them. The board-default routing stays.
NOT_COMPILED = frozenset(("VAG_18T_ME75_AWT", "AUDI_27T_ME71",
                          "VAG_18T_ME71_C4"))

_FRESH_TUNES = ()   # ("AUDI_27T_ME71", "VAG_18T_ME711", ME7.5 preset 1)
for _p in ENGINE_PRESETS:
    if _p.key in _FRESH_TUNES:
        _p.fresh_tune = True

# EVERY BASE TUNE LEAVES THE ELECTRONIC THROTTLE OFF (owner, 2026-10-31). A
# preset never arms a motor: until now the board defaults and the Porsche /
# ME7.5 presets did not write dbwEnable at all, so APPLY kept whatever the
# page held. The tuner enables DBW after AutoCal on the car's own body.
_DBW_OFF = Value(0, V, "owner 2026-10-31: a base tune never enables the "
                       "electronic throttle - enable it after AutoCal")
for _p in ENGINE_PRESETS:
    if _p.ident != 0:                    # CUSTOM populates nothing by design
        _p.values.setdefault("dbwEnable", _DBW_OFF)
        assert _p.values["dbwEnable"].value == 0, _p.key

# THE PAGE-EXTENSION FUNCTIONS (2026-11-03, hcxfn711.c). The owner's
# Ignitron study is a REFERENCE: none of these numbers is taken from it.
# Every value is HaniCore's own and says where it comes from; a function
# without evidence for its numbers ships OFF (0) - its page window explains
# what it does when switched on.
_J = P     # judgement: a starting point for a tuner, not a measurement
_X_ALL = {
    # ---- 1 throttle safety (owner's numbers, 2026-11-02 brief) ----
    "etbDevCutPct": Value(20, V, "owner 2026-11-02: plate more than 20 % off "
                          "target for more than 0.5 s cuts fuel and spark"),
    "etbDevCutTime": Value(50, V, "owner 2026-11-02: 0.50 s"),
    "etbPairAction": Value(1, V, "owner 2026-11-02: a throttle-sensor pair "
                           "fault under motor control stops the engine"),
    # ---- 2 idle (judgement; only acts with closed-loop idle) ----
    "idleIgnKi": Value(10, _J, "1.0 deg/s per 100 rpm: settles a 50 rpm "
                       "error in ~2 s inside the idle spark window"),
    "idleIgnFade": Value(30, _J, "0.30 s: about two revolutions at 800 rpm "
                         "x 3 - no step in torque when the pedal is touched"),
    "idleCorrThr": Value(70, _J, "70 % of the spark window used -> move air"),
    "idleCorrPeriod": Value(20, _J, "0.20 s: slower than the spark loop"),
    "idleCorrStep": Value(5, _J, "0.05 % throttle per step"),
    "idleCorrMax": Value(30, _J, "3.0 %: the corrector never replaces the "
                         "idle air curve"),
    "idleKickDrop": Value([6, 12, 20], _J, "60 / 120 / 200 rpm under target"),
    "idleKickStep": Value([3, 6, 10], _J, "0.3 / 0.6 / 1.0 % throttle"),
    "idleKickReset": Value(5, _J, "taken back 50 rpm above target"),
    "idleAdaptRate": Value(1, _J, "0.01 %/s: a leak is learned over minutes"),
    "idleAdaptMax": Value(20, _J, "+/-2.0 % throttle"),
    "idleAdaptClt": Value(10750, _J, "75 C: a warm engine only"),
    "stallRpm": Value(15, _J, "150 rpm under the idle target"),
    "stallGain": Value(20, _J, "2.0 % throttle per 100 rpm under"),
    "stallMax": Value(50, _J, "5.0 % at most"),
    # ---- 3 starting ----
    "crankFuelHold": Value(30, _J, "3.0 s of full cranking fuel"),
    "crankFuelDecay": Value(50, _J, "then over 5.0 s"),
    "crankFuelFloor": Value(60, _J, "to 60 %: a long crank stops wetting"),
    "firstRevsAdd": Value(25, _J, "+25 % for the first revolutions"),
    "firstRevsN": Value(3, _J, "3 revolutions after sync"),
    "aseHold": Value(10, _J, "after-start held 1.0 s before it decays"),
    "wuLambdaEnable": Value(0, V, "off: the warm-up enrichment curve is the "
                            "base tunes' cold fuel; switching to a lambda "
                            "target is the tuner's choice"),
    "wuLambdaClt": Value([9800, 10000, 10200, 10400, 10600, 10700], _J,
                         "-20 / 0 / 20 / 40 / 60 / 70 C"),
    "wuLambdaVal": Value([30, 34, 40, 48, 56, 60], _J,
                         "lambda 0.85 / 0.87 / 0.90 / 0.94 / 0.98 / 1.00"),
    # ---- 4 overrun and closed loop ----
    "dfcoCutTime": Value(20, _J, "fuel faded out over 0.20 s"),
    "dfcoRestoreTime": Value(20, _J, "and back in over 0.20 s"),
    "dfcoRestoreAdd": Value(10, _J, "+10 % on the first fuel after the cut"),
    "o2SatLambda": Value(30, _J, "lambda above 1.30 right after a cut = "
                         "the sensor is still full of air"),
    "o2SatRecLambda": Value(10, _J, "recovered below 1.10"),
    "o2SatRecTime": Value(15, _J, "for 1.5 s"),
    "o2SatTps": Value(15, _J, "below 15 % throttle"),
    "stftLeanLock": Value(15, _J, "no leaning for 1.5 s after the closed "
                          "loop starts"),
    "stftKp": Value([0, 0, 10, 10], _J, "P 0.10 %/% on power and cruise; idle "
                    "and overrun integral only"),
    # ---- 5 knock (MONITOR presets: the map is used once ACTIVE) ----
    "knockAmpEnable": Value(0, V, "off: knock control is MONITOR until a car "
                            "log calibrates it"),
    "knockAmpRpmAx": Value([20, 35, 50, 65], _J, "2000..6500 rpm"),
    "knockAmpAx": Value([15, 20, 30, 40], _J, "1.5..4.0 x the quiet reference"),
    "knockAmpMap": Value([6, 6, 6, 6, 8, 8, 8, 8, 10, 10, 10, 10,
                          14, 14, 12, 12], _J,
                         "1.5 / 2.0 / 2.5 / 3.5 deg by strength (the fixed "
                         "step is 2.25 deg, Bosch KRFKN)"),
    "knockAdaptMode": Value(0, V, "off until knock control is ACTIVE"),
    "knockAdaptCyl": Value(2, _J, "two cylinders knocking together"),
    "knockAdaptAttack": Value(50, _J, "learn half of the retard"),
    "knockAdaptDecay": Value(5, _J, "0.5 deg per minute given back"),
    "knockAdaptMax": Value(24, _J, "6.0 deg"),
    "knockAdaptLoadAx": Value([20, 40, 60, 80], _J, "40..160 % filling"),
    # ---- 6 boost ----
    "boostIRpmAx": Value([20, 30, 40, 50, 60, 70], _J, "2000..7000 rpm"),
    "boostIMin": Value([20, 20, 20, 20, 20, 20], _J, "the integral may take "
                       "20 % duty away"),
    "boostIMax": Value([30, 30, 30, 25, 25, 25], _J, "and add 30 % (25 % at "
                       "high rpm where the turbine is fast)"),
    "boostLimIatAx": Value([10400, 10600, 10800, 11000], _J, "40..100 C"),
    "boostLimIat": Value([125, 120, 100, 80], _J, "250 / 240 / 200 / 160 kPa "
                         "absolute: hot charge, less boost"),
    "boostLimCltAx": Value([10000, 10600, 11050, 11150], _J,
                           "0 / 60 / 105 / 115 C"),
    "boostLimClt": Value([85, 125, 125, 80], _J, "170 kPa cold, 250 warm, "
                         "160 overheating"),
    # ---- 7 limp mode ----
    "limpEnable": Value(6, _J, "pressure + coolant; lean waits for a "
                        "qualified wideband, knock for ACTIVE knock control"),
    "limpThrottle": Value(30, _J, "30 % throttle in limp mode"),
    "limpLean": Value(15, _J, "0.15 leaner than the target"),
    "limpLeanTps": Value(50, _J, "above 50 % throttle"),
    "limpLeanTime": Value(20, _J, "for 2.0 s"),
    "limpMap": Value(130, _J, "260 kPa: above any base tune's boost target "
                     "and the 250 kPa overboost cut's neighbourhood"),
    "limpMapTime": Value(10, _J, "for 1.0 s"),
    "limpClt": Value(11150, _J, "115 C"),
    "limpKnock": Value(24, _J, "6 deg"),
    "limpKnockCyl": Value(3, _J, "on 3 cylinders"),
    # ---- 8 throttle response (only with DBW enabled) ----
    "dbwSpeedAx": Value([3, 10, 50, 100], _J, "plate position %"),
    "dbwSpeedClose": Value([10, 30, 60, 60], _J, "1 % per 10 ms into the "
                           "closed stop (spring + motor on plastic gears)"),
    "dbwOverrunRpmAx": Value([8, 15, 25, 40], _J, "800..4000 rpm"),
    "dbwOverrunMax": Value([70, 45, 30, 30], _J, "7.0 / 4.5 / 3.0 % with "
                           "the pedal released"),
    # ---- 9 traction (off: motorsport bit 4 is the switch) ----
    "tcRetard": Value(5, _J, "5 deg while the rpm runs away"),
    "tcCut": Value(30, _J, "30 % spark cut"),
}
# THE BODY: the VAG DV-E5 as the AWT car's own Grab read it (2026-09-27,
# track 1 cavity 92 rising 102 -> 954, track 2 cavity 84 falling 919 -> 71
# counts) in 0.02 V.
_X_DVE5 = {
    "tpsExpected": Value([25, 233, 225, 17], V,
                         "AWT car Grab 2026-09-27: 0.50 / 4.66 / 4.49 / 0.35 V"),
    "tpsExpTol": Value(25, V, "owner 2026-11-02: refuse endpoints more than "
                       "0.5 V from the body's"),
}
# THE 1.8T START (owner 2026-11-02: "set the start maps so the 1.8T base map
# is right"; a tester's 1.8T started poorly). Ignitron's start maps were the
# REFERENCE they were checked against - no number taken from them:
#   cranking fuel = the stoichiometric charge of one 1.8T cylinder at a
#     cranking fill of 65 % (445 cc, air density at min(coolant, 50 C)) x a
#     vaporisation factor that doubles every 15 C below 30 C (1.05 + 0.45 x
#     2^((30-T)/15), capped at 4.5). Ignitron's cranking enrichment lands
#     within 10 % of that factor from -10 to 30 C.
#   after-start: held 2 s and decaying over 12 s - the 5 s decay before
#     ended the extra while the port walls were still wetting.
#   good teeth before sync: owner 2026-11-02, the firmware minimum (2) - the
#     first gap after 2 teeth syncs, a revolution sooner than 6.
_START_18T_AX = [9700, 9900, 10100, 10300, 10500, 10700, 10900, 11100]
_START_18T = {
    "crankPwAx": Value(_START_18T_AX, _J, "-30..110 C, 20 C steps"),
    "crankPwVal": Value([1287, 1033, 536, 344, 264, 241, 232, 228], _J,
                        "0.1 mg/cyl: 28.6 mg stoich at -30 C x 4.5 ... "
                        "21.5 mg x 1.06 at 110 C (model above)"),
    "aseHold": Value(20, _J, "after-start held 2.0 s"),
    "asDecayMs": Value(15000, _J, "then decays over 15 s: the port walls "
                       "keep wetting longer than the 5 s decay lasted"),
    "trigMinTeeth": Value(2, V, "owner 2026-11-02: sync on the first gap "
                          "after 2 good teeth (firmware minimum) - faster start"),
    "revLimit": Value(7000, V, "owner 2026-11-03: 7000 rpm (Ignitron's 1.8T base "
                      "file 6800 soft / 7000 hard). CPU: 4 cylinders at 7000 = "
                      "28 000 events/min, fewer than the 2.7T's 6 at 6000 "
                      "(36 000) on the same 24 MHz C167 - runtime_stress"),
    "crankRpmMax": Value(550, _J, "cranking until 550 rpm (was the generic "
                         "400): a cold 1.8T's first firings flare past 400 "
                         "and dropped to running fuel too early"),
    # COLD FUEL, re-split (owner 2026-11-02: Ignitron's start/warm-up is
    # tested on the 1.8T). Long-term warm-up was richer than a tested 1.8T
    # cold engine needs (+40 % at 0 C), the after-start extra weaker. Ours:
    # a warm-up that ends at 70 C and a larger after-start that decays.
    # Product (short term, at the end of cranking) -30/0/20 C = 3.0 / 2.0 /
    # 1.5 x; long term 1.50 / 1.30 / 1.20 x. Cross-check: Ignitron's
    # startup x warm-up-lambda lands within 10 % of both at -30..40 C.
    "cltEnrVal": Value([150, 143, 136, 130, 125, 120, 115, 110, 106, 103,
                        101, 100, 100, 100, 100, 100], _J,
                       "-30..120 C: +50 % -> none from 80 C"),
    "asPct": Value([100, 90, 75, 55, 38, 25, 17, 12, 9, 6, 4, 3, 3, 3, 3, 3],
                   _J, "-30..120 C after-start extra, decaying (above)"),
    # IDLE: the owner's car idled warm at 852 rpm on 2.6 % throttle
    # (the maintainer's records, 221 rows) - kept; the
    # cold side opened further: the earlier cold points let a cold engine
    # idle on too little air (Ignitron's tested cold idle throttle is ~8 %).
    "idleTargetAx": Value([9800, 10000, 10200, 10400, 10600, 10800, 11000,
                           11200], _J, "-20..120 C"),
    "idleTargetVal": Value([1250, 1200, 1150, 1050, 900, 850, 850, 850], _J,
                           "850 warm (the car's 852), 1200 at 0 C"),
    "idleBaseVal": Value([75, 68, 52, 37, 30, 26, 26, 26], _J,
                         "-20..120 C: 2.6 % warm (car), 6.8 % at 0 C"),
    # TIMING CORRECTIONS - there was none on the 1.8T. A charge-cooled
    # turbo engine sees 60..80 C intake air on boost; hot air and an
    # overheating head knock earlier. Ignitron retards to about -6 deg by
    # 70 C IAT and -6 deg at 120 C coolant.
    "ignIatCorr": Value([0, 0, 0, 0, -10, -30, -50, -70], _J,
                        "-20..120 C IAT: -1 deg at 60 C .. -7 deg at 120 C"),
    "ignCltCorr": Value([0] * 14 + [-20, -50], _J,
                        "-2 deg at 110 C, -5 deg at 120 C coolant"),
}
# THE CAN IDENTITY OF THE STOCK 1.8T (2026-11-03, comms/hccan711.c). CAN stays
# OFF (canEnable 0): the tuner switches it on for a car whose cluster / ABS /
# gearbox are on the bus. The identity is the stock ME7.5 1.8T's.
_S_A2L75 = ("SAME-FAMILY ECU REFERENCE: reference/a2l_me75_x505p/24HGCM8g.A2L + "
            ".hex (.scratch/can-bus/a2l_me75_24HGCM8g_can_values.txt)")
_CAN_18T = {
    "canEnable": Value(0, V, "off until the tuner enables it for the car"),
    "canVag": Value(1, P, "the VAG engine messages once CAN is on"),
    "canVers": Value(10, P, _S_A2L75 + ": CANVERS 10 (v4.0.2)"),
    "canEngineCode": Value(34, P, _S_A2L75 + ": FMOTC 34 (that image's "
                           "car; 38 is the longitudinal code - check the car)"),
    "canGearboxCode": Value(15, P, "FR CAN 51.570 gearbox table: 15 = manual"),
    "canEngineType": Value(4, P, _S_A2L75 + ": MOTTYP 0x04 (petrol, turbo, "
                           "4 cylinders)"),
    "canTorqueNorm": Value(400, P, _S_A2L75 + ": MDNORM 400 Nm"),
    "canTorqueMax": Value(230, P, _S_A2L75 + ": MDMAXKBI 230 Nm (the 132 kW "
                          "variant)"),
    "canTorqueMaxRpm": Value(2000, P, _S_A2L75 + ": NMAXKBI 2000 rpm"),
    "canConsumptionNorm": Value(780, P, _S_A2L75 + ": KVNPZ 780"),
    "canEpcSource": Value(3, _J, "EPC on a throttle fault and in limp mode, "
                          "as the stock E-gas lamp"),
    "canHotClt": Value(11200, _J, "coolant lamp above 120 C"),
    # owner 2026-11-30: EVAP purge works on the base map (judgement values:
    # the stock TEV map is not extracted; modest duty, light load only)
    "purgeEnable": Value(0, _J, "owner 2026-12-01: off in the release preset "
                         "(the owner's own car tune keeps it on)"),
    "purgeCltMin": Value(10700, _J, "70 C"),
    "purgeDelayS": Value(60, _J, "a minute of running first"),
    "purgeRampS": Value(5, _J, "0 -> 100 % in 5 s: closed loop follows"),
    "purgeFreqHz": Value(15, _J, "15 Hz, typical for a VAG N80"),
    "purgeLoadAx": Value([20, 40, 60, 90], _J, "VE table load"),
    "purgeDuty": Value([30, 20, 8, 0], _J, "most at light load, none at "
                       "high load / boost"),
    # owner 2026-11-30: the speed input set up on the base map
    "vssPulsesPerKm": Value(4131, P, S_BIN + "AIMVM (speed pulses per m, "
                            "KwUw x 0.001) = 0x1023 = 4.131 at 0x813A80, "
                            "located by its neighbourhood matching the X505P "
                            "A2L's AIMVM @0x813A76 (= 4131 there too)"),
}
# 2026-12-09: THE BOSCH ME7 WALL FILM + LATE SHOT (firmware/engine/hctrans.h,
# hcxfn711.c hc_x_lateshot) - the owner's stock 4B0906018DC calibration
# (= X505P A2L 24HGCM8g except KFBAKL): WFRL 0x813FBC resampled 31 -> 12
# points (every point a stock point), KFBAKL 0x8191D8 at 1200 rpm on the
# -30..120 C axis, KFVAKL 0x819249 ~0.75 of it at 90 C, KFABAK 0x81915A /
# KFAVAK 0x819199 hot, ZBAKM 0x81883C, ZBALM 0x8192BF at 80 C, DUKK, and
# the %ACIFI late shot DTIABS 0.2 ms. Values:
# the maintainer's records.
_S_UK = "stock 4B0906018DC %ESUK: "
_UK_BOSCH = {
    "wallFilmModel": Value(1, V, _S_UK + "the Bosch ME7 model (owner "
                           "2026-12-09: do it as Bosch does)"),
    "wfLoadAx": Value([0, 8, 16, 24, 32, 40, 56, 72, 96, 128, 176, 240], V,
                      _S_UK + "WFRL axis rlp (% rl)"),
    "wfFuel": Value([21, 22, 24, 29, 38, 47, 66, 82, 103, 127, 153, 180], V,
                    _S_UK + "WFRL 83.2 .. 719.2 % rk in 4 % units"),
    "wfAccFactor": Value([97, 93, 88, 83, 77, 70, 63, 56, 50, 43, 36, 29,
                          23, 21, 19, 19], V,
                         _S_UK + "KFBAKL 1200 rpm x16: 6.06 at -30 C .. "
                         "1.81 at 80 C .. 1.19 at 110 C"),
    "wfDecPct": Value(75, V, _S_UK + "KFVAKL / KFBAKL at 90 C (1.06 / 1.44)"),
    "wfFastAcc": Value(44, V, _S_UK + "KFABAK 80 C ~0.44"),
    "wfFastDec": Value(36, V, _S_UK + "KFAVAK 80 C ~0.36"),
    "wfFastRelease": Value(25, V, _S_UK + "ZBAKM 0.25"),
    "wfSlowRelease": Value(34, V, _S_UK + "ZBALM 80 C 0.0337"),
    "wfFastMin": Value(4, V, _S_UK + "DUKK 0.375 % rk"),
    "lateShotPct": Value(100, V, "Bosch %ACIFI: the whole missing time"),
    "lateShotMinUs": Value(20, V, "Bosch DTIABS 0.2 ms"),
}
for _p in ENGINE_PRESETS:
    if _p.key.startswith("VAG_18T_") or _p.key == "ME75_DC_BOARD":
        for _k, _v in _UK_BOSCH.items():
            _p.values.setdefault(_k, _v)
# 2026-12-09: THE BOSCH DECEL + IDLE CATCH (hcxfn711.c, hcidle.c coast_rpm)
# - 1.8T X505P %LLRRM DMLLNGEZ x GFDLDN and %BBSAWE NWENG (A2L 24HGCM8g +
# its hex; the maintainer's records)
_CATCH_BOSCH = {
    "coastRpm": Value(15, V, "owner 2026-12-09: throttle closed on a lift "
                      "above 1500 rpm (car D test: 2500 -> 1300 in 0.5-0.9 s)"),
    "idleDAirX10": Value(8, V, "Bosch DMLLNGEZ max 4 % torque; at the 018DC "
                         "car's hot idle (2.5 % throttle, 840 rpm) ~+30 % "
                         "air = 0.8 % (INFERENCE: idle torque ~12-16 %)"),
    "dfcoResumeLift": Value(44, V, "Bosch NWENG: +440 rpm at 3000 rpm/s"),
}
for _p in ENGINE_PRESETS:
    if _p.key.startswith("VAG_18T_") or _p.key == "ME75_DC_BOARD":
        for _k, _v in _CATCH_BOSCH.items():
            _p.values.setdefault(_k, _v)
for _p in ENGINE_PRESETS:
    if _p.key.startswith("VAG_18T_"):
        for _k, _v in _CAN_18T.items():
            _p.values.setdefault(_k, _v)
# owner 2026-12-13: knock -> boost ON from the start, on every page that
# names a board (Bosch LDRLMX/FLDRRX). Harmless on a routing-only board
# default: it acts only while knock control is ACTIVE. hc_update gives a
# migrated tune the firmware default of a new field, so the car gets it.
for _p in ENGINE_PRESETS:
    if _p.ident != 0:
        _p.values.setdefault("knockBoostKpa", Value(
            10, V, "owner 2026-12-13: 0.1 bar per degree of mean knock "
            "retard (3 deg on all cylinders = -30 kPa); acts only with "
            "knock control ACTIVE"))
for _p in ENGINE_PRESETS:
    if _p.key.startswith("VAG_18T_") or _p.key.startswith("AUDI_27T_"):
        for _k, _v in _X_ALL.items():
            _p.values.setdefault(_k, _v)
    if _p.key.startswith("VAG_18T_"):
        for _k, _v in _X_DVE5.items():
            _p.values.setdefault(_k, _v)
        for _k, _v in _START_18T.items():
            _p.values[_k] = _v          # replaces the generic start values
# OWNER 2026-12-01: "make my car the base map" - preset 1 (the 1.8T on the
# 018DC) carries the owner's AWT car tune (018DC, APU injectors), which has
# started, driven and run stable on HaniCore. hanicore_car_18t.py is generated
# from the ECU's page (store gen 22) and leaves out what never travels: pedal /
# TPS endpoints, board-only fields, sensor curves, dbwEnable, purgeEnable.
from hanicore_car_18t import CAR_18T  # noqa: E402
_S_CAR = ("PHYSICAL: the owner's 1.8T AWT car on the 018DC, tune store gen 22 "
          "(2026-12-01), driven")
for _p in ENGINE_PRESETS:
    if _p.ident == 1:
        for _k, _v in CAR_18T.items():
            _p.values[_k] = Value(_v, V, _S_CAR)
        _p.gaps.pop("bench", None)
# The 2.7T presets carry NO expected endpoints (tpsExpTol 0 = no check): the
# only 2.7T body measured is the bench's, which read track 1 FALLING
# (920 -> 67, 2026-11-02) - the opposite of the AWT car's cavity 92. Its
# own car must be measured first.

# --------------------------------------------------------------------------
# Component presets.
#
# EMPTY BY DESIGN, except for CUSTOM. Not one injector, coil or pressure
# sensor datasheet exists in this repository, so not one of them can be shipped
# as a preset. The framework below is complete and the moment a datasheet lands
# in docs/ a preset is a few lines - which is the correct cost, and much lower
# than the cost of a fabricated dead-time curve running an engine lean.
# --------------------------------------------------------------------------
COMPONENT_PRESETS: dict[str, list[Preset]] = {
    "INJECTORS": [
        Preset(0, "CUSTOM", "Custom injector", "",
               gaps={"flow, reference pressure, dead time vs voltage, dead time "
                     "vs differential pressure, short-pulse correction":
                     "Required fields for any injector preset. A part number "
                     "alone is not a dataset."}),
    ],
    "COILS": [
        Preset(0, "CUSTOM", "Custom ignition coil", "",
               gaps={"driver topology, polarity, dwell vs voltage, cranking "
                     "dwell, maximum dwell":
                     "Required fields for any coil preset. Getting polarity or "
                     "topology wrong destroys the coil or the driver."}),
    ],
    "PRESSURE_SENSORS": [
        Preset(0, "CUSTOM", "Custom pressure sensor", "",
               gaps={"absolute or gauge, transfer function, valid voltage "
                     "window, measurement range":
                     "Required fields. A transfer function that is 10 % wrong "
                     "is a boost target that is 10 % wrong."}),
    ],
}


def all_presets() -> list[Preset]:
    out = list(ENGINE_PRESETS)
    for group in COMPONENT_PRESETS.values():
        out.extend(group)
    return out


def main() -> int:
    show_gaps = "--gaps" in sys.argv
    for p in ENGINE_PRESETS:
        print("[%d] %s  (%s)" % (p.ident, p.name, p.target or "target agnostic"))
        for k, v in p.values.items():
            print("      %-18s = %-24s %-10s %s"
                  % (k, v.value, v.evidence.value, v.source[:80]))
        if show_gaps:
            for k, why in p.gaps.items():
                print("      GAP  %-16s %s" % (k, why[:110]))
        print()
    for group, items in COMPONENT_PRESETS.items():
        print("%s: %d preset(s)" % (group, len(items)))
        if show_gaps:
            for p in items:
                for k, why in p.gaps.items():
                    print("      GAP  %s: %s" % (k, why[:110]))
    return 0


if __name__ == "__main__":
    sys.exit(main())
