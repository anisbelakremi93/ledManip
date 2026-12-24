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