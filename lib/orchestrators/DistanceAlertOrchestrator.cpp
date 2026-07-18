#include <Arduino.h>
#include "DistanceAlertOrchestrator.h"
#include "../models/Threshold.h"
#include <optional>


Threshold DistanceAlertOrchestrator::thresholdCalculator(float currentDistance)
{
    float increment = SENSOR_START_THRESHOLD / 8;
    // No reading
    if (currentDistance <= 0.0f)
    {
        return Threshold::THRESHOLD_NO_READING;
    }

    // Too far away
    if (currentDistance >= SENSOR_START_THRESHOLD)
    {
        return Threshold::THRESHOLD_BELOW_MIN;
    }

    if (currentDistance < (increment * 1))
    {
        return Threshold::THRESHOLD_1;
    }

    if (currentDistance < (increment * 2))
    {
        return Threshold::THRESHOLD_2;
    }
    if (currentDistance < (increment * 3))
    {
        return Threshold::THRESHOLD_3;
    }
     if (currentDistance < (increment * 4))
    {
        return Threshold::THRESHOLD_4;
    }
    if (currentDistance < (increment * 5))
    {
        return Threshold::THRESHOLD_5;
    }
       if (currentDistance < (increment * 6))
    {
        return Threshold::THRESHOLD_6;
    }
       if (currentDistance < (increment * 7))
    {
        return Threshold::THRESHOLD_7;
    }
      if (currentDistance <= SENSOR_START_THRESHOLD)
    {
        return Threshold::THRESHOLD_8;
    }

}

 void DistanceAlertOrchestrator::handleNoRecording(){
    Serial.println("No echo");
    return;
 }

 void DistanceAlertOrchestrator::printlnAction(SensorResult sensorResult){
    if(sensorResult.threshold == Threshold::THRESHOLD_8) {
        Serial.print("ALERT OVER MAX !=");
        Serial.print(sensorResult.distanceRecorded);
        Serial.println("m =!");

    } else if(sensorResult.threshold == Threshold::THRESHOLD_BELOW_MIN) {
        Serial.print("ALERT ok !=");
        Serial.print(sensorResult.distanceRecorded);
        Serial.println("m =!");
    } else {
        handleNoRecording();
    }
 }
 std::optional<int> DistanceAlertOrchestrator::returnColumnForThreshold(Threshold threshold) {
    switch(threshold) {
         case Threshold::THRESHOLD_1:
         return 0;
         break;
         case Threshold::THRESHOLD_2:
         return 1;
         break;
         case Threshold::THRESHOLD_3:
         return 2;
         break;
         case Threshold::THRESHOLD_4:
         return 3;
         break;
         case Threshold::THRESHOLD_5:
         return 4;
         break;
         case Threshold::THRESHOLD_6:
         return 5;
         break;
         case Threshold::THRESHOLD_7:
         return 6;
         break;
         case Threshold::THRESHOLD_8:
         return 7;
         break;
         default:
         return std::nullopt;
         break;
    }
 }
 
 void DistanceAlertOrchestrator::triggerWholeColumnOn(int& row, int& column) {
    if(row >= 8) {
        return;
    } else {
     max7219.triggerOn(row, column);
     int nextRow = row + 1;
     triggerWholeColumnOn(nextRow, column);
    }
 }
 void DistanceAlertOrchestrator::triggerWholeColumnOff(int& row, int& column) {
    if(row >= 8) {
        return;
    } else {
     max7219.triggerOff(row, column);
     int nextRow = row + 1;
     triggerWholeColumnOff(nextRow, column);
    }
 }

void DistanceAlertOrchestrator::turnOffPreviousColumnLoop(int& row, int& column) {
    if (column < 1) {
        return;
    } else {
        int columnValue = column - 1;
        triggerWholeColumnOff(row, columnValue);
        turnOffPreviousColumnLoop(row, columnValue);
    }
}
void DistanceAlertOrchestrator::turnOnAfterColumnLoop(int& row, int& column) {
    if (column > 6) {
        return;
    } else {
        int columnValue = column + 1;
        triggerWholeColumnOn(row, columnValue);
        turnOnAfterColumnLoop(row, columnValue);
    }
}

 void DistanceAlertOrchestrator::displayAction(SensorResult sensorResult) {
    max7219.setMaxbrightness();
    int initialRow = 0;
    std::optional<int> column = returnColumnForThreshold(sensorResult.threshold);

    if(column.has_value()) {
        int columnValue = column.value();
        // trigger the column on that corresponds to the threshild
        triggerWholeColumnOn(initialRow, columnValue);
        // trigger columns on after the threshold
        turnOnAfterColumnLoop(initialRow, columnValue);
        // turn off columns that display after the threshold
        turnOffPreviousColumnLoop(initialRow, columnValue);
    } else {
        max7219.turnOffAll();
        Serial.println("Threshold not valid to display");
        return;
    }
}

void DistanceAlertOrchestrator::runCalculatePrintlnAlert() {
   long durationOfEcho = hcsr04.captureEchoTime();
   float distance = hcsr04.calculateDistanceInMetres(durationOfEcho);
   Threshold calculatedThreshold = thresholdCalculator(distance);

   printlnAction(SensorResult{calculatedThreshold, distance});
   delay(200);
}
void DistanceAlertOrchestrator::runCalculateDisplay() {

   long durationOfEcho = hcsr04.captureEchoTime();
    
   float distance = hcsr04.calculateDistanceInMetres(durationOfEcho);
   Threshold calculatedThreshold = thresholdCalculator(distance);

   displayAction(SensorResult{calculatedThreshold, distance});
   delay(200);
}

