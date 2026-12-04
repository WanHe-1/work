
#include <OneWire.h>
#include <DallasTemperature.h>

#define UV_PIN A0
#define TEMP_PIN 9
#define CONTROL_PIN 8

OneWire oneWire(TEMP_PIN);
DallasTemperature sensors(&oneWire);

unsigned long lastReadTime = 0;
const unsigned long READ_INTERVAL = 1000;

void setup()
{
  Serial.begin(9600);

  sensors.begin();

  pinMode(CONTROL_PIN, OUTPUT);
  digitalWrite(CONTROL_PIN, LOW);
}

void loop()
{
  if (millis() - lastReadTime >= READ_INTERVAL)
  {
    lastReadTime = millis();

    int sensorValue = analogRead(UV_PIN);

    sensors.requestTemperatures();

    float temperature = sensors.getTempCByIndex(0);

    if (temperature >= 12.0 && temperature <= 18.0)
    {
      digitalWrite(CONTROL_PIN, HIGH);
    }
    else
    {
      digitalWrite(CONTROL_PIN, LOW);
    }


    Serial.print("UV:");
    Serial.print(sensorValue);

    Serial.print("\tTemperature:");
    Serial.println(temperature, 2);
  }
}
