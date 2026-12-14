#include "alarm_led_buzzer.h"
#include "config.h"

float batasPeringatan = BATAS_PERINGATAN_DEFAULT;
float batasBahaya     = BATAS_BAHAYA_DEFAULT;

static StatusAlarm statusSaatIni = STATUS_NORMAL;

void alarmInit() {
  pinMode(PIN_LED_HIJAU, OUTPUT);
  pinMode(PIN_LED_KUNING, OUTPUT);
  pinMode(PIN_LED_MERAH, OUTPUT);
  pinMode(PIN_BUZZER, OUTPUT);
  digitalWrite(PIN_LED_HIJAU, LOW);
  digitalWrite(PIN_LED_KUNING, LOW);
  digitalWrite(PIN_LED_MERAH, LOW);
  digitalWrite(PIN_BUZZER, LOW);
}

StatusAlarm alarmEvaluasi(float suhu) {
  if (suhu >= batasBahaya)     return STATUS_BAHAYA;
  if (suhu >= batasPeringatan) return STATUS_PERINGATAN;
  return STATUS_NORMAL;
}

void alarmTerapkan(StatusAlarm status) {
  statusSaatIni = status;
  digitalWrite(PIN_LED_HIJAU,  status == STATUS_NORMAL);
  digitalWrite(PIN_LED_KUNING, status == STATUS_PERINGATAN);
  digitalWrite(PIN_LED_MERAH,  status == STATUS_BAHAYA || status == STATUS_ERROR);
}

void alarmUpdate() {
  static unsigned long terakhir = 0;
  static bool nyala = false;
  unsigned long sekarang = millis();

  unsigned long interval = 0;
  if (statusSaatIni == STATUS_BAHAYA)          interval = 200;   // bip cepat
  else if (statusSaatIni == STATUS_PERINGATAN) interval = 800;   // bip pelan
  else if (statusSaatIni == STATUS_ERROR)      interval = 400;

  if (interval == 0) {
    digitalWrite(PIN_BUZZER, LOW);
    nyala = false;
    return;
  }
  if (sekarang - terakhir >= interval) {
    terakhir = sekarang;
    nyala = !nyala;
    digitalWrite(PIN_BUZZER, nyala);
  }
}

const char *alarmNama(StatusAlarm status) {
  switch (status) {
    case STATUS_NORMAL:     return "NORMAL";
    case STATUS_PERINGATAN: return "WASPADA";
    case STATUS_BAHAYA:     return "BAHAYA";
    default:                return "SENSOR ERR";
  }
}
