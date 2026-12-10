#pragma once
#include <Arduino.h>
#include <DHT.h>

// -------- Piny ------------
constexpr uint8_t DHT_PIN = 2;
constexpr uint8_t DHT_TYPE = DHT11;
constexpr uint8_t POT_PIN = A0;
constexpr uint8_t FAN_EN_PIN = 9;
constexpr uint8_t FAN_IN1_PIN = 8;
constexpr uint8_t FAN_IN2_PIN = 7;
constexpr uint8_t RGB_R_PIN = 5;
constexpr uint8_t RGB_G_PIN = 6;
constexpr uint8_t RGB_B_PIN = 10;
constexpr uint8_t BUZZER_PIN = 4;

// -------- DHT -------------
constexpr uint8_t TEMP_MAX_ERRORS = 3;

// -------- LCD -------------
// LCD: I2C -> SDA = A4, SCL = A5 (sprzętowe, nie konfigurowalne)
constexpr uint8_t LCD_ADDRESS = 0x27;
constexpr uint8_t LCD_COLS = 16;
constexpr uint8_t LCD_ROWS = 2;

// -------- Czasy -----------
constexpr uint32_t DHT_INTERVAL_MS = 2000;
constexpr uint32_t POT_INTERVAL_MS = 180;

// -------- POTENCJOMETR ----
constexpr uint8_t POT_SAMPLES = 8;

// -------- SETPOINT --------
constexpr uint8_t SETPOINT_MIN_C = 20;
constexpr uint8_t SETPOINT_MAX_C = 35;

// -------- FAN -------------
constexpr uint8_t FAN_PWM_MIN = 150;
constexpr uint8_t FAN_PWM_MAX = 255;
constexpr float FAN_FULL_SPEED_DELTA_C = 5.0;
constexpr float FAN_HYSTERESIS_C = 1.0;

// -------- DIODA RGB -------
constexpr bool RGB_COMMON_ANODE = false;
constexpr uint8_t RGB_RED = 255;
constexpr uint8_t RGB_GREEN = 255;
constexpr uint8_t RGB_BLUE = 255;
constexpr uint8_t RGB_WARN_GREEN = 30;

// -------- STATUS ----------
constexpr float ALARM_DELTA_C = 5.0;

// -------- BUZZER ----------
constexpr uint32_t ALARM_BEEP_ON_MS = 200;
constexpr uint32_t ALARM_BEEP_PERIOD_MS = 1000;
constexpr uint32_t FAULT_BEEP_ON_MS = 100;
constexpr uint32_t FAULT_BEEP_PERIOD_MS = 3000;