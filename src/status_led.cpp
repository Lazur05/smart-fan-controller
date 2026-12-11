#include "status_led.h"
#include "config.h"
#include <Arduino.h>

void ledInit()
{
    // Wyznaczenie pinów diody RGB
    pinMode(RGB_R_PIN, OUTPUT);
    pinMode(RGB_G_PIN, OUTPUT);
    pinMode(RGB_B_PIN, OUTPUT);
}

// Funkcja ustawiająca kolor diody RGB
static void setRgb(uint8_t r, uint8_t g, uint8_t b)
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

void ledShowState(SystemState s)
{
    switch (s)
    {
    case SystemState::FAULT:
        setRgb(RGB_RED, 0, RGB_BLUE);
        break;
    case SystemState::WARN:
        setRgb(RGB_RED, RGB_WARN_GREEN, 0);
        break;
    case SystemState::ALARM:
        setRgb(RGB_RED, 0, 0);
        break;
    case SystemState::OK:
        setRgb(0, RGB_GREEN, 0);
        break;
    default:
        break;
    }
}