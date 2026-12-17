// Obstacle-avoiding car - Eldar Blazh, EE110
// The car drives forward. When something is closer than 25 cm,
// it brakes, looks left and right with the servo,
// and turns to the side with more space.

#include <AFMotor.h>
#include <Servo.h>

AF_DCMotor leftMotor(2);   // left wheel on M2
AF_DCMotor rightMotor(1);  // right wheel on M1
Servo head;                // servo that turns the sensor

int trigPin = A0;
int echoPin = A1;

int driveSpeed = 180;
int turnSpeed = 200;
int stopDistance = 25;   // cm
int clearDistance = 35;  // cm
int turnTime = 400;      // about 90 degrees
int backTime = 400;

bool motorsOn = true;    // false = test on the desk

// runs once when the car is turned on
void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  head.write(90);   // set angle first, or the servo jumps
  head.attach(10);
  delay(3000);      // time to put the car down
}

// runs again and again:
// if the way is clear, drive forward, if not, avoid()
void loop() {
  int distance = getDistance();

  if (distance > stopDistance) {
    forward();
    delay(30);
  } else {
    avoid();
  }
}

// sends a sound and measures how long the echo takes,
// then turns that time into cm
int getDistance() {
  digitalWrite(trigPin, LOW);
  delayMicroseconds(2);
  digitalWrite(trigPin, HIGH);
  delayMicroseconds(10);
  digitalWrite(trigPin, LOW);

  long duration = pulseIn(echoPin, HIGH, 30000);
  if (duration == 0) return 999;   // no echo, nothing in front
  return duration / 58;
}

// turns the head to an angle and measures the distance there
int lookAt(int angle) {
  head.write(angle);
  delay(350);
  return getDistance();
}

// runs when something is closer than 25 cm:
// brake, look left and right, then turn to the side with more space
void avoid() {
  stopCar();
  delay(150);

  int left = lookAt(175);
  int right = lookAt(5);
  head.write(90);
  delay(250);

  Serial.print("left: ");
  Serial.print(left);
  Serial.print("  right: ");
  Serial.println(right);

  if (left < clearDistance && right < clearDistance) {
    // dead end: back up and turn around
    backward();
    delay(backTime);
    stopCar();
    delay(100);
    if (left > right) turnLeft();
    else turnRight();
    delay(turnTime * 2);
  } else if (left > right) {
    turnLeft();
    delay(turnTime);
  } else {
    turnRight();
    delay(turnTime);
  }

  stopCar();
  delay(100);
}

// ---------- driving ----------
// the right motor is wired backwards,
// so it uses BACKWARD to go forward

// sets the speed of both wheels (0 if motorsOn is false)
void setSpeeds(int speed) {
  if (!motorsOn) speed = 0;
  leftMotor.setSpeed(speed);
  rightMotor.setSpeed(speed);
}

// both wheels forward
void forward() {
  setSpeeds(driveSpeed);
  leftMotor.run(FORWARD);
  rightMotor.run(BACKWARD);
}

// both wheels backward
void backward() {
  setSpeeds(driveSpeed);
  leftMotor.run(BACKWARD);
  rightMotor.run(FORWARD);
}

// turn left in place: left wheel back, right wheel forward
void turnLeft() {
  setSpeeds(turnSpeed);
  leftMotor.run(BACKWARD);
  rightMotor.run(BACKWARD);
}

// turn right in place: left wheel forward, right wheel back
void turnRight() {
  setSpeeds(turnSpeed);
  leftMotor.run(FORWARD);
  rightMotor.run(FORWARD);
}

// brakes so the wheels stop right away
void stopCar() {
  leftMotor.setSpeed(255);
  rightMotor.setSpeed(255);
  leftMotor.run(RELEASE);
  rightMotor.run(RELEASE);
}
