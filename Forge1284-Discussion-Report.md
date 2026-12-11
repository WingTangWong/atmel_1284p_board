# Forge 1284 Rev A | Board discussion and engineering record

**Wing Wong and ChatGPT** · 10 December 2026 · ATmega1284P-AU · USB-C · CH340C · AVR ISP · MightyCore Standard

**Project navigation:** [Project home](README.md) · [Hardware design](hardware/Forge1284/README.md) · [Examples](examples/README.md) · [Libraries](libraries/README.md) · [Documents](documents/README.md)

## LEGEND

| Marker | How to read the entry |
|---|---|
| **Wing · Question** or **Wing · Request** | The user’s words appear in a blockquote, with the original spelling. |
| **Wing · Photo** | A description of visual evidence supplied by Wing. An image-only turn has no invented quotation. |
| **ChatGPT · Answer** | A restatement of the response, grouped with the question it answers. These passages are a technical summary, not a verbatim transcript. |
| **Engineering note** | The supporting calculation, evidence, constraint or reason for a decision. This records the rationale that can be checked from the design. |
| **Rev A** | A decision or connection present in the delivered hardware files. This takes precedence over an earlier proposal. |
| **Calculated** | A result derived from values and assumptions. |
| **Checked** | A finding supported by the released schematic, netlist, board, assembly records or CAD reports. |
| **Pending** | A physical measurement or test for which no result was recorded. |

**Reading the labels.** `U1.9` means physical contact 9 on the AVR. `J2.4` means contact 4 of the programmer header. `PD0` is a port bit. `D8` is a MightyCore digital pin number. `A0` is an analog alias when used on the AVR. A trailing `#` or `_N` marks an active-low signal. Memory sizes use 1 KiB = 1,024 bytes and 1 MiB = 1,048,576 bytes.

## Board at a glance

**The project became a 5 V, 16 MHz ATmega1284P development board with two programming paths.** A programmer on J2 installs the bootloader and fuses. A USB-C cable on J1 powers the board and carries routine uploads through the CH340C. The design reserves the three ISP bus pins and uses separate reset drivers so a compatible idle programmer can stay connected.

| Question | Rev A outcome |
|---|---|
| Which part from the bin drives the project? | The 44-lead Atmel AVR. The purple ADC breakout was a separate find. |
| What remains for applications? | 27 distinct GPIO, including eight ADC inputs, six PWM outputs, UART1 and I²C. These functions overlap. |
| What is reserved? | D5–D7 for ISP and D8–D9 for UART0 through the USB bridge. RESET has its own pin. |
| Where did the parts come from? | One photographed AVR plus 50 placements drawn from 20 stock codes in the 12 September 2026 inventory. |
| What is established? | The KiCad and connection checks passed. The first physical assembly, reset waveform and repeated USB uploads remain pending. |

## Contents

1. [The purple ADC breakout](#1-the-purple-adc-breakout)
2. [The close-up and the TI part marking](#2-the-close-up-and-the-ti-part-marking)
3. [The Atmel chip from the parts bin](#3-the-atmel-chip-from-the-parts-bin)
4. [External memory on the 1284P](#4-external-memory-on-the-1284p)
5. [Which AVRs supported XMEM](#5-which-avrs-supported-xmem)
6. [Why 16 KiB was significant](#6-why-16-kib-was-significant)
7. [Flashing the AVR from USB](#7-flashing-the-avr-from-usb)
8. [The inventory-only board request](#8-the-inventory-only-board-request)
9. [The 5.03 kΩ question](#9-usb-c-pull-down-current)
10. [MightyCore labels and wiring](#10-mightycore-labels-and-wiring)
11. [How reset works with the programmer attached](#11-how-reset-works-with-the-programmer-attached)
12. [Programming and first power-up](#12-programming-and-first-power-up)
13. [Inventory and assembly record](#13-inventory-and-assembly-record)
14. [Release checks and open tests](#14-release-checks-and-open-tests)
15. [Closing request and handoff](#15-closing-request-and-handoff)

The first ten sections follow the conversation in order. Sections 11–14 expand the final board answer using the Rev A records. Reference links appear alongside the subjects they support. The report stands alone without the previously transferred images, CAD, PDF or CSV files.

---

## 1. The purple ADC breakout

**Wing · Question**

> Identify the board and purpose

**Wing · Photo** · The first two views showed a narrow purple PCB with two mounting holes, a row of ten contacts and the silk legend `GY-ADS1115/ADS1015`.

**ChatGPT · Answer**

This is an I²C analog-to-digital converter breakout. It lets a controller measure analog voltages by reading digital conversion results over two signal lines. The board artwork accommodates two related Texas Instruments devices. The first images pointed toward the ADS1115, but the shared PCB name alone could not distinguish the fitted converter.

| Candidate | Resolution | Maximum conversion rate | Common features |
|---|---:|---:|---|
| [TI ADS1115](https://www.ti.com/product/ADS1115) | 16 bits | 860 samples/s | Multiplexer, programmable gain, reference, comparator and I²C |
| [TI ADS1015](https://www.ti.com/product/ADS1015) | 12 bits | 3,300 samples/s | Same general pinout and interface, faster maximum rate |

The input multiplexer selects one measurement at a time. It can take four single-ended readings against ground or measure two separate differential pairs. Scanning four inputs shares the conversion rate across them.

| Marking on the photographed board | Purpose |
|---|---|
| V | Converter supply, 2.0–5.5 V for the TI IC |
| G | Ground and common reference |
| SCL | I²C clock |
| SDA | I²C data |
| ADDR | I²C address selection |
| ALERT | Programmable comparator alert or conversion-ready output |
| A0, A1, A2, A3 | Four analog input terminals |

**Engineering note** · Examples discussed included battery voltage through a suitable divider, analog sensors, potentiometers, joysticks, voltage drop across a current shunt and capacitor charge or discharge curves. It can also add analog measurement to an FPGA system. The breakout measures voltage. A shunt converts current to a measurable voltage.

**Rev A** · This was the first item identified in the discussion. The subsequent AVR board does not contain this module. Its own `A0–A7` labels refer to the AVR’s internal ADC.

## 2. The close-up and the TI part marking

**Wing · Photo** · A third photograph showed the TI logo and a lower marking that reads `BOGI`. This turn contained only an image.

**ChatGPT · Answer**

The marking supports **ADS1115 in the ten-pin DGS package**. The [ADS1115 datasheet and package addendum](https://www.ti.com/lit/ds/symlink/ads1115.pdf) list `BOGI` for the ADS1115IDGSR. The corresponding [ADS1015 datasheet and package addendum](https://www.ti.com/lit/ds/symlink/ads1015.pdf) list `BRPI` for the ADS1015IDGSR. That is stronger evidence than the board lettering. A photograph identifies the marked part without independently testing the silicon.

The ADS1115 is a delta-sigma converter with selectable rates from 8 to 860 samples/s. Its programmable gain trades input span for a smaller nominal voltage step. With ADDR connected to ground the seven-bit I²C address is `0x48`. Connections to VDD, SDA and SCL select `0x49`, `0x4A` and `0x4B` respectively. The photo alone did not establish the active strap.

**Calculated** · The positive half of a signed 16-bit range contains 32,768 code intervals. The nominal voltage per code is the positive full-scale magnitude divided by 32,768.

| PGA setting | Programmed differential full scale | Nominal voltage per code |
|---:|---:|---:|
| ⅔× | ±6.144 V | 187.5 µV |
| 1× | ±4.096 V | 125 µV |
| 2× | ±2.048 V | 62.5 µV |
| 4× | ±1.024 V | 31.25 µV |
| 8× | ±0.512 V | 15.625 µV |
| 16× | ±0.256 V | 7.8125 µV |

**Engineering note** · The selected range describes the difference being converted. Each physical input still has to stay within the device’s allowed terminal voltages. On a 3.3 V supply, selecting ±6.144 V does not make a 6 V input acceptable. Code spacing also differs from achieved measurement accuracy.

## 3. The Atmel chip from the parts bin

**Wing · Question**

> So found this in my parts bin. Identify.

**Wing · Photo** · The tray photograph showed an Atmel logo, a marking consistent with `ATMEGA1284P`, a second line reading `AU 1235` and eleven leads on each edge.

**ChatGPT · Answer**

The working identification was **Atmel ATmega1284P-AU**, an 8-bit AVR microcontroller in a 44-pin TQFP. The `P` denotes the picoPower variant. The `-AU` ordering code corresponds to the surface-mount package used here. The body measures 10 × 10 mm with 0.8 mm lead pitch. The original KiCad footprint reference was `Package_QFP:TQFP-44_10x10mm_P0.8mm`. Rev A keeps the matching footprint in its project library.

| Property | Device capability |
|---|---|
| Core | 8-bit AVR RISC, up to 20 MHz and approximately 20 MIPS peak |
| Program storage | 128 KiB of in-system programmable flash, including any boot section |
| Working memory | 16 KiB SRAM |
| Nonvolatile data | 4 KiB EEPROM |
| Digital I/O | 32 lines across ports A, B, C and D |
| Analog | Eight 10-bit ADC channels and an analog comparator |
| Serial peripherals | Two USARTs, one dedicated SPI controller and one TWI/I²C controller |
| Timing | Two 8-bit and two 16-bit timers, up to eight PWM outputs |
| Programming and debug | SPI-based ISP, bootloader self-programming and JTAG |
| Package and grade | TQFP-44, industrial temperature range −40 to +85 °C |

**Engineering note** · The digits `1235` are consistent with week 35 of 2012 under a year/week convention. That reading remains an inference from the marking. See [Microchip’s example of package date coding](https://onlinedocs.microchip.com/oxy/GUID-174CB4CE-C435-49E8-BF01-3B8ABC11F056-en-US-8/GUID-2E316C07-BC92-409C-91F8-96B2DB05129C.html).

**Pending** · The last letter of the device name is partly obscured. An ISP signature read distinguishes the variants before programming. [Microchip’s family datasheet, Table 27-6](https://ww1.microchip.com/downloads/en/devicedoc/atmel-8272-8-bit-avr-microcontroller-atmega164a_pa-324a_pa-644a_pa-1284_p_datasheet.pdf#page=290) gives `1E 97 05` for the ATmega1284P and `1E 97 06` for the ATmega1284. The board and firmware settings assume the P version.

### Clock and supply

| Operating range | Rated supply range |
|---|---|
| 0–4 MHz | 1.8–5.5 V |
| 0–10 MHz | 2.7–5.5 V |
| 0–20 MHz | 4.5–5.5 V |

A factory-configured device starts from the internal 8 MHz oscillator divided by eight, giving a 1 MHz CPU clock. A chip recovered from stock may have different fuses. Rev A uses a 16 MHz external crystal and nominal 5 V USB power. The selected clock takes effect when the fuses match the hardware.

The identification and ratings are documented on the [Microchip product page](https://www.microchip.com/en-us/product/atmega1284p), in the [ATmega1284P full datasheet](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-42719-ATmega1284P_Datasheet.pdf), the [short device summary](https://www.microchip.com/content/dam/mchp/documents/OTH/ProductDocuments/DataSheets/8059S.pdf), the [earlier full datasheet](https://www.microchip.com/content/dam/mchp/documents/OTH/ProductDocuments/DataSheets/doc8059.pdf) and the [combined ATmega164/324/644/1284 family reference](https://ww1.microchip.com/downloads/en/DeviceDoc/ATmega164A_PA-324A_PA-644A_PA-1284_P_Data-Sheet-40002070B.pdf).

## 4. External memory on the 1284P

**Wing · Question**

> Does this chip support access to external memory?

**ChatGPT · Answer**

**Yes, through a peripheral or firmware-controlled bus. The ATmega1284P has no hardware external memory interface (XMEM).** Its [data-memory map](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-42719-ATmega1284P_Datasheet.pdf#page=30) places the 16 KiB of internal SRAM at `0x0100–0x40FF`. Connecting a memory chip to I/O pins does not extend that address range.

| Approach discussed | What the AVR would do | Consequence |
|---|---|---|
| SPI SRAM, serial flash or FRAM | Select the device, send a command and address, then exchange bytes | Relatively few wires. Access uses driver calls. Rev A reserves the dedicated SPI pins for ISP. |
| I²C EEPROM or FRAM | Select a bus address, then read or write a device-specific memory location | Shares a two-wire bus. Rev A exposes this bus on D16 and D17. |
| Parallel SRAM or ROM on GPIO | Drive the address, switch data direction and control the read or write strobes | Firmware performs every bus cycle. The number of pins depends on multiplexing and latches. |
| Hardware XMEM | The CPU would generate the bus cycle automatically on a load or store | This peripheral is absent from the 1284P. |

A software-managed store could expose an interface like the following. The names are illustrative driver functions, with no implementation implied.

```c
uint8_t value = external_read(0x123456UL);
external_write(0x123456UL, 0xAB);
```

**Calculated** · A straightforward 64 KiB × 8 SRAM interface needs 16 address outputs, eight bidirectional data lines and three controls, typically `/CE`, `/OE` and `/WE`. That sums to 27 GPIO. The bare AVR has five left. On Rev A the five already reserved for programming and USB leave exactly 27 expansion GPIO. The same direct bus would consume all of them with JTAG disabled.

The wider concept used 24 address bits and eight data bits. A byte-wide device with 2²⁴ locations holds 16,777,216 bytes, or **16 MiB**. Latches or other expansion logic can retain address bytes between transfers. The AVR still needs software to perform those transactions, and it cannot execute instructions directly from that external data memory.

**Rev A** · No external memory, address latch or parallel memory connector was added. The memory discussion established what the chip could do and where a different AVR would be useful.

## 5. Which AVRs supported XMEM

**Wing · Question**

> Hmm… so which chips supported xmem?

**ChatGPT · Answer**

Several classic AVRs included XMEM. In particular, the **ATmega128 and ATmega128A** have it. The similarly named **ATmega1284P** does not. Flash capacity by itself is a poor guide to the available bus hardware.

On a typical full-width XMEM bus, eight pins carry the low address byte and then the data byte, eight more carry A8–A15, and three carry `ALE`, `/RD` and `/WR`. This uses 19 MCU signals. An external transparent latch such as a 74HC573 captures the low address during the address phase. The AVR then uses those same eight lines for data. Devices with configurable wait states can lengthen the cycle for slower memory.

Once the interface and external decoding are configured, an ordinary volatile access in the external window can generate a bus cycle. The following example belongs to the **XMEM-equipped devices** in this section.

```c
volatile uint8_t *ram = (volatile uint8_t *)0x8000;
ram[0] = 0xAB;
ram[1] = 0xCD;
uint8_t value = ram[0];
```

### Address space comparison

The classic 16-bit data address space contains 65,536 byte addresses in total. Registers, I/O and internal SRAM occupy the low part. The contiguous external window below assumes normal operation, full address width and the standard internal map. The number of bytes equals `0x10000 − first external address`.

| XMEM-capable family and datasheet | Flash | SRAM | Normal external window | Usable bytes | Package examples |
|---|---:|---:|---|---:|---|
| [ATmega8515](https://ww1.microchip.com/downloads/en/DeviceDoc/doc2512.pdf) | 8 KiB | 512 B | `0x0260–0xFFFF` | 64,928 · 63.41 KiB | DIP-40, TQFP-44 |
| [ATmega162](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-2513-8-bit-AVR-Microntroller-ATmega162_Datasheet.pdf) | 16 KiB | 1 KiB | `0x0500–0xFFFF` | 64,256 · 62.75 KiB | DIP-40, TQFP-44 |
| [ATmega64](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-2490-8-bit-AVR-Microcontroller-ATmega64-L_datasheet.pdf) and [64A](https://www.microchip.com/content/dam/mchp/documents/OTH/ProductDocuments/DataSheets/Atmel-8160-8-bit-AVR-Microcontroller-ATmega64A-datasheet.pdf) | 64 KiB | 4 KiB | `0x1100–0xFFFF` | 61,184 · 59.75 KiB | TQFP-64 |
| [ATmega128](https://ww1.microchip.com/downloads/en/devicedoc/doc2467.pdf) and [128A](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-8151-8-bit-AVR-ATmega128A_Datasheet.pdf) | 128 KiB | 4 KiB | `0x1100–0xFFFF` | 61,184 · 59.75 KiB | TQFP-64 |
| [ATmega640, 1280 and 2560](https://www.microchip.com/content/dam/mchp/documents/OTH/ProductDocuments/DataSheets/ATmega640-1280-1281-2560-2561-Datasheet-DS40002211A.pdf) | 64, 128 or 256 KiB | 8 KiB | `0x2200–0xFFFF` | 56,832 · 55.50 KiB | TQFP-100 |
| [ATmega1281 and 2561](https://www.microchip.com/bin/mchp/product-ds.ATmega2560.pdf#page=27) | 128 or 256 KiB | 8 KiB | `0x2200–0xFFFF` | 56,832 · 55.50 KiB | TQFP-64 |

The individual data-memory diagrams provide page-level references for the [8515](https://ww1.microchip.com/downloads/en/devicedoc/doc2512.pdf#page=18), [162](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-2513-8-bit-AVR-Microntroller-ATmega162_Datasheet.pdf#page=19), [64A](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-8160-8-bit-AVR-Microcontroller-ATmega64A-datasheet.pdf#page=49) and [128A](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-8151-8-bit-AVR-ATmega128A_Datasheet.pdf#page=34).

**Engineering note** · The ATmega8515 and the dual-USART ATmega162 were relevant as 40-pin through-hole choices. The ATmega128A-AU offered 128 KiB of flash with XMEM. The 100-pin ATmega2560 offered 86 I/O lines. A common lead count does not establish pin compatibility. For example, the [ATmega162 package summary](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-2513-8-bit-AVR-Microntroller-ATmega162_Datasheet-Summary.pdf) places ALE on TQFP contact 27, where the 1284P requires AVCC.

Other families covered in the comparison included the following.

- The CAN-equipped [AT90CAN32, AT90CAN64 and AT90CAN128](https://ww1.microchip.com/downloads/en/devicedoc/doc7679.pdf).
- The USB-equipped AT90USB646, 647, 1286 and [1287](https://www.microchip.com/en-us/product/at90usb1287), covered by the [USB AVR family summary](https://ww1.microchip.com/downloads/en/devicedoc/7593s.pdf) and [full family reference](https://www.microchip.com/content/dam/mchp/documents/OTH/ProductDocuments/DataSheets/doc7593.pdf).
- The older [ATmega603 and ATmega103](https://www.farnell.com/datasheets/46193.pdf), [ATmega103 reference](https://ww1.microchip.com/downloads/en/DeviceDoc/doc0945.pdf) and [ATmega161](https://ww1.microchip.com/downloads/en/devicedoc/doc1228.pdf).
- The [AT90S4414 and AT90S8515 summary](https://people.ece.cornell.edu/land/courses/ece4760/AtmelStuff/8515.pdf) and [AT90S8515 full datasheet](https://ww1.microchip.com/downloads/en/devicedoc/doc0841.pdf).

### What bank switching would change

Eight additional high address bits can select 256 banks. With 64 KiB of physical memory per bank, the gross capacity is 16 MiB. If the internal AVR memory map shadows the bottom of every bank, a simple bank register leaves that part inaccessible through the normal XMEM window. A different mapping or additional decoding would be needed to reach all locations. Switching a bank changes which storage the pointer reaches. The CPU still sees a 16-bit data address.

## 6. Why 16 KiB was significant

**Wing · Question**

> Interesting. So 16KB was considered alot

**ChatGPT · Answer**

Yes. In the classic 8-bit AVR family, the 1284P had unusually generous SRAM. It offered twice the working memory of an ATmega2560 even though the latter had twice the program flash.

| Comparison MCU | Internal SRAM | Ratio of 1284P SRAM to this MCU |
|---|---:|---:|
| ATmega8515 | 512 B | 32× |
| ATmega162 | 1 KiB | 16× |
| ATmega128A | 4 KiB | 4× |
| ATmega2560 | 8 KiB | 2× |
| ATmega1284P | 16 KiB | 1× |

**Engineering note** · The AVR uses separate program and data spaces. Code normally remains in flash. SRAM holds working variables, initialized data copied at startup, buffers, the call stack and any heap. That separation makes 16 KiB useful for small displays, communications and control applications.

**Calculated** · Each row below is an independent use of the same 16,384 bytes, before runtime overhead.

| Example | Calculation | Bytes |
|---|---:|---:|
| 128 × 128 image, 8 bits/pixel | 128 × 128 | 16,384 |
| 256 × 256 image, 2 bits/pixel | 256 × 256 ÷ 4 | 16,384 |
| 512 × 256 monochrome image | 512 × 256 ÷ 8 | 16,384 |
| Eight 80 × 25 text screens, one byte per character | 8 × 80 × 25 | 16,000 |
| 8,192 integers at 16 bits each | 8,192 × 2 | 16,384 |
| 4,096 values at 32 bits each | 4,096 × 4 | 16,384 |

A full 16,384-byte buffer would leave no room for the stack or other SRAM users. The examples illustrate scale. The exact application budget depends on the compiled program.

## 7. Flashing the AVR from USB

**Wing · Question**

> I’m seeing that i would need a usb to serial chip to make this suitable for flashing via usb

**ChatGPT · Answer**

For a USB cable connected directly to this board and a conventional Arduino-style serial upload, **yes**. The ATmega1284P lacks a native USB controller. A USB-to-UART bridge provides the computer-facing port. A bootloader running on the AVR listens to UART0 and writes the application to flash.

The other way to program this chip from a USB-equipped computer is an external USB ISP programmer, such as a [USBasp](https://www.fischl.de/usbasp/). It can program a blank chip, set fuses and restore a bootloader. The ISP connection by itself provides no general-purpose serial console.

| Operation | USB-to-UART bridge | External ISP programmer |
|---|---|---|
| Program an otherwise blank AVR | Needs the serial bootloader installed first | Yes, when the target clock and programming interface are available |
| Install bootloader and clock fuses | Use ISP for initial setup | Yes |
| Routine sketch upload | Yes, through the matching bootloader | Yes, with a direct programming command |
| Serial console | Yes, over UART0 | Outside the normal ISP function |

The bridge examples under discussion included the CH340C, CH343P, CP2102N and FT232RL. The specific part selected for Rev A was the **CH340C**.

**Engineering note · Initial proposal** · The conventional circuit crosses bridge TXD to AVR RXD0 and bridge RXD to AVR TXD0, shares ground, and couples DTR through 100 nF to a reset line pulled up by 10 kΩ. An asserted DTR transition generates a temporary reset so the bootloader sees the beginning of the upload. The [SparkFun CH340C and USB-C reference schematic](https://cdn.sparkfun.com/assets/5/2/5/4/2/Serial-Basic-CH340C-and-USBC.pdf) illustrates the bridge side of this approach.

**Rev A · Change from the initial proposal** · Leaving the ISP attached added a second reset source. The final design moved the coupling capacitor to the gate-control circuit for Q2 and gave ISP its own driver. [Section 11](#11-how-reset-works-with-the-programmer-attached) explains why the resulting circuit can release the AVR while DTR stays asserted.

The [MightyCore project](https://github.com/MCUdude/MightyCore) supplies the board definitions, bootloader and Arduino integration. The [MightyCore PlatformIO notes](https://github.com/MCUdude/MightyCore/blob/master/PlatformIO.md) document the equivalent project settings.

## 8. The inventory-only board request

**Wing · Request**

> Okay. Using only parts from my inventory, create a board that uses this chip.
>
> Lets have the pins for ISP be dedicated and not used for any other purpose so that one can leave the programmer connected to flash. Definitely go with the USB c interface. And the ch340c board. Make sure that it can properly and reliably control and reset the chip for reprogramming over usb.

**ChatGPT · Answer**

The project became **Forge 1284 Rev A**. The photographed chip was assigned U1. The stock list contained the WCH CH340C IC, so the USB interface was implemented on the main PCB using U2 and a USB-C receptacle. No separate CH340C daughterboard is required. The board uses the USB supply directly at a nominal 5 V.

| Wing’s requirement | Implementation in Rev A | Evidence or qualification |
|---|---|---|
| Use parts already owned | U1 from the parts bin, all other positions from the dated JLCPCB list | 51 placements total. The stock record is a snapshot. |
| Reserve ISP pins | PB5, PB6 and PB7 run only from U1 to J2 | Exact two-endpoint connection check on each signal |
| Leave the programmer connected | Buffer its active-low reset independently from the USB reset pulse | Requires a compatible powered, idle programmer. See [reset conditions](#11-how-reset-works-with-the-programmer-attached). |
| Use USB-C | J1 accepts USB 2.0 data and bus power in either orientation | Both D+ contacts join D+ and both D− contacts join D−. CC1 and CC2 are independent. |
| Use CH340C | U2’s serial signals are dedicated to UART0 | R5 and R6 each provide 1 kΩ in series |
| Reset for a USB upload | DTR# produces a short pull-down through Q1, C10 and Q2 | Waveform and upload repeatability await bench testing |

**Engineering note** · The 16 MHz crystal, 5 V rail, four-layer layout, particular transistor stages, socket arrangement and assembly split were implementation choices. The required behaviors were inventory-only construction, USB-C, CH340C, dedicated ISP and dependable automatic reset. The later MightyCore request determined how those signals were labeled.

### Power, clock and analog section

| U1 contact or circuit | Connection in the released board | Purpose |
|---|---|---|
| 5, 17, 38 | +5 V, with C1, C2 and C3 at 100 nF each | Digital supply bypassing |
| 6, 18, 28, 39 | Common ground | Return paths for every ground contact |
| 27, AVCC | +5 V through FB1, with C4 at 100 nF to ground | Filtered analog and port A supply |
| 29, AREF | C5 at 100 nF to ground | ADC reference bypass |
| 7, XTAL2 and 8, XTAL1 | X1 at 16 MHz, C7 and C6 at 12 pF respectively | External clock for the AVR |
| 4, RESET | R11 at 10 kΩ to +5 V, D4 clamp, SW1 and two drain outputs | Single active-low reset node |
| C11 and C12 | Two 10 µF, 10 V ceramics in series from +5 V to ground | 5 µF nominal bulk capacitance with a floating midpoint named `MID` |
| R15 and D5 | 3.3 kΩ and red LED from +5 V to ground | Power indication without an MCU output |

**Calculated** · Two equal 12 pF capacitors contribute `12 × 12 ÷ (12 + 12) = 6 pF` to the crystal load. Allowing about 3 pF for pins and board parasitics gives an estimated 9 pF, matching the intended [YXC X322516MLB4SI crystal load](https://www.100y.com.tw/pdf_file/42-YXC-X322516MLB4SI.pdf). The CH340C uses its own clock. The series pair of 10 µF capacitors similarly gives `10 × 10 ÷ (10 + 10) = 5 µF` before ceramic DC-bias effects. The midpoint has no other connection.

### USB connector and serial bridge

The footprint follows the [HRO TYPE-C-31-M-12 drawing for C165948](https://datasheet.lcsc.com/datasheet/pdf/9e56b777c022540fcce7c7f67825f55e.pdf?productCode=C165948). The older footprint was compared with the [connector drawing history](https://wiki.adom.inc/adom/type-c-31-m-12/commit/a99a83d7dc7922dfc64ef3a8bc9ae95ef6f4d450). The stock [WCH CH340C datasheet](https://datasheet.lcsc.com/datasheet/pdf/e2f14e51aaa60c793f1f0cbc8a5d5faa.pdf?productCode=C84681) identifies the UART and modem-control pins. D1 and D2 use the [RCLAMP0521P-N device drawing](https://atta.szlcsc.com/upload/public/pdf/source/20230323/857E6BA9A57A9F9B7EBD75363A7B9341.pdf).

| Signal | Physical path | Reason |
|---|---|---|
| VBUS | J1 A4, A9, B4, B9 to +5 V | One USB-powered supply |
| Ground and shield | J1 A1, A12, B1, B12 and shell to ground | Common reference |
| USB D+ | J1 A6 and B6, D1 to ground, U2.5 | Positive data line with ESD protection |
| USB D− | J1 A7 and B7, D2 to ground, U2.6 | Negative data line with ESD protection |
| CC1 and CC2 | J1 A5 and B5, each with a separate pull-down | Sink identification in both orientations |
| Bridge transmit | U2.2 TXD → R5 → U1.9 PD0 / D8 / RXD0 | PC sends bytes to the AVR |
| Bridge receive | U1.10 PD1 / D9 / TXD0 → R6 → U2.3 RXD | AVR replies to the PC |
| Auto-reset | U2.13 DTR# → Q1 input | Start an upload with a reset pulse |
| Bridge supply | U2.16 at +5 V with C8, U2.1 and U2.15 at ground, U2.4 V3 bypassed by C9 | C8 and C9 are 100 nF each. R232 is held low. |
| Intentionally unused | J1 A8 and B8, U2.7–12 and U2.14 | Nine no-connects. RTS# does not trigger reset. |

**Rev A** · J3.1 and J7.1 expose the same USB bus rail as the MCU. The design treats them as outputs and uses a single source. The analog supply bead is rated 100 Ω at 100 MHz. That figure describes high-frequency impedance, not a 100 Ω series resistor in the DC supply path.

## 9. USB-C pull-down current

**Wing · Question**

> Is 5.03k ohm hi or low in regards to current usage? Or is that the correct value?

**ChatGPT · Answer**

**5.03 kΩ is an appropriate value for each USB-C sink pull-down.** It is 70 Ω, or about 1.37%, below the nominal 5.1 kΩ. The resistor identifies the attached device as a sink. The current powering the AVR travels through VBUS, separate from the small signaling current on CC.

| Contact | Stock components in series | Nominal total | Worst-case total with 1% parts |
|---|---|---:|---:|
| J1 A5, CC1 | R1 at 4.70 kΩ and R2 at 330 Ω | 5,030 Ω | 4,979.7–5,080.3 Ω |
| J1 B5, CC2 | R3 at 4.70 kΩ and R4 at 330 Ω | 5,030 Ω | 4,979.7–5,080.3 Ω |

**Calculated** · The deviation is `(5,030 − 5,100) ÷ 5,100 × 100 = −1.37%`. A ±20% band around 5.1 kΩ runs from 4,080 to 6,120 Ω. The complete 1% stock range sits well inside that band. Separate networks let the source detect which CC contact is active regardless of connector orientation.

The active CC connection includes the **source pull-up** as well as the board’s pull-down. With a 5 V resistive source model, `I_CC = 5 V ÷ (Rp + 5,030 Ω)`. Dividing 5 V by 5,030 Ω alone would treat the CC pin as a direct VBUS connection.

| Example source indication | Source Rp | Calculated current in active CC | Calculated CC voltage |
|---|---:|---:|---:|
| Default USB current | 56 kΩ | 81.9 µA | 0.412 V |
| 1.5 A available | 22 kΩ | 185.0 µA | 0.930 V |
| 3.0 A available | 10 kΩ | 332.7 µA | 1.673 V |

**Engineering note** · The source advertisement describes available current. A 3 A advertisement does not cause this board to draw 3 A. The two resistor chains are not a power-selection control. Rev A uses default USB power, has no USB Power Delivery negotiation and does not measure the advertised CC level. No total operating-current measurement was reported.

The [USB-IF connector document index](https://www.usb.org/documents?search=USB+Type-C+connector) lists specification releases. The values come from the [USB Type-C specification, Release 2.4, Tables 4-27 and 4-28](https://e2e.ti.com/cfs-file/__key/communityserver-discussions-components-files/196/USB-Type_2D00_C-Spec-R2.4-_2D00_-October-2024.pdf). Further context is in the [USB-IF Type-C specification, Release 2.0](https://www.usb.org/sites/default/files/USB%20Type-C%20Spec%20R2.0%20-%20August%202019.pdf) and the [STMicroelectronics overview of USB Type-C and Power Delivery](https://www.st.com/resource/en/technical_article/ta0357-overview-of-usb-typec-and-power-delivery-technologies-stmicroelectronics.pdf).

## 10. MightyCore labels and wiring

**Wing · Request**

> Good. Will be using mightycore and its labelling for pinouts and the like. Please label the various pins in the schematic appropriately for the mcu

**ChatGPT · Answer**

The schematic and breakouts use **MightyCore Standard**. The mapping comes from [MightyCore’s Standard variant pin definitions](https://github.com/MCUdude/MightyCore/blob/master/avr/variants/standard/pins_arduino.h). Selecting Bobuino or Sanguino would change how sketch pin numbers correspond to this hardware.

| AVR port | Standard numbering | Board use |
|---|---|---|
| PB0–PB7 | D0–D7 | D0–D4 on sockets, D5–D7 on J2 |
| PD0–PD7 | D8–D15 | D8–D9 on UART0, D10–D15 on sockets |
| PC0–PC7 | D16–D23 | I²C and general I/O, including the four JTAG pins |
| PA0–PA7 | D24–D31, also A0–A7 | Eight channels connected to the AVR ADC |

**Checked** · The schematic associates the MightyCore labels with the AVR port bits at U1, with the reserved pins at the bridge and ISP header, and with all eight expansion sockets. The upper board legend identifies digital and analog pin numbers. The reverse carries port names. A short line on a digital pin label identifies an available PWM channel.

### Every digital pin and its physical destination

The direction of RX and TX is given from the AVR’s perspective. The heading “U1” below is the TQFP lead number. The destination column identifies the other end of the connection.

| MightyCore | Analog | AVR | U1 | Destination | Net | Assignment |
|---|---|---|---:|---|---|---|
| D0 | · | PB0 | 40 | J4.3 | `PB0` | GPIO |
| D1 | · | PB1 | 41 | J4.2 | `PB1` | GPIO |
| D2 | · | PB2 | 42 | J4.1 | `PB2` | GPIO |
| D3 | · | PB3 | 43 | J3.4 | `PB3` | PWM |
| D4 | · | PB4 | 44 | J3.3 | `PB4` | PWM |
| D5 | · | PB5 | 1 | J2.4 | `ISP_MOSI` | ISP MOSI only |
| D6 | · | PB6 | 2 | J2.1 | `ISP_MISO` | ISP MISO only |
| D7 | · | PB7 | 3 | J2.3 | `ISP_SCK` | ISP SCK only |
| D8 | · | PD0 | 9 | U2.2 via R5 | `RXD0` | USB RX0 only |
| D9 | · | PD1 | 10 | U2.3 via R6 | `TXD0` | USB TX0 only |
| D10 | · | PD2 | 11 | J7.3 | `PD2` | RX1 |
| D11 | · | PD3 | 12 | J7.4 | `PD3` | TX1 |
| D12 | · | PD4 | 13 | J8.1 | `PD4` | PWM |
| D13 | · | PD5 | 14 | J8.2 | `PD5` | PWM |
| D14 | · | PD6 | 15 | J8.3 | `PD6` | PWM |
| D15 | · | PD7 | 16 | J8.4 | `PD7` | PWM |
| D16 | · | PC0 | 19 | J9.1 | `PC0` | SCL |
| D17 | · | PC1 | 20 | J9.2 | `PC1` | SDA |
| D18 | · | PC2 | 21 | J9.3 | `PC2` | GPIO |
| D19 | · | PC3 | 22 | J9.4 | `PC3` | GPIO |
| D20 | · | PC4 | 23 | J10.1 | `PC4` | GPIO |
| D21 | · | PC5 | 24 | J10.2 | `PC5` | GPIO |
| D22 | · | PC6 | 25 | J10.3 | `PC6` | GPIO |
| D23 | · | PC7 | 26 | J10.4 | `PC7` | GPIO |
| D24 | A0 | PA0 | 37 | J5.1 | `PA0` | ADC0 |
| D25 | A1 | PA1 | 36 | J5.2 | `PA1` | ADC1 |
| D26 | A2 | PA2 | 35 | J5.3 | `PA2` | ADC2 |
| D27 | A3 | PA3 | 34 | J5.4 | `PA3` | ADC3 |
| D28 | A4 | PA4 | 33 | J6.1 | `PA4` | ADC4 |
| D29 | A5 | PA5 | 32 | J6.2 | `PA5` | ADC5 |
| D30 | A6 | PA6 | 31 | J6.3 | `PA6` | ADC6 |
| D31 | A7 | PA7 | 30 | J6.4 | `PA7` | ADC7 |

### Expansion sockets

View the component side with the USB-C connector on the left. Read each four-contact group from left to right. The sockets have 2.54 mm pitch.

| Row | Ref | 1 | 2 | 3 | 4 |
|---|---|---|---|---|---|
| Upper | J3 | +5 V | GND | D4 | D3 |
| Upper | J4 | D2 | D1 | D0 | GND |
| Upper | J5 | D24 / A0 | D25 / A1 | D26 / A2 | D27 / A3 |
| Upper | J6 | D28 / A4 | D29 / A5 | D30 / A6 | D31 / A7 |
| Lower | J7 | +5 V | GND | D10 / RX1 | D11 / TX1 |
| Lower | J8 | D12 | D13 | D14 | D15 |
| Lower | J9 | D16 / SCL | D17 / SDA | D18 | D19 |
| Lower | J10 | D20 | D21 | D22 | D23 |

**Calculated** · Eight sockets × four contacts gives 32 positions. Two supply and three ground contacts leave **27 distinct GPIO**. The same number follows from `32 AVR GPIO − 3 ISP − 2 UART0 = 27`. Eight analog aliases refer to eight of those 27 pins.

**Engineering note** · Six PWM outputs remain on D3, D4 and D12–D15. The other two PWM-capable pins, D6 and D7, are reserved for ISP. UART1 is free on D10 and D11. I²C clock is D16 and data is D17. Disable JTAG to reclaim D18–D21 as normal GPIO.

With the pin configured as an output, the sketch call `digitalWrite(12, HIGH)` refers to D12, which is PD4 at U1.13 and J8.1. The call `analogRead(A0)` refers to D24, PA0 at U1.37 and J5.1. The physical LED marked **D5** in the parts list is a power indicator driven through R15. The board has no software-controlled LED on digital pin 5. The Standard variant’s `LED_BUILTIN` definition points to digital 0, which is accessible on J4.3.

## 11. How reset works with the programmer attached

**ChatGPT · Answer to the reset requirement in section 8**

The critical case is a serial upload while an ISP programmer is still plugged in. An idle programmer that drives its reset output high could oppose another circuit trying to pull the same wire low. Rev A routes the programmer signal into a MOSFET gate. The programmer and the USB bridge can both request a low level at U1.4. Neither output stage drives U1.4 high. R11 restores the high level after all reset requests end.

### ISP header and dedicated traces

View J2 from the component side, with the pin-one triangle at the upper left.

| Left contact | Signal | Right contact | Signal |
|---|---|---|---|
| 1 | D6 / PB6 / MISO, U1.2 | 2 | VTREF through R14 |
| 3 | D7 / PB7 / SCK, U1.3 | 4 | D5 / PB5 / MOSI, U1.1 |
| 5 | ISP reset input, active low | 6 | GND |

**Checked** · The three programming nets have exactly the following endpoints. Their names also show why MCU contact numbers and header contact numbers must be kept separate.

| Net | MCU contact | Header contact | Other connected devices |
|---|---|---|---|
| `ISP_MOSI` | U1.1 | J2.4 | None |
| `ISP_MISO` | U1.2 | J2.1 | None |
| `ISP_SCK` | U1.3 | J2.3 | None |

The [ATmega1284P serial programming diagrams and pin mapping, pages 390–391](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-42719-ATmega1284P_Datasheet.pdf#page=390) explain the MCU side of J2. No LED, breakout, serial bridge or peripheral is tapped onto these traces. Firmware must also leave PB5–PB7 and the hardware SPI peripheral unused by the application to preserve that arrangement. PB4, the AVR’s normal SPI slave-select function, remains available as D4 because the ISP header uses RESET to enter programming.

**Rev A** · The exclusivity requirement applies to the three ISP bus signals. The AVR has a single physical reset input. USB, manual reset and ISP all have to assert it. The reset input from J2 goes through its own two-transistor stage.

### USB reset pulse

1. **Idle.** R7, 47 kΩ, pulls `DTR_N` up when the bridge releases it. Q1 conducts and holds `EDGE` low. R10, 47 kΩ, holds the gate of Q2 low, so Q2 releases `RESET_N`.
2. **Upload begins.** U2.13 asserts DTR# low. Q1 turns off and R8, 1 kΩ, raises `EDGE`. The rising transition passes through R9, 330 Ω, and C10, 100 nF, to the `PULSE` node at Q2’s gate.
3. **AVR enters reset.** Q2 conducts, pulling U1.4 low. This starts the reset sequence without requiring a manual button press.
4. **AVR leaves reset.** The gate voltage decays through the resistor network. Q2 stops pulling down and R11, 10 kΩ, restores the high level. A held-low DTR# therefore produces an initial pulse rather than a continuous reset. The bootloader can begin listening on UART0.
5. **DTR returns high.** Q1 pulls `EDGE` low. D3 limits the negative return excursion on `PULSE`. D4 limits positive excursions at `RESET_N`. The pulse network recovers for a subsequent upload.

D3 has its anode at ground and cathode at `PULSE`. D4 has its anode at `RESET_N` and cathode at +5 V. C10 sits between `TRIG` and `PULSE`. **It is not connected directly to U1.4.** Opening a serial port can reset the MCU if the host asserts DTR. A new pulse requires a new transition and sufficient recovery time.

### ISP and manual reset

R12 at 10 kΩ pulls J2.5 high when released. With J2.5 high, Q3 conducts and holds the Q4 gate low. With J2.5 low, Q3 turns off. R13 at 10 kΩ raises the Q4 gate, and Q4 holds the MCU in reset for as long as the programmer requests. SW1 connects `RESET_N` directly to ground when pressed.

| Event | Q2 USB driver | Q4 ISP driver | U1.4 outcome |
|---|---|---|---|
| Both interfaces idle, button released | Off | Off | High through R11 |
| DTR# falls while ISP is idle | On briefly | Off | Low pulse, then high |
| DTR# stays low after the pulse | Off | Off | High, AVR can run |
| Programmer holds J2.5 low | Either state | On | Low until the programmer releases |
| SW1 pressed | Either state | Either state | Low until the button and any other requests release |

**Engineering note** · The two open-drain outputs prevent a high output on one reset path from fighting a low output on the other. They do not arbitrate two simultaneous programming sessions. If the programmer holds reset low, an ordinary serial upload cannot proceed.

**Programmer compatibility.** J2.2 receives the target voltage through R14, 1 kΩ. It is a high-impedance sense connection. A programmer that depends on this pin to power its interface buffers can load it excessively. The programmer should have its own power, accept a 5 V target, have its target-power output disabled and release reset or hold its own reset output high at idle. R14 does not provide galvanic isolation or power-source selection.

The relevant design references are [Microchip’s AVR hardware design considerations, AN2519](https://www.microchip.com/en-us/application-notes/an2519), [Microchip’s RESET interface guidance](https://onlinedocs.microchip.com/oxy/GUID-EEA42155-A873-46B4-9500-D88617041B0B-en-US-2/GUID-59E184A1-A73A-47DE-96C3-B5FC86F5DBE8.html), the [stock C2926144 MOSFET reference](https://datasheet.lcsc.com/datasheet/pdf/ce829b1533a6e33efbd3d758e179f98b.pdf?productCode=C2926144) and the [Vishay 2N7002K pinout reference](https://www.vishay.com/docs/71333/2n7002k.pdf). The last document is a package and pin reference. The [LCSC listing for C2926144](https://www.lcsc.com/product-detail/C2926144.html) identifies the selected part as the FOSAN 2N7002K.

### Pulse calculation and its limits

**Calculated** · At 5.0 V with a recovered C10, a low starting voltage at Q1’s drain and negligible gate loading, the following expressions estimate Q2 gate drive.

| Quantity | Expression | Nominal value |
|---|---|---:|
| Resistance in the transient path | R8 + R9 + R10 | 48,330 Ω |
| Initial Q2 gate voltage | 5.0 V × 47,000 ÷ 48,330 | 4.862 V |
| Decay time constant, τ | 48,330 Ω × 100 nF | 4.833 ms |
| First-order gate decay | V(t) = V(0) × exp(−t/τ) | Exponential |
| Time above a chosen gate voltage | τ × ln[V(0) ÷ Vtest] | Depends on Vtest |

The archived estimate evaluated a 4.5–5.25 V supply, ±1% resistors and ±10% C10.

| Model output | Low estimate | High estimate |
|---|---:|---:|
| Initial gate voltage | 4.374 V | 5.108 V |
| Decay time constant | 4.306 ms | 5.369 ms |
| Time above 3.5 V gate drive | 0.960 ms | 2.029 ms |
| Time above 2.5 V gate drive | 2.410 ms | 3.835 ms |
| Time above 1.0 V gate drive | 6.357 ms | 8.754 ms |

**Pending** · The 4.833 ms figure is a gate time constant. The actual reset duration depends on the MOSFET transfer curve, the reset pull-up, gate and trace loading, the capacitor under bias and temperature. The pass criterion comes from [ATmega1284P Table 29-7, page 413](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-42719-ATmega1284P_Datasheet.pdf#page=413). At U1.4, verify a low below 0.2 × VCC for at least 2.5 µs, followed by a return high. At 5 V this low threshold is 1 V. The physical reset measurement and actual upload trials are decisive.

## 12. Programming and first power-up

**ChatGPT · Answer to the programming and MightyCore requests**

The first programming operation and subsequent sketch uploads use different interfaces. The CH340C carries UART bytes. ISP installs the code that knows what to do with those bytes.

### Initial setup through J2

1. After the unpowered checks in [section 14](#14-release-checks-and-open-tests), connect a USB-C data cable at J1. Use the board’s USB supply. Confirm the bridge enumerates and U1 has power.
2. Connect the powered 5 V-compatible ISP programmer to J2, matching pin 1 to MISO. Disable target power from the programmer. Begin at **125 kHz ISP SCK or slower** for a factory-clocked chip.
3. Read the device signature. Expect `1E 97 05` for the 1284P. Resolve a different signature before choosing the processor variant.
4. Install [MightyCore](https://github.com/MCUdude/MightyCore) using its [Arduino Boards Manager index](https://mcudude.github.io/MightyCore/package_MCUdude_MightyCore_index.json). Apply the settings below.
5. Select the attached ISP tool and run **Burn Bootloader**. This also programs the clock and boot fuses. The selected external clock must match X1 on the board.

| Setting | Rev A choice | What it controls |
|---|---|---|
| Board | ATmega1284 | Processor family |
| Variant | 1284P | Device signature and build target |
| Pinout | Standard | The D0–D31 and A0–A7 assignments on the schematic |
| Clock | External 16 MHz | Crystal selection, delay timing and UART baud generation |
| Bootloader | UART0 | Uploads through PD0/PD1 and U2 |
| Brownout detection | 4.3 V | Selected low-supply reset setting |
| JTAG | Disabled | Frees PC2–PC5 for D18–D21 |
| Programmer | The actual ISP hardware on J2 | Used for bootloader installation and direct ISP operations |

### Subsequent uploads through J1

1. Keep the powered ISP programmer attached and idle, with J2.5 released or high.
2. Select the serial port belonging to the CH340C. Use the IDE’s normal **Upload** command.
3. The host asserts DTR. Q2 generates a reset pulse. The bootloader starts on UART0, receives the image and transfers control to the sketch.
4. Confirm the newly uploaded sketch runs without pressing SW1. SW1 remains available for a deliberate manual reset.

**Engineering note** · A direct **Upload Using Programmer** can erase the serial bootloader. If that occurs, reinstall it through J2 before returning to normal serial uploads. No specific ISP model was qualified by the design review.

## 13. Inventory and assembly record

**Rev A** · The [JLCPCB parts inventory dated 12 September 2026](https://chatgpt.com/library?file_id=libfile_a7c121a8610481919ca7c2fad44d19ea&account_id=personal) recorded 74 stock codes and 179,417 pieces. Its quantities are historical. The separate photographed AVR was allocated from Wing’s parts bin. The table below preserves the selected components in text so the component history remains available without reopening a spreadsheet.

| Assembly group | Placements per board | Contents |
|---|---:|---|
| Inventory SMT assembly | 42 | USB connector, vertical ISP header, bridge, clock, passives, MOSFETs, diodes, LED and switch |
| Hand-fitted AVR | 1 | U1, the photographed ATmega1284P-AU |
| Hand-fitted sockets | 8 | J3–J10, four contacts per socket |
| **Total** | **51** | **50 stock placements across 20 codes, plus U1** |

### Parts selected for one board

The stock column reports the original snapshot. Multiple references in a row share the same part.

| References | Qty | Part or value | Manufacturer designation | Stock code | Stock |
|---|---:|---|---|---|---:|
| U1 | 1 | ATmega1284P-AU | `ATmega1284P-AU` | Parts bin | 1 reserved |
| FB1 | 1 | 100 Ω at 100 MHz | `GZ2012D101TF` | C1015 | 1,368 |
| X1 | 1 | 16 MHz | `X322516MLB4SI` | C13738 | 200 |
| C1–C5, C8–C10 | 8 | 100 nF | `CC0603KRX7R9BB104` | C14663 | 775 |
| J1 | 1 | TYPE-C-31-M-12 | `TYPE-C-31-M-12` | C165948 | 55 |
| R5, R6, R8, R14 | 4 | 1 kΩ | `QR0603F1K00P05Z` | C176132 | 500 |
| J2 | 1 | 2 × 3 ISP header | `2.54-2*3P立贴针` | C192301 | 327 |
| C11, C12 | 2 | 10 µF | `CL10A106KP8NNNC` | C19702 | 3,890 |
| R15 | 1 | 3.3 kΩ | `0603WAF3301T5E` | C22978 | 9,955 |
| R2, R4, R9 | 3 | 330 Ω | `0603WAF3300T5E` | C23138 | 9,720 |
| R1, R3 | 2 | 4.7 kΩ | `0603WAF4701T5E` | C23162 | 10,000 |
| R11, R12, R13 | 3 | 10 kΩ | `0603WAF1002T5E` | C25804 | 14,930 |
| R7, R10 | 2 | 47 kΩ | `0603WAF4702T5E` | C25819 | 9,950 |
| J3–J10 | 8 | 1 × 4 socket | `2.54-1*4P母` | C2718488 | 300 |
| Q1–Q4 | 4 | 2N7002K | `2N7002K` | C2926144 | 1,000 |
| SW1 | 1 | Reset switch | `TS-1187A-B-A-B` | C318884 | 4,925 |
| C6, C7 | 2 | 12 pF | `CL10C120JB8NNNC` | C38523 | 1,990 |
| D1, D2 | 2 | RCLAMP0521P-N | `RCLAMP0521P-N` | C5380329 | 1,000 |
| D5 | 1 | Red power LED | `F.0603.00139/P2-0603R1TS2-06T-002` | C7496820 | 2,000 |
| U2 | 1 | CH340C | `CH340C` | C84681 | 100 |
| D3, D4 | 2 | LL4148 | `LL4148` | C9808 | 10,000 |

### Physical board and fabrication notes

| Attribute | Rev A record |
|---|---|
| Dimensions | 78.00 × 46.64 mm, 1.60 mm FR-4 |
| Layer order | Front signals, inner ground, inner +5 V, rear signals |
| Mounting | Four 3.2 mm routed cutouts, each centered 4 mm from both adjacent edges |
| USB fit | J1 faces left. The shell extends approximately 1.2 mm beyond the edge. |
| Expansion | Two rows of four 1 × 4 sockets |
| Fabrication origin | Lower-left corner for Gerber, drill and assembly placement data |
| Plated drills | 54 at 0.30 mm, four 0.60 mm slot features and 32 at 1.00 mm, totaling 90 |
| Nonplated drills | Two at 0.60 mm. The four mounting cutouts are part of the board profile. |

**Engineering note · Footprints** · The inventory description for J2 was inconsistent about its orientation. The [C192301 mechanical drawing](https://datasheet.lcsc.com/datasheet/pdf/a49511dddf2611d8e1803f12ad75cee0.pdf?productCode=C192301) supported a vertical 2 × 3 surface-mount header. Rev A uses that pattern with pin 1 at the upper left. A physical stock comparison remains part of the assembly check. J1 uses the 2020 HRO layout, including the plated shell slots. Those slot features need to be fabricated as slots.

**Engineering note · Assembly** · The assembly list and placement list for machine assembly both cover the same 42 parts. The full stencil includes U1 paste apertures. Leave those apertures unprinted if fitting the photographed part later. U1 and U2 have pin 1 at the upper left. D3 and D4 have the cathode bands at the top. The red LED cathode faces right. Q1–Q4 use pins 1, 2 and 3 for gate, source and drain, respectively.

The project includes local schematic symbols, footprints and approximate STEP models. An early rendering discrepancy in lead count was corrected before export. A model helps with orientation and fit review. Electrical contact numbering comes from the footprint and netlist. Standard footprint adaptations are covered by [KiCad library attribution and licensing](https://www.kicad.org/libraries/license/).

## 14. Release checks and open tests

**ChatGPT · Final board response**

The Rev A handoff contained the KiCad project, schematic, routed board, local symbols and footprints, 3D models, manufacturing plots, drill files, placement data, assembly views, pin map and verification reports. The separate schematic PDF, parts CSV and board views served as convenient references. Wing confirmed those files had already been transferred, so this document preserves the decisions and findings without duplicating those deliverables.

### What was checked

| Evidence | Result in Rev A | What the result establishes |
|---|---|---|
| KiCad 10.0.8 electrical rules check | 0 errors, 0 warnings | No reported schematic violations under the enabled rules |
| Board design rules check | 0 violations, 0 unconnected pads, 0 footprint errors | The released routing passed the configured board checks |
| Board-to-schematic parity and archive recheck | Passed | The exported design was checked again after extraction |
| Netlist audit | 199 symbol pins on 51 parts, including 9 deliberate no-connects | Supply, bypass, clamp, reset, USB and programming endpoints accounted for |
| Exclusive ISP check | Two endpoints per MOSI, MISO and SCK net | No third device shares any reserved data or clock trace |
| MightyCore review | D0–D31, A0–A7, 27 distinct expansion GPIO | Pin labels and destinations agree with the Standard mapping |
| Inventory and manufacturing list review | 42 stocked SMT positions, 9 hand placements | The two assembly groups account for every reference |
| Reset and CC calculations | Values and tolerance ranges recorded in sections 9 and 11 | A circuit estimate and a basis for the bench checks |

**Engineering note** · These results describe the released design under the rules enabled in the KiCad reports. They establish connectivity and layout checks. USB impedance, USB compliance, power consumption, physical component fit, clock startup and upload reliability require separate evidence. No assembled unit or measured waveform was reported.

### What remains to be demonstrated on the first board

**Pending** · These are the acceptance checks inherited from the design handoff. All boxes are intentionally open.

- [ ] **Unpowered inspection.** Check that +5 V is clear of ground shorts and that the USB data lines are not shorted together. Check J1 and J2 against the stocked connectors and verify U1, U2, Q1–Q4 and diode orientation.
- [ ] **Both CC networks.** Measure CC1 to ground and CC2 to ground separately. Expect approximately 4.98–5.08 kΩ on each before allowing for meter uncertainty.
- [ ] **USB power and orientation.** Verify the supply at U1 and U2, high idle RESET at U1.4 and CH340C enumeration with the plug in both orientations.
- [ ] **Device identity.** Read the signature through J2 at low ISP speed. Confirm `1E 97 05` for the intended 1284P, then program the selected MightyCore bootloader and fuses.
- [ ] **USB reset.** With the powered programmer attached and idle, observe U1.4 while DTR# asserts and remains low. Verify a low interval below 0.2 × VCC for at least 2.5 µs, then a return high while DTR# remains asserted.
- [ ] **ISP reset and button.** Hold J2.5 low, verify U1.4 stays low, release it and confirm recovery. Check SW1 separately.
- [ ] **Upload repeatability.** Complete ten consecutive USB uploads in each plug orientation with ISP attached and idle. Confirm all 20 images start without pressing RESET.
- [ ] **Return to ISP.** Repeat a signature read through J2 to confirm both programming paths remain available.

**Status at handoff** · Rev A is an unbuilt, CAD-checked prototype. The circuit addresses the leave-connected requirement by separating the two reset drivers. The twenty-upload trial is the practical test of that requirement.

## 15. Closing request and handoff

**Wing · Request**

> Please create a detailed report of the entire discussion regarding the board from beginning till now with detailed response and answer notes. Structure this in Markdown with clear LEGEND header and clear indicators marking who is talking and who is responding and your response as well as any relevant internal thought processes. Include ALL URL resources and such inline in the Markdown document. The image/kicard/pdf/csv files created can be omitted as they are already transferred. Make this into a single file I can download.

**ChatGPT · Answer**

This Markdown report records the questions in order, the answers in technical summary, and the design choices, calculations and evidence behind them. It distinguishes the separate ADC find, the memory concepts considered, the initial serial programming proposal and the circuit actually released. The reference links appear inline. For the older AT90USB family PDF, the USB-C specification files and the stock MOSFET PDF, direct access could not be confirmed during the final review. The corresponding manufacturer, standards body or catalog links are preserved alongside them. The hardware files remain in the earlier transfer.

For the next review, the central distinction is between **what the circuit connects** and **what the first assembly demonstrates**. The connection audit establishes dedicated ISP signals and separate reset drivers. The open test is whether that exact board, programmer and host complete repeated UART0 uploads with the programmer left connected.

[Return to the legend](#legend) · [Return to contents](#contents)

