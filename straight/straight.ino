#include <AFMotor.h>

// Create motor objects
AF_DCMotor motorLeftFront(1);
AF_DCMotor motorLeftBack(2);
AF_DCMotor motorRightFront(3);
AF_DCMotor motorRightBack(4);

void setup() {
  // Set all motors to the same speed
  motorLeftFront.setSpeed(255);   // Speed range: 0–255
  motorLeftBack.setSpeed(255);
  motorRightFront.setSpeed(255);
  motorRightBack.setSpeed(255);
}

void loop() {
  // Move all motors forward for straight motion
  motorLeftFront.run(FORWARD);
  motorLeftBack.run(FORWARD);
  motorRightFront.run(FORWARD);
  motorRightBack.run(FORWARD);

  delay(5000); // Move straight for 5 seconds

  // Stop all motors
  motorLeftFront.run(RELEASE);
  motorLeftBack.run(RELEASE);
  motorRightFront.run(RELEASE);
  motorRightBack.run(RELEASE);

  
}

