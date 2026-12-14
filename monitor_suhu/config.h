#pragma once
#include <Arduino.h>

// =====================================================
//  KONFIGURASI UMUM  (ESP32-S3 DevKitC-1)
// =====================================================

// ---------- PIN ----------
// RS485 (modul TTL-RS485 auto direction) -> UART1
#define PIN_RS485_RX   18   // ESP32 RX  <- pin TXD modul RS485
#define PIN_RS485_TX   17   // ESP32 TX  -> pin RXD modul RS485

// LCD 16x2 I2C
#define PIN_LCD_SDA    8
#define PIN_LCD_SCL    9
#define LCD_ALAMAT     0x27 // jika layar kosong coba 0x3F

// LED indikator (via resistor 220 ohm)
#define PIN_LED_HIJAU  4
#define PIN_LED_KUNING 5
#define PIN_LED_MERAH  6

// Buzzer aktif
#define PIN_BUZZER     7

// ---------- MODBUS XY-MD02 ----------
#define MODBUS_ID      1
#define MODBUS_BAUD    9600

// ---------- BATAS SUHU DEFAULT (derajat C) ----------
#define BATAS_PERINGATAN_DEFAULT 30.0f
#define BATAS_BAHAYA_DEFAULT     35.0f

// ---------- WIFI ----------
#define WIFI_SSID      "NAMA_WIFI_KAMU"
#define WIFI_PASSWORD  "PASSWORD_WIFI_KAMU"

// ---------- FIREBASE (Realtime Database) ----------
#define FIREBASE_API_KEY       "ISI_WEB_API_KEY"
#define FIREBASE_DATABASE_URL  "https://NAMA-PROJECT-default-rtdb.asia-southeast1.firebasedatabase.app/"
#define FIREBASE_USER_EMAIL    "alat@contoh.com"
#define FIREBASE_USER_PASSWORD "password_user_firebase"

// ---------- INTERVAL (ms) ----------
#define INTERVAL_BACA_SENSOR   2000UL
#define INTERVAL_KIRIM_LIVE    5000UL
#define INTERVAL_KIRIM_RIWAYAT 60000UL
#define INTERVAL_AMBIL_BATAS   30000UL
