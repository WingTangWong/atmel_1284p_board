/*
  Forge 1284 Rev A: USB serial echo

  Serial uses UART0 through the CH340C: AVR RX0 is D8 and AVR TX0 is D9.
  Keep D8/D9 free for the USB bridge and bootloader.
*/

void setup() {
  Serial.begin(115200);
  Serial.println(F("Forge 1284 UART0 echo ready"));
}

void loop() {
  while (Serial.available() > 0) {
    const int value = Serial.read();
    Serial.write(static_cast<uint8_t>(value));
  }
}
