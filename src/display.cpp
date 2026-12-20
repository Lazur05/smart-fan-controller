#include "display.h"
#include "config.h"
#include <stdint.h>
#include <LiquidCrystal_I2C.h>
#include <Wire.h>

static LiquidCrystal_I2C lcd(LCD_ADDRESS, LCD_COLS, LCD_ROWS);

void displayInit()
{
    // Uruchomienie LCD
    lcd.init();
    lcd.backlight();

    lcd.setCursor(0, 0);
    lcd.print(F("T:--.-"));

    lcd.setCursor(10, 0);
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
    lcd.setCursor(10, 0);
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

void displayManualMode() {
    lcd.setCursor(0, 1);
    lcd.print(F("MANUAL    "));
}