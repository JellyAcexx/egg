#include "HX711.h"

#define DOUT 3
#define CLK 2

HX711 scale;

void setup() {
  Serial.begin(9600);

  Serial.println("Initializing...");

  scale.begin(DOUT, CLK);

  // Temporary calibration value
  scale.set_scale(1);

  // Set current reading as zero
  scale.tare();

  Serial.println("Ready!");
}

void loop() {

  long reading = scale.get_units(10);

  Serial.print("Weight: ");
  Serial.println(reading);

  delay(500);
}