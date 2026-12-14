#pragma once
#include <Arduino.h>

void displayInit();
void displayPesan(const char *baris1, const char *baris2);
void displayData(float suhu, float hum, const char *status, bool wifiOk, bool firebaseOk);
