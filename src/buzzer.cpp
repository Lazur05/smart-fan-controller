#include "buzzer.h"
#include "config.h"
#include <Arduino.h>


void buzzerInit() {
    pinMode(BUZZER_PIN, OUTPUT);
}

void buzzerSet(bool on) {
    digitalWrite(BUZZER_PIN, on ? HIGH : LOW);
}