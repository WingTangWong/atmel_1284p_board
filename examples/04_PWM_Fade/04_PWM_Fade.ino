/*
  Forge 1284 Rev A: PWM output ramp.

  D12 / PD4 is PWM-capable and appears at J8.1. Use an appropriate external
  LED resistor or other load. The board's red D5 component is only a power LED.
*/

constexpr uint8_t PWM_PIN = 12;

void setup() {
  pinMode(PWM_PIN, OUTPUT);
}

void loop() {
  for (int duty = 0; duty <= 255; ++duty) {
    analogWrite(PWM_PIN, duty);
    delay(8);
  }
  for (int duty = 255; duty >= 0; --duty) {
    analogWrite(PWM_PIN, duty);
    delay(8);
  }
}
