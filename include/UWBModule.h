#ifndef UWB_MODULE_H
#define UWB_MODULE_H

#include <cstddef>
#include <cstdint>

// Forward-declare DW1000 device type from the vendor library so callers can use pointer.
class DW1000Device;

class UWBModule {
public:
    static void begin(int irqPin, int rstPin, int csPin);
    static void select(int csPin);
    static void setup();
    static bool readDeviceId(uint8_t* buf, size_t len);
    static void getEUI(uint8_t* eui);
    static void readBytes(uint16_t reg, uint8_t sub, uint8_t* buf, size_t len);

    // Ranging helpers
    static void initRanging(int rstPin, int csPin, int irqPin);
    static DW1000Device* getDistantDevice();
};

#endif // UWB_MODULE_H
