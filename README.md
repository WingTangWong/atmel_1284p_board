# Forge 1284 Rev A

**ATmega1284P-AU · 5 V · 16 MHz · USB-C · CH340C · AVR ISP · MightyCore Standard**

**Project navigation:** [Hardware design](hardware/Forge1284/README.md) · [Examples](examples/README.md) · [Libraries](libraries/README.md) · [Documents](documents/README.md) · [Discussion and engineering record](Forge1284-Discussion-Report.md)

## Project overview

Forge 1284 is a small development board built around an ATmega1284P-AU from the project owner’s parts bin. USB-C supplies the board and carries serial uploads through an onboard CH340C. A six-pin AVR ISP header installs the MightyCore bootloader and fuses and supports direct programming. The board’s expansion connectors follow the MightyCore **Standard** pin mapping.

The design reserves D5–D7 for the ISP data and clock lines and D8–D9 for UART0 through the CH340C. The remaining expansion sockets provide 27 distinct GPIO, including eight analog inputs, six available PWM channels, UART1, and I²C. Disable JTAG in the MightyCore configuration to use D18–D21 as GPIO.

## Start here

1. Read the [hardware README](hardware/Forge1284/README.md) for the pinout, power, programming, assembly and first-article checks.
2. Open `hardware/Forge1284/Forge1284.kicad_pro` in KiCad 10 to view or edit the design. Keep the project directory intact so its local symbol, footprint and model paths resolve.
3. Review the [documents index](documents/README.md) for the schematic PDF, board views and BOM.
4. Follow the [programming setup](hardware/Forge1284/README.md#programming) to burn the bootloader and select the MightyCore Standard variant.
5. Browse the [example sketches](examples/README.md) and [board support library](libraries/README.md).

## Project status

Rev A is an **unbuilt prototype**. The checked-in KiCad reports record zero ERC errors or warnings, zero DRC violations and zero unconnected pads, along with a schematic-to-board connection audit. These CAD checks do not replace first-article electrical, assembly, USB, reset or upload measurements. See [release checks and open tests](hardware/Forge1284/README.md#first-article-checks).

## Repository map

| Path | Contents |
|---|---|
| [`hardware/Forge1284/`](hardware/Forge1284/README.md) | KiCad source, project libraries, fabrication outputs, assembly files and CAD checks |
| [`documents/`](documents/README.md) | Convenient PDF, board render, BOM and original component photo |
| [`examples/`](examples/README.md) | Starter sketches for GPIO, ADC, PWM, UART0, UART1 and I²C |
| [`libraries/`](libraries/README.md) | Forge 1284 pin constants and board mapping reference |
| [`Forge1284-Discussion-Report.md`](Forge1284-Discussion-Report.md) | Detailed chronological discussion and engineering decisions |

## Important board conventions

- Select **ATmega1284**, variant **1284P**, **Standard** pinout, external **16 MHz** clock, **UART0** bootloader and **4.3 V** brownout detection in MightyCore. Burn the bootloader through J2 before the first serial upload.
- J2 pin 2 is a high-impedance target-voltage sense connection through 1 kΩ. Use a powered, 5 V-compatible ISP programmer and disable its target-power output.
- J3 and J7 expose the USB 5 V rail. They are power outputs; use one supply source.
- The red component designated D5 is a power LED. It is not connected to digital pin D5. D5 is reserved for ISP MOSI.
- D16 is SCL and D17 is SDA. D10 is UART1 RX and D11 is UART1 TX, viewed from the AVR’s perspective.

## HTML documentation

The Markdown pages use relative `.md` links so they work in the repository. Run [`tools/build-docs.sh`](tools/build-docs.sh) from this directory to generate a mirrored `site/` tree. The included Pandoc filter changes those page links to `.html` links in the generated pages, keeping navigation intact. The default output directory is ignored by Git.

## Source of truth

The KiCad schematic, PCB and project files in `hardware/Forge1284/` define Rev A connectivity and geometry. Its `Assembly/MightyCore-Standard.csv` is the detailed pin map, and `Checks/` contains the saved reports. The discussion report preserves the earlier reasoning and decisions; where an earlier proposal differs from the released board, the KiCad design and hardware README describe Rev A.
