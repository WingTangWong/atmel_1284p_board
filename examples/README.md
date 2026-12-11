# Example sketches

**Navigation:** [Project home](../README.md) · [Hardware design](../hardware/Forge1284/README.md) · [Libraries](../libraries/README.md) · [Documents](../documents/README.md) · [Discussion report](../Forge1284-Discussion-Report.md)

These sketches demonstrate the released Forge 1284 Rev A pin assignments with MightyCore’s **ATmega1284 / 1284P / Standard** configuration. They are starter examples, not evidence of a tested physical board.

## Examples

| Sketch | Demonstrates | Board connections |
|---|---|---|
| [01 Digital output](01_Digital_Output/01_Digital_Output.ino) | Toggle a GPIO output | D12, J8.1 |
| [02 UART0 echo](02_UART0_Echo/02_UART0_Echo.ino) | USB serial through the CH340C | UART0, D8/D9; serial port at the host |
| [03 ADC read](03_ADC_Read/03_ADC_Read.ino) | Read an analog input | A0 / D24, J5.1 |
| [04 PWM fade](04_PWM_Fade/04_PWM_Fade.ino) | Generate PWM | D12, J8.1 |
| [05 UART1 echo](05_UART1_Echo/05_UART1_Echo.ino) | Use the second hardware UART | AVR RX1 D10 / J7.3 and TX1 D11 / J7.4 |
| [06 I²C scanner](06_I2C_Scanner/06_I2C_Scanner.ino) | Find responding 7-bit I²C addresses | SCL D16 / J9.1 and SDA D17 / J9.2 |

## Upload and pin conventions

1. Install MightyCore and select **ATmega1284**, variant **1284P**, **Standard** pinout, external **16 MHz**, the UART0 bootloader and 4.3 V brownout detection.
2. Use J2 and **Burn Bootloader** for the first setup, including clock and boot fuses. Use the CH340C serial port and ordinary **Upload** for subsequent sketches.
3. The board’s D5 component is a power indicator, not a software-controlled D5 LED. The digital output and PWM examples use D12 at J8.1; connect the load appropriate to the example.
4. D5–D7 are reserved for ISP MOSI/MISO/SCK. D8–D9 are UART0 and are used by the bridge and bootloader. Avoid using those pins for application hardware.

For the connector orientation, electrical limits and programming details, see the [hardware README](../hardware/Forge1284/README.md). For constants that make reserved and peripheral pins explicit in code, see the [board support library](../libraries/README.md).
