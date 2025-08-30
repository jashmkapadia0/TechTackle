#include <AFMotor.h>

// Create motor objects
AF_DCMotor motorLeftFront(1);
AF_DCMotor motorLeftBack(2);
AF_DCMotor motorRightFront(3);
AF_DCMotor motorRightBack(4);

void setup() {
  // Set speed
  motorLeftFront.setSpeed(255);
  motorLeftBack.setSpeed(255);
  motorRightFront.setSpeed(255);
  motorRightBack.setSpeed(255);
}

void loop() {
  // Rotate right (clockwise)
  motorLeftFront.run(FORWARD);
  motorLeftBack.run(FORWARD);
  motorRightFront.run(BACKWARD);
  motorRightBack.run(BACKWARD);
  delay(4000);  // 4s rotation

  // Rotate left (counter-clockwise)
  motorLeftFront.run(BACKWARD);
  motorLeftBack.run(BACKWARD);
  motorRightFront.run(FORWARD);
  motorRightBack.run(FORWARD);
  delay(4000);  // 4s rotation

  // Rotate right again
  motorLeftFront.run(FORWARD);
  motorLeftBack.run(FORWARD);
  motorRightFront.run(BACKWARD);
  motorRightBack.run(BACKWARD);
  delay(2000);  // ✅ This delay was missing!

  // Stop all motors
  motorLeftFront.run(RELEASE);
  motorLeftBack.run(RELEASE);
  motorRightFront.run(RELEASE);
  motorRightBack.run(RELEASE);

  // Stop further execution permanently
}



