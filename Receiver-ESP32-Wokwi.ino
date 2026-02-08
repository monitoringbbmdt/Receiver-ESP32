#include <WiFi.h>
#include <HTTPClient.h>

/* =======================
   KONFIGURASI WIFI WOKWI
   ======================= */
const char* ssid = "Wokwi-GUEST";
const char* password = "";

/* =======================
   KONFIGURASI SERVER
   ======================= */
const char* host = "https://erp.monitoring-bbm.site/API/upload.php";

/* =======================
   DATA STATIC
   ======================= */
String nik = "K01";
String companyname = "Perusahaan Tambang A";

/* =======================
   INTERVAL KIRIM DATA
   ======================= */
unsigned long lastSend = 0;
const unsigned long interval = 5000;

void setup() {
  Serial.begin(115200);
  delay(1000);

  Serial.println("=== ESP32 WOKWI START ===");

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nWiFi Connected!");
  Serial.print("IP Address: ");
  Serial.println(WiFi.localIP());

  randomSeed(millis());
}

void loop() {
  if (millis() - lastSend >= interval) {
    lastSend = millis();

    // Generate BBM random (misal 300 - 1000)
    int bbmRandom = random(300, 1000);

    // Bangun string data otomatis
    String dataReceived =
      "NIK:" + nik +
      " BBM:" + String(bbmRandom);

    Serial.println("\nData otomatis dibuat:");
    Serial.println(dataReceived);

    processData(dataReceived);
  }
}

/* =======================
   PROSES DATA
   ======================= */
void processData(String dataReceived) {
  int nikIndex = dataReceived.indexOf("NIK:");
  int bbmIndex = dataReceived.indexOf("BBM:");

  if (nikIndex == -1 || bbmIndex == -1) {
    Serial.println("❌ Format data tidak valid");
    return;
  }

  String bbmValue = dataReceived.substring(bbmIndex + 4);
  bbmValue.trim();

  Serial.println("NIK        : " + nik);
  Serial.println("Level BBM  : " + bbmValue + " liter");

  if (WiFi.status() == WL_CONNECTED) {
    sendData(nik, bbmValue);
  } else {
    Serial.println("❌ WiFi terputus");
  }
}

/* =======================
   KIRIM DATA KE SERVER
   ======================= */
void sendData(String nik, String bbm) {
  HTTPClient http;

  http.begin(host);
  http.addHeader("Content-Type", "application/x-www-form-urlencoded");

  String postData =
    "NIK=" + nik +
    "&companyname=" + companyname +
    "&BBM=" + bbm;

  Serial.println("Mengirim data...");
  int httpResponseCode = http.POST(postData);

  if (httpResponseCode > 0) {
    Serial.println("HTTP Code : " + String(httpResponseCode));
    Serial.println("Response  : " + http.getString());
  } else {
    Serial.println("❌ Gagal kirim data");
  }

  http.end();
}