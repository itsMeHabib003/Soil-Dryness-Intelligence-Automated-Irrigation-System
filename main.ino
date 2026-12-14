// Pin Definitions
#define SOIL1_PIN A0
#define SOIL2_PIN A1
#define LDR_PIN 3
#define DHT_PIN 2
#define DHTTYPE DHT11
#define RELAY_VALVE1 8
#define RELAY_VALVE2 9

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>

LiquidCrystal_I2C lcd(0x3F, 16, 2);
DHT dht(DHT_PIN, DHTTYPE);

#define DRY_THRESHOLD 40
#define DRYING_RATE_THRESHOLD 5
#define PREDICT_INTERVAL 600000UL // 10 minutes
#define WATER_TIME_MS 6000UL // 6 seconds
#define SERIAL_INTERVAL 10000UL // 10 seconds

unsigned long lastPredictTime = 0;
unsigned long lastSerialTime = 0;
float prevMoisture1 = 0;
float prevMoisture2 = 0;
float moisture1 = 0;
float moisture2 = 0;
float temp = 0;
float hum = 0;
unsigned long relayStartTime1 = 0;
unsigned long relayStartTime2 = 0;
bool relay1Active = false;
bool relay2Active = false;

void setup() {
  Serial.begin(9600);
  Serial.println("System Starting...");

  pinMode(LDR_PIN, INPUT);
  pinMode(RELAY_VALVE1, OUTPUT);
  pinMode(RELAY_VALVE2, OUTPUT);

  digitalWrite(RELAY_VALVE1, HIGH);
  digitalWrite(RELAY_VALVE2, HIGH);

  dht.begin();
  lcd.init();
  lcd.backlight();
  lcd.clear();
  lcd.setCursor(0,0);
  lcd.print("Irrigation Sys");
  lcd.setCursor(0,1);
  lcd.print("Ready");

  delay(2000);

  prevMoisture1 = readSoil(SOIL1_PIN);
  prevMoisture2 = readSoil(SOIL2_PIN);
  Serial.println("Initial moisture recorded.");
}

void loop() {
  unsigned long now = millis();

  // Read sensors
  moisture1 = readSoil(SOIL1_PIN);
  moisture2 = readSoil(SOIL2_PIN);
  temp = dht.readTemperature();
  hum = dht.readHumidity();

  // Serial display every 10 sec
  if (now - lastSerialTime >= SERIAL_INTERVAL) {
    lastSerialTime = now;
    Serial.println("---------------------");
    Serial.print("Temperature: "); Serial.print(temp); Serial.println(" C");
    Serial.print("Humidity: "); Serial.print(hum); Serial.println(" %");
    Serial.print("Tub 1 Moisture: "); Serial.print(moisture1);
    Serial.print(" Tub 2 Moisture: "); Serial.println(moisture2);
  }

  // Reactive Watering
  if (moisture1 < DRY_THRESHOLD && !relay1Active) {
    digitalWrite(RELAY_VALVE1, LOW);
    relayStartTime1 = now;
    relay1Active = true;
    Serial.println("Reactive: Water Tub 1");
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Water Tub 1");
  }

  if (moisture2 < DRY_THRESHOLD && !relay2Active) {
    digitalWrite(RELAY_VALVE2, LOW);
    relayStartTime2 = now;
    relay2Active = true;
    Serial.println("Reactive: Water Tub 2");
    lcd.clear();
    lcd.setCursor(0,0);
    lcd.print("Water Tub 2");
  }

  // Proactive Watering
  if (now - lastPredictTime >= PREDICT_INTERVAL) {
    lastPredictTime = now;
    float newMoist1 = readSoil(SOIL1_PIN);
    float newMoist2 = readSoil(SOIL2_PIN);

    float rate1 = prevMoisture1 - newMoist1;
    float rate2 = prevMoisture2 - newMoist2;

    Serial.println("--- Proactive check ---");

    if (rate1 > DRYING_RATE_THRESHOLD && !relay1Active) {
      digitalWrite(RELAY_VALVE1, LOW);
      relayStartTime1 = now;
      relay1Active = true;
      Serial.println("Predictive: Water Tub 1");
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Water Tub 1");
    }

    if (rate2 > DRYING_RATE_THRESHOLD && !relay2Active) {
      digitalWrite(RELAY_VALVE2, LOW);
      relayStartTime2 = now;
      relay2Active = true;
      Serial.println("Predictive: Water Tub 2");
      lcd.clear();
      lcd.setCursor(0,0);
      lcd.print("Water Tub 2");
    }

    prevMoisture1 = newMoist1;
    prevMoisture2 = newMoist2;
  }

  // Turn off relays after water time
  if (relay1Active && now - relayStartTime1 >= WATER_TIME_MS) {
    digitalWrite(RELAY_VALVE1, HIGH);
    relay1Active = false;
    Serial.println("Tub 1 Done");
    lcd.setCursor(0,1);
    lcd.print("Done");
  }

  if (relay2Active && now - relayStartTime2 >= WATER_TIME_MS) {
    digitalWrite(RELAY_VALVE2, HIGH);
    relay2Active = false;
    Serial.println("Tub 2 Done");
    lcd.setCursor(0,1);
    lcd.print("Done");
  }

  delay(50); // Small delay to reduce CPU usage
}

// Function to read soil moisture
float readSoil(int pin) {
  int raw = analogRead(pin);
  if (raw < 10) raw = 10;
  if (raw > 1010) raw = 1010;
  float percent = map(raw, 1023, 0, 0, 100);
  return percent;
}