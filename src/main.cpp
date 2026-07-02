#include <Arduino.h>
#include <ESP32Servo.h>

#define joystickX 4
#define joystickY 5

int theta1 = 90;
int theta2 = 90;

Servo shoulder;
Servo elbow;

void setup() {
  delay(3000);
  Serial.begin(115200);
  Serial.println("RANA BDINA");
  shoulder.attach(15);
  elbow.attach(16);
  shoulder.write(90);
  elbow.write(90);
  pinMode(joystickX, INPUT);
  pinMode(joystickY, INPUT);
}

void loop() {
  Serial.print("X: ");
  Serial.print(analogRead(joystickX));
  Serial.print("   Y: ");
  Serial.println(analogRead(joystickY));
  if (analogRead(joystickX) > 4000){
    theta1 = theta1 + 3;
  } else if(analogRead(joystickX) < 1000){
    theta1 = theta1 - 3;
  }
  if (analogRead(joystickY) > 4000){
    theta2 = theta2 + 3;
  } else if (analogRead(joystickY) < 1000){
    theta2 = theta2 - 3;
  }

  theta1 = constrain(theta1, 0, 180);
  theta2 = constrain(theta2, 0, 180);

  shoulder.write(theta1);
  elbow.write(theta2);
  delay(100);
}