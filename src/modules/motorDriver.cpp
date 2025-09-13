#include <Arduino.h>
#include <modules/ultrasonic.cpp>
#include <ESP32Servo.h>

const uint8_t servoPin = 4;
const uint8_t trigPin = 33;
const uint8_t echoPin = 35;

class MotorDriver {
    private:
        uint8_t _enaLeft, _enbLeft, _in1Left, _in2Left, _in3Left, _in4Left, _enaRight, _enbRight, _in1Right, _in2Right, _in3Right, _in4Right;
        Servo _servo;
        Ultrasonic _ultrasonic;

    public:
        MotorDriver(
            uint8_t enaLeft, uint8_t enbLeft, uint8_t in1Left, uint8_t in2Left, uint8_t in3Left, uint8_t in4Left,
            uint8_t enaRight, uint8_t enbRight, uint8_t in1Right, uint8_t in2Right, uint8_t in3Right, uint8_t in4Right) : 
            _enaLeft(enaLeft), _enbLeft(enbLeft), _in1Left(in1Left), _in2Left(in2Left), _in3Left(in3Left), _in4Left(in4Left),
            _enaRight(enaRight), _enbRight(enbRight), _in1Right(in1Right), _in2Right(in2Right), _in3Right(in3Right), _in4Right(in4Right), _ultrasonic(trigPin, echoPin) {}

        void begin()
        {
            Serial.println("\n==========================");
            Serial.println("    INITIALIZING MOTORS   ");
            Serial.println("==========================");

            pinMode(_enaLeft, OUTPUT);
            pinMode(_enaRight, OUTPUT);
            pinMode(_enbLeft, OUTPUT);
            pinMode(_enbRight, OUTPUT);

            pinMode(_in1Left, OUTPUT);
            pinMode(_in2Left, OUTPUT);
            pinMode(_in3Left, OUTPUT);
            pinMode(_in4Left, OUTPUT);

            pinMode(_in1Right, OUTPUT);
            pinMode(_in2Right, OUTPUT);
            pinMode(_in3Right, OUTPUT);
            pinMode(_in4Right, OUTPUT);

            Serial.println("=========================");
            Serial.println("    INITIALIZING SERVO   ");
            Serial.println("=========================");

            _servo.attach(servoPin);
            _ultrasonic.begin();
            
            Serial.println("====================");
            Serial.println("     MOTORS READY   ");
            Serial.println("====================");
        }

        void forward(uint8_t pwm)
        {
            analogWrite(_enaLeft, pwm);
            analogWrite(_enbLeft, pwm);
            analogWrite(_enaRight, pwm);
            analogWrite(_enbRight, pwm);

            digitalWrite(_in1Left, HIGH);
            digitalWrite(_in2Left, LOW);

            digitalWrite(_in3Left, HIGH);
            digitalWrite(_in4Left, LOW);

            digitalWrite(_in1Right, HIGH);
            digitalWrite(_in2Right, LOW);

            Serial.println("FORWARD");
        }

        void backward(uint8_t pwm)
        {
            analogWrite(_enaLeft, pwm);
            analogWrite(_enbLeft, pwm);
            analogWrite(_enaRight, pwm);
            analogWrite(_enbRight, pwm);

            digitalWrite(_in1Left, LOW);
            digitalWrite(_in2Left, HIGH);

            digitalWrite(_in3Left, LOW);
            digitalWrite(_in4Left, HIGH);

            digitalWrite(_in1Right, LOW);
            digitalWrite(_in2Right, HIGH);

            Serial.println("BACKWARD");
        }

        void turnLeft(uint8_t pwm)
        {
            analogWrite(_enaLeft, pwm + 20);
            analogWrite(_enaRight, pwm);
            analogWrite(_enbLeft, pwm + 20);
            analogWrite(_enbRight, pwm);

            digitalWrite(_in1Left, LOW);
            digitalWrite(_in2Left, HIGH);

            digitalWrite(_in3Left, LOW);
            digitalWrite(_in4Left, HIGH);

            digitalWrite(_in1Right, HIGH);
            digitalWrite(_in2Right, LOW);

            
            Serial.println("TURN LEFT");
        }

        void turnRight(uint8_t pwm)
        {
            analogWrite(_enaLeft, pwm);
            analogWrite(_enaRight, pwm + 20);
            analogWrite(_enbLeft, pwm);
            analogWrite(_enbRight, pwm + 20);

            digitalWrite(_in1Left, HIGH);
            digitalWrite(_in2Left, LOW);

            digitalWrite(_in3Left, HIGH);
            digitalWrite(_in4Left, LOW);

            digitalWrite(_in1Right, LOW);
            digitalWrite(_in2Right, HIGH);

            Serial.println("TURN RIGHT");
        }

        void spinning(uint8_t pwm) {
            analogWrite(_enaLeft, pwm);
            analogWrite(_enaRight, pwm);
            analogWrite(_enbLeft, pwm);
            analogWrite(_enbRight, pwm);

            digitalWrite(_in1Left, HIGH);
            digitalWrite(_in2Left, LOW);

            digitalWrite(_in3Left, HIGH);
            digitalWrite(_in4Left, LOW);

            digitalWrite(_in1Right, LOW);
            digitalWrite(_in2Right, HIGH);

            Serial.println("SPINNING");
        }

        void stop()
        {
            analogWrite(_enaLeft, 0);
            analogWrite(_enbLeft, 0);
            analogWrite(_enaRight, 0);
            analogWrite(_enbRight, 0);

            Serial.println("STOP");
        }

        void obstacleAvoidanceMode(int pwm) {
            _servo.write(90);  
            delay(300);  
            int distance = _ultrasonic.getDistance();  
            Serial.print("Front: "); Serial.println(distance);

            if (distance < 25) {  
                Serial.println("STOP");
                stop();

                // Cek kiri
                _servo.write(155);
                delay(400);
                int leftDistance = _ultrasonic.getDistance();
                Serial.print("Left: "); Serial.println(leftDistance);

                // Cek kanan
                _servo.write(20);
                delay(400);
                int rightDistance = _ultrasonic.getDistance();
                Serial.print("Right: "); Serial.println(rightDistance);

                // Balik ke depan
                _servo.write(90);  
                delay(200);

                if (leftDistance < 15 && rightDistance < 15) {
                    Serial.println("MUNDUR");  
                    backward(200);
                    delay(500);
                } 
                else if (leftDistance > rightDistance) {
                    Serial.println("TURN LEFT");
                    turnLeft(200);
                    delay(500);
                    Serial.println("MAJU");
                } 
                else {
                    Serial.println("TURN RIGHT");
                    turnRight(200);
                    delay(500);
                    Serial.println("MAJU");
                }
            } 
            else {
                Serial.println("MAJU NORMAL");
                forward(200);
            }
            delay(200);
        }
};