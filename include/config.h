#pragma once
#include <Arduino.h>
#include <DHT.h>

// -------- Piny ------------
constexpr uint8_t DHT_PIN = 2;
constexpr uint8_t DHT_TYPE = DHT11;
constexpr uint8_t POT_PIN = A0;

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

