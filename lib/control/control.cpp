#include "control.h"
#include <math.h>

const char *stateName(SystemState state)
{
    switch (state)
    {
    case SystemState::ALARM:
        return "ALARM";
    case SystemState::WARN:
        return "WARN";
    case SystemState::OK:
        return "OK";
    case SystemState::FAULT:
        return "FAULT";
    default:
        return "???";
    }
}

// Funkcja ograniczająca wartość do przedziału [a,b]
static float clamp(float x, float a, float b)
{
    if (x < a)
    {
        return a;
    }
    if (x > b)
    {
        return b;
    }
    return x;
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
    uint8_t constrainedPwm = clamp(pwm, FAN_PWM_MIN, FAN_PWM_MAX);
    return constrainedPwm;
}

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

bool isBuzzerOn(SystemState state, uint32_t elapsedTime)
{
    uint32_t period;
    uint32_t onTime;
    switch (state)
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
        return false;
    }
    return elapsedTime % period < onTime; // Zamiana rosnącego czasu na cykl (reszta z dzielenia czasu stanu z okresem mniejsza od czasu uruchomionego buzzera)
}

uint8_t pwmToPercent(uint8_t pwm)
{
    uint8_t percent = (pwm * 100 + 127) / 255;
    return percent;
}

uint8_t stepManualPwm(uint8_t currentPwm, StepDirection direction)
{
    if (direction == StepDirection::UP)
    {
        if (currentPwm == 0)
            return FAN_PWM_MIN;
        int next = currentPwm + FAN_MANUAL_STEP;
        if (next > FAN_PWM_MAX)
            next = FAN_PWM_MAX;
        return (uint8_t)next;
    }
    int next = currentPwm - FAN_MANUAL_STEP;
    if (next < FAN_PWM_MIN)
        next = 0;
    return (uint8_t)next;
}