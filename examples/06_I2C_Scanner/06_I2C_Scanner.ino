/*
  Forge 1284 Rev A: I2C address scanner.

  MightyCore Standard maps SCL to D16 / PC0 / J9.1 and SDA to
  D17 / PC1 / J9.2. Use pull-ups to the correct bus voltage if the attached
  device or carrier does not already provide them.
*/

#include <Wire.h>

void setup() {
  Serial.begin(115200);
  Wire.begin();
  Serial.println(F("I2C scan: D16=SCL, D17=SDA"));
}

void loop() {
  uint8_t found = 0;

  for (uint8_t address = 1; address < 127; ++address) {
    Wire.beginTransmission(address);
    const uint8_t result = Wire.endTransmission();
    if (result == 0) {
      Serial.print(F("Found 7-bit address 0x"));
      if (address < 16) Serial.print('0');
      Serial.println(address, HEX);
      ++found;
    }
  }

  if (found == 0) {
    Serial.println(F("No responding devices"));
  }
  Serial.println();
  delay(2000);
}
