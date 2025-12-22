#include "UWBModule.h"

// Current implementation delegates to the vendored DW1000 library.
// Replace this file's implementation with Makerfabs MaUWB-specific calls
// when the MaUWB library is available. This wrapper centralizes
// hardware and library differences so the rest of the codebase stays
// unchanged.

// If you want to use the Makerfabs MaUWB library, define `USE_MAUWB`
// in `platformio.ini` build_flags (or via an environment). When
// `USE_MAUWB` is defined, implement the calls below using the
// MaUWB API. The current `#else` block keeps existing DW1000 behaviour.

#ifdef USE_MAUWB
// Simple MaUWB AT-mode serial integration
#include <HardwareSerial.h>

static HardwareSerial MaUWBSerial(1); // Use UART1 by default

static String sendAT(const String &cmd, unsigned long timeout = 500) {
    while (MaUWBSerial.available()) MaUWBSerial.read();
    MaUWBSerial.print(cmd);
    MaUWBSerial.print("\r\n");
    unsigned long start = millis();
    String resp;
    while (millis() - start < timeout) {
        while (MaUWBSerial.available()) {
            char c = (char)MaUWBSerial.read();
            resp += c;
        }
        if (resp.indexOf("OK") >= 0 || resp.indexOf("ERROR") >= 0) break;
    }
    return resp;
}

void UWBModule::begin(int irqPin, int rstPin, int csPin) {
    // Initialize UART to MaUWB module. Default baud 115200.
    MaUWBSerial.begin(115200, SERIAL_8N1, MAUWB_RX_PIN, MAUWB_TX_PIN);
    delay(50);
    // Basic check
    sendAT("AT?", 200);
}

void UWBModule::select(int csPin) {
    // Not applicable for AT-mode module; no-op
}

void UWBModule::setup() {
    // Example: restore defaults and set reporting on
    sendAT("AT+RESTORE", 1000);
    sendAT("AT+SETRPT=1", 200);
}

bool UWBModule::readDeviceId(uint8_t* buf, size_t len) {
    if (len < 4) return false;
    String resp = sendAT("AT+GETID", 300);
    // Expected numeric response; parse hex or decimal from resp
    // Fallback: fill zeros if unknown
    buf[0] = buf[1] = buf[2] = buf[3] = 0;
    int parsed = 0;
    // try to extract first number from resp
    for (size_t i = 0; i < resp.length() && parsed < 4; ++i) {
        char c = resp[i];
        if (isxdigit(c)) {
            // naive: set bytes from ascii if available
            buf[parsed++] = (uint8_t)c;
        }
    }
    return true;
}

void UWBModule::getEUI(uint8_t* eui) {
    String resp = sendAT("AT+GETEUI", 300);
    // parse hex bytes from response into eui[]; best-effort
    int idx = 0;
    String token;
    for (size_t i = 0; i < resp.length() && idx < 8; ++i) {
        char c = resp[i];
        if (isxdigit(c)) token += c;
        else if (!token.isEmpty()) {
            eui[idx++] = (uint8_t) strtol(token.c_str(), NULL, 16);
            token = "";
        }
    }
    if (!token.isEmpty() && idx < 8) {
        eui[idx++] = (uint8_t) strtol(token.c_str(), NULL, 16);
    }
}

void UWBModule::readBytes(uint16_t reg, uint8_t sub, uint8_t* buf, size_t len) {
    // No direct register access in AT mode; try AT+READREG=<reg>
    char cmd[32];
    snprintf(cmd, sizeof(cmd), "AT+READREG=%u", (unsigned)reg);
    String resp = sendAT(String(cmd), 300);
    // naive parsing: fill buffer with response bytes if hex tokens found
    int idx = 0; String token;
    for (size_t i = 0; i < resp.length() && idx < (int)len; ++i) {
        char c = resp[i];
        if (isxdigit(c)) token += c;
        else if (!token.isEmpty()) {
            buf[idx++] = (uint8_t) strtol(token.c_str(), NULL, 16);
            token = "";
        }
    }
    if (!token.isEmpty() && idx < (int)len) buf[idx++] = (uint8_t) strtol(token.c_str(), NULL, 16);
}

void UWBModule::initRanging(int rstPin, int csPin, int irqPin) {
    // Configure MaUWB as anchor/tag via AT commands as needed
    // Example to set role=anchor(1) and default params:
    sendAT("AT+SETCFG=0,1,0,1", 200);
    sendAT("AT+SETCAP=10,15", 200);
}

DW1000Device* UWBModule::getDistantDevice() {
    // MaUWB reports ranges asynchronously; this wrapper does not provide
    // a DW1000Device-compatible pointer. Return nullptr to indicate
    // caller should be adapted to MaUWB's reporting mechanism.
    return nullptr;
}

#else

#include <DW1000.h>
#include <DW1000Ranging.h>

void UWBModule::begin(int irqPin, int rstPin, int csPin) {
    DW1000.begin(irqPin, rstPin);
    DW1000.select(csPin);
}

void UWBModule::select(int csPin) {
    DW1000.select(csPin);
}

void UWBModule::setup() {
    DW1000.setup();
}

bool UWBModule::readDeviceId(uint8_t* buf, size_t len) {
    if (len < 4) return false;
    DW1000.readBytes(DEV_ID, NO_SUB, buf, 4);
    return true;
}

void UWBModule::getEUI(uint8_t* eui) {
    DW1000.getEUI(eui);
}

void UWBModule::readBytes(uint16_t reg, uint8_t sub, uint8_t* buf, size_t len) {
    DW1000.readBytes(reg, sub, buf, len);
}

void UWBModule::initRanging(int rstPin, int csPin, int irqPin) {
    DW1000Ranging.initCommunication(rstPin, csPin, irqPin);
}

DW1000Device* UWBModule::getDistantDevice() {
    return DW1000Ranging.getDistantDevice();
}

#endif

