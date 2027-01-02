# Setup guide

## What you need

* a supported ECU (see the table in the [README](../README.md))
* a KKL (VAG-COM) cable, FTDI chip recommended
* a boot-mode tool for the first flash
* [LibreTune](https://github.com/MartinHani/LibreTune/releases) on a Windows PC
* the firmware `.bin` and the `.ini` file of the same release

## 1. First flash

The first flash is done in boot mode. After that, updates go in through the
K-line with the ECU closed.

1. Read the whole original flash and keep the file. It is your way back.
2. Write the `.bin` with any ME7 boot-mode tool. It is a full 1 MB image.
3. Do not let the tool correct checksums.

The tune storage is empty after a full flash.

## 2. Connect

1. In LibreTune choose **New project / Connect ECU**, then
   **K-line (KKL / VAG-COM cable)**.
2. Choose **ECU K-line pin** on a bench or **car OBD socket** in a car.
3. Choose the COM port of the cable. The speed is 57600 or 124800 baud.
4. When it asks for the ECU definition, open the `.ini` from the release.

The `.ini` has to belong to the firmware in the ECU. LibreTune refuses one that
does not match.

## 3. Load a base tune

**1.8T ME7.5 (018DC):** open `HaniCore_18T_basemap_v1.3.msq`, write it to the
ECU and Burn. It is made from the test car's tune: 1.8T 20V turbo, stock
injectors and turbo, onboard wideband, stock boost (about 0.6 bar), boost cut at
1.0 bar and rev limit 6500.

**Porsche ME7.1.1 on a 1.8T, and Audi 2.7T:** open **Controller > Base Tunes**,
choose the engine, press **APPLY ENGINE PRESET** with the engine stopped, Burn,
then switch the key off and on.

**Any other engine:** set the engine, trigger, injectors, ignition, sensors and
output pins yourself, then Burn.

The menu **Base Tunes** is still there on the 018DC, but this version has no
built-in engine presets for it. Use the base map file.

## 4. Electronic throttle and pedal

The base map has the test car's throttle and pedal values, so do this on every
car, engine off and key on:

1. **Sensors > Calibrate pedal sensor**: grab both ends.
2. **Throttle > Electronic Throttle Body > AutoCal ETB**: one button does the
   end stops, friction curve and controller. Keep your hands away from the
   throttle.
3. Burn.

## 5. Before the first start

1. Check that coolant, intake air, pressure and battery readings make sense.
2. On a new installation test every injector and coil one at a time in
   **Controller > Bench test**.
3. Crank and check that sync comes and stays.
4. Set fixed timing and check the trigger angle with a timing light. The test
   car runs -72.

If something is missing, open **Diagnostics > Why?**. It shows why there is no
spark, no sync, or why the fuel is cut.

Watch lambda and listen for knock when you start using boost. The spark table
comes from one car and one fuel.

## Updating

Save your tune as a `.msq` file first.

**Normal update:** engine stopped, **Tools > Update ECU Firmware** in LibreTune,
or from the command line:

```powershell
py tools\flash\hc_update.py --image <file>.bin --port COM3
```

Add `--kwp` when you are connected through the car's OBD socket. The tune is
kept.

**To v1.3 from any older version, on every ECU:** this one update has to be done in
boot mode, because the flash layout changed. Then open your saved tune, write it
and Burn. Later updates go through the K-line again.

If an update is interrupted and the ECU does not answer, flash it in boot mode.

## Wiring

All pins are in [PINOUT.md](PINOUT.md).

The 1.8T ME7.5 ECU fits its own harness. The Porsche ECU on a VAG 1.8T (ME7.5)
harness needs four wires moved in the connector first:

| Signal | From | To |
|---|---|---|
| ignition feed (KL15) | 3 | 21 |
| supply from the main relay | 121 | 3 |
| main relay control | 21 | 23 |
| intake air temperature | 85 | 26 |

Never plug the Porsche ECU onto an unmodified harness.
