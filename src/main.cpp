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
uint8_t fanPwm = 0;
uint8_t oldSetpointValue = 255; // wymusza pierwszy odczyt
uint8_t oldFanPwm = 255;
float lastTemperature = NAN;
uint8_t temperatureErrorCount = 0; // Licznik błędów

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

  pinMode(FAN_EN_PIN, OUTPUT);
  pinMode(FAN_IN1_PIN, OUTPUT);
  pinMode(FAN_IN2_PIN, OUTPUT);

  digitalWrite(FAN_IN1_PIN, HIGH);
  digitalWrite(FAN_IN2_PIN, LOW);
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

uint8_t calculateFanPwm(float temperature, uint8_t targetC, bool isRunning)
{
  if (isnan(temperature))
    return FAN_PWM_MAX;
  if (isRunning == false && temperature < targetC + FAN_HYSTERESIS_C)
    return 0;
  if (isRunning == true && temperature <= targetC)
  {
    return 0;
  }
  float surplus = temperature - targetC;
  float pwm = FAN_PWM_MIN + (FAN_PWM_MAX - FAN_PWM_MIN) * surplus / FAN_FULL_SPEED_DELTA_C;
  uint8_t constrainedPwm = constrain(pwm, FAN_PWM_MIN, FAN_PWM_MAX);
  return constrainedPwm;
}

void setFanPwm(uint8_t pwm)
{
  analogWrite(FAN_EN_PIN, pwm);
  if (pwm == 0)
    digitalWrite(FAN_IN1_PIN, LOW);
  if (pwm > 0)
    digitalWrite(FAN_IN1_PIN, HIGH);
}

void updateFan()
{
  fanPwm = calculateFanPwm(lastTemperature, setPoint, fanPwm > 0);
  setFanPwm(fanPwm);

  if (fanPwm != oldFanPwm)
  {
    uint8_t percent = (fanPwm * 100 + 127) / 255;
    lcd.setCursor(10, 1);
    lcd.print(F("F:"));
    if (percent < 100)
      lcd.print(' ');
    if (percent < 10)
      lcd.print(' ');
    lcd.print(percent);
    lcd.print('%');

    oldFanPwm = fanPwm;
  }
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
    // Wypisanie Temperatury i wilgoci na LCD
    if (isnan(temperature))
    {
      if (temperatureErrorCount < TEMP_MAX_ERRORS)
        temperatureErrorCount++;
      if (temperatureErrorCount >= TEMP_MAX_ERRORS)
        lastTemperature = NAN;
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

      lastTemperature = temperature;
      temperatureErrorCount = 0;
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

    updateFan();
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
      updateFan();
    }
  }
}
