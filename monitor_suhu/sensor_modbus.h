#pragma once
#include <Arduino.h>

struct DataSensor {
  float suhu;
  float kelembapan;
  bool  valid;
};

void sensorInit();
bool sensorBaca(DataSensor &data);
