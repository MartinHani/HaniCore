# Building

You do not need to build anything to use HaniCore. Ready files are in
[Releases](https://github.com/MartinHani/HaniCore/releases).

## You need

* Windows
* Keil C166 V7.53 (not included). The default folder is `C:\Keil\C166`, set
  `HANICORE_KEIL_C166` if yours is somewhere else.
* Python 3.11 or newer

## Build

```powershell
git clone https://github.com/MartinHani/HaniCore.git
cd HaniCore
py -m pip install -r requirements.txt
py tools\build\build_hanicore.py --board 4B0906018DC
```

`--board` is the ECU part number: `4B0906018DC`, `022906032BT`, `4B0907551F`,
`4F0910560` or `8E0909518AQ`. `--board all` builds every ECU.

The `.bin` and its `.ini` go to `bins\release\`.

If the build says that generated sources are stale, run this and build again:

```powershell
py tools\config_source\generate_config.py
```

## Test

```powershell
py tests\run_gates.py fast
```

These tests run on the PC and need no ECU.

## Where things are

| Folder | What is in it |
|---|---|
| `firmware/` | the firmware, by subsystem |
| `firmware/targets/me711/` | the code for the ME7 hardware |
| `tools/config_source/` | settings, pins and presets; the `generated` folders are made from these |
| `tools/flash/` | firmware update over the K-line |
| `tools/vehicle/` | logger and log analysis for the car |
| `tests/` | all tests |

Do not edit files in a `generated` folder. Change the source in
`tools/config_source/` and run `generate_config.py`.
