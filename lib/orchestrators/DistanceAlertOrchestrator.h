#pragma once
#include "../hardware/HCSR04.h"
#include "../hardware/MAX7219.h"
#include "../models/Threshold.h"
#include "../models/SensorResult.h"
#include <optional>

class DistanceAlertOrchestrator {
    public:
        explicit DistanceAlertOrchestrator(HCSR04& hcsr04, MAX7219& max7219) : hcsr04(hcsr04), max7219(max7219){};
        void runCalculatePrintlnAlert();
        void runCalculateDisplay();

    private:
        HCSR04& hcsr04;
        MAX7219& max7219;
        const float SENSOR_START_THRESHOLD   = 2.0f; // Green starts below this
    
        void handleNoRecording();
        void triggerWholeColumnOn(int& row, int& column);
        void triggerWholeColumnOff(int& row, int& column);
        void turnOffPreviousColumnLoop(int& row, int& column);
        void turnOnAfterColumnLoop(int& row, int& column);

        std::optional<int> returnColumnForThreshold(Threshold threshold);

        void printlnAction(SensorResult sensorResult);
        void displayAction(SensorResult sensorResult);

        Threshold thresholdCalculator(float currentDistance);     

};