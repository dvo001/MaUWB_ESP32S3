<!-- Auto-generated guidance for AI coding agents. Update only with clear, discoverable facts. -->
# Copilot instructions for MaUWB_ESP32S3

This project is an embedded PlatformIO/Arduino ESP32-S3 firmware. Be concise and edit only discoverable patterns.

- **Primary build env:** `mauwb_esp32s3` in [platformio.ini](platformio.ini).
- **Active sources (snapshot):** `tmp/src`, `tmp/include`, `tmp/lib` — many examples and libraries live under `tmp/` (e.g., [tmp/src/Main.cpp](tmp/src/Main.cpp#L1-L80)).
- **Key components:** `NetworkModule`, `MQTTModule`, `DistanceModule`, `DisplayModule`, `Webservermodule` (see `tmp/src/*` and `tmp/include/*`). Modules expose `begin()`/`reconnect()`/`publish()` style methods.
- **HW-specific code:** DW1000 SPI mapping and low-level checks are in [tmp/src/Main.cpp](tmp/src/Main.cpp#L1-L120). Do not change SPI pin constants (`PIN_SCK`, `PIN_MOSI`, `PIN_MISO`, `PIN_SS`) without confirming wiring.
- **Local libraries:** `tmp/lib/DW1000` and `tmp/lib/ArduinoJson` are vendored. Changes here affect builds directly; maintain API compatibility.
- **Build & flash commands:** use PlatformIO from the repo root:

```
pio run -e mauwb_esp32s3
pio run -e mauwb_esp32s3 -t upload
pio run -e mauwb_esp32s3 -t clean
pio device monitor -e mauwb_esp32s3
```

- **Serial settings:** `monitor_speed = 115200` and `monitor_filters = esp32_exception_decoder` in [platformio.ini](platformio.ini).
- **Include paths:** `platformio.ini` sets `-I include` and `lib_ldf_mode = chain+`. Prefer adding headers in `tmp/include` or `include` so PlatformIO finds them.
- **Coding patterns:** files follow header+implementation pairs (e.g., `MQTTModule.h`/`.cpp`). Module classes are lightweight wrappers around Arduino/ESP libraries (see [tmp/src/MQTTModule.cpp](tmp/src/MQTTModule.cpp#L1-L80)).
- **State & connectivity:** network logic waits for `WiFi.status() == WL_CONNECTED` before initializing MQTT; avoid blocking long on network calls — preserve retry/backoff behavior already present.
- **Testing & CI:** no automated tests detected. Manual verification is via serial logs and hardware integration (DW1000 board). Document any test scaffolding you add.
- **When editing:**
  - Prefer minimal, focused changes. Update `tmp/` files if they match the current working snapshot.
  - When changing build flags, update `platformio.ini` (root) and note monitor filters.
  - For DW1000 or SPI changes, include links to the wiring check in commit message and keep conservative retries/timeouts.

If any required information is missing (actual production source tree, CI config, or serial port specifics), ask the repo owner which tree (`src/` vs `tmp/src/`) is authoritative before large refactors.

---
If this file missed anything important, tell me which files or workflows to inspect and I'll iterate.
