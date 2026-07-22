#pragma once

// Copy your WiFi credentials here or replace these placeholders.
static const char *WIFI_SSID = "YOUR_WIFI_SSID";
static const char *WIFI_PASSWORD = "YOUR_WIFI_PASSWORD";

// Location for Open-Meteo weather requests.
static const char *LOCATION_LATITUDE = "39.422813";
static const char *LOCATION_LONGITUDE = "29.984417";

// Istanbul time is UTC+3.
static const long TIMEZONE_OFFSET_SECONDS = 3L * 3600L;
static const int DAYLIGHT_OFFSET_SECONDS = 0;
static const char *NTP_SERVER = "pool.ntp.org";

// Hardware pins.
static const uint8_t DHT_PIN = D5;
static const uint8_t DHT_TYPE = 11;
static const uint8_t LDR_PIN = A0;

// LCD settings.
static const uint8_t LCD_ADDRESS = 0x27;
static const uint8_t LCD_COLS = 16;
static const uint8_t LCD_ROWS = 2;

// Backlight calibration for your LDR circuit.
// Tune these values if your sensor behaves differently.
static const int LDR_DARK_RAW = 830;
static const int LDR_BRIGHT_RAW = 1024;
static const int BACKLIGHT_OFF_THRESHOLD = 20;

// Refresh intervals.
static const unsigned long WEATHER_REFRESH_MS = 60UL * 60UL * 1000UL;
static const unsigned long WEATHER_RETRY_MS = 10UL * 60UL * 1000UL;
static const unsigned long ROOM_TEMP_REFRESH_MS = 5000UL;
static const unsigned long SCREEN_INTERVAL_MS = 10000UL;
