#include "../common/sleep_packet.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    uint8_t p[64], wire[65];
    for (int code=0; code<4; ++code) {
        memset(p, 0xff, sizeof p);
        assert(ak820_build_sleep_packet(p, code));
        for (int i=0;i<64;++i) {
            int expected = i==1 || i==8 ? 1 : i==6 ? code : i==62 ? 0xaa : i==63 ? 0x55 : 0;
            assert(p[i]==expected);
        }
        wire[0]=0; memcpy(wire+1,p,64);
        assert(wire[7]==code && wire[63]==0xaa && wire[64]==0x55);
    }
    assert(!ak820_build_sleep_packet(p,-1));
    assert(!ak820_build_sleep_packet(p,4));
    puts("All four payloads and report-ID alignment passed; invalid inputs rejected.");
}
