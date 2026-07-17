#pragma once
#include "../hardware/HCSR04.h"
#include "../models/Threshold.h"
#include "../models/SensorResult.h"

class DistanceAlertOrchestrator {
    public:
        explicit DistanceAlertOrchestrator(HCSR04& hcsr04): hcsr04(hcsr04){};
        void runCalculatePrintlnAlert();

    private:
        HCSR04& hcsr04;
        const float MAX_THRESHOLD_IN_METRES = 2.0;
        void handleNoRecording();

        void printlnAction(SensorResult sensorResult);
        Threshold thresholdCalculator(float currentDistance);     

};