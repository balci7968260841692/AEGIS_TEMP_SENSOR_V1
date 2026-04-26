##include <DHT.h>
#include <EEPROM.h>

#define DHT_PIN 2        // Digital pin 2
#define DHT_TYPE DHT11   // DHT11 sensor type

DHT dht(DHT_PIN, DHT_TYPE);

const int MAX_DATA = 25;
const int DATA_START_ADDR = 0;

struct DataPoint {
  unsigned long timestamp;
  float temperature;
  float humidity;  // Added humidity since DHT11 provides it
};

int currentIndex = 0;
bool bufferFull = false;
unsigned long lastReading = 0;
const unsigned long interval = 60000;

void setup() {
  Serial.begin(9600);
  dht.begin();
  Serial.println("DHT11 sensor with EEPROM storage");
  Serial.println("Commands: 'd' = dump data, 'c' = clear data");
  
  EEPROM.get(1000, currentIndex);
  EEPROM.get(1004, bufferFull);
  
  if (currentIndex < 0 || currentIndex >= MAX_DATA) {
    currentIndex = 0;
    bufferFull = false;
  }
}

void loop() {
  if (Serial.available()) {
    while (Serial.available()) {
      char c = Serial.read();
      if (c == 'd') {
        dumpData();
        break;
      } else if (c == 'c') {
        clearData();
        break;
      }
    }
  }
  
  if (millis() - lastReading >= interval) {
    float temperatureC = dht.readTemperature();
    float humidity = dht.readHumidity();
    
    if (!isnan(temperatureC) && !isnan(humidity)) {
      DataPoint newData = {millis(), temperatureC, humidity};
      
      int addr = DATA_START_ADDR + (currentIndex * sizeof(DataPoint));
      EEPROM.put(addr, newData);
      
      currentIndex++;
      if (currentIndex >= MAX_DATA) {
        currentIndex = 0;
        bufferFull = true;
      }
      
      EEPROM.put(1000, currentIndex);
      EEPROM.put(1004, bufferFull);
    }
    
    lastReading = millis();
  }
}

void dumpData() {
  Serial.println("Time(ms), Temperature(C), Humidity(%)");
  int count = bufferFull ? MAX_DATA : currentIndex;
  
  for (int i = 0; i < count; i++) {
    DataPoint reading;
    int addr = DATA_START_ADDR + (i * sizeof(DataPoint));
    EEPROM.get(addr, reading);
    
    Serial.print(reading.timestamp);
    Serial.print(", ");
    Serial.print(reading.temperature);
    Serial.print(", ");
    Serial.println(reading.humidity);
  }
  Serial.println("END");
}

void clearData() {
  currentIndex = 0;
  bufferFull = false;
  EEPROM.put(1000, currentIndex);
  EEPROM.put(1004, bufferFull);
  Serial.println("Data cleared!");
}
