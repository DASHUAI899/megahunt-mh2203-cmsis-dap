# Megahunt DAP LINK

**English** · [简体中文](README.zh-CN.md)

Turn an **MH2203CBT6** board into a CMSIS-DAP v1 debug probe and a USB-to-UART bridge. Use one USB cable to flash and debug a target over SWD while watching its serial output.

**Firmware v2.2.4** · [Download HEX](OBJ/CMSIS_DAP_LINK.hex?raw=true) · [Target wiring](#target-wiring) · [Keil project](USER/DAP_LINK.uvprojx)

## At a glance

| Feature | Details |
| --- | --- |
| Probe MCU | Megahunt MH2203CBT6 · 128 KiB Flash · 32 KiB SRAM |
| Clock | 8 MHz external crystal · 216 MHz system clock · 48 MHz USB clock |
| USB Full Speed | CMSIS-DAP v1 over HID and a CDC ACM virtual COM port |
| Debug | SWD at 1 MHz by default, adjustable by the host. Supports flashing, breakpoints, stepping, and register and memory inspection in Keil. |
| Reset | Open-drain NRST output for hardware reset and connect under reset |
| Serial | Bidirectional USART1 with circular RX DMA, default 115200 8N1 |

The firmware supports SWD only. JTAG, SWO trace, target voltage sensing, and level shifting are unavailable.

## Flash the probe

Already have a programmed probe? Skip to [Target wiring](#target-wiring).

1. Use an MH2203CBT6 board with an 8 MHz crystal and USB D− on PA11 and D+ on PA12.
2. Connect an external programmer such as a J-Link to the **MH2203CBT6’s own SWD programming pins**. PB13 and PB14 are for the external target.
3. Select **MH2203CBT6** in the programming tool. Flash and verify [CMSIS_DAP_LINK.hex](OBJ/CMSIS_DAP_LINK.hex). The image starts at `0x08000000` and reserves no space for a bootloader.
4. Disconnect the programmer, power-cycle the probe, and connect it to the PC with a USB data cable.

## Target wiring

Power off both boards before wiring. Power the target separately, connect the grounds, and check that the logic levels are compatible. For SWD, connect PB13, PB14, and GND. Add PB12 for hardware reset.

| Probe pin | Direction | Target pin | Purpose |
| --- | :---: | --- | --- |
| PB13 | → | SWCLK | Debug clock |
| PB14 | ↔ | SWDIO | Debug data |
| PB12 | → | NRST | Active-low reset |
| PA10 / USART1_RX | ← | UART_TX | Read target logs |
| PA9 / USART1_TX | → | UART_RX | Send commands to the target |
| GND | — | GND | Common ground |

## Identify the probe in Windows

Device Manager should show both interfaces even with the target disconnected. Look for a HID device under **Human Interface Devices** and **USB Serial Device (COMx)** under **Ports (COM & LPT)**. Note the COM number.

Windows may use generic names. Under **Properties → Details → Hardware Ids**, look for `VID_C251&PID_F001`. The HID interface uses `MI_00` and the serial interface uses `MI_01`. The USB product string is `Megahunt DAP LINK CMSIS-DAP`.

## Debug a target in Keil µVision

1. Open the **target application project** and select the target MCU.
2. Go to **Options for Target → Debug → Use**, select **CMSIS-DAP Debugger**, and open **Settings**.
3. Select the probe, set **Port** to **SW**, and start with **Max Clock** at **1 MHz**. Check the probe serial number on the left and the target debug port ID under **SW Device** on the right.
4. Under **Flash Download**, select the flash algorithm for the target. Under **Utilities**, enable **Use Debug Driver**.
5. Build the application, press **F8** to download it, then press **Ctrl + F5** to start debugging.

## Use the serial bridge

For logs alone, connect PA10 and GND. Add PA9 to send commands. Open the probe’s COM port in a terminal, disable hardware flow control, and match the target’s baud rate, parity, and stop bits. The default is **115200 baud, 8 data bits, no parity, 1 stop bit**. Reset the target to see its startup messages.

For a loopback test, disconnect both target UART wires, short PA9 to PA10, and disable local echo in the terminal. Sent text should appear once. Remove the jumper before reconnecting the target.

## Troubleshooting

| Symptom | What to check |
| --- | --- |
| Neither USB interface appears | Check the data cable, probe power, crystal, USB wiring, and firmware. |
| COM port appears but Keil reports `No Debug Unit Device found` | Check the HID interface, close other debug tools, reconnect USB, and reopen Keil’s debugger settings. |
| Probe serial number appears but SW Device is empty | Check target power, ground, SWCLK, and SWDIO. Lower the clock or try **Connect under Reset** with NRST wired. |
| Target ID appears but download fails | Verify the target MCU, flash algorithm, and application address. |
| Serial output is missing or garbled | Check the COM port, crossed TX/RX wires, and serial settings. Try the loopback test above. |

## Build from source

The prebuilt HEX works without the build environment. To rebuild, place this project under `ModuleDemo/<project>` in the [MH22xx development package](https://github.com/DASHUAI899/megahunt-mh22xx-mcu-documentation/tree/master/SDK%20RELEASE). The project expects `../../Libraries` relative to this README.

Use Keil µVision with ARM Compiler 5.06 update 7 and [Megahunt.MH22xx_DFP 2.0.0](https://github.com/DASHUAI899/megahunt-mh22xx-mcu-documentation/tree/master/Pack). Open [DAP_LINK.uvprojx](USER/DAP_LINK.uvprojx), select `CMSIS_DAP_LINK`, and choose **Rebuild**. Output goes to `OBJ/CMSIS_DAP_LINK.hex`.

## License

[Mulan Permissive Software License, Version 2](LICENSE). Third-party components retain their respective licenses.
