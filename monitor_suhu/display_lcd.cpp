#include "display_lcd.h"
#include "config.h"
#include <Wire.h>
#include <LiquidCrystal_I2C.h>

static LiquidCrystal_I2C lcd(LCD_ALAMAT, 16, 2);

void displayInit() {
  Wire.begin(PIN_LCD_SDA, PIN_LCD_SCL);
  lcd.init();
  lcd.backlight();
  lcd.clear();
}

void displayPesan(const char *baris1, const char *baris2) {
  lcd.clear();
  lcd.setCursor(0, 0);
  lcd.print(baris1);
  lcd.setCursor(0, 1);
  lcd.print(baris2);
}

void displayData(float suhu, float hum, const char *status, bool wifiOk, bool firebaseOk) {
  char b1[17], b2[17];
  snprintf(b1, sizeof(b1), "T:%5.1fC H:%4.1f%%", suhu, hum);
  snprintf(b2, sizeof(b2), "%-9s W%c F%c", status, wifiOk ? '+' : '-', firebaseOk ? '+' : '-');
  lcd.setCursor(0, 0);
  lcd.print(b1);
  lcd.setCursor(0, 1);
  lcd.print(b2);
}
