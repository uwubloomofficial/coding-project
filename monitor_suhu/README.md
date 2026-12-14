# Monitoring Suhu & Kelembapan – ESP32-S3 + XY-MD02 (RS485) + Firebase

## 1. Rangkaian Pin

### Daya
| Dari | Ke |
|---|---|
| Adaptor 12V (+) | Buck converter IN+ |
| Adaptor 12V (−) | Buck converter IN− |
| Buck OUT+ (**set 5V dulu pakai multimeter!**) | Pin **5V** ESP32-S3, VCC LCD, (+) XY-MD02 |
| Buck OUT− | **GND** ESP32, GND LCD, GND modul RS485, (−) XY-MD02 |

> Semua GND harus disatukan (common ground).

### Modul RS485 TTL ↔ ESP32-S3 ↔ Sensor
| Modul RS485 | ESP32-S3 | Keterangan |
|---|---|---|
| VCC | 3V3 | (pakai 5V jika modulmu hanya mendukung 5V, lalu cek level TXD ≤ 3.3V) |
| GND | GND | |
| TXD | GPIO 18 | RX ESP32 |
| RXD | GPIO 17 | TX ESP32 |
| A+ | A+ XY-MD02 | |
| B+ (B−) | B− XY-MD02 | |

### Komponen lain
| Komponen | Pin ESP32-S3 |
|---|---|
| LCD I2C SDA | GPIO 8 |
| LCD I2C SCL | GPIO 9 |
| LCD VCC / GND | 5V / GND |
| LED Hijau (+resistor 220Ω) | GPIO 4 → resistor → anoda, katoda → GND |
| LED Kuning (+resistor 220Ω) | GPIO 5 |
| LED Merah (+resistor 220Ω) | GPIO 6 |
| Buzzer aktif (+) | GPIO 7 (− ke GND) |

> Pin di atas dipilih aman untuk ESP32-S3 (menghindari GPIO 0, 3, 19, 20, 26–37, 45, 46). Jika boardmu ESP32 biasa (bukan S3), ubah pin di `config.h`.
> Pada gambarmu modul RS485 tidak punya pin DE/RE, artinya auto-direction, jadi kodenya tidak memakai pin kontrol arah.

## 2. Struktur Kode (Arduino IDE)
Letakkan semua file dalam satu folder bernama `monitor_suhu` (nama folder = nama `.ino`):

```
monitor_suhu/
├── monitor_suhu.ino      # program utama
├── config.h              # pin, WiFi, Firebase, interval
├── sensor_modbus.h/.cpp  # baca XY-MD02
├── display_lcd.h/.cpp    # LCD
├── alarm_led_buzzer.h/.cpp
├── cloud_firebase.h/.cpp
└── platformio.ini        # untuk VS Code
```

Library (Arduino IDE → Library Manager):
- **Firebase Arduino Client Library for ESP8266 and ESP32** (Mobizt)
- **LiquidCrystal I2C** (Frank de Brabander / marcoschwartz)

Board: *ESP32S3 Dev Module* (esp32 by Espressif, versi 3.x). Baud monitor 115200.

## 3. Sambung ke VS Code
1. Install VS Code + ekstensi **PlatformIO IDE**.
2. *File → Open Folder* → pilih folder `monitor_suhu`.
3. PlatformIO otomatis mengunduh library dari `platformio.ini`.
4. Tombol ✔ (Build), → (Upload), 🔌 (Serial Monitor).

## 4. Setup Firebase
1. https://console.firebase.google.com → **Add project**.
2. **Build → Realtime Database → Create database** (lokasi Singapore), mode *locked*.
3. **Build → Authentication → Sign-in method → Email/Password** → aktifkan, lalu *Add user* (email & password untuk alat).
4. **Project settings → General → Web API Key** → isi `FIREBASE_API_KEY`.
5. URL database (tab Realtime Database) → isi `FIREBASE_DATABASE_URL`.
6. Isi email/password user di `config.h`.
7. Tab **Rules**:
```json
{
  "rules": {
    ".read": "auth != null",
    ".write": "auth != null"
  }
}
```
8. Struktur data yang dihasilkan:
```
/monitor/terkini   -> suhu, kelembapan, status, waktu   (update tiap 5 dtk)
/monitor/riwayat/* -> data berkala tiap 60 dtk
/pengaturan/batas_peringatan  (angka, boleh kamu isi manual, default 30)
/pengaturan/batas_bahaya      (angka, default 35)
```

## 5. Perilaku Alat
| Kondisi | LED | Buzzer |
|---|---|---|
| Suhu < batas peringatan | Hijau | Mati |
| ≥ batas peringatan | Kuning | Bip pelan |
| ≥ batas bahaya | Merah | Bip cepat |
| Sensor tidak terbaca | Merah | Bip sedang + LCD "Sensor ERROR" |

## 6. Troubleshooting
- **Sensor ERROR**: tukar kabel A/B, cek baud 9600 dan alamat 1, pastikan GND bersama.
- **LCD kosong**: putar trimpot kontras di belakang LCD, atau ganti `LCD_ALAMAT` ke `0x3F`.
- **Firebase tidak terkirim**: cek API key, URL database, user Auth, dan jam NTP (WiFi harus terhubung).
- **Serial Monitor kosong**: pakai port UART, atau aktifkan `-DARDUINO_USB_CDC_ON_BOOT=1` jika memakai port USB native.
