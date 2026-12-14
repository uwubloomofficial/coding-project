// =====================================================
//  Monitoring Suhu & Kelembapan  (ESP32-S3 + XY-MD02 RS485)
//  Bagian kode:
//    config.h            -> pin, WiFi, Firebase, interval
//    sensor_modbus.*     -> baca XY-MD02 via RS485 Modbus
//    display_lcd.*       -> LCD 16x2 I2C
//    alarm_led_buzzer.*  -> LED 3 warna + buzzer
//    cloud_firebase.*    -> WiFi + Firebase Realtime Database
// =====================================================
#include "config.h"
#include "sensor_modbus.h"
#include "display_lcd.h"
#include "alarm_led_buzzer.h"
#include "cloud_firebase.h"

DataSensor data;
unsigned long tBaca = 0, tLive = 0, tRiwayat = 0, tBatas = 0;
int gagalBeruntun = 0;

void setup() {
  Serial.begin(115200);
  delay(500);

  alarmInit();
  displayInit();
  displayPesan("Monitor Suhu", "Memulai...");

  sensorInit();

  displayPesan("Menyambung WiFi", WIFI_SSID);
  cloudInit();

  displayPesan("Sistem siap", cloudWifiOk() ? "WiFi OK" : "Mode offline");
  delay(1000);
}

void loop() {
  unsigned long now = millis();

  alarmUpdate();   // buzzer non-blocking, wajib dipanggil terus

  // --- Baca sensor + update LCD/LED ---
  if (now - tBaca >= INTERVAL_BACA_SENSOR) {
    tBaca = now;

    if (sensorBaca(data)) {
      gagalBeruntun = 0;
      StatusAlarm st = alarmEvaluasi(data.suhu);
      alarmTerapkan(st);
      displayData(data.suhu, data.kelembapan, alarmNama(st),
                  cloudWifiOk(), cloudFirebaseSiap());
      Serial.printf("Suhu: %.1f C | Hum: %.1f %% | %s\n",
                    data.suhu, data.kelembapan, alarmNama(st));
    } else {
      gagalBeruntun++;
      Serial.println("Gagal baca sensor (cek wiring A/B & alamat Modbus)");
      if (gagalBeruntun >= 3) {
        alarmTerapkan(STATUS_ERROR);
        displayPesan("Sensor ERROR", "Cek kabel RS485");
      }
    }
  }

  if (!data.valid || gagalBeruntun >= 3) return;

  StatusAlarm st = alarmEvaluasi(data.suhu);

  // --- Kirim data live ke Firebase ---
  if (now - tLive >= INTERVAL_KIRIM_LIVE) {
    tLive = now;
    cloudKirimLive(data.suhu, data.kelembapan, alarmNama(st));
  }

  // --- Simpan riwayat ---
  if (now - tRiwayat >= INTERVAL_KIRIM_RIWAYAT) {
    tRiwayat = now;
    cloudKirimRiwayat(data.suhu, data.kelembapan, alarmNama(st));
  }

  // --- Ambil batas dari Firebase (bisa diubah dari web/app) ---
  if (now - tBatas >= INTERVAL_AMBIL_BATAS) {
    tBatas = now;
    cloudAmbilBatas(batasPeringatan, batasBahaya);
  }
}
