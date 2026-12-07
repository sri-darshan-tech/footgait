const int sensorPin = A0;
int stepCount = 0;
int baseline = 0;
int threshold = 20;
unsigned long lastStepTime = 0;
const unsigned long debounceDelay = 250; // Prevents double-counting one press

void setup() {
  Serial.begin(9600);

  // Calibrate resting noise for 1 second
  long sum = 0;
  for (int i = 0; i < 100; i++) {
    sum += analogRead(sensorPin);
    delay(10);
  }
  baseline = sum / 100;
  threshold = baseline + 15;

  Serial.print("{\"status\":\"ready\",\"baseline\":");
  Serial.print(baseline);
  Serial.print(",\"threshold\":");
  Serial.print(threshold);
  Serial.println("}");
}

void loop() {
  int sensorValue = analogRead(sensorPin);

  if (sensorValue > threshold && (millis() - lastStepTime) > debounceDelay) {
    int peakValue = sensorValue;
    for (int i = 0; i < 10; i++) {
      int val = analogRead(sensorPin);
      if (val > peakValue) peakValue = val;
      delay(2);
    }

    stepCount++;
    lastStepTime = millis();
    float voltage = peakValue * (5.0 / 1023.0);

    Serial.print("{\"steps\":");
    Serial.print(stepCount);
    Serial.print(",\"voltage\":");
    Serial.print(voltage, 2);
    Serial.println("}");
  }
}