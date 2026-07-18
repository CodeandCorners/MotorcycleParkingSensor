#include <Arduino.h>
#include "../lib/hardware/HCSR04.h"
#include "../lib/hardware/MAX7219.h"
#include "../lib/orchestrators/DistanceAlertOrchestrator.h"

HCSR04 hcsr04;
MAX7219 max7219;
DistanceAlertOrchestrator dao(hcsr04, max7219);


void setup() {
  delay(2000);
  Serial.begin(115200);
  hcsr04.connect();
  max7219.connect();
  Serial.println("Finished connecting");
}

void loop()
{
  dao.runCalculateDisplay();

}