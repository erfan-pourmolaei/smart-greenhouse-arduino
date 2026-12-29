/*
 * ============================================================
 *  Smart Greenhouse Controller - v1.0
 *  Arduino Uno R3
 * ============================================================
 *
 *  Description:
 *  Monitoring and automatic watering system for a greenhouse.
 *  Temperature, humidity, soil moisture, light level and air
 *  quality (approximate CO2 from MQ-135) are read every 2 seconds
 *  and shown on a 16x2 I2C LCD, a 128x64 SPI OLED and Serial Monitor.
 *  When soil moisture drops below 30%, the pump relay turns ON.
 *
 *  Hardware:
 *    - Arduino Uno R3
 *    - DHT11 sensor            (D2)
 *    - Soil moisture sensor    (A0)
 *    - LDR light sensor        (A1)
 *    - MQ-135 gas sensor       (A2)
 *    - 16x2 LCD with I2C       (address 0x27)
 *    - SSD1306 OLED 128x64 SPI (CS=D5, DC=D6, RST=D7, MOSI=D11, CLK=D13)
 *    - 1-channel relay         (D8, Active-Low) - water pump
 *
 *  Libraries required:
 *    - LiquidCrystal_I2C
 *    - DHT sensor library (Adafruit)
 *    - Adafruit GFX Library
 *    - Adafruit SSD1306
 *
 *  Author : Erfan Pourmolaei
 *  License: MIT
 * ============================================================
 */

#include <Wire.h>
#include <LiquidCrystal_I2C.h>
#include <DHT.h>
#include <SPI.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>

// --- Pin definitions ---
#define DHTPIN 2
#define DHTTYPE DHT11

#define SOIL_PIN A0
#define LDR_PIN  A1
#define MQ135_PIN A2

#define RELAY_PIN 8

// --- OLED SPI pins ---
#define OLED_MOSI   11
#define OLED_CLK    13
#define OLED_DC     6
#define OLED_CS     5
#define OLED_RESET  7

#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64

// Display and sensor objects
LiquidCrystal_I2C lcd(0x27, 16, 2);
DHT dht(DHTPIN, DHTTYPE);
Adafruit_SSD1306 display(SCREEN_WIDTH, SCREEN_HEIGHT, &SPI, OLED_DC, OLED_RESET, OLED_CS);

// Sensor data variables
float temperature = 0.0;
float humidity = 0.0;
int soilMoistureRaw = 0;
int soilPercent = 0;
int ldrRaw = 0;
int lightPercent = 0;
int mq135Raw = 0;
float co2Ppm = 0.0;

bool isPumpOn = false; // Pump relay state

unsigned long lastUpdate = 0;
const unsigned long interval = 2000; // Read sensors every 2 seconds

// --- Read all sensors ---
void readSensors() {
  float h = dht.readHumidity();
  float t = dht.readTemperature();
  
  if (!isnan(h) && !isnan(t)) {
    humidity = h;
    temperature = t;
  }

  // Soil moisture sensor
  soilMoistureRaw = analogRead(SOIL_PIN);
  soilPercent = map(soilMoistureRaw, 1023, 0, 0, 100);
  soilPercent = constrain(soilPercent, 0, 100);

  // LDR light sensor
  ldrRaw = analogRead(LDR_PIN);
  lightPercent = map(ldrRaw, 0, 1023, 0, 100);
  lightPercent = constrain(lightPercent, 0, 100);

  // MQ-135 gas sensor (approximate CO2 value)
  mq135Raw = analogRead(MQ135_PIN);
  co2Ppm = ((float)mq135Raw / 1024.0) * 1000.0; 
}

// --- Pump relay control (Active-Low logic) ---
void relay_act() {
  if (soilPercent < 30) {
    digitalWrite(RELAY_PIN, LOW);   // Turn relay ON
    isPumpOn = true;
  } else {
    digitalWrite(RELAY_PIN, HIGH);  // Turn relay OFF
    isPumpOn = false;
  }
}

// --- Update 16x2 I2C LCD ---
void update_lcd_i2c() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(F("T:"));
  lcd.print((int)temperature);
  lcd.print(F("C  H:"));
  lcd.print((int)humidity);
  lcd.print(F("%"));

  lcd.setCursor(0, 1);
  lcd.print(F("Soil:"));
  lcd.print(soilPercent);
  lcd.print(F("% L:"));
  lcd.print(lightPercent);
  lcd.print(F("%"));
}

// --- Update SPI OLED display ---
void update_lcd_Spi() {
  display.clearDisplay();
  display.setTextSize(1);
  display.setTextColor(SSD1306_WHITE);

  display.setCursor(0, 0);
  display.print(F("--- GREENHOUSE ---"));

  display.setCursor(0, 14);
  display.print(F("Temp: "));
  display.print(temperature, 1);
  display.print(F(" C"));

  display.setCursor(0, 26);
  display.print(F("Humidity: "));
  display.print(humidity, 1);
  display.print(F(" %"));

  display.setCursor(0, 38);
  display.print(F("Soil: "));
  display.print(soilPercent);
  display.print(F("%  Light: "));
  display.print(lightPercent);
  display.print(F("%"));

  display.setCursor(0, 50);
  display.print(F("CO2: ~"));
  display.print((int)co2Ppm);
  display.print(F(" ppm"));

  display.display();
}

void setup() {
  Serial.begin(9600);
  
  // Setup relay (Active-Low: HIGH = OFF)
  pinMode(RELAY_PIN, OUTPUT);
  digitalWrite(RELAY_PIN, HIGH);

  dht.begin();

  // Init 16x2 LCD
  lcd.init();
  lcd.backlight();
  lcd.setCursor(0, 0);
  lcd.print(F("System Init..."));

  // Init SPI OLED
  if (!display.begin(SSD1306_SWITCHCAPVCC)) {
    Serial.println(F("OLED fail"));
  } else {
    display.clearDisplay();
    display.display();
  }

  delay(1000);
}

void loop() {
  unsigned long currentMillis = millis();

  if (currentMillis - lastUpdate >= interval) {
    lastUpdate = currentMillis;

    readSensors();
    relay_act();
    update_lcd_i2c();
    update_lcd_Spi();

    // Serial Monitor output with pump status
    Serial.print(F("T: ")); Serial.print(temperature);
    Serial.print(F(" | H: ")); Serial.print(humidity);
    Serial.print(F(" | Soil: ")); Serial.print(soilPercent);
    Serial.print(F("% | Light: ")); Serial.print(lightPercent);
    Serial.print(F("% | CO2: ")); Serial.print(co2Ppm);
    Serial.print(F(" | Pump: "));
    if (isPumpOn) {
      Serial.println(F("[ ON ]"));
    } else {
      Serial.println(F("[ OFF ]"));
    }
  }
}
