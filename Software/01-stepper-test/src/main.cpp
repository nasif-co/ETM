#include <Arduino.h>
#include <AccelStepper.h>

constexpr uint8_t STEP_PIN = A5;
constexpr uint8_t DIR_PIN = A4;

AccelStepper stepper(AccelStepper::DRIVER, STEP_PIN, DIR_PIN);

constexpr long TRAVEL_STEPS = 1000;

void setup() {
  pinMode(STEP_PIN, OUTPUT);
  pinMode(DIR_PIN, OUTPUT);
  pinMode(13, OUTPUT);
  digitalWrite(13, HIGH);
  stepper.setMaxSpeed(3000.0);
  stepper.setAcceleration(500.0);
  stepper.moveTo(TRAVEL_STEPS);
}

void loop() {
  if (stepper.distanceToGo() == 0) {
    stepper.moveTo(-stepper.currentPosition());
  }

  stepper.run();
}