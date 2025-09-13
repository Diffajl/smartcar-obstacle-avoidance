#include <Arduino.h>

class Ultrasonic {
    private:
        int _trigPin, _echoPin;
        long _duration;

    public:
        Ultrasonic(int trigpin, int echoPin) : _trigPin(trigpin), _echoPin(echoPin) {}

        void begin() {
            Serial.println("==============================");
            Serial.println("    INITIALIZING ULTRASONIC   ");
            Serial.println("==============================");

            pinMode(_trigPin, OUTPUT);
            pinMode(_echoPin, INPUT);

            Serial.println("========================");
            Serial.println("    ULTRASONIC READY   ");
            Serial.println("========================");
        }

        int getDistance() {
            digitalWrite(_trigPin, LOW);
            delayMicroseconds(2);
            digitalWrite(_trigPin, HIGH);
            delayMicroseconds(10);
            digitalWrite(_trigPin, LOW);

            _duration = pulseIn(_echoPin, HIGH);
            int distance = _duration * 0.034 / 2;
            return distance;
        }
};