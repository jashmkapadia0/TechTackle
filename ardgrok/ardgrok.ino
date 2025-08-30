#include <AFMotor.h> // Include the AFMotor library

// Initialize motor objects for all four motors
AF_DCMotor frontLeftMotor(1);  // Front-left motor connected to M1
AF_DCMotor frontRightMotor(3); // Front-right motor connected to M2
AF_DCMotor rearLeftMotor(2);   // Rear-left motor connected to M3
AF_DCMotor rearRightMotor(4);  // Rear-right motor connected to M4

long int mot;             // Value to alter motor speed
char x;                   // Character for serial communication
String val = "";          // String to stack received characters
int val_1, val_2;         // PWM values for left and right motors

void setup() {
  Serial.begin(9600);     // Start serial communication at 9600 bps
  // Initialize all motors to stopped state
  frontLeftMotor.setSpeed(0);
  frontLeftMotor.run(RELEASE);
  frontRightMotor.setSpeed(0);
  frontRightMotor.run(RELEASE);
  rearLeftMotor.setSpeed(0);
  rearLeftMotor.run(RELEASE);
  rearRightMotor.setSpeed(0);
  rearRightMotor.run(RELEASE);
}

void loop() {
  while (Serial.available()) { // While there are characters in the serial buffer
    x = Serial.read();        // Read character from Jetson Nano
    if (x == ',') {           // If comma is received, process the complete value
      mot = val.toInt();      // Convert string to integer
      mot = map(mot, 0, 1023, 0, 255); // Map input (0-1023) to PWM range (0-255)

      if (mot == 128) {       // Stop condition (input = 512, mapped to 128)
        frontLeftMotor.setSpeed(0);
        frontLeftMotor.run(RELEASE);
        frontRightMotor.setSpeed(0);
        frontRightMotor.run(RELEASE);
        rearLeftMotor.setSpeed(0);
        rearLeftMotor.run(RELEASE);
        rearRightMotor.setSpeed(0);
        rearRightMotor.run(RELEASE);
      } 
      else if (mot < 128) {   // Turn right (input < 512)
        val_1 = map(128 + 128 - mot, 0, 255, 0, 255); // Left motors speed (forward)
        val_2 = map(3 * mot - 128, -255, 255, -255, 255); // Right motors speed (forward/backward)

        // Left motors (front and rear) move forward
        frontLeftMotor.setSpeed(val_1);
        frontLeftMotor.run(FORWARD);
        rearLeftMotor.setSpeed(val_1);
        rearLeftMotor.run(FORWARD);

        // Right motors (front and rear) move forward or backward
        if (val_2 < 0) {
          frontRightMotor.setSpeed(abs(val_2));
          frontRightMotor.run(BACKWARD);
          rearRightMotor.setSpeed(abs(val_2));
          rearRightMotor.run(BACKWARD);
        } else {
          frontRightMotor.setSpeed(val_2);
          frontRightMotor.run(FORWARD);
          rearRightMotor.setSpeed(val_2);
          rearRightMotor.run(FORWARD);
        }
      } 
      else {                  // Turn left (input > 512)
        val_2 = map(mot, 0, 255, 0, 255); // Right motors speed (forward)
        val_1 = map(320 - 3 * mot, -255, 255, -255, 255); // Left motors speed (forward/backward)

        // Right motors (front and rear) move forward
        frontRightMotor.setSpeed(val_2);
        frontRightMotor.run(FORWARD);
        rearRightMotor.setSpeed(val_2);
        rearRightMotor.run(FORWARD);

        // Left motors (front and rear) move forward or backward
        if (val_1 < 0) {
          frontLeftMotor.setSpeed(abs(val_1));
          frontLeftMotor.run(BACKWARD);
          rearLeftMotor.setSpeed(abs(val_1));
          rearLeftMotor.run(BACKWARD);
        } else {
          frontLeftMotor.setSpeed(val_1);
          frontLeftMotor.run(FORWARD);
          rearLeftMotor.setSpeed(val_1);
          rearLeftMotor.run(FORWARD);
        }
      }
      val = ""; // Reset string for next value
    } else { // If character is not a comma, append to string
      val += x;
    }
  }
}