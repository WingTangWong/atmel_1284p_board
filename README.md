# ATMEGA 1284p Demo Board

Had found a tray of `ATMEL ATMEGA 1284P AU 1235` IC and wanted to use them up.

This board will make use of the chip and be compatible with "Arduino" style reprogramming:

- Use USB-C hardware interface
- Use CH340C USB-TTL IC for communication
- Use ATMEGA-1284P as the MCU
- Use [MightyCore](https://github.com/MCUdude/Mightycore) as the base firmware to facilitate communication over the UART
- Provide a AVR ISP port for low level programming of the chip
- External OSC to run at 16Mhz
- Vareious breakouts for other functions



