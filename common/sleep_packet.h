#ifndef AK820_SLEEP_PACKET_H
#define AK820_SLEEP_PACKET_H
#include "settings_packet.h"
/* Preserve the previously hardware-tested legacy sleep packet defaults. */
static inline int ak820_build_sleep_packet(uint8_t p[64], int code) {
    const ak820_settings s = {0, 0, 0, 0, code, 1};
    return ak820_build_settings_packet(p, &s);
}
#endif
