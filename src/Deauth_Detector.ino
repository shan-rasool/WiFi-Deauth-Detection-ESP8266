/*
 * ESP8266 Deauthentication Attack Detector
 * ------------------------------------------------------------
 * Educational wireless intrusion-detection prototype.
 *
 * Hardware:
 *   - NodeMCU / ESP8266
 *   - Red LED + 220 ohm resistor
 *   - Active buzzer (3.3 V compatible or transistor-driven module)
 *
 * Detection:
 *   IEEE 802.11 Management frame (type 0)
 *   Deauthentication subtype = 12 (0x0C)
 *
 * The detector counts deauthentication frames during a one-second
 * observation window. If the count reaches the configured threshold,
 * the red LED and buzzer are activated for ALERT_HOLD_MS.
 *
 * The device cycles through 2.4 GHz channels to observe traffic.
 * For a focused lab demonstration, set CHANNEL_HOPPING to false and
 * choose the test AP channel in FIXED_CHANNEL.
 *
 * Use only on networks and in environments where you have permission
 * to monitor and test wireless traffic.
 */

#include <Arduino.h>
#include <ESP8266WiFi.h>

extern "C" {
  #include "user_interface.h"
}

// ----------------------- Hardware -----------------------
#define RED_LED_PIN D1
#define BUZZER_PIN  D2

// ----------------------- Detection ----------------------
const uint8_t DEAUTH_SUBTYPE = 12;       // 0x0C
const uint8_t MANAGEMENT_TYPE = 0;

const uint16_t DEAUTH_THRESHOLD = 10;     // frames per window
const uint32_t WINDOW_MS = 1000;
const uint32_t ALERT_HOLD_MS = 2500;

// ----------------------- Channel scan -------------------
const bool CHANNEL_HOPPING = true;
const uint8_t FIXED_CHANNEL = 6;
const uint8_t FIRST_CHANNEL = 1;
const uint8_t LAST_CHANNEL = 13;
const uint32_t CHANNEL_DWELL_MS = 250;

// ----------------------- Shared state -------------------
volatile uint16_t deauthCount = 0;

uint32_t windowStart = 0;
uint32_t channelTimer = 0;
uint32_t alertUntil = 0;
uint8_t currentChannel = FIXED_CHANNEL;

// ESP8266 promiscuous callback.
// The first 12 bytes are the RX control metadata; the 802.11 frame
// begins at buf + 12 for the ESP8266 SDK sniffer format used here.
void ICACHE_FLASH_ATTR snifferCallback(uint8_t *buf, uint16_t len) {
  if (buf == nullptr || len < 14) {
    return;
  }

  const uint8_t *frame = buf + 12;
  const uint16_t frameControl =
      static_cast<uint16_t>(frame[0]) |
      (static_cast<uint16_t>(frame[1]) << 8);

  const uint8_t type = (frameControl >> 2) & 0x03;
  const uint8_t subtype = (frameControl >> 4) & 0x0F;

  if (type == MANAGEMENT_TYPE && subtype == DEAUTH_SUBTYPE) {
    if (deauthCount < 65535) {
      deauthCount++;
    }
  }
}

void setAlert(bool enabled) {
  digitalWrite(RED_LED_PIN, enabled ? HIGH : LOW);
  digitalWrite(BUZZER_PIN, enabled ? HIGH : LOW);
}

void changeChannel() {
  if (!CHANNEL_HOPPING) {
    return;
  }

  const uint32_t now = millis();

  if (now - channelTimer >= CHANNEL_DWELL_MS) {
    channelTimer = now;

    currentChannel++;
    if (currentChannel > LAST_CHANNEL) {
      currentChannel = FIRST_CHANNEL;
    }

    wifi_set_channel(currentChannel);
  }
}

void evaluateWindow() {
  const uint32_t now = millis();

  if (now - windowStart < WINDOW_MS) {
    return;
  }

  // Briefly stop capture while reading/resetting the shared counter.
  wifi_promiscuous_enable(0);

  const uint16_t observed = deauthCount;
  deauthCount = 0;
  windowStart = now;

  wifi_promiscuous_enable(1);

  Serial.print("Channel: ");
  Serial.print(currentChannel);
  Serial.print(" | Deauth frames in window: ");
  Serial.println(observed);

  if (observed >= DEAUTH_THRESHOLD) {
    alertUntil = now + ALERT_HOLD_MS;

    Serial.println("ALERT: Possible deauthentication attack detected.");
    setAlert(true);
  }
}

void setup() {
  Serial.begin(115200);
  delay(100);

  pinMode(RED_LED_PIN, OUTPUT);
  pinMode(BUZZER_PIN, OUTPUT);
  setAlert(false);

  Serial.println();
  Serial.println("==============================================");
  Serial.println(" ESP8266 Deauthentication Attack Detector");
  Serial.println("==============================================");

  // Disable normal Wi-Fi operation before enabling promiscuous mode.
  WiFi.mode(WIFI_OFF);
  delay(100);

  wifi_set_opmode(STATION_MODE);
  wifi_promiscuous_enable(0);

  wifi_set_promiscuous_rx_cb(snifferCallback);

  currentChannel = CHANNEL_HOPPING ? FIRST_CHANNEL : FIXED_CHANNEL;
  wifi_set_channel(currentChannel);

  wifi_promiscuous_enable(1);

  windowStart = millis();
  channelTimer = millis();

  Serial.print("Monitoring channel: ");
  Serial.println(currentChannel);
  Serial.println("Monitoring started...");
}

void loop() {
  changeChannel();
  evaluateWindow();

  if (alertUntil != 0 && millis() >= alertUntil) {
    alertUntil = 0;
    setAlert(false);
  }

  yield();
}
