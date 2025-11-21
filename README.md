x1# ESP8266 Weather Station

A comprehensive IoT weather station using NodeMCU ESP8266 with dual OLED displays, multiple sensors, cloud integration, and safety warnings.

![License](https://img.shields.io/badge/license-MIT-blue.svg)
![Arduino](https://img.shields.io/badge/Arduino-Compatible-green.svg)
![ESP8266](https://img.shields.io/badge/Platform-ESP8266-orange.svg)

## Features

- **Local Sensor Monitoring**: DHT11 (Temperature & Humidity), BMP280 (Pressure), MQ135 (Air Quality)
- **Weather Comparison**: Compare local readings with OpenWeatherMap data
- **Dual Display System**:
  - Main Display: Real-time sensor data with OWM comparison and temperature graph
  - WinStar Dual-Color Display: Weather forecast with icons (umbrella, sun, clouds, snow) using physical color zones (yellow/blue)
- **Cloud Integration**: Automatic data logging to ThingSpeak
- **Visual Feedback**: 
  - Temperature history graph (last 64 readings)
  - Warning triangles for unsafe environmental conditions
- **Safety Monitoring**: Visual alerts when readings exceed safe thresholds

## Safety Features

The system includes configurable safety thresholds that display warning triangles (⚠) next to readings that exceed safe limits:

- **Temperature**: Alerts when < 10°C or > 35°C
- **Humidity**: Alerts when < 20% or > 80%
- **Pressure**: Alerts when < 990 hPa or > 1030 hPa
- **Air Quality**: Alerts when MQ135 raw reading > 600

Thresholds can be adjusted in the code to match your environment.

## Hardware Requirements

### Components
- **NodeMCU ESP8266** (1x)
- **DHT11** Temperature & Humidity Sensor (1x)
- **MQ135** Air Quality Sensor (1x)
- **BMP280** Barometric Pressure Sensor (1x)
- **SSD1306 OLED Display** 128x64 I2C (2x)
- Breadboard and jumper wires
- Power supply (5V via USB or external)

### Wiring Diagram

#### NodeMCU ESP8266 Pinout
```
          NodeMCU ESP8266
       ┌─────────────────┐
       │                 │
3.3V ──┤ 3V3         VIN ├── 5V (USB/External)
    ──┤ GND         GND ├── GND
    ──┤ RST          RST├──
    ──┤ EN          A0  ├── MQ135 Analog Out
    ──┤ D0          D1  ├── I2C SCL (All I2C devices)
    ──┤ D1 (SCL)    D2  ├── I2C SDA (All I2C devices)
    ──┤ D2 (SDA)    D3  ├──
    ──┤ D3          D4  ├── DHT11 Data
    ──┤ D4 (LED)    3V3 ├── 3.3V
    ──┤ 3V3         GND ├── GND
    ──┤ GND         D5  ├──
    ──┤ D5          D6  ├──
    ──┤ D6          D7  ├──
    ──┤ D7          D8  ├──
    ──┤ RX          TX  ├──
       └─────────────────┘
```

#### Detailed Connections

**DHT11 Sensor**
```
DHT11          NodeMCU
─────────────────────
VCC    ───────  3.3V
DATA   ───────  D4 (GPIO2)
GND    ───────  GND
```

**MQ135 Air Quality Sensor**
```
MQ135          NodeMCU
─────────────────────
VCC    ───────  5V (VIN)
GND    ───────  GND
AOUT   ───────  A0
```

**BMP280 Pressure Sensor**
```
BMP280         NodeMCU
─────────────────────
VCC    ───────  3.3V
GND    ───────  GND
SCL    ───────  D1 (GPIO5)
SDA    ───────  D2 (GPIO4)
```

**OLED Display #1 (Main Display - 0x3C)**
```
OLED           NodeMCU
─────────────────────
VCC    ───────  3.3V
GND    ───────  GND
SCL    ───────  D1 (GPIO5)
SDA    ───────  D2 (GPIO4)
```

**OLED Display #2 (Icon Display - 0x3D)**
```
OLED           NodeMCU
─────────────────────
VCC    ───────  3.3V
GND    ───────  GND
SCL    ───────  D1 (GPIO5)
SDA    ───────  D2 (GPIO4)
```

> **Note**: Both OLEDs share the same I2C bus but have different addresses (0x3C and 0x3D). If your displays have the same address, you'll need to change one using the address selection jumper on the back of the module.

#### Complete Wiring Summary
```
Power Rails:
- 3.3V: DHT11, BMP280, OLED #1, OLED #2
- 5V: MQ135
- GND: All sensors and displays

I2C Bus (Shared):
- SCL (D1): BMP280, OLED #1, OLED #2
- SDA (D2): BMP280, OLED #1, OLED #2

Digital/Analog:
- D4: DHT11 Data
- A0: MQ135 Analog Output
```

## Software Requirements

### Arduino IDE Setup

1. **Install Arduino IDE** (1.8.19 or later)
   - Download from: https://www.arduino.cc/en/software

2. **Add ESP8266 Board Support**
   - Go to: File → Preferences
   - Add to "Additional Board Manager URLs":
     ```
     http://arduino.esp8266.com/stable/package_esp8266com_index.json
     ```
   - Go to: Tools → Board → Boards Manager
   - Search for "esp8266" and install "ESP8266 by ESP8266 Community"

3. **Select Board**
   - Tools → Board → ESP8266 Boards → NodeMCU 1.0 (ESP-12E Module)
   - Tools → Upload Speed → 115200
   - Tools → CPU Frequency → 80 MHz
   - Tools → Flash Size → 4MB (FS:2MB OTA:~1019KB)

### Required Libraries

Install via Arduino IDE Library Manager (Sketch → Include Library → Manage Libraries):

1. **ESP8266WiFi** (Included with ESP8266 core)
2. **ESP8266HTTPClient** (Included with ESP8266 core)
3. **Adafruit GFX Library** (by Adafruit)
4. **Adafruit SSD1306** (by Adafruit)
5. **DHT sensor library** (by Adafruit)
6. **Adafruit BMP280 Library** (by Adafruit)
7. **ArduinoJson** (by Benoit Blanchon) - Version 6.x

#### Installation Commands
```
1. Open Arduino IDE
2. Sketch → Include Library → Manage Libraries
3. Search and install each library:
   - "Adafruit GFX Library"
   - "Adafruit SSD1306"
   - "DHT sensor library"
   - "Adafruit BMP280"
   - "ArduinoJson"
```

## Configuration

### 1. API Keys Setup

#### OpenWeatherMap API Key
1. Sign up at: https://openweathermap.org/api
2. Go to API Keys section
3. Generate a new API key (free tier allows 60 calls/minute)

#### ThingSpeak API Key
1. Sign up at: https://thingspeak.com/
2. Create a new channel
3. Add 4 fields:
   - Field 1: Temperature
   - Field 2: Humidity
   - Field 3: Pressure
   - Field 4: Air Quality
4. Copy the Write API Key

### 2. Configure the Code

**IMPORTANT: Do NOT commit your credentials to GitHub!**

The main sketch file `weather_station.ino` comes with placeholder credentials. You need to add your own:

1. Open `weather_station.ino` in Arduino IDE
2. Update the configuration section (lines 29-41) with your credentials:

   ```cpp
   // WiFi Configuration
   const char* WIFI_SSID = "Your_WiFi_Name";
   const char* WIFI_PASSWORD = "Your_WiFi_Password";
   
   // OpenWeatherMap Configuration
   const char* OWM_API_KEY = "your_openweathermap_api_key";
   const char* OWM_CITY = "Your_City";
   const char* OWM_COUNTRY = "US";  // Your country code
   
   // ThingSpeak Configuration
   const char* THINGSPEAK_API_KEY = "your_thingspeak_write_api_key";
   const unsigned long THINGSPEAK_CHANNEL_ID = 123456;  // Your channel ID
   ```

**Alternative:** You can also use `config_template.h` as a reference for creating a separate config file.

### 3. I2C Address Configuration

Check your OLED display addresses using I2C scanner. If both displays have address 0x3C:
- Look for a resistor or jumper on the back of one display
- Move the resistor/close the jumper to change address to 0x3D
- Or modify the code to use only one display

## Upload and Run

1. Connect NodeMCU to your computer via USB
2. Select the correct COM port in Tools → Port
3. Click Upload button
4. Open Serial Monitor (115200 baud) to see debug output

## Usage

### Display Information

**Main Display (Left/First OLED)**
```
┌─────────────────────────────┐
│ LOCAL     |   OWM           │
├─────────────────────────────┤
│ 28.5°C        27.8°C        │
│ 65%           68%            │
│ 1013hPa       1012hPa       │
│ AQ:245        ---           │
│ [Temperature Graph]  WiFi:OK│
└─────────────────────────────┘
```

**Icon Display (Right/Second OLED)**
```
┌─────────────────────────────┐
│ Today's Weather:            │
│                             │
│         [Icon]              │
│                             │
│    Take Umbrella! / Sunny!  │
└─────────────────────────────┘
```

### Weather Icons
- ☀️ **Sun**: Clear weather
- ☁️ **Cloud**: Cloudy conditions
- ☂️ **Umbrella**: Rain/Drizzle/Thunderstorm
- ❄️ **Snow**: Snowy conditions

## Troubleshooting

### Sensor Issues

**DHT11 reads NaN**
- Check wiring and power (3.3V)
- Add 10kΩ pull-up resistor between DATA and VCC
- Wait 2 seconds after power-on before first reading

**BMP280 not found**
- Try changing address from 0x76 to 0x77 in code
- Check I2C connections
- Use I2C scanner to find actual address

**MQ135 shows constant values**
- Sensor needs 24-48 hours warm-up time
- Check 5V power connection
- Values range from 0-1023

### Display Issues

**One or both OLEDs not detected**
- Run I2C scanner to find addresses
- Check SDA/SCL connections
- Verify both displays have different addresses
- Check 3.3V power supply

**Displays show garbage**
- Reset NodeMCU
- Check for loose connections
- Verify I2C pull-up resistors (usually built-in)

### Network Issues

**WiFi won't connect**
- Check SSID and password in config.h
- Ensure 2.4GHz WiFi (ESP8266 doesn't support 5GHz)
- Check WiFi signal strength

**OpenWeatherMap returns error**
- Verify API key is correct
- Check city name spelling
- Ensure API key is activated (may take a few minutes)
- Free tier: max 60 calls/minute

**ThingSpeak upload fails**
- Verify Write API Key
- Free tier: minimum 15-second interval between updates
- Check channel field configuration

## Code Structure

```
weather_station.ino
├── Configuration (WiFi, APIs, Pins)
├── Sensor Reading Functions
├── OpenWeatherMap Integration
├── ThingSpeak Upload
├── Display Management
│   ├── Main Display
│   ├── Icon Display
│   └── Weather Icons
└── Temperature Graph
```

## Customization

### Adjust Update Intervals
Edit in `config.h`:
```cpp
#define SENSOR_UPDATE_INTERVAL 2000      // Sensor reading frequency
#define OWM_UPDATE_INTERVAL 600000       // Weather API calls
#define THINGSPEAK_UPDATE_INTERVAL 60000 // Data logging
#define GRAPH_UPDATE_INTERVAL 10000      // Graph updates
```

### Change Display Layout
Modify functions in main sketch:
- `updateMainDisplay()` - Main screen layout
- `updateIconDisplay()` - Icon screen layout

### Add More Weather Icons
Add new icon drawing functions:
```cpp
void drawYourIcon(Adafruit_SSD1306 &display, int x, int y) {
  // Your drawing code
}
```

## Power Consumption

Typical power consumption:
- NodeMCU ESP8266: ~80mA (WiFi active)
- DHT11: 0.5-2.5mA
- BMP280: 0.002mA (sleep) - 1.6mA (active)
- MQ135: ~150mA (heating element)
- 2x OLED: ~40mA total

**Total: ~270-300mA @ 5V**

Recommendations:
- Use 5V 1A power supply minimum
- USB power from computer works fine
- For battery operation, use 3.7V Li-Ion with boost converter

## Serial Monitor Output

```
=================================
ESP8266 Weather Station Starting
=================================

Initializing sensors...
✓ DHT11 initialized
✓ BMP280 initialized
✓ MQ135 initialized
Initializing displays...
✓ Main OLED initialized
✓ Icon OLED initialized
Connecting to WiFi: YourNetwork
................
✓ WiFi connected!
IP Address: 192.168.1.100
Setup complete!

Local: T=28.5°C H=65.0% P=1013.2hPa AQ=245
Fetching OpenWeatherMap data...
✓ OWM data updated
OWM: T=27.8°C H=68.0% P=1012.0hPa light rain
Uploading to ThingSpeak...
✓ ThingSpeak upload successful
```

## Future Enhancements

Possible additions:
- [ ] Web server for remote monitoring
- [ ] Historical data storage on SD card
- [ ] Email/SMS alerts for extreme conditions
- [ ] Multiple location weather comparison
- [ ] Solar/battery power with sleep modes
- [ ] RGB LED status indicator
- [ ] Touch button controls
- [ ] Weather forecast (3-5 days)

## License

This project is open source. Feel free to modify and distribute.

## Support

For issues and questions:
1. Check troubleshooting section
2. Verify all wiring connections
3. Check serial monitor output
4. Test sensors individually

## Credits

Built using:
- Adafruit Libraries
- ESP8266 Arduino Core
- OpenWeatherMap API
- ThingSpeak IoT Platform

---

**Version**: 1.0  
**Last Updated**: November 2025  
**Author**: Weather Station Project
