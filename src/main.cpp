#include <Arduino.h>
#include <Servo.h>
#include "HX711.h"

namespace {
constexpr uint8_t HX711_DOUT_PIN = 3;
constexpr uint8_t HX711_CLOCK_PIN = 2;
constexpr uint8_t SERVO_PIN = 9;
constexpr long SERIAL_BAUD_RATE = 115200;
constexpr unsigned long WEIGHT_REPORT_INTERVAL_MS = 500;
constexpr float SCALE_CALIBRATION = 1.0F;
constexpr int SMALL_POSITION_DEGREES = 30;
constexpr int LARGE_POSITION_DEGREES = 120;
constexpr int HOME_POSITION_DEGREES = 90;

HX711 scale;
Servo sorterServo;
unsigned long lastWeightReportMs = 0;

void printWeightReading() {
  const long reading = lround(scale.get_units(10));
  Serial.print("WEIGHT:");
  Serial.println(reading);
}

void handleCommand(const String& rawCommand) {
  String command = rawCommand;
  command.trim();
  command.toUpperCase();

  if (command.length() == 0) {
    return;
  }

  if (command == "STATUS") {
    Serial.print("STATUS:READY;WEIGHT:");
    Serial.println(lround(scale.get_units(5)));
    return;
  }

  if (command == "SMALL") {
    sorterServo.write(SMALL_POSITION_DEGREES);
    Serial.println("ACK:SMALL");
    return;
  }

  if (command == "LARGE") {
    sorterServo.write(LARGE_POSITION_DEGREES);
    Serial.println("ACK:LARGE");
    return;
  }

  Serial.print("ERR:UNKNOWN_COMMAND:");
  Serial.println(command);
}
}  // namespace

void setup() {
  Serial.begin(SERIAL_BAUD_RATE);

  scale.begin(HX711_DOUT_PIN, HX711_CLOCK_PIN);
  scale.set_scale(SCALE_CALIBRATION);
  scale.tare();

  sorterServo.attach(SERVO_PIN);
  sorterServo.write(HOME_POSITION_DEGREES);

  Serial.println("STATUS:BOOTED");
}

void loop() {
  if (Serial.available() > 0) {
    const String command = Serial.readStringUntil('\n');
    handleCommand(command);
  }

  const unsigned long now = millis();
  if (now - lastWeightReportMs >= WEIGHT_REPORT_INTERVAL_MS) {
    lastWeightReportMs = now;
    printWeightReading();
  }
}
