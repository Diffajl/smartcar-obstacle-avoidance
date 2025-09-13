#include <Arduino.h>
#include <modules/controller.cpp>

bool forwardState, reverseState, turnRightState, turnLeftState, obstacleMode = false, humanFollowingMode = false; 
const char* ssid = "SMARTCAR-17";
const char* pass = "12345678";

Controller controler(ssid, pass, forwardState, reverseState, turnRightState, turnLeftState, obstacleMode, humanFollowingMode, 200);

void setup() {
  Serial.begin(9600);
  controler.begin();

  pinMode(2, OUTPUT);

  digitalWrite(2, HIGH);

  Serial.println("==================");
  Serial.println("    ROBOT READY   ");
  Serial.println("==================");
}

void loop() {
  controler.loop();
}