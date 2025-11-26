#include <WiFi.h>
#include <HTTPClient.h>
#include <Update.h>

const char* ssid = "ptcL";
const char* password = "12345678";

// URL of firmware.bin from GitHub Release
String firmwareURL = "https://github.com/Kumaillx/esp32-ota-firmware/releases/download/v1.0/firmware.bin";

// ===========================
//   Perform OTA Update
// ===========================
void checkForOTA() {
  Serial.println("Checking for OTA...");

  HTTPClient http;
  http.setFollowRedirects(HTTPC_STRICT_FOLLOW_REDIRECTS);
  http.begin(firmwareURL);
  

  int httpCode = http.GET();
  if (httpCode != 200) {
    Serial.println("Failed to download firmware. HTTP Code: " + String(httpCode));
    return;
  }

  int contentLength = http.getSize();
  if (contentLength <= 0) {
    Serial.println("Invalid content length");
    return;
  }

  WiFiClient *stream = http.getStreamPtr();

  if (!Update.begin(contentLength)) {
    Serial.println("Not enough space for OTA");
    return;
  }

  Serial.println("Starting OTA...");

  size_t written = Update.writeStream(*stream);

  if (written == contentLength) {
    Serial.println("OTA written: " + String(written) + " bytes");

    if (Update.end() && Update.isFinished()) {
      Serial.println("OTA SUCCESS! Rebooting...");
      delay(1000);
      ESP.restart();
    }
  } else {
    Serial.println("OTA FAILED. Bytes written: " + String(written));
  }

  http.end();
}

// ===========================
//   WiFi Setup
// ===========================
void setup() {
  Serial.begin(115200);

  WiFi.begin(ssid, password);
  Serial.print("Connecting to WiFi");

  while (WiFi.status() != WL_CONNECTED) {
    delay(500);
    Serial.print(".");
  }

  Serial.println("\nConnected!");
}

// ===========================
//   LOOP — Check OTA
// ===========================
void loop() {
  checkForOTA();

  // Only check once per boot (optional)
  while (true) delay(1000);
}
