#include <Arduino.h>
#include "DistanceAlertOrchestrator.h"
#include "../models/Threshold.h"

Threshold DistanceAlertOrchestrator::thresholdCalculator(float currentDistance){
    if(currentDistance > MAX_THRESHOLD_IN_METRES){
        return Threshold::MAX;
    } else if (currentDistance == 0) {
    return Threshold::NO_READING;
    } else {
    return Threshold::OK;
 }
}

 void DistanceAlertOrchestrator::handleNoRecording(){
    Serial.println("No echo");
    return;
 }

 void DistanceAlertOrchestrator::printlnAction(SensorResult sensorResult){
    if(sensorResult.threshold == Threshold::MAX) {
        Serial.print("ALERT OVER MAX !=");
        Serial.print(sensorResult.distanceRecorded);
        Serial.println("m =!");

    } else if(sensorResult.threshold == Threshold::OK) {
        Serial.print("ALERT ok !=");
        Serial.print(sensorResult.distanceRecorded);
        Serial.println("m =!");
    } else {
        handleNoRecording();
    }
 }

void DistanceAlertOrchestrator::runCalculatePrintlnAlert() {
    Serial.println("run?");
   long durationOfEcho = hcsr04.captureEchoTime();
   float distance = hcsr04.calculateDistanceInMetres(durationOfEcho);
   Threshold calculatedThreshold = thresholdCalculator(distance);

   printlnAction(SensorResult{calculatedThreshold, distance});
   delay(200);

}

