#include <Wire.h>
#include <VL53L0X.h>

VL53L0X sensor;
bool ready = false;

void setup() {
  Serial.begin(115200);
  delay(500);
  Wire.begin(SDA, SCL);
  sensor.setTimeout(500);
  Serial.printf("SDA=%d SCL=%d\n", SDA, SCL);
}

void loop() {
  if (!ready) {
    Wire.beginTransmission(0x29);
    if (Wire.endTransmission() != 0) {
      Serial.println("No response at 0x29");
      delay(1500);
      return;
    }
    if (!sensor.init()) {
      Serial.println("0x29 found, init failed");
      delay(1500);
      return;
    }
    sensor.startContinuous(100);
    ready = true;
    Serial.println("0x29 OK");
  }

  uint16_t mm = sensor.readRangeContinuousMillimeters();
  if (sensor.timeoutOccurred()) {
    Serial.println("TIMEOUT");
  } else if (mm == 0 || mm >= 8190) {
    Serial.println("INVALID");
  } else {
    Serial.print("Distance: ");
    Serial.print(mm / 10.0f, 1);
    Serial.println(" cm");
  }
  delay(300); 
}
