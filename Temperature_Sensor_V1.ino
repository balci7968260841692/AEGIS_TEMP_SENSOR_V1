#define MAX_DATA 200   // how many readings you store

float data[MAX_DATA];
int indexPos = 0;
bool bufferFull = false;

int sensorPin = A0;

void setup() {
  Serial.begin(9600);
}

void loop() {
  // Read sensor
  int reading = analogRead(sensorPin);

  // Convert to voltage
  float voltage = reading * (5.0 / 1023.0);

  // Convert to temperature (TMP36 style)
  float temperature = (voltage - 0.5) * 100;

  // Store in buffer
  data[indexPos] = temperature;
  indexPos++;

  if (indexPos >= MAX_DATA) {
    indexPos = 0;
    bufferFull = true;
  }

  delay(60000); // 1 reading per minute
}

// Run this manually to dump data
void serialEvent() {
  while (Serial.available()) {
    char c = Serial.read();

    if (c == 'd') {
      Serial.println("START");

      int count = bufferFull ? MAX_DATA : indexPos;

      for (int i = 0; i < count; i++) {
        Serial.println(data[i]);
      }

      Serial.println("END");
    }
  }
}