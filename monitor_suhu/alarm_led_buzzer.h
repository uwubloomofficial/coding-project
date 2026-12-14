#pragma once
#include <Arduino.h>

enum StatusAlarm { STATUS_NORMAL, STATUS_PERINGATAN, STATUS_BAHAYA, STATUS_ERROR };

extern float batasPeringatan;
extern float batasBahaya;

void alarmInit();
StatusAlarm alarmEvaluasi(float suhu);
void alarmTerapkan(StatusAlarm status);   // set LED
void alarmUpdate();                       // panggil terus di loop (buzzer non-blocking)
const char *alarmNama(StatusAlarm status);
