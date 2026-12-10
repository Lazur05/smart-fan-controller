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
uint32_t stateChangedAt = 0;

// Sprawdzanie stanu systemu
enum class SystemState
{
  OK,
  WARN,
  ALARM,
  FAULT
};

SystemState currentState = SystemState::OK;
SystemState determineState(float temperature, uint8_t targetC, uint8_t pwm)
{
  if (isnan(temperature))
  {
    return SystemState::FAULT;
  }

  if (temperature >= targetC + ALARM_DELTA_C)
  {
    return SystemState::ALARM;
  }

  if (pwm > 0)
  {
    return SystemState::WARN;
  }
  return SystemState::OK;
}
// Funkcja ustawiająca kolor diody RGB
void setRgb(uint8_t r, uint8_t g, uint8_t b)
{
  if (RGB_COMMON_ANODE)
  {
    analogWrite(RGB_R_PIN, 255 - r);
    analogWrite(RGB_G_PIN, 255 - g);
    analogWrite(RGB_B_PIN, 255 - b);
  }
  else
  {
    analogWrite(RGB_R_PIN, r);
    analogWrite(RGB_G_PIN, g);
    analogWrite(RGB_B_PIN, b);
  }
}

// Funkcja ustawiająca stan systemu i diody
void updateStatus(uint32_t now)
{
  SystemState state = determineState(lastTemperature, setPoint, fanPwm);
  if (state != currentState)
  {
    switch (state)
    {
    case SystemState::FAULT:
      Serial.println(F("Zmiana statusu na FAULT"));
      setRgb(RGB_RED, 0, RGB_BLUE);
      break;
    case SystemState::WARN:
      Serial.println(F("Zmiana statusu na WARN"));
      setRgb(RGB_RED, RGB_WARN_GREEN, 0);
      break;
    case SystemState::ALARM:
      Serial.println(F("Zmiana statusu na ALARM"));
      setRgb(RGB_RED, 0, 0);
      break;
    case SystemState::OK:
      Serial.println(F("Zmiana statusu na OK"));
      setRgb(0, RGB_GREEN, 0);
      break;
    default:
      break;
    }
    currentState = state;
    stateChangedAt = now;
  }
}

// Funkcja obliczająca średnią potencjometru
uint16_t readPotAveraged()
{
  uint32_t sum = 0;
  for (uint8_t i = 0; i < POT_SAMPLES; i++)
  {
    sum += analogRead(POT_PIN);
  }
  return sum / POT_SAMPLES;
}

// Funkcja obliczająca prędkość obrotu wentylatora
uint8_t calculateFanPwm(float temperature, uint8_t targetC, bool isRunning)
{
  if (isnan(temperature))
    return FAN_PWM_MAX;
  if (!isRunning && temperature < targetC + FAN_HYSTERESIS_C)
    return 0;
  if (isRunning && temperature <= targetC)
  {
    return 0;
  }
  float surplus = temperature - targetC;
  float pwm = FAN_PWM_MIN + (FAN_PWM_MAX - FAN_PWM_MIN) * surplus / FAN_FULL_SPEED_DELTA_C;
  uint8_t constrainedPwm = constrain(pwm, FAN_PWM_MIN, FAN_PWM_MAX);
  return constrainedPwm;
}

// Funkcja ustawiająca prędkość obrotu wentylatora
void setFanPwm(uint8_t pwm)
{
  analogWrite(FAN_EN_PIN, pwm);
  if (pwm == 0)
    digitalWrite(FAN_IN1_PIN, LOW);
  else
    digitalWrite(FAN_IN1_PIN, HIGH);
}

// Funkcja aktualizująca stan wentylatora i wyświetlająca go na LCD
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

void updateBuzzer(uint32_t now)
{
  uint32_t period;
  uint32_t onTime;

  switch (currentState)
  {
  case SystemState::ALARM:
    period = ALARM_BEEP_PERIOD_MS;
    onTime = ALARM_BEEP_ON_MS;
    break;
  case SystemState::FAULT:
    period = FAULT_BEEP_PERIOD_MS;
    onTime = FAULT_BEEP_ON_MS;
    break;
  default:
    // OK I WARN
    digitalWrite(BUZZER_PIN, LOW);
    return;
  }
  uint32_t elapsed = now - stateChangedAt; // Jak długo trwa obecny stan (teraz - moment wejścia w stan)

  if (elapsed % period < onTime) // Zamiana rosnącego czasu na cykl (reszta z dzielenia czasu stanu z okresem mniejsza od czasu uruchomionego buzzera)
    digitalWrite(BUZZER_PIN, HIGH);
  else
    digitalWrite(BUZZER_PIN, LOW);
}

void setup()
{
  Serial.begin(115200);
  // Uruchomienie LCD
  lcd.init();
  lcd.backlight();
  dht.begin();

  lcd.setCursor(0, 0);
  lcd.print(F("T:--.-"));

  lcd.setCursor(10, 0);
  lcd.print(F("H:--"));

  // Wyznaczenie pinów wentylatora
  pinMode(FAN_EN_PIN, OUTPUT);
  pinMode(FAN_IN1_PIN, OUTPUT);
  pinMode(FAN_IN2_PIN, OUTPUT);

  digitalWrite(FAN_IN1_PIN, HIGH);
  digitalWrite(FAN_IN2_PIN, LOW);

  // Wyznaczenie pinów diody RGB
  pinMode(RGB_R_PIN, OUTPUT);
  pinMode(RGB_G_PIN, OUTPUT);
  pinMode(RGB_B_PIN, OUTPUT);

  // Wyznaczenie pinu buzzera
  pinMode(BUZZER_PIN, OUTPUT);

  updateFan();    // temperatura nieznana → fail-safe 100% (autotest)
  updateStatus(millis()); // stan FAULT → fioletowa dioda + piknięcie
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
    updateStatus(now);
  }

  // Odczytywanie setPointu z potencjometru
  if (now - lastPotRead >= POT_INTERVAL_MS)
  {
    lastPotRead = now;
    uint16_t raw = readPotAveraged();
    setPoint = map(raw, 0, 1024, SETPOINT_MIN_C, SETPOINT_MAX_C + 1);

    if (oldSetpointValue != setPoint)
    {
      Serial.print(F("Setpoint: "));
      Serial.println(setPoint);
      lcd.setCursor(0, 1);
      lcd.print(F("Set: "));
      lcd.print(setPoint);
      lcd.print((char)223);
      lcd.print(F("C "));
      oldSetpointValue = setPoint;
      updateFan();
      updateStatus(now);
    }
  }

  updateBuzzer(now);
}
