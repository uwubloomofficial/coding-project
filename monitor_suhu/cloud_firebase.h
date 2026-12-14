#pragma once
#include <Arduino.h>

void cloudInit();
bool cloudWifiOk();
bool cloudFirebaseSiap();
bool cloudKirimLive(float suhu, float hum, const char *status);
bool cloudKirimRiwayat(float suhu, float hum, const char *status);
void cloudAmbilBatas(float &peringatan, float &bahaya);
