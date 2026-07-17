#include <Arduino.h>
#include "../lib/hardware/HCSR04.h"
#include "../lib/orchestrators/DistanceAlertOrchestrator.h"

HCSR04 hcsr04;
DistanceAlertOrchestrator dao(hcsr04);

void setup() {
  Serial.begin(115200);
  hcsr04.connect();
}

void loop() {
  dao.runCalculatePrintlnAlert();
 
}