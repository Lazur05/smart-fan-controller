#pragma once
#include <stdint.h>
void displayInit();
void displayTemperature(float temperature);
void displayHumidity(float humidity);
void displaySetpoint(uint8_t setPoint);
void displayFanPercent(uint8_t percent);
void displayManualMode();
void displayMuted(bool muted);