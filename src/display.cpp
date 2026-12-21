#include "display.h"
#include "config.h"
#include <stdint.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

static constexpr uint8_t CHAR_BELL_MUTED = 1;
static LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLS, LCD_ROWS);
static uint8_t bellMuted[8] = {0x4, 0xe, 0xe, 0xe, 0x1f, 0x0, 0x4};

void displayInit()
{
    // Uruchomienie LCD
    lcd.init();
    lcd.backlight();
    lcd.createChar(CHAR_BELL_MUTED, bellMuted);

    lcd.setCursor(0, 0);
    lcd.print(F("T:--.-"));

    lcd.setCursor(9, 0);
    lcd.print(F("H:--"));
}

void displayTemperature(float temperature)
{
    lcd.setCursor(0, 0);
    if (isnan(temperature))
    {
        lcd.print(F("T:"));
        lcd.print(F("ERR   "));
    }
    else
    {
        lcd.print(F("T:"));
        lcd.print(temperature, 1);
        lcd.print((char)223);
        lcd.print(F("C "));
    }
}
void displayHumidity(float humidity)
{
    lcd.setCursor(9, 0);
    if (isnan(humidity))
    {
        lcd.print(F("H:"));
        lcd.print(F("ERR"));
    }
    else
    {

        lcd.print(F("H:"));
        lcd.print(humidity, 0);
        lcd.print(F("% "));
    }
}

void displaySetpoint(uint8_t setPoint)
{
    lcd.setCursor(0, 1);
    lcd.print(F("Set: "));
    lcd.print(setPoint);
    lcd.print((char)223);
    lcd.print(F("C "));
}

void displayFanPercent(uint8_t percent)
{
    lcd.setCursor(10, 1);
    lcd.print(F("F:"));
    if (percent < 100)
        lcd.print(' ');
    if (percent < 10)
        lcd.print(' ');
    lcd.print(percent);
    lcd.print('%');
}

void displayManualMode()
{
    lcd.setCursor(0, 1);
    lcd.print(F("MANUAL    "));
}

void displayMuted(bool muted)
{
    lcd.setCursor(15, 0);
    muted ? lcd.write(CHAR_BELL_MUTED) : lcd.print(' ');
}