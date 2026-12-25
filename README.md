# ledManip

Embedded Linux Application for learning purposes

## Target

- Raspberry Pi 4 model B
- Yocto Project (Nanbield branch)

## Description

Controls LED lighting scenarios via button push, uses the bcm2835 library for GPIO control (available under meta-raspberrypi layer)

## Dependencies

- C++20 compiler
- CMake 3.18 or newer
- bcm2835 library

## Usage

LED pins can be specified via command line arguments.
Example: 
ledmanip 17 27 23 24

help: 
ledmanip --help

Press Ctrl+C to exit.

## Next Steps

Add unit tests

## License

Copyright (C) 2026 Anis Belakermi

You may redistribute and modify ledManip under the
[GNU General Public License, version 3 only](LICENSE) (GPL-3.0-only).
The software comes without warranty, including any implied warranty of
merchantability or fitness for a particular purpose.

## Third-party dependency

ledManip links against [bcm2835](https://www.airspayce.com/mikem/bcm2835/)
by Mike McCauley for GPIO access. The
[meta-raspberrypi Nanbield recipe](https://layers.openembedded.org/layerindex/recipe/379016/)
provides version 1.71 under GPL-3.0-only. This repository does not bundle
the library.
