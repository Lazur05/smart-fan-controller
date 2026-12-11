#include "fan.h"
#include "config.h"
#include <Arduino.h>

void fanInit()
{
    // Wyznaczenie pinów wentylatora
    pinMode(FAN_EN_PIN, OUTPUT);
    pinMode(FAN_IN1_PIN, OUTPUT);
    pinMode(FAN_IN2_PIN, OUTPUT);

    digitalWrite(FAN_IN1_PIN, LOW);
    digitalWrite(FAN_IN2_PIN, LOW);
}

void fanSetPwm(uint8_t pwm)
{
    analogWrite(FAN_EN_PIN, pwm);
    if (pwm == 0)
        digitalWrite(FAN_IN1_PIN, LOW);
    else
        digitalWrite(FAN_IN1_PIN, HIGH);
}