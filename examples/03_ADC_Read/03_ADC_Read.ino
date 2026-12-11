/*
  Forge 1284 Rev A: read analog input A0.

  A0 is also D24 / PA0 / ADC0 at J5.1. Keep the input within the board's
  supply and analog-input limits. Readings are sent through USB UART0.
*/

constexpr uint8_t ANALOG_INPUT = A0;

void setup() {
  Serial.begin(115200);
  Serial.println(F("ADC0 readings on A0 / D24"));
}

void loop() {
  const int raw = analogRead(ANALOG_INPUT);
  Serial.println(raw);
  delay(250);
}
