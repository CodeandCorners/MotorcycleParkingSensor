#pragma once

class HCSR04 {
    public:
        void connect();
        long captureEchoTime();
        float calculateDistanceInMetres(long echoTime);

    private:
        // HC-SR04 pins
        const int TRIG_PIN = 5;
        const int ECHO_PIN = 18;

};