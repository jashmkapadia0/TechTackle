#include <AFMotor.h> // Include the AFMotor library

// Initialize motor objects for all four motors
AF_DCMotor frontLeftMotor(1);  // Front-left motor connected to M1
AF_DCMotor frontRightMotor(3); // Front-right motor connected to M2
AF_DCMotor rearLeftMotor(2);   // Rear-left motor connected to M3
AF_DCMotor rearRightMotor(4);  // Rear-right motor connected to M4

long int mot;             // Value to alter motor speed
char x;                   // Character for serial communication
String val = "";          // String to stack received characters
int leftSpeed, rightSpeed; // PWM speeds for left and right motors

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

      if (mot == 128) {       // Straight motion (input = 512, mapped to 128)
        frontLeftMotor.setSpeed(255);
        frontLeftMotor.run(FORWARD);
        frontRightMotor.setSpeed(255);
        frontRightMotor.run(FORWARD);
        rearLeftMotor.setSpeed(255);
        rearLeftMotor.run(FORWARD);
        rearRightMotor.setSpeed(255);
        rearRightMotor.run(FORWARD);
      } 
      else if (mot < 128) {   // Right turn (input < 512)
        leftSpeed = 255;      // Left motors at max speed
        rightSpeed = map(mot, 0, 127, 0, 255); // Right motors: zero to full speed

        // Left motors (front and rear) move forward at max speed
        frontLeftMotor.setSpeed(leftSpeed);
        frontLeftMotor.run(FORWARD);
        rearLeftMotor.setSpeed(leftSpeed);
        rearLeftMotor.run(FORWARD);

        // Right motors (front and rear) move forward at reduced speed
        frontRightMotor.setSpeed(rightSpeed);
        frontRightMotor.run(FORWARD);
        rearRightMotor.setSpeed(rightSpeed);
        rearRightMotor.run(FORWARD);
      } 
      else {                  // Left turn (input > 512)
        rightSpeed = 255;     // Right motors at max speed
        leftSpeed = map(mot, 129, 255, 255, 0); // Left motors: full to zero speed

        // Right motors (front and rear) move forward at max speed
        frontRightMotor.setSpeed(rightSpeed);
        frontRightMotor.run(FORWARD);
        rearRightMotor.setSpeed(rightSpeed);
        rearRightMotor.run(FORWARD);

        // Left motors (front and rear) move forward at reduced speed
        frontLeftMotor.setSpeed(leftSpeed);
        frontLeftMotor.run(FORWARD);
        rearLeftMotor.setSpeed(leftSpeed);
        rearLeftMotor.run(FORWARD);
      }
      val = ""; // Reset string for next value
    } else { // If character is not a comma, append to string
      val += x;
    }
  }
}

