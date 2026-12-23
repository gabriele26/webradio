#include <WiFi.h>
#include "Audio.h"

#define I2S_BCLK 5
#define I2S_LRC  6
#define I2S_DOUT 7

// LED RGB a bordo: GPIO48 sulla DevKitC-1 v1.0, GPIO38 sulla v1.1
#define LED_RGB  48
#define LED_LUM  30   // luminosità 0-255

const char* ssid     = "IntelligentCPS1";
const char* password = "wella123456";
const char* url      = "http://icecast.unitedradio.it/Radio105.mp3";

Audio audio;
bool connesso = false;

void setLed(uint8_t r, uint8_t g, uint8_t b) {
#if ESP_ARDUINO_VERSION_MAJOR >= 3
  rgbLedWrite(LED_RGB, r, g, b);
#else
  neopixelWrite(LED_RGB, r, g, b);
#endif
}

// Aggiorna il LED solo quando lo stato del WiFi cambia
void controllaWiFi() {
  bool ora = (WiFi.status() == WL_CONNECTED);
  if (ora == connesso) return;
  connesso = ora;

  if (connesso) {
    setLed(0, LED_LUM, 0);       // verde
    Serial.println("\nWiFi connesso");
    audio.connecttohost(url);    // avvia (o riavvia) lo stream
  } else {
    setLed(LED_LUM, 0, 0);       // rosso
    Serial.println("WiFi disconnesso");
    audio.stopSong();
  }
}

void setup() {
  Serial.begin(115200);
  delay(1000);

  setLed(LED_LUM, 0, 0);         // rosso all'avvio

  Serial.printf("PSRAM: %d byte\n", ESP.getPsramSize());

  audio.setPinout(I2S_BCLK, I2S_LRC, I2S_DOUT);
  audio.setVolume(18); // 0-21

  WiFi.mode(WIFI_STA);
  WiFi.setAutoReconnect(true);
  WiFi.begin(ssid, password);
}

void loop() {
  controllaWiFi();
  audio.loop();
  vTaskDelay(1);
}

void audio_info(const char *info)           { Serial.print("info: ");     Serial.println(info); }
void audio_showstation(const char *info)    { Serial.print("stazione: "); Serial.println(info); }
void audio_showstreamtitle(const char *info){ Serial.print("titolo: ");   Serial.println(info); }