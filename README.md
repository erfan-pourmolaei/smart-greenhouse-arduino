# Smart Greenhouse Controller — v1.0

An automatic greenhouse monitoring and irrigation system built with Arduino Uno R3.

The system continuously reads air temperature and humidity, soil moisture, light intensity, and air quality (approximate CO₂ using the MQ-135 gas sensor). Data is displayed in real time on a 16×2 LCD and a 128×64 OLED display. When soil moisture drops below 30%, a relay automatically turns on the water pump.

## Features

- Real-time monitoring of temperature, humidity, soil moisture, and light level
- Automatic irrigation based on soil moisture threshold (30%)
- Dual displays: 16×2 LCD (I2C) and OLED SSD1306 (SPI)
- Non-blocking sensor polling every 2 seconds using `millis()`
- Serial Monitor output for debugging

## Hardware

| Component | Description |
|---|---|
| Microcontroller | Arduino Uno R3 |
| Temperature / Humidity Sensor | DHT11 (Digital Pin 2) |
| Soil Moisture Sensor | Analog Pin A0 |
| Light Sensor | LDR (Analog Pin A1) |
| Gas Sensor | MQ-135 (Analog Pin A2) |
| Display | 16×2 LCD with I2C module (Address `0x27`) |
| Display | OLED SSD1306, 128×64, SPI interface |
| Relay | 1-channel, Active-Low (Pin 8) — controls the water pump |

## Wiring

| Arduino Pin | Connection |
|---|---|
| D2 | DHT11 data pin |
| A0 | Soil moisture sensor |
| A1 | LDR |
| A2 | MQ-135 |
| D8 | Relay module (pump control, Active-Low) |
| D5 / D6 / D7 | OLED CS / DC / RESET |
| D11 / D13 | OLED MOSI / CLK (hardware SPI) |
| SDA / SCL | LCD I2C bus |

## Required Libraries

- `LiquidCrystal_I2C`
- `DHT sensor library` by Adafruit
- `Adafruit GFX Library`
- `Adafruit SSD1306`

## How It Works

Every 2 seconds, all sensors are read:

- If `soil moisture < 30%` → relay ON (LOW) → pump runs
- Otherwise → pump is OFF

Readings are shown simultaneously on the LCD, the OLED display, and the Serial Monitor.

## Project Status

✅ **v1.0 — Working on Arduino Uno R3**

🔜 **v2.0 planned:**
- Migration to Arduino Mega for more I/O pins
- Multiple relays for fan, grow light, and misting system
- Data logging to SD card
- Settings menu with keypad
- Wi-Fi gateway using ESP32 (remote monitoring)

## Notes

> The CO₂ value from the MQ-135 is approximate. It is suitable for tracking trends and relative changes, not for accurate scientific measurement.

## License

This project is licensed under the MIT License.

## Author

**Erfan Pourmolaei**
