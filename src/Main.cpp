#include <Arduino.h>
#include <SPI.h>
#include "UWBModule.h"
#include "common.h"

// Uses pin definitions from include/common.h (DW1000_* macros)

static void dumpBytes(const uint8_t* b, size_t n) {
  for (size_t i = 0; i < n; i++) {
    if (b[i] < 16) Serial.print('0');
    Serial.print(b[i], HEX);
    if (i + 1 < n) Serial.print(':');
  }
}

static bool readDw1000Basics() {
  // 1) DW1000 Core-Init über Library
  UWBModule::begin(DW1000_IRQ_PIN, DW1000_RST_PIN);
  UWBModule::select(DW1000_CS_PIN);

  // 2) Setup (setzt Standard-Konfigurationen + SPI Timing)
  DW1000.setup();

  // 3) Register lesen: Device-ID (DEV_ID, 4 Byte)
  uint8_t devId[4] = {0};
  UWBModule::readDeviceId(devId, sizeof(devId));

  Serial.print("DEV_ID: 0x");
  for (int i = 3; i >= 0; --i) { // DW1000 often displayed MSB..LSB
    if (devId[i] < 16) Serial.print('0');
    Serial.print(devId[i], HEX);
  }
  Serial.println();

  bool all00 = true, allFF = true;
  for (auto v : devId) {
    if (v != 0x00) all00 = false;
    if (v != 0xFF) allFF = false;
  }
  if (all00 || allFF) {
    Serial.println("WARNUNG: DEV_ID wirkt unplausibel (alles 00 oder FF). Prüfe CSN/MISO/MOSI/CLK, 3V3, GND, RSTN.");
    return false;
  }

  uint8_t eui[8] = {0};
  UWBModule::getEUI(eui);
  Serial.print("EUI: ");
  dumpBytes(eui, sizeof(eui));
  Serial.println();

  uint8_t sysStatus[5] = {0};
  UWBModule::readBytes(SYS_STATUS, NO_SUB, sysStatus, sizeof(sysStatus));
  Serial.print("SYS_STATUS: 0x");
  for (int i = 4; i >= 0; --i) {
    if (sysStatus[i] < 16) Serial.print('0');
    Serial.print(sysStatus[i], HEX);
  }
  Serial.println();

  return true;
}

void setup() {
  Serial.begin(115200);
  delay(500);

  Serial.println();
  Serial.println("DW1000/MAX2001 SPI Test (ESP32-S3 DevKit C)");
  Serial.println("-----------------------------------------");

  // Initialize SPI using pins from common
  SPI.begin(DW1000_SCLK_PIN, DW1000_MISO_PIN, DW1000_MOSI_PIN);

  // Optional: sauberen Reset-Puls geben (RSTN ist aktiv-low)
  pinMode(DW1000_RST_PIN, OUTPUT);
  digitalWrite(DW1000_RST_PIN, LOW);
  delay(10);
  digitalWrite(DW1000_RST_PIN, HIGH);
  delay(10);

  bool ok = false;
  for (int attempt = 1; attempt <= 3; ++attempt) {
    Serial.print("Init attempt ");
    Serial.print(attempt);
    Serial.println("...");
    ok = readUwbBasics();
    if (ok) break;
    delay(300);
  }

  if (ok) {
    Serial.println("OK: DW1000 antwortet plausibel ueber SPI.");
  } else {
    Serial.println("FEHLER: Keine plausible Antwort. Verdrahtung/Versorgung prüfen.");
  }
}

void loop() {
  uint8_t devId[4] = {0};
  UWBModule::readDeviceId(devId, sizeof(devId));

  Serial.print("Heartbeat DEV_ID: 0x");
  for (int i = 3; i >= 0; --i) {
    if (devId[i] < 16) Serial.print('0');
    Serial.print(devId[i], HEX);
  }
  Serial.println();

  delay(2000);
}
