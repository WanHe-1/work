
#define TRIG_PIN 7
#define ECHO_PIN 8

#define ENA_PIN 9
#define IN1_PIN 4
#define IN2_PIN 5

#define ENB_PIN 10
#define IN3_PIN 6
#define IN4_PIN 11

const float DETECT_DISTANCE = 80.0;

const unsigned long FADE_TIME = 2000;     
const unsigned long HOLD_TIME = 30000;     

int currentBrightness = 0;
int targetBrightness = 0;

unsigned long lastFadeTime = 0;
unsigned long lastMeasureTime = 0;
unsigned long holdStartTime = 0;

bool lightActive = false;

float getDistance() {

  digitalWrite(TRIG_PIN, LOW);
  delayMicroseconds(2);

  digitalWrite(TRIG_PIN, HIGH);
  delayMicroseconds(10);
  digitalWrite(TRIG_PIN, LOW);

  unsigned long duration = pulseIn(ECHO_PIN, HIGH, 30000);

  if (duration == 0) {
    return -1;
  }

  return duration * 0.0343 / 2.0;
}

void setBrightness(int brightness) {

  analogWrite(ENA_PIN, brightness);
  analogWrite(ENB_PIN, brightness);

}

void setup() {

  Serial.begin(9600);

  pinMode(TRIG_PIN, OUTPUT);
  pinMode(ECHO_PIN, INPUT);

  pinMode(ENA_PIN, OUTPUT);
  pinMode(IN1_PIN, OUTPUT);
  pinMode(IN2_PIN, OUTPUT);

  pinMode(ENB_PIN, OUTPUT);
  pinMode(IN3_PIN, OUTPUT);
  pinMode(IN4_PIN, OUTPUT);

  // A通道
  digitalWrite(IN1_PIN, HIGH);
  digitalWrite(IN2_PIN, LOW);

  // B通道
  digitalWrite(IN3_PIN, HIGH);
  digitalWrite(IN4_PIN, LOW);

  setBrightness(0);
}

void loop() {

  unsigned long now = millis();

  if (now - lastMeasureTime >= 60) {

    lastMeasureTime = now;

    float distance = getDistance();

    if (distance > 0) {

      Serial.print("Distance: ");
      Serial.print(distance);
      Serial.println(" cm");

      if (distance <= DETECT_DISTANCE && !lightActive) {

        lightActive = true;

        holdStartTime = now;

        targetBrightness = 255;

        Serial.println("Object detected! Light ON");
      }
    }
  }

  // 保持常亮30秒
  if (lightActive && now - holdStartTime >= HOLD_TIME) {

    lightActive = false;

    targetBrightness = 0;

    Serial.println("30 seconds finished! Light OFF");
  }

  if (now - lastFadeTime >= 1000UL / 255) {

    lastFadeTime = now;

    if (currentBrightness < targetBrightness) {

      currentBrightness++;
    }
    else if (currentBrightness > targetBrightness) {

      currentBrightness--;
    }

    setBrightness(currentBrightness);
  }
}
