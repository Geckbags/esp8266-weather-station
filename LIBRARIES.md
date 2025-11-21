# Required Arduino Libraries

## Installation Instructions

Install these libraries through Arduino IDE:
**Sketch → Include Library → Manage Libraries**

## Core ESP8266 Libraries (Pre-installed)
- ESP8266WiFi
- ESP8266HTTPClient
- Wire (I2C)

## Libraries to Install

### 1. Adafruit GFX Library
- **Name**: Adafruit GFX Library
- **Author**: Adafruit
- **Version**: Latest
- **Purpose**: Graphics primitives for displays

### 2. Adafruit SSD1306
- **Name**: Adafruit SSD1306
- **Author**: Adafruit
- **Version**: Latest
- **Purpose**: OLED display driver
- **Dependencies**: Automatically installs Adafruit GFX Library

### 3. DHT sensor library
- **Name**: DHT sensor library
- **Author**: Adafruit
- **Version**: Latest
- **Purpose**: DHT11/DHT22 temperature & humidity sensor
- **Dependencies**: Automatically installs Adafruit Unified Sensor

### 4. Adafruit BMP280 Library
- **Name**: Adafruit BMP280 Library
- **Author**: Adafruit
- **Version**: Latest
- **Purpose**: BMP280 pressure sensor
- **Dependencies**: Automatically installs Adafruit Unified Sensor, Adafruit BusIO

### 5. ArduinoJson
- **Name**: ArduinoJson
- **Author**: Benoit Blanchon
- **Version**: 6.x (NOT 7.x)
- **Purpose**: JSON parsing for API responses

## Quick Install via Library Manager

1. Open Arduino IDE
2. Go to: **Sketch → Include Library → Manage Libraries**
3. Search for each library name above
4. Click **Install** for each
5. Install dependencies when prompted

## Manual Installation (Alternative)

If Library Manager doesn't work:

```bash
# Download from GitHub and place in Arduino/libraries/ folder

1. Adafruit GFX: https://github.com/adafruit/Adafruit-GFX-Library
2. Adafruit SSD1306: https://github.com/adafruit/Adafruit_SSD1306
3. DHT Sensor: https://github.com/adafruit/DHT-sensor-library
4. Adafruit BMP280: https://github.com/adafruit/Adafruit_BMP280_Library
5. ArduinoJson: https://github.com/bblanchon/ArduinoJson
```

## Verification

After installation, verify by checking:
**Sketch → Include Library** - All libraries should appear in the list

## Troubleshooting

**Library not found after installation:**
- Restart Arduino IDE
- Check Arduino/libraries/ folder
- Re-install the library

**Compilation errors:**
- Update all libraries to latest version
- Check for conflicting library versions
- Ensure ArduinoJson is version 6.x (not 7.x)

**Dependencies missing:**
- Library Manager usually auto-installs dependencies
- If not, manually install: Adafruit Unified Sensor, Adafruit BusIO
