
#define PULSE_PIN 3

#define PIN_A 4
#define PIN_B 2

#define DETECT_THRESHOLD 800
#define DETECT_INTERVAL 3000
#define OUTPUT_DURATION 3000

#define PWM_VALUE 200

int currentValue = 0;
int previousValue = 0;

bool outputState = false;
bool detecting = true;
bool outputActive = false;

unsigned long lastTriggerTime = 0;
unsigned long outputStartTime = 0;
unsigned long lastSampleTime = 0;

void setup() {
  Serial.begin(115200);

  analogReadResolution(12);
  analogSetPinAttenuation(PULSE_PIN, ADC_11db);

  pinMode(PIN_A, OUTPUT);
  pinMode(PIN_B, OUTPUT);

  analogWriteResolution(PIN_A, 8);
  analogWriteResolution(PIN_B, 8);

  analogWrite(PIN_A, 0);
  analogWrite(PIN_B, 0);

  delay(500);

  previousValue = analogRead(PULSE_PIN);

  Serial.println("PulseSensor Control Start");
}

void loop() {

  unsigned long now = millis();

  if (outputActive) {

    if (now - outputStartTime >= OUTPUT_DURATION) {

      analogWrite(PIN_A, 0);
      analogWrite(PIN_B, 0);
      outputActive = false;
      detecting = false;
      lastTriggerTime = now;
      Serial.println("Output OFF");
    }
    return;
  }
  if (!detecting) {
    if (now - lastTriggerTime >= DETECT_INTERVAL) {
      detecting = true;
      previousValue = analogRead(PULSE_PIN);

      Serial.println("Detection Enabled");
    }
    return;
  }
  //5ms
  if (now - lastSampleTime >= 5) {

    lastSampleTime = now;

    currentValue = analogRead(PULSE_PIN);

    int difference = abs(currentValue - previousValue);

    Serial.print("Value:");
    Serial.print(currentValue);

    Serial.print("\tDifference:");
    Serial.println(difference);

    if (difference > DETECT_THRESHOLD) {
      outputState = !outputState;
      if (outputState) {

        analogWrite(PIN_A, PWM_VALUE);
        analogWrite(PIN_B, 0);
        Serial.println("GPIO4 PWM 200");

      } else {
        analogWrite(PIN_A, 0);
        analogWrite(PIN_B, PWM_VALUE);
        Serial.println("GPIO2 PWM 200");
      }
      outputActive = true;
      outputStartTime = now;
      Serial.println("Output ON - 4 Seconds");
    }
    previousValue = currentValue;
  }
}
