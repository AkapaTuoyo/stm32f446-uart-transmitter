# Bare-Metal STM32F446RE UART Transmitter (USART2 to PuTTY)

A bare-metal embedded C project that sends text from an STM32 Nucleo-F446RE (a board with no screen) to a serial terminal (PuTTY) on a computer, over the USB cable. Everything is done by writing directly to hardware registers using custom struct and union definitions. No HAL.

## What this project does

The STM32 board has no display, so there's no obvious way to *see* what the code is doing. This project gives the board a voice: it sends output over to my laptop, where I read it in PuTTY. The program enables the GPIOA and USART2 clocks, configures pin PA2 as the USART2 transmit line, sets the baud rate, enables the transmitter, and sends characters out. They travel through the on-board ST-LINK chip, over the USB cable, and appear in PuTTY.

## Why USART2

On the Nucleo-F446RE, USART2 (pins PA2/PA3) is the UART wired to the ST-LINK virtual COM port. That means its output reaches the computer over the *same* USB cable used to flash the board, so no extra hardware is needed. That's why this project uses USART2 specifically.

## Hardware

- STM32 Nucleo-F446RE development board
- Micro USB cable (power, flashing, and serial all on one cable)

## Tooling

- STM32CubeIDE
- Compiler: arm-none-eabi-gcc (default in CubeIDE)
- Flashing: ST-LINK over USB
- Terminal: PuTTY, configured to 9600 baud, 8 data bits, no parity, 1 stop bit (8N1)

## Key concepts demonstrated

- **Memory-mapped peripherals.** Peripheral registers live at fixed addresses; writing to them controls hardware directly.
- **Unions and bitfields for registers.** I modelled `RCC_AHB1ENR` and `RCC_APB1ENR` as unions with bitfields, so I can enable a clock by name (e.g. `gpioa_en = 1`) instead of doing manual bit math.
- **Clock gating.** Peripherals are off by default to save power, so the GPIOA and USART2 clocks must be enabled before use.
- **Alternate function.** A pin can do more than basic I/O. PA2 is switched to alternate-function mode and then pointed at USART2 (AF7).
- **Baud rate.** The BRR register holds a *divisor*, not the baud rate, computed from the peripheral clock.
- **TXE polling.** Waiting for the transmit register to be empty before writing each byte.

## How it works (step by step)

1. **Enable clocks.** Turn on the GPIOA and USART2 clocks through RCC, using my bitfield unions.
2. **Set the pin mode.** Put PA2 into alternate-function mode. The MODER bits for pin 2 are set to `10` (which is `2` in decimal).
3. **Select the alternate function.** Pin 2's 4-bit slot in AFRL starts at bit 8 (4 x pin number = 4 x 2 = 8). Clear bits 8 to 11, then set them to `7` to select USART2 (AF7). *(AFRL covers pins 0 to 7, which includes PA2; AFRH covers pins 8 to 15.)*
4. **Set the baud rate.** USART2's clock (APB1) runs at 16 MHz by default, and I want 9600 baud. The BRR value is roughly clock / baud = 16,000,000 / 9600, which rounds to 1667 = `0x683`.
5. **Enable the transmitter and USART.** Set TE (bit 3) and UE (bit 13) in the CR1 register.
6. **Send each byte.** Wait until the TXE flag (bit 7 of the status register, SR) is set, then write the byte to the data register. Loop over a string to send a whole message.

## Bugs I hit

### Setting BRR to the baud rate instead of the divisor

At first I set `BRR` directly to `9600`, assuming that *was* the baud rate. It isn't. BRR holds a **divisor** that the hardware uses to derive the baud rate from its clock, not the baud rate itself. Writing `9600` produced a completely wrong speed, and PuTTY showed garbage.

The fix, once it clicked: the value you write is roughly **clock / baud**. My clock is 16 MHz and I want 9600, so 16,000,000 / 9600 rounds to 1667 = `0x683`. After writing that, clean text appeared.

**Lesson:** the BRR value is roughly clock / baud, not the baud rate.

## What I'd improve next

- Add UART receive (RX) so the board can read messages typed into PuTTY.
- Build a command parser on top of RX (e.g. type `LED ON` / `LED OFF` and the board acts on it). This is the same pattern used to control real cellular modems.
- Move from polling to interrupt-driven transmit and receive.

## References

- **RM0390:** STM32F446xx Reference Manual (register layouts, baud-rate formula)
- **UM1724:** STM32 Nucleo-64 boards user manual (confirms USART2 to ST-LINK virtual COM port wiring)
- **DS10693:** STM32F446xx datasheet (alternate-function table; USART2 = AF7 on PA2)

## Demo

![Text appearing in PuTTY](docs/uart_demo.mp4)