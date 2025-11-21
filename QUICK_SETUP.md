# Quick Setup Guide

## 🚀 Quick Start (5 Minutes)

### 1. Hardware Connections (2 min)
```
Connect to NodeMCU:
├─ DHT11: 3.3V, GND, Data→D4
├─ MQ135: 5V, GND, A0→A0
├─ BMP280: 3.3V, GND, SCL→D1, SDA→D2
├─ OLED #1: 3.3V, GND, SCL→D1, SDA→D2 (Addr: 0x3C)
└─ OLED #2: 3.3V, GND, SCL→D1, SDA→D2 (Addr: 0x3D)
```

### 2. Software Setup (3 min)

**Install Libraries in Arduino IDE:**
```
Sketch → Include Library → Manage Libraries
Search and install:
1. Adafruit GFX Library
2. Adafruit SSD1306
3. DHT sensor library
4. Adafruit BMP280
5. ArduinoJson (v6)
```

**Configure:**
```cpp
1. Copy config_template.h → config.h
2. Edit config.h:
   - WiFi SSID and password
   - OpenWeatherMap API key
   - ThingSpeak API key
   - Your city name
```

**Upload:**
```
1. Tools → Board → NodeMCU 1.0
2. Tools → Port → [Select your COM port]
3. Click Upload
```

---

## 📋 Pin Reference Card

| Component | Pin | NodeMCU | Notes |
|-----------|-----|---------|-------|
| DHT11 VCC | → | 3.3V | Temperature/Humidity |
| DHT11 DATA | → | D4 | GPIO2 |
| DHT11 GND | → | GND | |
| MQ135 VCC | → | 5V (VIN) | Air Quality |
| MQ135 AOUT | → | A0 | Analog reading |
| MQ135 GND | → | GND | |
| BMP280 VCC | → | 3.3V | Pressure |
| BMP280 SCL | → | D1 | GPIO5 (I2C) |
| BMP280 SDA | → | D2 | GPIO4 (I2C) |
| BMP280 GND | → | GND | |
| OLED-1 VCC | → | 3.3V | Main Display |
| OLED-1 SCL | → | D1 | I2C 0x3C |
| OLED-1 SDA | → | D2 | I2C |
| OLED-1 GND | → | GND | |
| OLED-2 VCC | → | 3.3V | Icon Display |
| OLED-2 SCL | → | D1 | I2C 0x3D |
| OLED-2 SDA | → | D2 | I2C |
| OLED-2 GND | → | GND | |

---

## 🔑 API Keys Needed

### OpenWeatherMap (Free)
1. Visit: https://openweathermap.org/api
2. Sign up → API Keys → Copy key
3. Paste in `config.h` → `OWM_API_KEY`

### ThingSpeak (Free)
1. Visit: https://thingspeak.com/
2. New Channel → Add 4 fields (Temp, Humidity, Pressure, AQ)
3. Copy Write API Key
4. Paste in `config.h` → `THINGSPEAK_API_KEY`

---

## 🧪 Testing Checklist

- [ ] All sensors powered (check with multimeter)
- [ ] I2C devices detected (run I2C scanner if issues)
- [ ] WiFi connects (check serial monitor)
- [ ] Sensors reading values (not NaN or 0)
- [ ] Main display shows data
- [ ] Icon display shows weather
- [ ] ThingSpeak receives data

---

## ⚡ Common Issues & Quick Fixes

| Problem | Solution |
|---------|----------|
| DHT11 shows NaN | Add 10kΩ resistor between DATA and VCC |
| BMP280 not found | Try address 0x77 instead of 0x76 in code |
| OLED not found | Check I2C address with scanner |
| Both OLEDs same address | Change one display's address jumper |
| WiFi won't connect | Check SSID/password, use 2.4GHz only |
| OWM error 401 | API key invalid or not activated |
| ThingSpeak fails | Wait 60s between uploads (free tier) |
| MQ135 constant value | Needs 24-48hr warm-up period |

---

## 📊 Expected Serial Output

```
✓ DHT11 initialized
✓ BMP280 initialized
✓ MQ135 initialized
✓ Main OLED initialized
✓ Icon OLED initialized
✓ WiFi connected!
IP Address: 192.168.1.xxx
Local: T=28.5°C H=65.0% P=1013.2hPa AQ=245
✓ OWM data updated
OWM: T=27.8°C H=68.0% P=1012.0hPa clear sky
✓ ThingSpeak upload successful
```

---

## 🎨 Display Layout

**Main Display:**
```
┌──────────────────────────┐
│ LOCAL     |   OWM        │
├──────────────────────────┤
│ 28.5°C       27.8°C      │
│ 65%          68%         │
│ 1013hPa      1012hPa     │
│ AQ:245       ---         │
│ [Graph~~~~~] WiFi:OK     │
└──────────────────────────┘
```

**Icon Display:**
```
┌──────────────────────────┐
│ Today's Weather:         │
│                          │
│       ☀️/☂️/☁️/❄️         │
│                          │
│   Sunny / Take Umbrella! │
└──────────────────────────┘
```

---

## 🔧 I2C Scanner Code

If displays aren't detected, run this to find I2C addresses:

```cpp
#include <Wire.h>

void setup() {
  Wire.begin();
  Serial.begin(115200);
  Serial.println("\nI2C Scanner");
}

void loop() {
  byte count = 0;
  for (byte i = 8; i < 120; i++) {
    Wire.beginTransmission(i);
    if (Wire.endTransmission() == 0) {
      Serial.print("Found: 0x");
      Serial.println(i, HEX);
      count++;
    }
  }
  if (count == 0) Serial.println("No devices found");
  delay(5000);
}
```

---

## 📱 Viewing ThingSpeak Data

1. Go to: https://thingspeak.com/channels/YOUR_CHANNEL_ID
2. View graphs:
   - Field 1: Temperature
   - Field 2: Humidity
   - Field 3: Pressure
   - Field 4: Air Quality
3. Export data or create custom visualizations

---

## 🔋 Power Supply

**Minimum Requirements:**
- 5V, 1A power supply
- USB power works fine
- Total draw: ~270-300mA

**For Battery Operation:**
- Use 3.7V 18650 Li-Ion battery
- Add TP4056 charging module
- Add MT3608 boost converter (3.7V→5V)
- Expected runtime: ~6-8 hours (2200mAh battery)

---

## 📏 Physical Dimensions

**Breadboard Layout Suggestion:**
```
Half-size breadboard (minimum):
- Left side: NodeMCU + sensors
- Right side: Both OLEDs stacked
- Bottom: Power rails

Full-size recommended for easier access
```

---

## 🌡️ Sensor Specifications

| Sensor | Range | Accuracy | Response Time |
|--------|-------|----------|---------------|
| DHT11 Temp | 0-50°C | ±2°C | 2s |
| DHT11 Humidity | 20-80% | ±5% | 2s |
| BMP280 Pressure | 300-1100hPa | ±1hPa | <1s |
| MQ135 AQ | 10-1000ppm | ±10% | 24-48hr warm-up |

---

## 📞 Support Resources

- **ESP8266 Forum**: https://www.esp8266.com/
- **Arduino Forum**: https://forum.arduino.cc/
- **Adafruit Learn**: https://learn.adafruit.com/
- **ThingSpeak Docs**: https://www.mathworks.com/help/thingspeak/

---

**Pro Tip**: Keep Serial Monitor open (115200 baud) during first run to diagnose any issues!
