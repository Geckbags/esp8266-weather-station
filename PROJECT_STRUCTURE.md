# Project Structure

```
IOT/
├── weather_station.ino          # Main Arduino sketch
├── config_template.h            # Configuration template (reference only)
├── README.md                    # Comprehensive documentation
├── QUICK_SETUP.md              # Quick start guide
├── LIBRARIES.md                # Library installation guide
├── LICENSE                     # MIT License
├── .gitignore                  # Git ignore rules
└── (config.h)                  # Your local config (NOT in git)
```

## Files Description

### Main Files

- **weather_station.ino**: Complete Arduino code with all functionality
  - Sensor reading (DHT11, BMP280, MQ135)
  - OpenWeatherMap API integration
  - ThingSpeak data logging
  - Dual OLED display management
  - Safety warnings with visual alerts
  - Temperature graphing

- **config_template.h**: Template for configuration
  - Shows required API keys and settings
  - Use as reference for setting up your credentials
  - NOT actively used by the code

### Documentation

- **README.md**: Complete project documentation
  - Hardware requirements and wiring
  - Software setup instructions
  - API configuration guide
  - Troubleshooting section

- **QUICK_SETUP.md**: Fast-track setup guide
  - 5-minute quick start
  - Pin reference card
  - Common issues and fixes

- **LIBRARIES.md**: Arduino library installation
  - Required libraries list
  - Installation instructions
  - Version requirements

### Configuration

⚠️ **IMPORTANT**: Never commit your actual credentials!

The project uses inline configuration in `weather_station.ino`. To use:

1. Open `weather_station.ino`
2. Edit lines 29-41 with your credentials
3. Upload to your NodeMCU

The `config.h` file (if you create one locally) is automatically ignored by git.

## Getting Started

1. Clone the repository
2. Install required Arduino libraries (see LIBRARIES.md)
3. Wire up your sensors (see README.md)
4. Configure credentials in `weather_station.ino`
5. Upload to NodeMCU
6. Monitor via Serial (115200 baud)

## Key Features Implementation

### Dual Display System
- **Main Display (0x3C)**: Local vs OWM comparison, graph, WiFi status
- **WinStar Display (0x3D)**: Weather prediction with dual-color zones
  - Yellow zone: Status header
  - Blue zone: Weather icon and message

### Safety Warnings
- Visual triangle indicators appear next to unsafe readings
- Configurable thresholds for all parameters
- Real-time monitoring

### Data Logging
- ThingSpeak integration with 4 fields:
  - Field 1: Temperature
  - Field 2: Humidity
  - Field 3: Pressure
  - Field 4: Air Quality
- Automatic uploads every 60 seconds

### Weather Prediction
- Fetches current weather from OpenWeatherMap
- Displays appropriate icons:
  - ☀️ Clear/Sunny
  - ☁️ Cloudy
  - ☂️ Rain/Drizzle/Thunderstorm
  - ❄️ Snow
- Helpful messages ("Take Umbrella!", "Sunny Day!")

## Customization

All thresholds and intervals are defined as constants at the top of the code:

```cpp
// Update Intervals
#define SENSOR_UPDATE_INTERVAL 2000      // 2 seconds
#define OWM_UPDATE_INTERVAL 600000       // 10 minutes
#define THINGSPEAK_UPDATE_INTERVAL 60000 // 1 minute

// Safety Thresholds
#define TEMP_HIGH_C 35.0
#define TEMP_LOW_C 10.0
#define HUMIDITY_HIGH 80.0
#define HUMIDITY_LOW 20.0
#define PRESSURE_HIGH 1030.0
#define PRESSURE_LOW 990.0
#define AQ_RAW_HIGH 600
```

Adjust these values to match your requirements.

## Contributing

Feel free to submit issues and pull requests!

## License

MIT License - see LICENSE file for details
