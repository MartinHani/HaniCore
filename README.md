# HaniCore

HaniCore is open source engine management firmware for Bosch ME7 ECUs.

It replaces the factory software in the ECU, so a stock ME7 becomes a
standalone ECU you can tune yourself. No extra hardware is needed: you use the
original ECU, an ordinary KKL cable and a free tuning program.

**This is a development project. It is not ready for the road.** Use it on a
bench or in a closed test environment.

## Supported ECUs

| ECU | Part number | State | Download |
|---|---|---|---|
| 1.8T ME7.5 | `4B0906018DC` / `0261207636` | runs the test car | [v1.3](https://github.com/MartinHani/HaniCore/releases/tag/v1.3) |
| Porsche ME7.1.1 | `022906032BT` / `0261207696` | has run a 1.8T car on an older version, v1.3 simulator only | [v1.3](https://github.com/MartinHani/HaniCore/releases/tag/v1.3) |
| Audi 2.7T ME7.1 | `4B0907551F` / `0261206378` | bench only on an older version, v1.3 simulator only | [v1.3](https://github.com/MartinHani/HaniCore/releases/tag/v1.3) |
| Audi 4F 4.2 V8 ME7.1.1 | `4F0910560` / `0261208363` | experimental, v1.3 simulator only | [v1.3](https://github.com/MartinHani/HaniCore/releases/tag/v1.3) |
| Audi A4 B7 1.8T ME7.5 (BFB) | `8E0909518AQ` / `0261208524` | experimental | [v1.1.1](https://github.com/MartinHani/HaniCore/releases/tag/v1.1.1) |

The part number has to match. Do not flash an image made for another ECU.

Most of the work goes into the 1.8T ECU first and the other ECUs get the same
changes later. The BFB is still a few versions behind.

## Getting started

1. Download the firmware for your ECU from
   [Releases](https://github.com/MartinHani/HaniCore/releases).
2. Download [LibreTune](https://github.com/MartinHani/LibreTune/releases), the
   tuning program. It is available in English and Russian.
3. Follow the [setup guide](docs/SETUP.md).

## Documentation

* [Setup guide](docs/SETUP.md): flashing, connecting, first start, updates
* [What works](docs/WHAT_WORKS.md): every function, how it was tested, known problems
* [Connector pinout](docs/PINOUT.md): what every pin can do
* [Building](docs/BUILD.md): building the firmware from source

## Help the project

Test results help the most right now. If you have tried HaniCore, on a car or
only on the bench, please send a
[test report](https://github.com/MartinHani/HaniCore/issues/new?template=test-report.yml).
"It works" is useful too.

Everything that is still to be done is in the
[open issues](https://github.com/MartinHani/HaniCore/issues). Tasks marked
`help wanted` are a good place to start. Pull requests are welcome.

## Safety

This firmware controls the injectors, ignition coils, fuel pump and electronic
throttle. A wrong setting or a bug can damage the engine or cause a fire or a
crash. You use it at your own risk.

## License

[GPL-3.0-or-later](LICENSE). Details and third-party notes:
[docs/LICENSING.md](docs/LICENSING.md).
