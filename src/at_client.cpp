#include "at_client.h"

ATClient::ATClient(Stream& stream, uint32_t timeoutMs)
: _stream(stream), _timeoutMs(timeoutMs) {}

void ATClient::begin() {
    // aktuell nichts nötig, Platzhalter für spätere Erweiterungen
}

void ATClient::setTimeout(uint32_t timeoutMs) {
    _timeoutMs = timeoutMs;
}

void ATClient::send(const char* cmd) {
    _stream.print(cmd);
    _stream.print("\r\n");
}

void ATClient::send(const String& cmd) {
    _stream.print(cmd);
    _stream.print("\r\n");
}

bool ATClient::available() {
    return _stream.available();
}

String ATClient::readLine() {
    String line;
    readLineInternal(line);
    return line;
}

bool ATClient::waitFor(const char* expected) {
    String line;
    uint32_t start = millis();

    while (millis() - start < _timeoutMs) {
        if (readLineInternal(line)) {
            if (line.indexOf(expected) >= 0) {
                return true;
            }
        }
        delay(1);
    }
    return false;
}

bool ATClient::query(const char* cmd, String& response) {
    send(cmd);

    String line;
    uint32_t start = millis();

    while (millis() - start < _timeoutMs) {
        if (readLineInternal(line)) {
            if (line == "OK") {
                return true;
            }
            if (line == "ERROR") {
                return false;
            }
            response = line;   // erste sinnvolle Antwort merken
        }
        delay(1);
    }
    return false;
}

bool ATClient::readLineInternal(String& line) {
    if (!_stream.available()) {
        return false;
    }

    line = _stream.readStringUntil('\n');
    line.trim();   // entfernt \r, Leerzeichen etc.
    return line.length() > 0;
}
