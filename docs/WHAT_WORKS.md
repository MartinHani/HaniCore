# What works

"Car" means the function has been used in the test car, a 1.8T with electronic
throttle. "Bench" means a real ECU on the bench. "Simulator" means it has only
been tested in software, so expect surprises.

## Engine

| Function | Tested |
|---|---|
| crank and cam sync, sequential injection, sequential ignition | car |
| fuel table, warm-up, after-start, acceleration and overrun cut | car |
| ignition tables, dwell, temperature corrections | car |
| onboard wideband and closed-loop fuel | car |
| electronic throttle, idle, one-button throttle calibration | car |
| throttle safety cut | car |
| knock detection and knock retard | car |
| knock window by rpm and load | new in 1.3 |
| boost control by duty table, overboost cut | car |
| closed-loop boost | experimental, see below |
| limp mode | car |
| rev limiter, launch, flat shift, pit limiter | bench |
| knock adaptation, traction control | simulator |
| VVT, anti-lag | simulator |
| EVAP purge valve | simulator |
| cable throttle (idle valve, single throttle sensor) | simulator |

## Car

| Function | Tested |
|---|---|
| main relay, fuel pump, tacho | car |
| check engine and EPC lamps | car |
| tuning over the K-line, direct or through the OBD socket | car |
| saving the tune (Burn) with the engine running | car |
| firmware update over the K-line | car |
| VCDS: fault codes, measuring blocks | car |
| VCDS-Lite: basic settings, adaptation, output tests | bench |
| CAN ABS emulation | car |
| CAN: VAG messages, wideband, OBD-II, Haldex | simulator |
| vehicle speed and gears | simulator |

The firmware update has not been tried on the 4F yet.

## Known problems

1.8T ME7.5 (018DC), v1.3:

* **Closed-loop boost does not hold steady.** It overshoots and swings on the
  test car, so the base map uses a plain duty table.
* With a duty table the boost changes with temperature. Cold air gives more
  boost than warm air.
* The CPU runs out at about 7500 rpm (bench). The base map limits to 6500.
* A short hang can remain on a sharp throttle opening.
* Cold start: if the first fire revs up and drops back, the ECU can stay in run
  mode while the starter is still turning. Setting `crankRpmMax` to 550 helps.
* The K-line connection drops for about a second when the engine starts.

Porsche, 2.7T and 4F:

* **v1.3 has only run in the simulator on these three ECUs**, not on a real one.
  The table above is from the 1.8T ECU.
* 2.7T: keep the rev limit at 6000. Above that the CPU runs out of time.
* Now and then one message between two chips on the board has a checksum error
  with the engine running. The ECU does not reset and the next message is good.

Found something else? Open an
[issue](https://github.com/MartinHani/HaniCore/issues).
