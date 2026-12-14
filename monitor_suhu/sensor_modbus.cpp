#include "sensor_modbus.h"
#include "config.h"

// Sensor XY-MD02 : Modbus RTU, 9600 8N1, alamat default 1
// Input register 0x0001 = suhu (x10), 0x0002 = kelembapan (x10)

static uint16_t hitungCRC16(const uint8_t *buf, size_t len) {
  uint16_t crc = 0xFFFF;
  for (size_t i = 0; i < len; i++) {
    crc ^= buf[i];
    for (int j = 0; j < 8; j++) {
      if (crc & 1) crc = (crc >> 1) ^ 0xA001;
      else         crc >>= 1;
    }
  }
  return crc;
}

void sensorInit() {
  Serial1.begin(MODBUS_BAUD, SERIAL_8N1, PIN_RS485_RX, PIN_RS485_TX);
}

bool sensorBaca(DataSensor &data) {
  data.valid = false;

  // Frame permintaan: ID, fungsi 0x04, alamat 0x0001, jumlah 2, CRC
  uint8_t req[8] = {MODBUS_ID, 0x04, 0x00, 0x01, 0x00, 0x02, 0, 0};
  uint16_t crc = hitungCRC16(req, 6);
  req[6] = crc & 0xFF;
  req[7] = crc >> 8;

  while (Serial1.available()) Serial1.read();   // bersihkan buffer
  Serial1.write(req, sizeof(req));
  Serial1.flush();

  // Respon: ID, 0x04, 0x04, T_hi, T_lo, H_hi, H_lo, CRC_lo, CRC_hi (9 byte)
  uint8_t res[9];
  size_t n = 0;
  unsigned long mulai = millis();
  while (n < sizeof(res) && millis() - mulai < 500) {
    if (Serial1.available()) res[n++] = Serial1.read();
  }
  if (n < sizeof(res)) return false;
  if (res[0] != MODBUS_ID || res[1] != 0x04 || res[2] != 0x04) return false;

  uint16_t crcRes = res[7] | (res[8] << 8);
  if (crcRes != hitungCRC16(res, 7)) return false;

  int16_t rawSuhu = (int16_t)((res[3] << 8) | res[4]);   // bisa negatif
  uint16_t rawHum = (res[5] << 8) | res[6];

  data.suhu       = rawSuhu / 10.0f;
  data.kelembapan = rawHum / 10.0f;
  data.valid      = true;
  return true;
}
