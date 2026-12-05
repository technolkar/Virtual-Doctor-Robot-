// =====================================================================
// Virtual Doctor Robot - PCB version (Design B): Blynk control of 8 relays
// ---------------------------------------------------------------------
// Board:    NodeMCU ESP8266 (one sketch per NodeMCU, 2 NodeMCUs on the PCB)
// Relays:   two 4-channel relay modules per NodeMCU, active-LOW
//           (LOW = relay ON, HIGH = relay OFF; all start OFF)
//   Relay module A               Relay module B
//   K1  GPIO16 / D0              K5  GPIO2  / D4
//   K2  GPIO5  / D1              K6  GPIO14 / D5
//   K3  GPIO4  / D2              K7  GPIO12 / D6
//   K4  GPIO0  / D3              K8  GPIO13 / D7
// No manual switches: the robot is controlled only from the Blynk app.
// Serial:   9600 baud
//
// Blynk buttons (set each button to "Switch" mode, OFF = 0, ON = 1):
//   V1 - V8  ->  relays K1 - K8
//
// What each relay does (set NODE below before uploading):
//   NODE 1 (U1, base + mast):  K1/K2 left motors CW/CCW, K3/K4 right motors CW/CCW,
//                              K5/K6 mast CW/CCW, K7 LED lights, K8 cooling fans
//   NODE 2 (U2, drawers):      K1/K2 drawer 1 open/close, K3/K4 drawer 2,
//                              K5/K6 drawer 3, K7/K8 drawer 4
//
// Safety interlock: the two relays of one motor (CW/CCW or open/close) are
// never ON together. Switching one ON switches its partner OFF and updates
// the app. (With the relay H-bridge wiring, both ON would only brake the
// motor, but the interlock keeps the behaviour predictable.)
//
// Before uploading: set NODE, YOUR_AUTH_TOKEN, YOUR_WIFI_SSID and
// YOUR_WIFI_PASSWORD below. Each NodeMCU needs its own Blynk auth token.
//
// Author: Technolokar (Ajay Arjun Mannolkar)
// =====================================================================

#define NODE 1   // 1 = base, mast, lights, fans   |   2 = medicine drawers

//#define BLYNK_PRINT Serial
#include <ESP8266WiFi.h>
#include <BlynkSimpleEsp8266.h>

#define AUTH      "YOUR_AUTH_TOKEN"     // Blynk auth token of THIS NodeMCU
#define WIFI_SSID "YOUR_WIFI_SSID"      // Wi-Fi name
#define WIFI_PASS "YOUR_WIFI_PASSWORD"  // Wi-Fi password

const int NUM_RELAYS = 8;

// Relay pins in order K1 ... K8 (must match the PCB)
const int relayPin[NUM_RELAYS] = { 16, 5, 4, 0, 2, 14, 12, 13 };  // D0 D1 D2 D3 D4 D5 D6 D7

// Interlock partner of each relay (-1 = no partner)
#if NODE == 1
const int partner[NUM_RELAYS] = { 1, 0, 3, 2, 5, 4, -1, -1 };  // K7 lights, K8 fans are independent
#else
const int partner[NUM_RELAYS] = { 1, 0, 3, 2, 5, 4, 7, 6 };    // every drawer has open/close
#endif

bool relayOn[NUM_RELAYS] = { false };  // current state of each relay

BlynkTimer timer;

// Switch one relay and keep the app button in sync
void setRelay(int i, bool on) {
  relayOn[i] = on;
  digitalWrite(relayPin[i], on ? LOW : HIGH);  // active-LOW modules
  if (Blynk.connected()) {
    Blynk.virtualWrite(V1 + i, on ? 1 : 0);
  }
  Serial.print("K");
  Serial.print(i + 1);
  Serial.println(on ? " ON" : " OFF");
}

// Handle a button from the app, applying the interlock
void handleButton(int i, int value) {
  bool on = (value == 1);
  if (on && partner[i] >= 0 && relayOn[partner[i]]) {
    setRelay(partner[i], false);  // switch the opposite direction OFF first
    delay(50);                    // let the relay contact open
  }
  setRelay(i, on);
}

BLYNK_WRITE(V1) { handleButton(0, param.asInt()); }
BLYNK_WRITE(V2) { handleButton(1, param.asInt()); }
BLYNK_WRITE(V3) { handleButton(2, param.asInt()); }
BLYNK_WRITE(V4) { handleButton(3, param.asInt()); }
BLYNK_WRITE(V5) { handleButton(4, param.asInt()); }
BLYNK_WRITE(V6) { handleButton(5, param.asInt()); }
BLYNK_WRITE(V7) { handleButton(6, param.asInt()); }
BLYNK_WRITE(V8) { handleButton(7, param.asInt()); }

// After (re)connecting: show the real relay states in the app
BLYNK_CONNECTED() {
  for (int i = 0; i < NUM_RELAYS; i++) {
    Blynk.virtualWrite(V1 + i, relayOn[i] ? 1 : 0);
  }
}

// Safety: if the connection to Blynk is lost, stop every motor
// (relays without a partner, like lights and fans, stay as they are)
void checkBlynkStatus() {  // called every 3 seconds
  if (!Blynk.connected()) {
    for (int i = 0; i < NUM_RELAYS; i++) {
      if (relayOn[i] && partner[i] >= 0) {
        relayOn[i] = false;
        digitalWrite(relayPin[i], HIGH);
      }
    }
  }
}

void setup() {
  Serial.begin(9600);

  // All relays OFF before the pins become outputs (active-LOW)
  for (int i = 0; i < NUM_RELAYS; i++) {
    digitalWrite(relayPin[i], HIGH);
    pinMode(relayPin[i], OUTPUT);
    digitalWrite(relayPin[i], HIGH);
  }

  WiFi.begin(WIFI_SSID, WIFI_PASS);
  Blynk.config(AUTH);
  timer.setInterval(3000L, checkBlynkStatus);
}

void loop() {
  if (WiFi.status() == WL_CONNECTED) {
    Blynk.run();
  }
  timer.run();
}
