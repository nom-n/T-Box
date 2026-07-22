# T-Box

An ESP8266-based smart LCD project that:

- shows room temperature from a DHT11 sensor
- shows the current date and time via NTP
- fetches today's maximum temperature from Open-Meteo
- adjusts LCD backlight brightness using an LDR sensor

This version is organized as a proper GitHub-ready project instead of a single `.ino` file.

## Project Structure

- `platformio.ini` - build configuration
- `src/main.cpp` - main firmware
- `include/config.h` - device settings and calibration values

## Hardware

- ESP8266 board such as NodeMCU
- DHT11 temperature sensor
- 16x2 I2C LCD
- LDR sensor for ambient light

## Wiring

Suggested wiring used by the sketch:

- DHT11 data -> `D5`
- LDR analog output -> `A0`
- LCD I2C -> `SDA/SCL` on your ESP8266 board

If your board uses different pins, update `include/config.h`.

## Setup

1. Install [PlatformIO](https://platformio.org/).
2. Open this folder as a PlatformIO project.
3. Edit `include/config.h`:
   - WiFi SSID
   - WiFi password
   - latitude and longitude
   - backlight calibration if needed
4. Build and upload to your ESP8266 board.

## Notes

- HTTPS certificate verification is disabled for the weather request to keep the sketch simple.
- If your LCD address is not `0x27`, update `LCD_ADDRESS` in `config.h`.
- If the backlight behaves backwards, adjust `LDR_DARK_RAW` and `LDR_BRIGHT_RAW`.

