#include "HCSR04.h"
#include <Arduino.h>

void HCSR04::connect() {
  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);
  Serial.println("HCSR04 CONNECTED");
};

long HCSR04::captureEchoTime() {
// Send 10us trigger pulse
  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  // Measure echo time
  return pulseIn(ECHO_PIN, HIGH, 30000); // 30ms timeout

};
float HCSR04::calculateDistanceInMetres(long echoTime) {
    return (echoTime * 0.000343) / 2.0;
};
