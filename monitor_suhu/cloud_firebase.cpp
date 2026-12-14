#include "cloud_firebase.h"
#include "config.h"
#include <WiFi.h>
#include <time.h>
#include <Firebase_ESP_Client.h>
#include <addons/TokenHelper.h>

static FirebaseData fbdo;
static FirebaseAuth auth;
static FirebaseConfig fbConfig;

void cloudInit() {
  WiFi.mode(WIFI_STA);
  WiFi.begin(WIFI_SSID, WIFI_PASSWORD);
  Serial.print("Menyambung WiFi");
  unsigned long mulai = millis();
  while (WiFi.status() != WL_CONNECTED && millis() - mulai < 15000) {
    delay(300);
    Serial.print(".");
  }
  Serial.println(WiFi.status() == WL_CONNECTED ? " OK" : " GAGAL (lanjut offline)");

  configTime(7 * 3600, 0, "pool.ntp.org", "time.google.com");   // WIB

  fbConfig.api_key = FIREBASE_API_KEY;
  fbConfig.database_url = FIREBASE_DATABASE_URL;
  auth.user.email = FIREBASE_USER_EMAIL;
  auth.user.password = FIREBASE_USER_PASSWORD;
  fbConfig.token_status_callback = tokenStatusCallback;

  Firebase.begin(&fbConfig, &auth);
  Firebase.reconnectNetwork(true);
}

bool cloudWifiOk() {
  return WiFi.status() == WL_CONNECTED;
}

bool cloudFirebaseSiap() {
  return cloudWifiOk() && Firebase.ready();
}

static void isiJson(FirebaseJson &json, float suhu, float hum, const char *status) {
  json.set("suhu", suhu);
  json.set("kelembapan", hum);
  json.set("status", status);
  json.set("waktu", (int)time(nullptr));   // epoch detik
}

bool cloudKirimLive(float suhu, float hum, const char *status) {
  if (!cloudFirebaseSiap()) return false;
  FirebaseJson json;
  isiJson(json, suhu, hum, status);
  bool ok = Firebase.RTDB.setJSON(&fbdo, "/monitor/terkini", &json);
  if (!ok) Serial.println(fbdo.errorReason());
  return ok;
}

bool cloudKirimRiwayat(float suhu, float hum, const char *status) {
  if (!cloudFirebaseSiap()) return false;
  FirebaseJson json;
  isiJson(json, suhu, hum, status);
  bool ok = Firebase.RTDB.pushJSON(&fbdo, "/monitor/riwayat", &json);
  if (!ok) Serial.println(fbdo.errorReason());
  return ok;
}

void cloudAmbilBatas(float &peringatan, float &bahaya) {
  if (!cloudFirebaseSiap()) return;
  if (Firebase.RTDB.getFloat(&fbdo, "/pengaturan/batas_peringatan")) peringatan = fbdo.to<float>();
  if (Firebase.RTDB.getFloat(&fbdo, "/pengaturan/batas_bahaya"))     bahaya     = fbdo.to<float>();
}
