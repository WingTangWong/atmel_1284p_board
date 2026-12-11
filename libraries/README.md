# Board support library

**Navigation:** [Project home](../README.md) · [Hardware design](../hardware/Forge1284/README.md) · [Examples](../examples/README.md) · [Documents](../documents/README.md) · [Discussion report](../Forge1284-Discussion-Report.md)

This folder contains a small Arduino-compatible header library for naming Forge 1284 Rev A signals in sketches. It does not replace MightyCore, the Arduino core, or the wiring tables in the hardware files. The authoritative complete mapping is [`MightyCore-Standard.csv`](../hardware/Forge1284/Assembly/MightyCore-Standard.csv).

## Install

Copy `Forge1284Board/` into the `libraries/` folder inside the Arduino sketchbook, restart the IDE, and include the header:

```cpp
#include <Forge1284Board.h>
```

Select **ATmega1284 / 1284P / Standard / external 16 MHz** in MightyCore. See the [hardware programming instructions](../hardware/Forge1284/README.md#programming).

## Example

```cpp
#include <Forge1284Board.h>

void setup() {
  pinMode(Forge1284::Pin::D12, OUTPUT);
}

void loop() {
  digitalWrite(Forge1284::Pin::D12, HIGH);
  delay(500);
  digitalWrite(Forge1284::Pin::D12, LOW);
  delay(500);
}
```

The header uses integer constants in a namespace, so it does not alter the Arduino core’s `A0`, `D0`, or `LED_BUILTIN` definitions. The sketch API accepts the same numeric pin values.

## Pin groups

| Group | Library names | Board use |
|---|---|---|
| General I/O | `D0`–`D4`, `D10`–`D31` | Expansion sockets, subject to peripheral functions |
| ISP-reserved | `D5`, `D6`, `D7` | MOSI, MISO and SCK on J2; keep dedicated |
| USB serial | `D8`, `D9` | UART0 through the CH340C; needed for bootloader uploads |
| UART1 | `Uart1Rx`, `Uart1Tx` | D10 and D11 |
| I²C | `I2cScl`, `I2cSda` | D16 and D17 |
| ADC | `A0`–`A7` | D24–D31 on J5 and J6 |
| PWM examples | `D3`, `D4`, `D12`–`D15` | Available PWM channels; D6 and D7 remain reserved for ISP |

The board’s physical red LED is a power indicator and is **not** software-controlled through digital D5. For connector positions and J2 orientation, use the [board pinout](../hardware/Forge1284/README.md#expansion-sockets) and the hardware README’s [programming and ISP instructions](../hardware/Forge1284/README.md#programming).

## Contents

- [`Forge1284Board/library.properties`](Forge1284Board/library.properties) — Arduino library metadata.
- [`Forge1284Board/src/Forge1284Board.h`](Forge1284Board/src/Forge1284Board.h) — namespaced constants for standard digital pins, analog aliases and reserved peripheral signals.

No external Arduino libraries are required by this helper header. The I²C example uses the `Wire` library supplied with the selected core.
