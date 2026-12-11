# Voice-Integrated Calculator

E155 final project (Fall 2026) by Eduardo Ambriz Lazo, Arthur Cary and Cheyenne Trujillo.

A calculator, clock and timer controlled by spoken words. An STM32L432KC MCU reads an I2S microphone and recognizes 19 enrolled words using dynamic time warping. An iCE40 UP5K FPGA draws text on a 128×64 SSD1306 OLED.

Project website: `docs/` (Quarto).

## Layout

| Path | Contents |
|---|---|
| `src/mcu/` | MCU firmware (C). Entry point: `midpointmain.c` |
| `src/vic_proj/` | SEGGER Embedded Studio project (`vic.emProject`) |
| `src/fpga/` | FPGA design (SystemVerilog). Top level: `top.sv` |
| `src/fpga/sim/` | FPGA testbench (`tb_top.sv`) |
| `src/pins.pdc` | FPGA pin constraints |
| `tests/host/` | Host-side C tests: recognition accuracy, calculator, modes (`make eval`) |
| `src/proofofconcept/` | Python prototype of the recognizer and recordings |
| `docs/` | Project website source |

## Use

1. Flash the FPGA with the design in `src/fpga/` and the MCU from `src/vic_proj/vic.emProject`.
2. Hold PA0 for 1 s to enroll; say each word three times when prompted. Templates are saved to flash.
3. Say numbers and operators ("seven multiply six equals"), or "clock" / "timer" to switch modes.
4. Hold PA1 to bypass the anti-alias filter.
