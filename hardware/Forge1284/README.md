# Forge 1284  ·  Rev A

**ATmega1284P-AU / MightyCore Standard / 16 MHz / 5 V**

**Navigation:** [Project home](../../README.md) · [Examples](../../examples/README.md) · [Libraries](../../libraries/README.md) · [Documents](../../documents/README.md) · [Discussion report](../../Forge1284-Discussion-Report.md)

Open `Forge1284.kicad_pro` in KiCad 10 after extracting the complete directory. The schematic, PCB, symbols, footprints and STEP models use project-relative paths. The PDF is the full schematic. The top view in `Assembly/Top.png` is the pin reference with the USB-C port at left.

This is an unbuilt prototype. The exported board passed KiCad 10.0.8 ERC, DRC, and board-to-schematic parity. Calculated timing and rendered models still need confirmation on a physical assembly.

## Programming

1. Power the board at J1 with a USB-C data cable. J3 and J7 expose the same USB 5 V rail. Treat these as outputs. The design assumes one supply.
2. Fit a powered, 5 V compatible ISP programmer on J2. The triangle marks pin 1, MISO. Turn off target power on the programmer. Pin 2 is a high-impedance voltage reference feed through 1 kΩ. A programmer that needs its output buffers powered from this pin is incompatible with that feed.
3. For an unprogrammed chip, start at 125 kHz ISP SCK or slower. In MightyCore choose ATmega1284, variant 1284P, **Standard** pinout, external 16 MHz, UART0 bootloader and 4.3 V brownout detection. Disable JTAG to use D18–D21 as GPIO. Select your ISP tool and run **Burn Bootloader**. The clock and boot fuses are part of this step.
4. For routine updates, select the CH340C serial port and use **Upload**. The powered programmer can remain attached while idle with its RESET output high or released. Only one programming operation should run at a time. Uploading a sketch directly through ISP can erase the bootloader.
5. To force a manual reset, press SW1. Opening the serial port can also reset the AVR when the host asserts DTR.

### J2  ·  AVR ISP viewed from the component side

| Odd pin | Signal | Even pin | Signal |
|---|---|---|---|
| 1 | D6 / PB6 / MISO | 2 | VTREF sense |
| 3 | D7 / PB7 / SCK | 4 | D5 / PB5 / MOSI |
| 5 | Buffered ISP reset, active low | 6 | Ground |

Each of D5–D7 has just two connections, U1 and J2. Keep the AVR SPI peripheral and these pins unused by application code. D8 and D9 serve only UART0 on the CH340C. On this board D5, the component beside the PWR legend, is a power indicator. It has no connection to Arduino digital pin 5.

## Expansion sockets

The table reads left to right with J1 at the left. Each group has four contacts at 2.54 mm pitch. A short line on a digital label marks an available PWM channel. The back shows the AVR port names. Use the numeric digital pin in a sketch, for example `digitalWrite(12, HIGH)` for D12. The analog aliases A0–A7 can be used directly.

| Row | Ref | 1 | 2 | 3 | 4 |
|---|---|---|---|---|---|
| Upper | J3 | 5 V | GND | D4 | D3 |
| Upper | J4 | D2 | D1 | D0 | GND |
| Upper | J5 | D24 / A0 | D25 / A1 | D26 / A2 | D27 / A3 |
| Upper | J6 | D28 / A4 | D29 / A5 | D30 / A6 | D31 / A7 |
| Lower | J7 | 5 V | GND | D10 / RX1 | D11 / TX1 |
| Lower | J8 | D12 | D13 | D14 | D15 |
| Lower | J9 | D16 / SCL | D17 / SDA | D18 | D19 |
| Lower | J10 | D20 | D21 | D22 | D23 |

## Reset paths and power

- U2 pin 13 supplies DTR#. A falling edge turns off Q1, so R8 raises EDGE. R9 and C10 couple this transition to Q2. R10 discharges its gate, releasing the CPU even with DTR asserted. D3 limits the negative return pulse. D4 clamps positive excursions at RESET.
- J2 pin 5 drives a separate pair, Q3 and Q4. With the programmer idle high, Q3 holds Q4 off. With J2 pin 5 low, Q4 pulls the MCU reset low. Q2 and Q4 both have open drains, so an idle programmer cannot force the AVR reset pin high during a USB upload. R11 restores the high level.
- J1 has separate 4.7 kΩ + 330 Ω chains on CC1 and CC2. These 5.03 kΩ pull-downs identify a sink. This board uses default USB power and has no PD negotiation. C11 and C12 are two 10 µF, 10 V ceramics in series, giving 5 µF nominal before DC bias. MID is their floating junction.
- The CH340C runs at the USB rail with V3 bypassed to ground. The 16 MHz crystal is for U1. Its two 12 pF capacitors give 6 pF in series, with an estimated 3 pF stray load. The USB data traces are short, with an inner ground plane. No controlled-impedance or USB compliance test has been performed.

## Fabrication and assembly

- 78.00 × 46.64 mm nominal outline, 1.60 mm FR-4, four copper layers in order F.Cu, GND, +5 V, B.Cu. The Gerber job file reports a 78.05 × 46.69 mm board bounding size; reconcile the 0.05 mm per-axis difference against Edge.Cuts before fabrication. Four 3.2 mm mounting cutouts are routed on Edge.Cuts, each 4 mm from adjacent edges. The USB shell projects about 1.2 mm beyond the board.
- The fabrication ZIP has four copper plots, masks, legends, top paste, profile, job file and separate plated and nonplated Excellon files. Drill, placement and Gerber origins are the lower-left corner. Plated USB slots must be milled as slots.
- `Assembly/BOM.csv` covers all 51 placements. U1 is the photographed TQFP-44. The other 50 placements use 20 SKUs from the JLCPCB inventory report dated 2026-09-12. Stock counts are those recorded on that date. No separate CH340C daughterboard is required.
- `Assembly/SMT-BOM.csv` and `Assembly/SMT-CPL.csv` form a matched pair for the 42 stocked SMT placements. Reserve U1 and eight through-hole sockets J3–J10 for hand assembly. U1 has paste openings on the full stencil. Leave those openings unprinted if fitting it later. `Positions.csv` is the complete KiCad placement export. `Placement.pdf` locates references. `MightyCore-Standard.csv` lists every Arduino pin and its TQFP contact.
- Check the assembly preview against the actual stock. J1 faces left. J2 is vertical with pin 1 at top left. U1 and U2 have pin 1 at the upper left. D3 and D4 have cathode bands at the top. The red LED cathode is on the right. Q1–Q4 use G/S/D pins 1/2/3. The local 3D models approximate the mechanical envelopes.
- The board uses the 2020 HRO land drawing for C165948 and the vertical 2×3 drawing for C192301. The inventory's header package description was inconsistent. Compare the physical header against this vertical land pattern before assembly.

## First-article checks

1. With power removed, check for shorts from +5 V to ground and between USB data pins. Measure each CC pin to ground separately. Expected resistance is 4.98–5.08 kΩ.
2. With USB power, verify CH340C enumeration in both plug orientations. Check supply at U1 and U2 and a high logic level on U1 pin 4 while idle.
3. Read the AVR signature at low ISP speed, burn the bootloader and verify that normal upload works with the programmer still attached. Check U1 pin 4 with a scope while asserting and then holding DTR. It should go low for a few milliseconds, then return high. Confirm RESET is below 0.2 × VCC for at least 2.5 µs. Repeat with the ISP reset asserted and held, then released.
4. Perform ten consecutive USB uploads in each cable orientation with the programmer idle. Confirm each image runs without pressing RESET. Repeat an ISP signature read to confirm that both paths still operate.

## References

- [ATmega1284P datasheet, pinout, ISP and reset timing](https://ww1.microchip.com/downloads/en/DeviceDoc/Atmel-42719-ATmega1284P_Datasheet.pdf)
- [MightyCore setup and bootloader](https://github.com/MCUdude/MightyCore) and [Standard pin definitions](https://github.com/MCUdude/MightyCore/blob/master/avr/variants/standard/pins_arduino.h)
- [WCH CH340C](https://datasheet.lcsc.com/datasheet/pdf/e2f14e51aaa60c793f1f0cbc8a5d5faa.pdf?productCode=C84681)
- [HRO C165948 receptacle drawing](https://datasheet.lcsc.com/datasheet/pdf/9e56b777c022540fcce7c7f67825f55e.pdf?productCode=C165948) and [C192301 header drawing](https://datasheet.lcsc.com/datasheet/pdf/a49511dddf2611d8e1803f12ad75cee0.pdf?productCode=C192301)
- [USB Type-C specification, Tables 4-27 and 4-28](https://e2e.ti.com/cfs-file/__key/communityserver-discussions-components-files/196/USB-Type_2D00_C-Spec-R2.4-_2D00_-October-2024.pdf)
- The project footprint library includes adaptations from KiCad 10 libraries. [KiCad library attribution and licensing](https://www.kicad.org/libraries/license/). The USB, ISP and DFN patterns and some drawing fields were adapted for this board.
