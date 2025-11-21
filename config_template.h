/*
 * Configuration Template
 * 
 * INSTRUCTIONS:
 * 1. Copy this file and save as: config.h
 * 2. Fill in your actual credentials below
 * 3. NEVER commit config.h to GitHub (it's in .gitignore)
 * 
 * IMPORTANT: Keep your API keys and passwords private!
 */

#ifndef CONFIG_H
#define CONFIG_H

// ==================== WiFi Configuration ====================
#define WIFI_SSID "Your_WiFi_Network_Name"
#define WIFI_PASSWORD "Your_WiFi_Password"

// ==================== OpenWeatherMap Configuration ====================
// Get your free API key from: https://openweathermap.org/api
#define OWM_API_KEY "your_openweathermap_api_key_here"
#define OWM_CITY "Bangalore"           // Your city name
#define OWM_COUNTRY "IN"                // Country code (ISO 3166)

// ==================== ThingSpeak Configuration ====================
// Get your free API key from: https://thingspeak.com/
#define THINGSPEAK_API_KEY "your_thingspeak_write_api_key_here"
#define THINGSPEAK_CHANNEL_ID 0         // Your ThingSpeak Channel ID

// ==================== Hardware Pin Configuration ====================
// Sensor Pins
#define DHTPIN D4                       // DHT11 data pin (GPIO2)
#define DHTTYPE DHT11                   // DHT sensor type
#define MQ135PIN A0                     // MQ135 analog pin

// I2C Configuration (default for ESP8266)
// SDA = D2 (GPIO4)
// SCL = D1 (GPIO5)

// OLED Display I2C Addresses
#define OLED_MAIN_ADDR 0x3C            // Main display I2C address
#define OLED_ICON_ADDR 0x3D            // Weather icon display I2C address
// Note: If you have only one display or both have same address (0x3C),
// you'll need to modify one display's address using its address jumper

// BMP280 I2C Address
#define BMP280_ADDR 0x76               // Some modules use 0x77

// ==================== Update Intervals (milliseconds) ====================
#define SENSOR_UPDATE_INTERVAL 2000           // 2 seconds - Local sensor readings
#define OWM_UPDATE_INTERVAL 600000            // 10 minutes - OpenWeatherMap API
#define THINGSPEAK_UPDATE_INTERVAL 60000      // 1 minute - ThingSpeak upload
                                              // Note: Free tier limit is 15 seconds
#define GRAPH_UPDATE_INTERVAL 10000           // 10 seconds - Temperature graph

// ==================== Display Configuration ====================
#define SCREEN_WIDTH 128
#define SCREEN_HEIGHT 64
#define OLED_RESET -1                  // Reset pin (not used with I2C)

#endif // CONFIG_H
