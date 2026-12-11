/*
  Forge 1284 Rev A: UART1 echo.

  From the AVR's perspective, RX1 is D10 at J7.3 and TX1 is D11 at J7.4.
  Connect a 5 V-compatible UART device with crossed TX/RX and common ground.
  USB Serial remains available on UART0 for status messages.
*/

void setup() {
  Serial.begin(115200);
  Serial1.begin(9600);
  Serial.println(F("UART1 echo ready: D10 RX1, D11 TX1"));
}

void loop() {
  while (Serial1.available() > 0) {
    const int value = Serial1.read();
    Serial1.write(static_cast<uint8_t>(value));
  }
}
