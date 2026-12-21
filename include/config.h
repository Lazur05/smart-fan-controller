
#pragma once
#include <Arduino.h>
#include <DHT.h>

// -------- Piny ------------
constexpr uint8_t DHT_PIN = 2;
constexpr uint8_t POT_PIN = A0;
constexpr uint8_t FAN_EN_PIN = 9;
constexpr uint8_t FAN_IN1_PIN = 8;
constexpr uint8_t FAN_IN2_PIN = 7;
constexpr uint8_t RGB_R_PIN = 5;
constexpr uint8_t RGB_G_PIN = 6;
constexpr uint8_t RGB_B_PIN = 10;
constexpr uint8_t BUZZER_PIN = 4;
constexpr uint8_t IR_PIN = 12;

// -------- DHT -------------
constexpr uint8_t TEMP_MAX_ERRORS = 3;
#ifdef SIMULATION    
    #define DHT_TYPE DHT22
#else
    #define DHT_TYPE DHT11
#endif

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

// -------- DIODA RGB -------
constexpr bool RGB_COMMON_ANODE = false;
constexpr uint8_t RGB_RED = 255;
constexpr uint8_t RGB_GREEN = 255;
constexpr uint8_t RGB_BLUE = 255;
constexpr uint8_t RGB_WARN_GREEN = 30;

// -------- IR REMOTE -------
#ifdef SIMULATION
    constexpr uint8_t IR_CMD_OK = 0xA8; // Play
    constexpr uint8_t IR_CMD_UP = 0x02; // +
    constexpr uint8_t IR_CMD_DOWN = 0x98; // -
    constexpr uint8_t IR_CMD_ZERO = 0x68; // 0
    constexpr uint8_t IR_CMD_STAR = 0xB0; // C
#else
    constexpr uint8_t IR_CMD_OK = 0x40;
    constexpr uint8_t IR_CMD_UP = 0x46;
    constexpr uint8_t IR_CMD_DOWN = 0x15;
    constexpr uint8_t IR_CMD_ZERO = 0x52;
    constexpr uint8_t IR_CMD_STAR = 0x42;
#endif