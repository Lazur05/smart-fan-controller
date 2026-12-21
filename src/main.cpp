#include "config.h"
#include "status_led.h"
#include "fan.h"
#include "buzzer.h"
#include "display.h"
#include "control.h"
#include "ir_remote.h"
#include <Arduino.h>
#include <Adafruit_Sensor.h>
#include <DHT.h>
#include <DHT_U.h>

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
SystemState currentState = SystemState::OK;
FanMode fanMode = FanMode::AUTO;
uint8_t manualPwm = 0;
bool alarmMuted = false; // true - bieżący alarm potwierdzony (wyciszony)

// Funkcja ustawiająca stan systemu i diody
void updateStatus(uint32_t now)
{
  SystemState state = determineState(lastTemperature, setPoint, fanPwm);
  if (state != currentState)
  {
    ledShowState(state);
    Serial.print(F("Zmiana statusu na: "));
    Serial.println(stateName(state));
    currentState = state;
    stateChangedAt = now;
    alarmMuted = false;
    displayMuted(false);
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

// Funkcja aktualizująca stan wentylatora i wyświetlająca go na LCD
void updateFan()
{
  fanPwm = fanMode == FanMode::AUTO ? calculateFanPwm(lastTemperature, setPoint, fanPwm > 0) : manualPwm;
  fanSetPwm(fanPwm);

  if (fanPwm != oldFanPwm)
  {
    displayFanPercent(pwmToPercent(fanPwm));
    oldFanPwm = fanPwm;
  }
}

void updateBuzzer(uint32_t now)
{
  buzzerSet(!alarmMuted && isBuzzerOn(currentState, now - stateChangedAt));
}

void updateTemperature(float reading)
{
  if (isnan(reading))
  {
    if (temperatureErrorCount < TEMP_MAX_ERRORS)
      temperatureErrorCount++;
    if (temperatureErrorCount >= TEMP_MAX_ERRORS)
      lastTemperature = NAN;
    Serial.println(F("Error reading temperature"));
  }
  else
  {
    Serial.print(F("Temperature: "));
    Serial.print(reading);
    Serial.println(F("°C"));
    lastTemperature = reading;
    temperatureErrorCount = 0;
  }
}

void handleRemoteKey(RemoteKey key, uint32_t now)
{
  if (key != RemoteKey::NONE)
  {
    Serial.println(keyName(key));
  }
  switch (key)
  {
  case RemoteKey::OK:
    if (fanMode == FanMode::AUTO)
    {
      fanMode = FanMode::MANUAL;
      manualPwm = fanPwm;
      displayManualMode();
    }
    else
    {
      fanMode = FanMode::AUTO;
      displaySetpoint(setPoint);
    }

    break;

  case RemoteKey::UP:
  case RemoteKey::DOWN:
  case RemoteKey::ZERO:
    if (fanMode != FanMode::MANUAL)
      return;
    if (key == RemoteKey::UP)
      manualPwm = stepManualPwm(manualPwm, StepDirection::UP);
    else if (key == RemoteKey::DOWN)
      manualPwm = stepManualPwm(manualPwm, StepDirection::DOWN);
    else
      manualPwm = 0;
    break;

  case RemoteKey::STAR:
    alarmMuted = true;
    displayMuted(true);
    break;

  default:
    return;
  }

  updateFan();
  updateStatus(now);
}

void setup()
{
  Serial.begin(115200);
  displayInit();
  dht.begin();
  ledInit();
  fanInit();
  buzzerInit();
  irInit();

  updateFan();            // temperatura nieznana → fail-safe 100% (autotest)
  updateStatus(millis()); // stan FAULT → fioletowa dioda + piknięcie
}

void loop()
{
  uint32_t now = millis();
  handleRemoteKey(irReadKey(), now);

  // Odczytywanie temperatury i wilgoci
  if (now - lastDhtRead >= DHT_INTERVAL_MS)
  {
    lastDhtRead = now;
    sensors_event_t event;
    dht.temperature().getEvent(&event);
    float temperature = event.temperature;
    updateTemperature(temperature);
    displayTemperature(temperature);
    dht.humidity().getEvent(&event);
    float hum = event.relative_humidity;
    if (isnan(hum))
    {
      Serial.println(F("Error reading humidity"));
    }
    else
    {
      Serial.print(F("Humidity: "));
      Serial.print(hum, 1);
      Serial.println(F("%"));
    }
    displayHumidity(hum);
    updateFan();
    updateStatus(now);
  }

  // Odczytywanie setPointu z potencjometru
  if (now - lastPotRead >= POT_INTERVAL_MS)
  {
    lastPotRead = now;
    uint16_t raw = readPotAveraged();
    setPoint = map(raw, 0, 1024, SETPOINT_MIN_C, SETPOINT_MAX_C + 1);
    if (fanMode == FanMode::AUTO)
    {
      if (oldSetpointValue != setPoint)
      {
        Serial.print(F("Setpoint: "));
        Serial.println(setPoint);
        displaySetpoint(setPoint);
        oldSetpointValue = setPoint;
        updateFan();
        updateStatus(now);
      }
    }
  }

  updateBuzzer(now);
}
