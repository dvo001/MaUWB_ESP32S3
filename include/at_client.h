#pragma once

#include <Arduino.h>

class ATClient {
public:
    explicit ATClient(Stream& stream, uint32_t timeoutMs = 1000);

    // Basis
    void begin();
    void setTimeout(uint32_t timeoutMs);

    // Senden
    void send(const char* cmd);
    void send(const String& cmd);

    // Lesen
    bool available();
    String readLine();

    // High-Level
    bool waitFor(const char* expected);
    bool query(const char* cmd, String& response);

private:
    Stream& _stream;
    uint32_t _timeoutMs;

    bool readLineInternal(String& line);
};
