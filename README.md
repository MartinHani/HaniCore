# HaniCore

**Open standalone engine-management firmware for Bosch ME7 ECUs.**

HaniCore replaces the factory software of a Bosch ME7 ECU with a configurable
engine controller, tuned with [LibreTune](#tuning-app-libretune) over an
ordinary KKL (K-line) cable. Every image runs on HaniCore's own boot region:
it contains no Bosch code. v1.2.2, development, not road-ready. Test car: VW/Audi 1.8T,
drive-by-wire, on its own 1.8T ME7.5 ECU (018DC). v1.2.2 ships the 18T image and the
test car's tune as a base map; the other ECUs' current images are in v1.1.1.

| ECU (`--board`) | hardware | release files | proven |
|---|---|---|---|
| Porsche ME7.1.1 (`porsche`, the default) | `0261207696`, C167 40 MHz | `HaniCore_Porsche_022906032BT_<build>` | **car** (1.8T) and bench (outputs, crank, Burn, OBD update) |
| Audi 2.7T ME7.1 (`27t`) | `4B0907551F` / `0261206378`, C167CR 24 MHz | `HaniCore_27T_4B0907551F_<build>` | bench (outputs, crank to 7500 rpm, Burn, OBD update); ceiling 7800 rpm |
| Audi 4F 4.2 V8 ME7.1.1 (`4f`) | `0261208363`, C167 40 MHz | `HaniCore_4F_4F0910560_<build>` | experimental: connects to LibreTune |
| VAG 1.8T ME7.5 (`18t`) | `4B0906018DC` / `0261207636`, C167CR 24 MHz | `HaniCore_18T_4B0906018DC_<build>` | **car** (1.8T: cold and warm starts, idle, driven daily, boost to 240 kPa; its tune is the base map) and bench (outputs, crank to 7200 rpm, Burn, OBD update) |
| Audi A4 B7 1.8T BFB ME7.5 (`bfb`) | `8E0909518AQ` / `0261208524`, C167CR **32 MHz** | `HaniCore_BFB_8E0909518AQ_<build>` (experimental) | experimental: K-line link and firmware update on a bench ECU |

## What works

| function | tested |
|---|---|
| crank + cam sync, sequential injection, sequential coil-on-plug | car |
| fuel (VE, alpha-N × pressure, warm-up, after-start, wall film, DFCO) | car |
| ignition tables, dwell, coolant/air corrections | car |
| wideband lambda and closed-loop fuel trim | car |
| electronic throttle: control, idle, one-button calibration | car |
| throttle safety cut | car |
| check-engine and EPC lamps | car |
| Burn while driving, main relay, fuel pump, tacho | car |
| tuning and firmware update over the K-line (direct or OBD socket) | car |
| VCDS / VAG-COM: fault codes, measuring blocks | car |
| VCDS-Lite Basic Settings, adaptation, output tests (KW1281) | bench |
| rev limiter, launch, flat shift, pit limiter | bench |
| knock detection | car |
| knock spark retard (on in the 1.8T base map) | car |
| boost control (N75, open loop) and overboost cut | car |
| CAN ABS emulation | car |
| CAN: VAG messages, wideband, OBD-II, Haldex | simulator |
| vehicle speed and gears | simulator |
| limp mode, knock adaptation, traction control | simulator |
| VVT, anti-lag | simulator |
| EVAP purge valve | simulator |
| cable throttle (idle air valve, single TPS) | simulator |

Also: read-only vehicle logger with automatic analysis
(`tools\vehicle\me711_vehicle_test.py`, `me711_log_analyze.py`). The K-line
update is not tried on the 4F yet.

## Known bugs

1.8T ME7.5 (018DC), v1.2.2 - from the test car and the bench:

* **Injector duty protection stutters.** When it trips (`injDutyInstX10` /
  `injDutySustX10`) it cuts fuel, and the cut lets go after ~10 ms because the
  duty it judges drops to 0 with the fuel - on and off, felt as misfires
  (for example with wheelspin: rpm jumps, duty hits 100 %). Keep the boost
  where the injectors stay below ~90 % duty; the base map does. The next
  build turns it into a boost-off limp released by lifting off.
* The 24 MHz CPU tops out near 7500 rpm (bench); the base map limits 6500.
* Sharp tip-in: much better since the Bosch wall film and the late injection,
  a short hang can remain.
* Cold start: if the first fire flares above `crankRpmMax` + 100 rpm and falls
  back, the ECU stays in run mode while the starter turns. Workaround:
  `crankRpmMax` 550.
* The K-line link drops for ~1 s right when the engine catches.
* Log: planned minus executed injections grows by 1-2 at each fuel-cut entry -
  an opening already queued when the cut starts is refused. No fuel is lost.

All boards:

* Porsche / 2.7T: now and then an ASIC frame checksum error with the engine
  running (no reset, the next frame is good; about one in 18 min on the 2.7T
  bench since the SSC fix)
* at 9600 rpm full acceleration (simulation) a few injector openings are
  skipped; 9600 rpm is far above an I4 1.8T's limit (the hardware-compare
  output executor is built and simulator-proven, off by default)

## Build the firmware

No Keil? The flash images and `.ini` files are under
[Releases](https://github.com/MartinHani/HaniCore/releases).

Keil C166 V7.53 (not included), Python 3.11+, Windows.

```powershell
py -m pip install -r requirements.txt
py tools\build\build_hanicore.py --board 4B0907551F    # or --board all
```

`--board` is the ECU part number from the table (022906032BT, 4B0907551F,
4F0910560, 4B0906018DC). It writes `bins\release\HaniCore_27T_4B0907551F_<build>.bin`
and the `.ini` for exactly that image - the same files as a release.
Offline checks: `py tests\run_gates.py fast`.

## Flash

The image is a full 1 MiB flash image. Write
it with any ME7 boot-mode tool; do not let the tool correct checksums. A
full-image flash leaves the calibration store blank.

**Update over the K-line, ECU closed.** The release images take it: the
first one goes in by boot mode, every later one over cavity 43 or the car's
diagnostic port, engine stopped - from LibreTune (**Tools → Update ECU
Firmware**) or:

```powershell
py tools\flash\hc_update.py --image HaniCore_27T_4B0907551F_<build>.bin --port COM3 [--kwp]
```

It saves the tune, writes the new image, lets a resident loader install it
and puts the tune back (carried across by field name after a page-layout
change). Bench: ~40 s on the Porsche, ~60 s on the 2.7T, ~45 s on the
1.8T ME7.5. An interrupted
update is recovered by boot mode.

## Wiring

The Porsche ECU on a VAG 1.8T DBW (ME7.5) harness needs four terminal moves in the
harness connector: KL15 3 → 21, relay-switched feed 121 → 3, main-relay drive
21 → 23, intake-air temperature 85 → 26. Every cavity: [docs/PINOUT.md](docs/PINOUT.md).

## Tuning app: LibreTune

**TunerStudio is no longer supported; HaniCore uses LibreTune only.**

HaniCore is tuned with **LibreTune**, an open-source tuning app. Its K-line
support (an ordinary KKL / VAG-COM cable: the line's echo removed, the car's
OBD wake-up) is in HaniCore's LibreTune build:
[github.com/MartinHani/LibreTune/releases](https://github.com/MartinHani/LibreTune/releases)
(a fork of [RallyPat/LibreTune](https://github.com/RallyPat/LibreTune),
GPL-2.0; its own source and license).

## First setup

1. LibreTune: **New project / Connect ECU** → **K-line (KKL / VAG-COM
   cable)** → cable connected to **ECU K-line pin** (bench) or **car OBD
   socket**, the KKL's COM port, 57600 or 124800 baud. When asked for the
   ECU definition, import the board's `.ini` from the release (or from
   `tuning\` after a build).
2. Base calibration:
   * 1.8T on the 018DC: open the release's `HaniCore_18T_basemap_<version>.msq`
     (the test car's tune: 1.8T 20V turbo, stock injectors and turbo, onboard
     wideband, knock retard on, open-loop boost ~0.8 bar, rev limit 6500) and
     write it to the ECU, Burn. Then check the trigger angle with a timing
     light (`trigAngle`, the test car runs -72) and run the throttle AutoCal
     below - the map carries the test car's throttle values;
   * an engine with a preset (today *VAG 1.8T DBW* or *Audi 2.7T biturbo V6*): **Controller →
     Base Tunes**, choose it, **APPLY ENGINE PRESET** with the engine stopped,
     Burn, key off and on;
   * any other engine: set the engine, trigger, injectors, ignition, sensors
     and output pins yourself, then Burn.
3. Electronic throttle:
   * **Throttle → Electronic Throttle Body → AutoCal ETB**: one button -
     endpoints, friction curve, PID and a check;
   * **Sensors → Calibrate pedal sensor**: grab both ends;
   * Burn.
4. Check the sensors and the trigger, then start.

The ECU identifies itself as `HaniCore <board> <layout>`; the layout id makes
an `.ini` for another page layout refuse to match.

## Resources used

| resource | size | used | free |
|---|---|---|---|
| near code (one 64 KiB segment) | 64 512 B | 59 444 B | 5 068 B (3 072 kept as reserve) |
| far code | 167 600 B | 152 002 B | 15 598 B |
| constants (near + huge) | 28 992 B | 10 609 B | 18 383 B |
| internal RAM (near data) | — | — | 10 B |
| on-chip XRAM | — | — | 134 B |
| user / system stack (worst case) | 512 / 634 B | — | ≤ 85 % (build gate) |
| external SRAM | 32 KiB | — | 760 B spare |
| calibration page | 4 480 B (4 096 + 384 extension) | 4 091 + 200 B | 189 B (extension) |
| live data block | 1 696 B | — | — |
| flash | 1 MiB | code, resident loader 64 KiB, update staging 256 KiB | calibration store: 40 records of 8 KiB |

1.8T ME7.5 (4B0906018DC) image, 2026-11-04. Code space is not the limit; the
calibration page and RAM are.

## Safety

This firmware drives injectors, ignition coils, a fuel pump and an electronic
throttle. A configuration error or a firmware defect can damage an engine or
cause a fire or a crash. Use it on test benches and closed test environments,
off public roads.

## License

GPL-3.0-or-later ([LICENSE](LICENSE)). No warranty.
[docs/LICENSING.md](docs/LICENSING.md).
