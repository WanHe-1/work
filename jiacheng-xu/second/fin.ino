
#include <Servo.h>

const int hallPin1 = A0;
const int hallPin2 = A1;
const int hallPin3 = A2;

const int servoPin = 9;

Servo myServo;

const int CHANGE_THRESHOLD = 60;

const int initialAngle = 0;
const int stepAngle = 20;

const unsigned long MOVE_TIME = 2000;

int angleNow = 0;

int sensor1Last = 0;
int sensor2Last = 0;
int sensor3Last = 0;

bool triggered1 = false;
bool triggered2 = false;
bool triggered3 = false;

void moveServoSmooth(int targetAngle) {

  int startAngle = myServo.read();

  int distance = abs(targetAngle - startAngle);

  if (distance == 0) return;

  int direction = (targetAngle > startAngle) ? 1 : -1;

  unsigned long interval = MOVE_TIME / distance;

  for (int angle = startAngle; angle != targetAngle; angle += direction) {

    myServo.write(angle);

    delay(interval);
  }

  myServo.write(targetAngle);
}

void setup() {

  Serial.begin(9600);

  pinMode(hallPin1, INPUT);
  pinMode(hallPin2, INPUT);
  pinMode(hallPin3, INPUT);

  myServo.attach(servoPin);

  // 舵机初始化为 0°
  myServo.write(initialAngle);

  angleNow = initialAngle;

  delay(1000);

  // 获取传感器初始数值
  sensor1Last = analogRead(hallPin1);
  sensor2Last = analogRead(hallPin2);
  sensor3Last = analogRead(hallPin3);

  Serial.println("System Ready");
  Serial.println("Servo: 0 Degree");
}

void loop() {

  // 读取三个霍尔传感器
  int sensor1 = analogRead(hallPin1);
  int sensor2 = analogRead(hallPin2);
  int sensor3 = analogRead(hallPin3);

  // 计算数值变化
  int change1 = abs(sensor1 - sensor1Last);
  int change2 = abs(sensor2 - sensor2Last);
  int change3 = abs(sensor3 - sensor3Last);

  // 霍尔传感器1
  if (!triggered1 && change1 > CHANGE_THRESHOLD) {

    triggered1 = true;

    angleNow += stepAngle;

    moveServoSmooth(angleNow);

    Serial.println("Hall 1 Triggered!");
    Serial.print("Servo Angle: ");
    Serial.println(angleNow);
  }

  // 霍尔传感器2
  if (!triggered2 && change2 > CHANGE_THRESHOLD) {

    triggered2 = true;

    angleNow += stepAngle;

    moveServoSmooth(angleNow);

    Serial.println("Hall 2 Triggered!");
    Serial.print("Servo Angle: ");
    Serial.println(angleNow);
  }

  // 霍尔传感器3
  if (!triggered3 && change3 > CHANGE_THRESHOLD) {

    triggered3 = true;

    angleNow += stepAngle;

    moveServoSmooth(angleNow);

    Serial.println("Hall 3 Triggered!");
    Serial.print("Servo Angle: ");
    Serial.println(angleNow);
  }

  // 更新传感器数值
  sensor1Last = sensor1;
  sensor2Last = sensor2;
  sensor3Last = sensor3;

  // 串口输出
  Serial.print("H1: ");
  Serial.print(sensor1);

  Serial.print(" (");
  Serial.print(change1);
  Serial.print(")");

  Serial.print(" | H2: ");
  Serial.print(sensor2);

  Serial.print(" (");
  Serial.print(change2);
  Serial.print(")");

  Serial.print(" | H3: ");
  Serial.print(sensor3);

  Serial.print(" (");
  Serial.print(change3);
  Serial.print(")");

  Serial.print(" | Servo: ");
  Serial.println(angleNow);

  delay(100);
}
