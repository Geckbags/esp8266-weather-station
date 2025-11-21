/*
 * ESP8266 Weather Station with Dual OLED Displays
 * 
 * Hardware:
 * - NodeMCU ESP8266
 * - DHT11 Temperature & Humidity Sensor
 * - MQ135 Air Quality Sensor
 * - BMP280 Pressure Sensor
 * - 2x SSD1306 OLED Displays (128x64)
 * 
 * Features:
 * - Local sensor readings
 * - OpenWeatherMap API integration
 * - ThingSpeak data logging
 * - Dual display: Main data + Weather icon
 * - Temperature/Humidity graph
 */

#include <ESP8266WiFi.h>
#include <ESP8266HTTPClient.h>
#include <WiFiClient.h>
#include <Wire.h>
#include <Adafruit_GFX.h>
#include <Adafruit_SSD1306.h>
#include <DHT.h>
#include <Adafruit_BMP280.h>
#include <ArduinoJson.h>

// ==================== CONFIGURATION ====================
// WiFi Configuration
const char* WIFI_SSID = "YOUR_WIFI_SSID";
const char* WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// OpenWeatherMap Configuration
const char* OWM_API_KEY = "YOUR_OWM_API_KEY";
const char* OWM_CITY = "Bangalore";
const char* OWM_COUNTRY = "IN"; // e.g., "IN", "US"

// ThingSpeak Configuration
const char* THINGSPEAK_API_KEY = "YOUR_THINGSPEAK_WRITE_API_KEY";
const unsigned long THINGSPEAK_CHANNEL_ID = 0; // Your channel ID

// Pin Definitions
#define DHTPIN D4          // DHT11 data pin
#define DHTTYPE DHT11      // DHT sensor type
#define MQ135PIN A0        // MQ135 analog pin

// OLED Display Configuration
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1

// I2C Addresses for displays
#define OLED_MAIN_ADDR 0x3C    // Main display address
#define WINSTAR_ADDR 0x3D      // WinStar dual-color weather prediction display

// Update Intervals (milliseconds)
#define SENSOR_UPDATE_INTERVAL 2000      // 2 seconds
#define OWM_UPDATE_INTERVAL 600000       // 10 minutes
#define THINGSPEAK_UPDATE_INTERVAL 60000 // 1 minute (free tier limit: 15 sec)
#define GRAPH_UPDATE_INTERVAL 10000      // 10 seconds

// Safety Thresholds (tune for your environment)
#define TEMP_HIGH_C 35.0
#define TEMP_LOW_C 10.0
#define HUMIDITY_HIGH 80.0
#define HUMIDITY_LOW 20.0
#define PRESSURE_HIGH 1030.0
#define PRESSURE_LOW 990.0
#define AQ_RAW_HIGH 600

// ==================== GLOBAL OBJECTS ====================
DHT dht(DHTPIN, DHTTYPE);
Adafruit_BMP280 bmp;
Adafruit_SSD1306 displayMain(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);
Adafruit_SSD1306 displayWinStar(SCREEN_WIDTH, SCREEN_HEIGHT, &Wire, OLED_RESET);

WiFiClient wifiClient;

// WinStar dual-zone display configuration
// Top zone (yellow/amber) for status, Bottom zone (blue) for weather prediction
#define WINSTAR_ZONE1_HEIGHT 16  // Top zone (usually yellow/amber)
#define WINSTAR_ZONE2_START 16   // Bottom zone start (usually blue)

// ==================== SENSOR DATA STRUCTURES ====================
struct SensorData {
  float temperature;
  float humidity;
  float pressure;
  int airQuality;
  bool valid;
};

struct WeatherData {
  float temperature;
  float humidity;
  float pressure;
  String description;
  String icon;
  String main;
  bool valid;
};

// ==================== GLOBAL VARIABLES ====================
SensorData localData = {0, 0, 0, 0, false};
WeatherData owmData = {0, 0, 0, "", "", "", false};

unsigned long lastSensorUpdate = 0;
unsigned long lastOWMUpdate = 0;
unsigned long lastThingSpeakUpdate = 0;
unsigned long lastGraphUpdate = 0;

// Graph data (store last 64 readings for temperature)
float tempHistory[64];
int graphIndex = 0;
bool graphFull = false;

// WinStar display status
enum SystemStatus {
  STATUS_OK,
  STATUS_WARNING,
  STATUS_ERROR
};
SystemStatus currentStatus = STATUS_OK;

// ==================== SETUP ====================
void setup() {
  Serial.begin(115200);
  delay(100);
  
  Serial.println("\n\n=================================");
  Serial.println("ESP8266 Weather Station Starting");
  Serial.println("=================================\n");

  // Initialize sensors
  initSensors();
  
  // Initialize displays
  initDisplays();
  
  // Connect to WiFi
  connectWiFi();
  
  // Initialize graph history with invalid marker
  for (int i = 0; i < 64; i++) {
    tempHistory[i] = -999.0;  // Use -999 as "no data" marker
  }
  
  Serial.println("Setup complete!");
}

// ==================== MAIN LOOP ====================
void loop() {
  unsigned long currentMillis = millis();
  
  // Update local sensor readings
  if (currentMillis - lastSensorUpdate >= SENSOR_UPDATE_INTERVAL) {
    lastSensorUpdate = currentMillis;
    readSensors();
  }
  
  // Update OpenWeatherMap data
  if (currentMillis - lastOWMUpdate >= OWM_UPDATE_INTERVAL || lastOWMUpdate == 0) {
    lastOWMUpdate = currentMillis;
    fetchOpenWeatherMap();
  }
  
  // Upload to ThingSpeak
  if (currentMillis - lastThingSpeakUpdate >= THINGSPEAK_UPDATE_INTERVAL) {
    lastThingSpeakUpdate = currentMillis;
    uploadToThingSpeak();
  }
  
  // Update graph data
  if (currentMillis - lastGraphUpdate >= GRAPH_UPDATE_INTERVAL) {
    lastGraphUpdate = currentMillis;
    updateGraph();
  }
  
  // Update displays
  updateMainDisplay();
  updateWinStarDisplay();
  
  delay(100); // Small delay to prevent overwhelming the system
}

// ==================== INITIALIZATION FUNCTIONS ====================
void initSensors() {
  Serial.println("Initializing sensors...");
  
  // Initialize DHT11
  dht.begin();
  Serial.println("✓ DHT11 initialized");
  
  // Initialize BMP280
  if (!bmp.begin(0x76)) { // Try 0x76, some modules use 0x77
    Serial.println("✗ BMP280 not found! Check wiring.");
  } else {
    // Configure BMP280
    bmp.setSampling(Adafruit_BMP280::MODE_NORMAL,
                    Adafruit_BMP280::SAMPLING_X2,
                    Adafruit_BMP280::SAMPLING_X16,
                    Adafruit_BMP280::FILTER_X16,
                    Adafruit_BMP280::STANDBY_MS_500);
    Serial.println("✓ BMP280 initialized");
  }
  
  // Initialize MQ135
  pinMode(MQ135PIN, INPUT);
  Serial.println("✓ MQ135 initialized");
}

void initDisplays() {
  Serial.println("Initializing displays...");
  
  // Initialize main display
  if (!displayMain.begin(SSD1306_SWITCHCAPVCC, OLED_MAIN_ADDR)) {
    Serial.println("✗ Main OLED not found at 0x3C");
  } else {
    displayMain.clearDisplay();
    displayMain.setTextColor(SSD1306_WHITE);
    displayMain.display();
    Serial.println("✓ Main OLED initialized");
  }
  
  // Initialize WinStar dual-zone display (weather prediction)
  if (!displayWinStar.begin(SSD1306_SWITCHCAPVCC, WINSTAR_ADDR)) {
    Serial.println("✗ WinStar dual-zone OLED not found at 0x3D");
  } else {
    displayWinStar.clearDisplay();
    displayWinStar.setTextColor(SSD1306_WHITE);
    displayWinStar.display();
    Serial.println("✓ WinStar dual-zone OLED initialized");
  }
  
  // Show startup screen
  showStartupScreen();
}

void connectWiFi() {
  Serial.print("Connecting to WiFi: ");
  Serial.println(WIFI_SSID);
  
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  
  int attempts = 0;
  while (WiFi.status() != WL_CONNECTED && attempts < 30) {
    delay(500);
    Serial.print(".");
    attempts++;
  }
  
  if (WiFi.status() == WL_CONNECTED) {
    Serial.println("\n✓ WiFi connected!");
    Serial.print("IP Address: ");
    Serial.println(WiFi.localIP());
  } else {
    Serial.println("\n✗ WiFi connection failed!");
  }
}

// ==================== SENSOR READING FUNCTIONS ====================
void readSensors() {
  // Read DHT11
  float temp = dht.readTemperature();
  float hum = dht.readHumidity();
  
  // Read BMP280
  float pressure = bmp.readPressure() / 100.0F; // Convert to hPa
  
  // Read MQ135
  int airQuality = analogRead(MQ135PIN);
// DEBUG: Print raw ADC value
  Serial.print("Raw MQ135 ADC: ");
  Serial.println(airQuality);
  
  // Validate readings
  if (!isnan(temp) && !isnan(hum)) {
    localData.temperature = temp;
    localData.humidity = hum;
    localData.pressure = pressure;
    localData.airQuality = airQuality;
    localData.valid = true;
    
    Serial.printf("Local: T=%.1f°C H=%.1f%% P=%.1fhPa AQ=%d\n", 
                  temp, hum, pressure, airQuality);
  } else {
    localData.valid = false;
    Serial.println("✗ Sensor reading failed!");
  }
}

// ==================== OPENWEATHERMAP FUNCTIONS ====================
void fetchOpenWeatherMap() {
  if (WiFi.status() != WL_CONNECTED) {
    Serial.println("✗ WiFi not connected, skipping OWM update");
    return;
  }
  
  Serial.println("Fetching OpenWeatherMap data...");
  
  HTTPClient http;
  String url = "http://api.openweathermap.org/data/2.5/weather?q=" + 
               String(OWM_CITY) + "," + String(OWM_COUNTRY) + 
               "&appid=" + String(OWM_API_KEY) + "&units=metric";
  
  http.begin(wifiClient, url);
  int httpCode = http.GET();
  
  if (httpCode == HTTP_CODE_OK) {
    String payload = http.getString();
    parseOWMResponse(payload);
    Serial.println("✓ OWM data updated");
  } else {
    Serial.printf("✗ OWM request failed: %d\n", httpCode);
    owmData.valid = false;
  }
  
  http.end();
}

void parseOWMResponse(String json) {
  StaticJsonDocument<1024> doc;
  DeserializationError error = deserializeJson(doc, json);
  
  if (error) {
    Serial.println("✗ JSON parsing failed!");
    owmData.valid = false;
    return;
  }
  
  owmData.temperature = doc["main"]["temp"];
  owmData.humidity = doc["main"]["humidity"];
  owmData.pressure = doc["main"]["pressure"];
  owmData.description = doc["weather"][0]["description"].as<String>();
  owmData.icon = doc["weather"][0]["icon"].as<String>();
  owmData.main = doc["weather"][0]["main"].as<String>();
  owmData.valid = true;
  
  Serial.printf("OWM: T=%.1f°C H=%.1f%% P=%.1fhPa %s\n", 
                owmData.temperature, owmData.humidity, 
                owmData.pressure, owmData.description.c_str());
}

// ==================== THINGSPEAK FUNCTIONS ====================
void uploadToThingSpeak() {
  if (WiFi.status() != WL_CONNECTED || !localData.valid) {
    Serial.println("✗ Cannot upload to ThingSpeak");
    return;
  }
  
  Serial.println("Uploading to ThingSpeak...");
  
  HTTPClient http;
  String url = "http://api.thingspeak.com/update?api_key=" + 
               String(THINGSPEAK_API_KEY) +
               "&field1=" + String(localData.temperature) +
               "&field2=" + String(localData.humidity) +
               "&field3=" + String(localData.pressure) +
               "&field4=" + String(localData.airQuality);
  
  http.begin(wifiClient, url);
  int httpCode = http.GET();
  
  if (httpCode > 0) {
    String response = http.getString();
    if (response != "0") {
      Serial.println("✓ ThingSpeak upload successful");
    } else {
      Serial.println("✗ ThingSpeak upload failed");
    }
  }
  
  http.end();
}

// ==================== GRAPH FUNCTIONS ====================
void updateGraph() {
  if (localData.valid) {
    tempHistory[graphIndex] = localData.temperature;
    graphIndex = (graphIndex + 1) % 64;
    if (graphIndex == 0) graphFull = true;
  }
}

void drawGraph(Adafruit_SSD1306 &display, int x, int y, int w, int h) {
  // Count valid data points and find min/max
  float minTemp = 999, maxTemp = -999;
  int validCount = 0;
  
  for (int i = 0; i < 64; i++) {
    if (tempHistory[i] > -999) {  // Valid data point
      validCount++;
      if (tempHistory[i] < minTemp) minTemp = tempHistory[i];
      if (tempHistory[i] > maxTemp) maxTemp = tempHistory[i];
    }
  }
  
  // Draw border first
  display.drawRect(x, y, w, h, SSD1306_WHITE);
  
  // Need at least 2 points to draw a graph
  if (validCount < 2) {
    display.setCursor(x + 2, y + 3);
    display.setTextSize(1);
    display.print("No data");
    return;
  }
  
  float range = maxTemp - minTemp;
  if (range < 0.1) range = 1.0; // Avoid division by zero
  
  // Draw graph lines
  int pointsDrawn = 0;
  int lastValidIdx = -1;
  
  for (int i = 0; i < 64 && pointsDrawn < w - 2; i++) {
    int idx = (graphIndex - 64 + i + 64) % 64;
    
    if (tempHistory[idx] > -999) {  // Valid point
      int currentX = x + 1 + pointsDrawn;
      int currentY = y + h - 1 - (int)((tempHistory[idx] - minTemp) / range * (h - 2));
      
      // Draw line from previous valid point
      if (lastValidIdx >= 0) {
        int prevIdx = lastValidIdx;
        int prevX = x + 1 + (pointsDrawn - 1);
        int prevY = y + h - 1 - (int)((tempHistory[prevIdx] - minTemp) / range * (h - 2));
        display.drawLine(prevX, prevY, currentX, currentY, SSD1306_WHITE);
      }
      
      lastValidIdx = idx;
      pointsDrawn++;
    }
  }
}

// ==================== DISPLAY FUNCTIONS ====================
// Warning helpers
bool isTempUnsafe(float t) { return (t >= TEMP_HIGH_C || t <= TEMP_LOW_C); }
bool isHumUnsafe(float h) { return (h >= HUMIDITY_HIGH || h <= HUMIDITY_LOW); }
bool isPressureUnsafe(float p) { return (p >= PRESSURE_HIGH || p <= PRESSURE_LOW); }
bool isAirQualityUnsafe(int aq) { return (aq >= AQ_RAW_HIGH); }

// Small right-pointing warning triangle, vertically centered around y
void drawWarningTriangle(Adafruit_SSD1306 &display, int x, int yCenter) {
  int yTop = yCenter - 3;
  // Filled triangle
  display.fillTriangle(x, yTop, x + 6, yTop + 3, x, yTop + 6, SSD1306_WHITE);
  // Small "!" dot inside (clear pixel to make it visible)
  display.drawPixel(x + 2, yTop + 4, SSD1306_BLACK);
}
void showStartupScreen() {
  displayMain.clearDisplay();
  displayMain.setTextSize(2);
  displayMain.setCursor(10, 10);
  displayMain.println("Weather");
  displayMain.setCursor(10, 30);
  displayMain.println("Station");
  displayMain.setTextSize(1);
  displayMain.setCursor(25, 50);
  displayMain.println("Starting...");
  displayMain.display();
  
  displayWinStar.clearDisplay();
  displayWinStar.setTextSize(1);
  displayWinStar.setCursor(20, 28);
  displayWinStar.println("Initializing");
  displayWinStar.display();
  
  delay(2000);
}

void updateMainDisplay() {
  displayMain.clearDisplay();
  
  // Title
  displayMain.setTextSize(1);
  displayMain.setCursor(0, 0);
  displayMain.println("LOCAL     |   OWM");
  displayMain.drawLine(0, 9, 128, 9, SSD1306_WHITE);
  
  if (localData.valid) {
    // Temperature
    displayMain.setCursor(0, 12);
    displayMain.printf("%.1fC", localData.temperature);
    if (isTempUnsafe(localData.temperature)) {
      drawWarningTriangle(displayMain, 56, 12);
    }
    
    // Humidity
    displayMain.setCursor(0, 22);
    displayMain.printf("%.0f%%", localData.humidity);
    if (isHumUnsafe(localData.humidity)) {
      drawWarningTriangle(displayMain, 56, 22);
    }
    
    // Pressure
    displayMain.setCursor(0, 32);
    displayMain.printf("%.0fhPa", localData.pressure);
    if (isPressureUnsafe(localData.pressure)) {
      drawWarningTriangle(displayMain, 56, 32);
    }
    
    // Air Quality
    displayMain.setCursor(0, 42);
    displayMain.printf("AQ:%d", localData.airQuality);
    if (isAirQualityUnsafe(localData.airQuality)) {
      drawWarningTriangle(displayMain, 56, 42);
    }
  } else {
    displayMain.setCursor(0, 25);
    displayMain.println("No data");
  }
  
  // OWM data
  if (owmData.valid) {
    displayMain.setCursor(70, 12);
    displayMain.printf("%.1fC", owmData.temperature);
    
    displayMain.setCursor(70, 22);
    displayMain.printf("%.0f%%", owmData.humidity);
    
    displayMain.setCursor(70, 32);
    displayMain.printf("%.0fhPa", owmData.pressure);
  } else {
    displayMain.setCursor(70, 25);
    displayMain.println("---");
  }
  
  // Draw mini graph
  drawGraph(displayMain, 0, 52, 64, 12);
  
  // WiFi status
  displayMain.setCursor(68, 56);
  if (WiFi.status() == WL_CONNECTED) {
    displayMain.print("WiFi:OK");
  } else {
    displayMain.print("WiFi:--");
  }
  
  displayMain.display();
}

// ==================== ICON DRAWING FUNCTIONS ====================
void drawSunIcon(Adafruit_SSD1306 &display, int x, int y) {
  // Draw sun circle
  display.fillCircle(x, y, 8, SSD1306_WHITE);
  
  // Draw sun rays
  for (int i = 0; i < 8; i++) {
    float angle = i * PI / 4;
    int x1 = x + cos(angle) * 12;
    int y1 = y + sin(angle) * 12;
    int x2 = x + cos(angle) * 16;
    int y2 = y + sin(angle) * 16;
    display.drawLine(x1, y1, x2, y2, SSD1306_WHITE);
  }
}

void drawCloudIcon(Adafruit_SSD1306 &display, int x, int y) {
  // Draw cloud
  display.fillCircle(x - 6, y, 5, SSD1306_WHITE);
  display.fillCircle(x, y - 3, 6, SSD1306_WHITE);
  display.fillCircle(x + 6, y, 5, SSD1306_WHITE);
  display.fillRect(x - 11, y, 22, 5, SSD1306_WHITE);
}

void drawUmbrellaIcon(Adafruit_SSD1306 &display, int x, int y) {
  // Draw umbrella top
  display.drawLine(x, y + 10, x - 10, y, SSD1306_WHITE);
  display.drawLine(x, y + 10, x + 10, y, SSD1306_WHITE);
  display.drawLine(x - 10, y, x + 10, y, SSD1306_WHITE);
  display.fillTriangle(x, y + 10, x - 10, y, x + 10, y, SSD1306_WHITE);
  
  // Draw handle
  display.drawLine(x, y + 10, x, y + 18, SSD1306_WHITE);
  display.drawLine(x, y + 18, x + 3, y + 18, SSD1306_WHITE);
  
  // Draw rain drops
  display.drawLine(x - 8, y - 5, x - 8, y - 8, SSD1306_WHITE);
  display.drawLine(x, y - 5, x, y - 8, SSD1306_WHITE);
  display.drawLine(x + 8, y - 5, x + 8, y - 8, SSD1306_WHITE);
}

void drawSnowIcon(Adafruit_SSD1306 &display, int x, int y) {
  // Draw cloud
  drawCloudIcon(display, x, y - 5);
  
  // Draw snowflakes
  for (int i = 0; i < 3; i++) {
    int sx = x - 8 + i * 8;
    int sy = y + 8;
    display.drawPixel(sx, sy, SSD1306_WHITE);
    display.drawPixel(sx - 1, sy + 1, SSD1306_WHITE);
    display.drawPixel(sx + 1, sy + 1, SSD1306_WHITE);
    display.drawPixel(sx, sy + 2, SSD1306_WHITE);
  }
}

// ==================== WINSTAR DUAL-COLOR DISPLAY FUNCTIONS ====================
void updateWinStarDisplay() {
  displayWinStar.clearDisplay();
  
  // ===== TOP ZONE (Yellow/Amber) - Status Message =====
  displayWinStar.setTextSize(1);
  displayWinStar.setCursor(0, 4);
  displayWinStar.println("Today's Weather:");
  
  // Draw separator line between zones
  displayWinStar.drawLine(0, WINSTAR_ZONE1_HEIGHT - 1, 128, WINSTAR_ZONE1_HEIGHT - 1, SSD1306_WHITE);
  
  // ===== BOTTOM ZONE (Blue) - Weather Prediction =====
  if (owmData.valid) {
    // Determine weather icon and message
    String message = "";
    int iconX = 64;  // Center position for icon
    int iconY = WINSTAR_ZONE2_START + 15;
    
    if (owmData.main == "Rain" || owmData.main == "Drizzle" || owmData.main == "Thunderstorm") {
      drawUmbrellaIcon(displayWinStar, iconX, iconY);
      message = "Take Umbrella!";
    } 
    else if (owmData.main == "Clear") {
      drawSunIcon(displayWinStar, iconX, iconY);
      message = "Sunny Day!";
    }
    else if (owmData.main == "Clouds") {
      drawCloudIcon(displayWinStar, iconX, iconY);
      message = "Cloudy";
    }
    else if (owmData.main == "Snow") {
      drawSnowIcon(displayWinStar, iconX, iconY);
      message = "Snowy";
    }
    else {
      drawCloudIcon(displayWinStar, iconX, iconY);
      message = owmData.main;
    }
    
    // Display message at bottom of blue zone
    displayWinStar.setTextSize(1);
    int textWidth = message.length() * 6;
    int textX = (128 - textWidth) / 2;  // Center text
    displayWinStar.setCursor(textX, WINSTAR_ZONE2_START + 38);
    displayWinStar.println(message);
    
    // Update system status based on conditions
    SystemStatus status = STATUS_OK;
    if (WiFi.status() != WL_CONNECTED || !localData.valid) {
      status = STATUS_ERROR;
    } else if (!owmData.valid || localData.airQuality > 600) {
      status = STATUS_WARNING;
    }
    
    if (status != currentStatus) {
      currentStatus = status;
      Serial.print("System status changed: ");
      Serial.println(message);
    }
  } else {
    // No weather data available
    displayWinStar.setTextSize(1);
    displayWinStar.setCursor(20, WINSTAR_ZONE2_START + 15);
    displayWinStar.println("Updating...");
    displayWinStar.setCursor(10, WINSTAR_ZONE2_START + 28);
    displayWinStar.println("Fetching data");
  }
  
  displayWinStar.display();
}
