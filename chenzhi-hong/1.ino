
#include <OneWire.h>
#include <DallasTemperature.h>
#include <Adafruit_NeoPixel.h>


#define TEMP_PIN 9
#define LED_PIN 6

#define LED_COUNT 30


#define TEMP_OFF 35.0
#define TEMP_YELLOW 37.0
#define TEMP_RED 40.0


#define BRIGHTNESS 150

#define FADE_STEP 2
#define BLINK_INTERVAL 500

#define TEMP_INTERVAL 500

OneWire oneWire(TEMP_PIN);
DallasTemperature sensors(&oneWire);

Adafruit_NeoPixel strip(
  LED_COUNT,
  LED_PIN,
  NEO_GRB + NEO_KHZ800
);

float temperature = 0;

int currentR = 0;
int currentG = 0;
int currentB = 0;

int targetR = 0;
int targetG = 0;
int targetB = 0;

bool blinkState = true;

unsigned long lastBlinkTime = 0;
unsigned long lastTempTime = 0;
unsigned long lastFadeTime = 0;

void setup() {

  Serial.begin(9600);

  sensors.begin();

  strip.begin();
  strip.setBrightness(BRIGHTNESS);
  strip.show();

  Serial.println("DS18B20 RGB Temperature Control");
}

void readTemperature() {

  sensors.requestTemperatures();

  float t = sensors.getTempCByIndex(0);

  if (t == DEVICE_DISCONNECTED_C || t < -55 || t > 125) {
    Serial.println("DS18B20 Error!");
    return;
  }

  temperature = t;

  Serial.print("Temperature: ");
  Serial.print(temperature);
  Serial.println(" C");

  if (temperature < TEMP_OFF) {
    targetR = 0;
    targetG = 0;
    targetB = 0;

  }

  else if (temperature < TEMP_YELLOW) {
    targetR = 255;
    targetG = 180;
    targetB = 0;

  }

  else if (temperature <= TEMP_RED) {
    targetR = 255;
    targetG = 0;
    targetB = 0;

  }

  else {
    targetR = 255;
    targetG = 0;
    targetB = 0;

  }
}

void updateFade() {

  unsigned long now = millis();

  if (now - lastFadeTime < 10) {
    return;
  }

  lastFadeTime = now;

  // R 通道
  if (currentR < targetR) {
    currentR += FADE_STEP;
    if (currentR > targetR) currentR = targetR;
  }
  else if (currentR > targetR) {
    currentR -= FADE_STEP;
    if (currentR < targetR) currentR = targetR;
  }

  // G 通道
  if (currentG < targetG) {
    currentG += FADE_STEP;
    if (currentG > targetG) currentG = targetG;
  }
  else if (currentG > targetG) {
    currentG -= FADE_STEP;
    if (currentG < targetG) currentG = targetG;
  }

  // B 通道
  if (currentB < targetB) {
    currentB += FADE_STEP;
    if (currentB > targetB) currentB = targetB;
  }
  else if (currentB > targetB) {
    currentB -= FADE_STEP;
    if (currentB < targetB) currentB = targetB;
  }
}

void updateBlink() {

  unsigned long now = millis();

  if (now - lastBlinkTime >= BLINK_INTERVAL) {

    lastBlinkTime = now;

    blinkState = !blinkState;
  }
}
void updateLED() {
  if (temperature > TEMP_RED) {

    updateBlink();

  } else {

    blinkState = true;
  }

  int r = currentR;
  int g = currentG;
  int b = currentB;
  if (!blinkState && temperature > TEMP_RED) {

    r = 0;
    g = 0;
    b = 0;
  }

  for (int i = 0; i < LED_COUNT; i++) {

    strip.setPixelColor(i, strip.Color(r, g, b));

  }

  strip.show();
}

void loop() {

  unsigned long now = millis();
  if (now - lastTempTime >= TEMP_INTERVAL) {

    lastTempTime = now;

    readTemperature();
  }

  updateFade();

  updateLED();
}
