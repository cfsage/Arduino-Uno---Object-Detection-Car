/* 
  Obstacle Avoidance Robot Car with Drift
  Final Version by ChatGPT (based on SriTu Tech Team)
*/

#include <AFMotor.h>
#include <Servo.h>

// ------------------ Constants ------------------
#define SPEED 180        // Base motor speed (0-255)
#define DRIFT_SPEED 100  // Slower wheel speed for drifting
#define TRIG A0          // Ultrasonic trigger pin
#define ECHO A1          // Ultrasonic echo pin
#define CENTER 90        // Servo center position

#define SAFE_DISTANCE 15 // Minimum safe distance (cm)

// ------------------ Variables ------------------
int distance;
int leftDist;
int rightDist;

Servo servo;

// 4 Motors on Adafruit Motor Shield
AF_DCMotor M1(1);
AF_DCMotor M2(2);
AF_DCMotor M3(3);
AF_DCMotor M4(4);

// ------------------ Setup ------------------
void setup() {
  pinMode(TRIG, OUTPUT);
  pinMode(ECHO, INPUT);

  servo.attach(10);
  servo.write(CENTER);
  delay(500);

  // Initialize motor speeds
  M1.setSpeed(SPEED);
  M2.setSpeed(SPEED);
  M3.setSpeed(SPEED);
  M4.setSpeed(SPEED);

  startSequence(); // Servo startup animation
}

// ------------------ Main Loop ------------------
void loop() {
  distance = getDistance();

  if (distance <= SAFE_DISTANCE) {
    Stop();
    backward();
    delay(200);
    Stop();

    // Look left
    leftDist = lookLeft();
    delay(300);

    // Look right
    rightDist = lookRight();
    delay(300);

    servo.write(CENTER); // Reset servo

    // Decide which way to go
    if (leftDist > rightDist && leftDist > SAFE_DISTANCE) {
      // Choose either driftLeft() or turnLeft()
      driftLeft();
      // turnLeft();
      delay(500);
    } 
    else if (rightDist > leftDist && rightDist > SAFE_DISTANCE) {
      // Choose either driftRight() or turnRight()
      driftRight();
      // turnRight();
      delay(500);
    } 
    else {
      // Both blocked → reverse longer
      backward();
      delay(600);
    }

    Stop();
    delay(200);
  } 
  else {
    forward();
  }
}

// ------------------ Movement Functions ------------------
void forward() {
  setMotorSpeed(SPEED, SPEED, SPEED, SPEED);
  M1.run(FORWARD);
  M2.run(FORWARD);
  M3.run(FORWARD);
  M4.run(FORWARD);
}

void backward() {
  setMotorSpeed(SPEED, SPEED, SPEED, SPEED);
  M1.run(BACKWARD);
  M2.run(BACKWARD);
  M3.run(BACKWARD);
  M4.run(BACKWARD);
}

// Pivot turn (in place)
void turnLeft() {
  setMotorSpeed(SPEED, SPEED, SPEED, SPEED);
  M1.run(BACKWARD);
  M2.run(BACKWARD);
  M3.run(FORWARD);
  M4.run(FORWARD);
}

void turnRight() {
  setMotorSpeed(SPEED, SPEED, SPEED, SPEED);
  M1.run(FORWARD);
  M2.run(FORWARD);
  M3.run(BACKWARD);
  M4.run(BACKWARD);
}

// Drift turn (smooth arc)
void driftLeft() {
  setMotorSpeed(DRIFT_SPEED, DRIFT_SPEED, SPEED, SPEED); // Left slow, right fast
  M1.run(FORWARD);
  M2.run(FORWARD);
  M3.run(FORWARD);
  M4.run(FORWARD);
}

void driftRight() {
  setMotorSpeed(SPEED, SPEED, DRIFT_SPEED, DRIFT_SPEED); // Right slow, left fast
  M1.run(FORWARD);
  M2.run(FORWARD);
  M3.run(FORWARD);
  M4.run(FORWARD);
}

void Stop() {
  M1.run(RELEASE);
  M2.run(RELEASE);
  M3.run(RELEASE);
  M4.run(RELEASE);
}

// ------------------ Ultrasonic & Servo ------------------
int getDistance() {
  digitalWrite(TRIG, LOW);
  delayMicroseconds(2);
  digitalWrite(TRIG, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG, LOW);

  long duration = pulseIn(ECHO, HIGH, 20000L); // timeout 20ms
  int cm = duration / 29 / 2;
  if (cm == 0) cm = 200; // No echo = very far
  return cm;
}

int lookLeft() {
  servo.write(30);
  delay(400);
  return getDistance();
}

int lookRight() {
  servo.write(150);
  delay(400);
  return getDistance();
}

// ------------------ Utility ------------------
void setMotorSpeed(int s1, int s2, int s3, int s4) {
  M1.setSpeed(s1);
  M2.setSpeed(s2);
  M3.setSpeed(s3);
  M4.setSpeed(s4);
}

// ------------------ Startup Servo Animation ------------------
void startSequence() {
  delay(2000); // Wait before starting
  for (int i = 0; i < 2; i++) {
    servo.write(CENTER);
    delay(200);
    servo.write(40);
    delay(200);
    servo.write(140);
    delay(200);
    servo.write(CENTER);
    delay(200);
  }
}
