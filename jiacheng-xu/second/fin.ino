
#include <Servo.h>

const int hallPin1 = A0;
const int hallPin2 = A1;
const int hallPin3 = A2;

const int servoPin = 9;

Servo myServo;

const int threshold = 500;

const int initialAngle = 0;
const int triggerAngle = 20;

int angleNow = 0;

void setup() {
  Serial.begin(9600);

  pinMode(hallPin1, INPUT);
  pinMode(hallPin2, INPUT);
  pinMode(hallPin3, INPUT);

  myServo.attach(servoPin);

  myServo.write(initialAngle);
  angleNow = initialAngle;

  delay(500);

  Serial.println("System Ready");
}

void loop() {

  int sensor1 = analogRead(hallPin1);
  int sensor2 = analogRead(hallPin2);
  int sensor3 = analogRead(hallPin3);

  bool detected = (
    sensor1 < threshold ||
    sensor2 < threshold ||
    sensor3 < threshold
  );

  if (detected) {

    if (angleNow != triggerAngle) {
      myServo.write(triggerAngle);
      angleNow = triggerAngle;
      Serial.println("Detected! Servo -> 20");
    }

  } else {

    if (angleNow != initialAngle) {
      myServo.write(initialAngle);
      angleNow = initialAngle;
      Serial.println("Nothing detected. Servo -> 0");
    }

  }

  Serial.print("Hall 1: ");
  Serial.print(sensor1);

  Serial.print(" | Hall 2: ");
  Serial.print(sensor2);

  Serial.print(" | Hall 3: ");
  Serial.print(sensor3);

  Serial.print(" | Servo: ");
  Serial.println(angleNow);

  delay(100);
}
