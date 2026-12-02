# Bare-Metal SoC Validation Framework

## Overview

An ARM Cortex-M3 bare-metal firmware and SoC
validation project using C, C++, ARM Assembly,
Verilog, Python, QEMU and Icarus Verilog.

## Architecture

```mermaid
flowchart TD
    A[SoC Validation Framework] --> B[ARM Cortex-M3 Firmware]
    A --> C[APB DMA RTL Controller]
    A --> D[C++ Register Access Layer]
    B --> E[Hardware Abstraction Layer]
    E --> F[QEMU Emulator]
    F --> G[Python Automated Tests]
    C --> H[Self-Checking RTL Testbench]
    D --> I[Host-Based Unit Tests]
```

## Key Features

- Bare-metal boot without an operating system
- ARM startup assembly and interrupt vector table
- Custom linker script
- UART communication
- 256-byte memory read/write validation
- Memory-mapped register access
- CPU identification
- SysTick interrupt handling
- Interrupt counting, masking and unmasking
- Hardware Abstraction Layer (HAL)
- APB-based memory-to-memory DMA controller
- DMA completion and error handling
- C++ register and bit-field manipulation
- Automated Python validation and logging
- RTL waveform generation

## Boot Flow

Reset -> Vector Table -> Reset Handler ->
Startup Assembly -> main() -> Hardware Tests

## Validation Results

| Module | Tests | Passed | Failed |
|---|---:|---:|---:|
| ARM Cortex-M3 Firmware | 8 | 8 | 0 |
| APB DMA RTL | 9 | 9 | 0 |
| C++ Register Access | 5 | 5 | 0 |
| Total | 22 | 22 | 0 |

Reported test pass rate: 100%.

## Firmware Validation

- Boot test
- Memory test
- MMIO register test
- CPU identification test
- Interrupt test
- Exact interrupt count test
- Interrupt mask test
- Interrupt unmask test

## DMA Validation

- Reset test
- Register test
- DMA transfer test
- Transfer boundary test
- Completion status test
- DMA interrupt test
- Interrupt clear test
- Zero-length error test
- Address range error test

## C++ Validation

- Register read/write
- Bit set
- Bit clear
- Bit check
- Bit-field operations

## Build and Run

### Firmware

```bash
arm-none-eabi-gcc -mcpu=cortex-m3 -mthumb \
-ffreestanding -nostdlib -O2 -T linker.ld \
src/startup.s src/main.c -o firmware.elf

python3 tests/run_tests.py
```

### DMA RTL Simulation

```bash
mkdir -p logs
iverilog -g2012 -o /tmp/dma_sim \
rtl/apb_dma.v tb/tb_apb_dma.v

vvp /tmp/dma_sim
```

### C++ Register Tests

```bash
g++ -std=c++17 cpp/test_register.cpp \
-o /tmp/register_test

/tmp/register_test
```

## Tools and Technologies

C, C++, ARM Assembly, Verilog HDL, Python,
Linux, QEMU, ARM GCC, Icarus Verilog and Git.

## Limitations and Future Work

- Firmware validation uses QEMU emulation.
- DMA validation uses standalone RTL simulation.
- C++ register tests execute on the host.
- Physical silicon validation is not performed.
- Shared test execution across RTL, emulation
  and silicon remains future work.
- AXI integration and advanced DMA features
  are planned extensions.

