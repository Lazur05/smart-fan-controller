#pragma once
#include <stdint.h>

//  --- Parametry sterowania (bez zależności od sprzętu) ---
constexpr uint8_t FAN_PWM_MIN = 150;
constexpr uint8_t FAN_PWM_MAX = 255;
constexpr float FAN_FULL_SPEED_DELTA_C = 5.0;
constexpr float FAN_HYSTERESIS_C = 1.0;
constexpr uint8_t FAN_MANUAL_STEP = 26;

constexpr float ALARM_DELTA_C = 5.0;

constexpr uint32_t ALARM_BEEP_ON_MS = 200;
constexpr uint32_t ALARM_BEEP_PERIOD_MS = 1000;
constexpr uint32_t FAULT_BEEP_ON_MS = 100;
constexpr uint32_t FAULT_BEEP_PERIOD_MS = 3000;

enum class SystemState
{
  OK,
  WARN,
  ALARM,
  FAULT
};

enum class FanMode
{
  AUTO,
  MANUAL
};

enum class StepDirection
{
  UP,
  DOWN
};

const char *stateName(SystemState state);
uint8_t calculateFanPwm(float temperature, uint8_t targetC, bool isRunning);
SystemState determineState(float temperature, uint8_t targetC, uint8_t pwm);
bool isBuzzerOn(SystemState state, uint32_t elapsedTime);
uint8_t pwmToPercent(uint8_t pwm);
uint8_t stepManualPwm(uint8_t currentPwm, StepDirection direction);