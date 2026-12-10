#ifndef AK820_SETTINGS_PACKET_H
#define AK820_SETTINGS_PACKET_H
#include <stdint.h>
#include <string.h>
/* Reconstructed from the vendor settings routines at 0x414060 and 0x4142d0.
 * Indices in the wired payload exclude the Linux HIDAPI report ID.
 * The wireless buffer is an offline reconstruction, NOT an approved transport.
 */
typedef struct ak820_settings {
    int disable_alt_tab, disable_alt_f4, disable_win;
    int fn_switch, sleep, response;
} ak820_settings;
static inline int ak820_settings_valid(const ak820_settings *s) {
    return s && s->disable_alt_tab >= 0 && s->disable_alt_tab <= 1 &&
        s->disable_alt_f4 >= 0 && s->disable_alt_f4 <= 1 &&
        s->disable_win >= 0 && s->disable_win <= 1 &&
        s->fn_switch >= 0 && s->fn_switch <= 1 &&
        s->sleep >= 0 && s->sleep <= 3 && s->response >= 0 && s->response <= 5;
}
static inline int ak820_build_settings_packet(uint8_t p[64], const ak820_settings *s) {
    if (!p || !ak820_settings_valid(s)) return 0;
    memset(p, 0, 64);
    p[1] = 1;
    p[2] = (uint8_t)s->disable_alt_tab;
    p[3] = (uint8_t)s->disable_alt_f4;
    p[4] = (uint8_t)s->disable_win;
    p[5] = (uint8_t)s->fn_switch;
    p[6] = (uint8_t)s->sleep;
    p[8] = (uint8_t)s->response;
    p[62] = 0xaa; p[63] = 0x55;
    return 1;
}
/* Raw vendor buffer before transport/checksum processing. Do not transmit. */
static inline int ak820_build_wireless_settings_draft(uint8_t p[65], const ak820_settings *s) {
    if (!p || !ak820_settings_valid(s)) return 0;
    memset(p, 0, 65);
    p[1] = 7; p[2] = 0x10; p[5] = 1;
    p[6] = (uint8_t)s->disable_alt_tab;
    p[7] = (uint8_t)s->disable_alt_f4;
    p[8] = (uint8_t)s->disable_win;
    p[9] = (uint8_t)s->fn_switch;
    p[10] = (uint8_t)s->sleep;
    p[12] = (uint8_t)s->response;
    p[18] = 0xaa; p[19] = 0x55;
    return 1;
}
/* 0x44f5f0: sum all 65 prepared bytes, store low 8 bits at offset 32,
 * transmit the first 33 bytes (including report ID zero). */
static inline int ak820_build_wireless_settings_report(uint8_t wire[33], const ak820_settings *s) {
    uint8_t draft[65];
    if (!wire || !ak820_build_wireless_settings_draft(draft, s)) return 0;
    uint8_t sum = 0;
    for (int i = 0; i < 65; ++i) sum = (uint8_t)(sum + draft[i]);
    draft[32] = sum;
    memcpy(wire, draft, 33);
    return 1;
}
/* Linux hid_read returns 32 payload bytes for an unnumbered report.
 * Also accept a 33-byte result with an explicit zero report ID. */
static inline int ak820_wireless_reply_matches(const uint8_t sent[33], const uint8_t *reply, int len) {
    if (!sent || !reply) return 0;
    if (len == 33 && reply[0] == 0) { ++reply; --len; }
    return len == 32 && reply[0] == sent[1] && reply[1] == sent[2] && reply[2] == sent[3];
}
#endif
