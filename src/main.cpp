#include <Arduino.h>
#include <ArduinoJson.h>
#include <DHT.h>
#include <ESP8266HTTPClient.h>
#include <ESP8266WiFi.h>
#include <LiquidCrystal_I2C.h>
#include <WiFiClientSecure.h>
#include <time.h>

#include "config.h"

namespace {

DHT dht(DHT_PIN, DHT_TYPE);
LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLS, LCD_ROWS);

byte smiley[8] = {
    B00000,
    B01010,
    B00000,
    B00000,
    B10001,
    B01110,
    B00000,
    B00000,
};

float lastRoomTemp = NAN;
float lastTodayMaxTemp = NAN;
bool weatherOk = false;

unsigned long lastWeatherFetch = 0;
unsigned long lastWeatherAttempt = 0;
unsigned long lastRoomTempRead = 0;
unsigned long lastScreenSwitch = 0;
int activeScreen = 0;

void printLine(uint8_t row, const String &text) {
  lcd.setCursor(0, row);
  String padded = text;
  while (padded.length() < LCD_COLS) {
    padded += " ";
  }
  lcd.print(padded.substring(0, LCD_COLS));
}

int computeBacklightLevel() {
  const int raw = analogRead(LDR_PIN);
  int level = map(raw, LDR_DARK_RAW, LDR_BRIGHT_RAW, 0, 255);
  return constrain(level, 0, 255);
}

void updateBacklight() {
  const int level = computeBacklightLevel();
  if (level <= BACKLIGHT_OFF_THRESHOLD) {
    lcd.noBacklight();
  } else {
    lcd.backlight();
  }
}

String twoDigits(int value) {
  if (value < 10) {
    return "0" + String(value);
  }
  return String(value);
}

bool fetchTodayMaxTemp(float &tmax) {
  String url = String("https://api.open-meteo.com/v1/forecast?latitude=") +
               LOCATION_LATITUDE + "&longitude=" + LOCATION_LONGITUDE +
               "&daily=temperature_2m_max&forecast_days=1&timezone=auto";

  WiFiClientSecure client;
  client.setInsecure();

  HTTPClient http;
  if (!http.begin(client, url)) {
    return false;
  }

  const int code = http.GET();
  if (code != HTTP_CODE_OK) {
    http.end();
    return false;
  }

  const String payload = http.getString();
  http.end();

  DynamicJsonDocument doc(12 * 1024);
  const DeserializationError error = deserializeJson(doc, payload);
  if (error) {
    return false;
  }

  JsonArray temps = doc["daily"]["temperature_2m_max"].as<JsonArray>();
  if (temps.isNull() || temps.size() == 0) {
    return false;
  }

  tmax = temps[0].as<float>();
  return true;
}

void connectWifi() {
  lcd.clear();
  printLine(0, "Connecting WiFi");
  printLine(1, "Please wait...");

  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
  }

  lcd.clear();
  printLine(0, "WiFi connected");
  printLine(1, WiFi.localIP().toString());
  delay(2500);
}

void syncTime() {
  configTime(TIMEZONE_OFFSET_SECONDS, DAYLIGHT_OFFSET_SECONDS, NTP_SERVER);
}

void readRoomTemperature(bool force = false) {
  const unsigned long now = millis();
  if (!force && now - lastRoomTempRead < ROOM_TEMP_REFRESH_MS) {
    return;
  }

  const float temp = dht.readTemperature();
  if (!isnan(temp)) {
    lastRoomTemp = temp;
  }
  lastRoomTempRead = now;
}

void refreshWeatherIfNeeded() {
  const unsigned long now = millis();
  if (lastWeatherFetch != 0 && now - lastWeatherFetch < WEATHER_REFRESH_MS) {
    return;
  }

  if (lastWeatherAttempt != 0 && now - lastWeatherAttempt < WEATHER_RETRY_MS) {
    return;
  }

  lastWeatherAttempt = now;

  float fetchedTemp = NAN;
  if (fetchTodayMaxTemp(fetchedTemp)) {
    lastTodayMaxTemp = fetchedTemp;
    weatherOk = true;
    lastWeatherFetch = now;
  } else {
    weatherOk = false;
  }
}

void drawHomeScreen() {
  const String roomText = isnan(lastRoomTemp)
                              ? "Room: --.-C"
                              : "Room: " + String(lastRoomTemp, 1) + "C";
  const String maxText = weatherOk && !isnan(lastTodayMaxTemp)
                             ? "Max: " + String(lastTodayMaxTemp, 1) + "C"
                             : "Max: --.-C";

  printLine(0, roomText);
  printLine(1, maxText);
}

void drawClockScreen() {
  struct tm timeInfo {};
  if (!getLocalTime(&timeInfo)) {
    printLine(0, "Time sync failed");
    printLine(1, "Waiting NTP...");
    return;
  }

  const String dateText = "Date: " + String(1900 + timeInfo.tm_year) + "/" +
                          String(timeInfo.tm_mon + 1) + "/" +
                          String(timeInfo.tm_mday);

  const String clockText = "Clock: " + twoDigits(timeInfo.tm_hour) + ":" +
                           twoDigits(timeInfo.tm_min) + ":" +
                           twoDigits(timeInfo.tm_sec);

  printLine(0, dateText);
  printLine(1, clockText);
}

void drawBootScreen() {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print("      Hi ");
  lcd.write(byte(0));
  delay(1500);
}

void ensureInitialWeatherFetch() {
  if (!weatherOk || lastWeatherFetch == 0) {
    refreshWeatherIfNeeded();
  }
}

}  // namespace

void setup() {
  Serial.begin(115200);
  dht.begin();
  lcd.init();
  lcd.createChar(0, smiley);
  lcd.backlight();

  drawBootScreen();
  connectWifi();
  syncTime();

  readRoomTemperature(true);
  refreshWeatherIfNeeded();

  lastScreenSwitch = millis();
  activeScreen = 0;
  lcd.clear();
}

void loop() {
  updateBacklight();
  readRoomTemperature();
  ensureInitialWeatherFetch();
  refreshWeatherIfNeeded();

  const unsigned long now = millis();
  if (now - lastScreenSwitch >= SCREEN_INTERVAL_MS) {
    activeScreen = (activeScreen + 1) % 2;
    lastScreenSwitch = now;
    lcd.clear();
  }

  if (activeScreen == 0) {
    drawHomeScreen();
  } else {
    drawClockScreen();
  }

  delay(1000);
}
