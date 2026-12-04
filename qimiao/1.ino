const int outputPin = A0;
unsigned long startTime = 0;
const unsigned long duration = 20000; 
bool isRunning = false;
void setup() {
  Serial.begin(9600);

  pinMode(outputPin, OUTPUT);
  digitalWrite(outputPin, LOW);
}

void loop() {
  if (Serial.available() > 0) {

    char data = Serial.read();
    if (data == '1') {
      Serial.println("Yellow Plate");

      digitalWrite(outputPin, HIGH);
      startTime = millis();
      isRunning = true;
    }

    else if (data == '2') {
      Serial.println("Green Plate");

      digitalWrite(outputPin, HIGH);
      startTime = millis();
      isRunning = true;
    }
    else if (data == '3') {
      Serial.println("Blue Plate");

      digitalWrite(outputPin, HIGH);
      startTime = millis();
      isRunning = true;
    }
  }
  if (isRunning && millis() - startTime >= duration) {

    digitalWrite(outputPin, LOW);
    isRunning = false;

    Serial.println("Output LOW");
  }
}
