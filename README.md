# ledManip

C++ Application for learning purposes on RaspberryPi for Yocto build

## Target

- Raspberry Pi 4 model B
- Yocto Project (Nanbield branch)

## Description

Controls LED lighting scenarios via button push, uses the bcm2835 library for GPIO control (available under meta-raspberrypi layer)

## Yocto integration

Create a new recipe for this application: 
meta-raspberrypi/recipes-devtools/ledmanip/ledmanip_1.0.0.bb

Here is how the recipe should look like:

SUMMARY = "Raspberry Pi LED scenario controller"

DESCRIPTION = "C++20 application for controlling multiple LEDs \
using a push button and the BCM2835 GPIO library."

HOMEPAGE = "https://github.com/anisbelakremi93/ledManip"

SECTION = "applications"

LICENSE = "GPL-3.0-only"

LIC_FILES_CHKSUM = "file://LICENSE;md5=d32239bcb673463ab874e80d47fae504"

SRC_URI = "git://github.com/anisbelakremi93/ledManip.git;protocol=https;branch=main"

SRCREV = "68fb0aced1efc5790e46432ae229e489d0eba27d"

S = "${WORKDIR}/git"

inherit cmake

DEPENDS = "bcm2835"

FILES:${PN} += "${datadir}/licenses/ledmanip/LICENSE"

Do not forget to add the recipe in your local.conf file:
IMAGE_INSTALL:append = " ledmanip"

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
