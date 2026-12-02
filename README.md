# Bare-Metal SoC Validation Framework

## Overview
ARM Cortex-M3 bare-metal firmware and automated
SoC validation framework using C, Assembly,
Python and QEMU.

## Features
- Bare-metal boot without an operating system
- UART communication
- 256-byte memory read/write validation
- Memory-mapped register validation
- ARM CPU identification
- SysTick interrupt handling
- Automated Python test execution
- Validation log generation

## Tools and Technologies
- C Programming
- ARM Assembly
- ARM Cortex-M3
- ARM GCC Cross Compiler
- QEMU
- Python
- Linux

## Build
arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb -ffreestanding -nostdlib -O2 -T linker.ld src/startup.s src/main.c -o firmware.elf

## Run Automated Tests
python3 tests/run_tests.py

## Test Results
| Test | Result |
|---|---|
| Boot | PASS |
| Memory | PASS |
| MMIO Register | PASS |
| CPU Identification | PASS |
| Interrupt | PASS |

Total Tests: 5
Passed: 5
Failed: 0
Pass Rate: 100%

## Scope
This project demonstrates basic pre-silicon
validation concepts using QEMU emulation.
It does not involve physical silicon testing.
