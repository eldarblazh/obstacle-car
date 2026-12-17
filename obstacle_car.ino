#include <AFMotor.h>
#include <Servo.h>

AF_DCMotor leftMotor(2);   // left wheel on M2
AF_DCMotor rightMotor(1);  // right wheel on M1
Servo head;

int trigPin = A0;
int echoPin = A1;

int driveSpeed = 180;
int turnSpeed = 200;
int stopDistance = 25;   // cm
int clearDistance = 35;  // cm
int turnTime = 400;      // about 90 degrees
int backTime = 400;

bool motorsOn = true;    // false = test on the desk

void setup() {
  Serial.begin(9600);
  pinMode(trigPin, OUTPUT);
  pinMode(echoPin, INPUT);
  head.write(90);   // set angle first, or the servo jumps
  head.attach(10);
  delay(3000);      // time to put the car down
}

void loop() {
  int distance = getDistance();

  if (distance > stopDistance) {
    forward();
    delay(30);
  } else {
    avoid();
  }
}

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

int lookAt(int angle) {
  head.write(angle);
  delay(350);
  return getDistance();
}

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

// the right motor is wired backwards,
// so it uses BACKWARD to go forward

void setSpeeds(int speed) {
  if (!motorsOn) speed = 0;
  leftMotor.setSpeed(speed);
  rightMotor.setSpeed(speed);
}

void forward() {
  setSpeeds(driveSpeed);
  leftMotor.run(FORWARD);
  rightMotor.run(BACKWARD);
}

void backward() {
  setSpeeds(driveSpeed);
  leftMotor.run(BACKWARD);
  rightMotor.run(FORWARD);
}

void turnLeft() {
  setSpeeds(turnSpeed);
  leftMotor.run(BACKWARD);
  rightMotor.run(BACKWARD);
}

void turnRight() {
  setSpeeds(turnSpeed);
  leftMotor.run(FORWARD);
  rightMotor.run(FORWARD);
}

void stopCar() {
  leftMotor.setSpeed(255);
  rightMotor.setSpeed(255);
  leftMotor.run(RELEASE);   // brake
  rightMotor.run(RELEASE);
}
