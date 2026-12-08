#include <Arduino.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>
#include "config.h"

LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLS, LCD_ROWS);
DHT_Unified dht(DHT_PIN, DHT_TYPE);
uint32_t lastDhtRead = 0;
uint32_t lastPotRead = 0;
uint8_t setPoint = 0;
uint8_t oldSetpointValue = 255; // wymusza pierwszy odczyt

void setup()
{
  Serial.begin(115200);
  lcd.init();
  lcd.backlight();
  dht.begin();

  lcd.setCursor(0, 0);
  lcd.print(F("T:--.-"));

  lcd.setCursor(10, 0);
  lcd.print(F("H:--"));
}

uint16_t readPotAveraged()
{
  uint32_t sum = 0;
  for (uint8_t i = 0; i < POT_SAMPLES; i++)
  {
    sum += analogRead(POT_PIN);
  }
  return sum / POT_SAMPLES;
}

void loop()
{
  // Odczytywanie temperatury i wilgoci
  uint32_t now = millis();
  if (now - lastDhtRead >= DHT_INTERVAL_MS)
  {
    lastDhtRead = now;
    sensors_event_t event;
    dht.temperature().getEvent(&event);
    float temperature = event.temperature;
    lcd.setCursor(0, 0);
    if (isnan(temperature))
    {
      Serial.println(F("Error reading temperature"));
      lcd.print(F("T:"));
      lcd.print(F("ERR   "));
    }
    else
    {
      Serial.print(F("Temperature: "));
      Serial.print(temperature);
      Serial.println(F("°C"));

      lcd.print(F("T:"));
      lcd.print(temperature, 1);
      lcd.print((char)223);
      lcd.print(F("C "));
    }

    dht.humidity().getEvent(&event);
    float hum = event.relative_humidity;
    lcd.setCursor(10, 0);
    if (isnan(hum))
    {
      Serial.println(F("Error reading humidity"));
      lcd.print(F("H:"));
      lcd.print(F("ERR"));
    }
    else
    {
      Serial.print(F("Humidity: "));
      Serial.print(hum, 1);
      Serial.println(F("%"));

      lcd.print(F("H:"));
      lcd.print(hum, 0);
      lcd.print(F("% "));
    }
  }

  // Odczytywanie setPointu z potencjometru
  if (now - lastPotRead >= POT_INTERVAL_MS)
  {
    lastPotRead = now;
    uint16_t raw = readPotAveraged();
    setPoint = map(raw, 0, 1024, SETPOINT_MIN_C, SETPOINT_MAX_C + 1);

    if (oldSetpointValue != setPoint)
    {
      Serial.println(setPoint);
      lcd.setCursor(0, 1);
      lcd.print(F("Set: "));
      lcd.print(setPoint);
      lcd.print((char)223);
      lcd.print(F("C "));
      oldSetpointValue = setPoint;
    }
  }
}
