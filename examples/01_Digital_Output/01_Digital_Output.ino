/*
  Forge 1284 Rev A: digital output

  MightyCore: ATmega1284 / 1284P / Standard / external 16 MHz.
  D12 is PD4 and appears at J8.1. The board has no user LED on D12.
*/

constexpr uint8_t OUTPUT_PIN = 12;

void setup() {
  pinMode(OUTPUT_PIN, OUTPUT);
}

void loop() {
  digitalWrite(OUTPUT_PIN, HIGH);
  delay(500);
  digitalWrite(OUTPUT_PIN, LOW);
  delay(500);
}
