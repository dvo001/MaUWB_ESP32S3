#include <Arduino.h>
#include "at_client.h"

ATClient at(Serial, 1000);

void setup() {
    Serial.begin(115200);
    while (!Serial) delay(10);

    at.begin();

    Serial.println("MaUWB AT-Client Test");

    // Basis-Test
    at.send("AT");
    if (at.waitFor("OK")) {
        Serial.println("AT OK");
    } else {
        Serial.println("AT TIMEOUT");
    }

    String response;
    if (at.query("AT+VER?", response)) {
        Serial.print("Version: ");
        Serial.println(response);
    }
}

void loop() {
    // Passiv mitlesen (z. B. Streaming-Positionen)
    if (at.available()) {
        String line = at.readLine();
        Serial.print("UWB: ");
        Serial.println(line);
    }
}
