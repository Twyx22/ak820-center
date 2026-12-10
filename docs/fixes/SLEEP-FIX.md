# Experimental standby fix

Based on uploaded source commit 0410425f6098dace280c25385448b820a6eafe58 and static inspection of AJAZZ Windows driver 1.0.0.5. Not a hardware-verified fix.

Windows routine at 0x414060 constructs a buffer starting at [ebp-0x54]: header 00 01, flags at offsets 2–4, Fn at 5, sleep at 6, response time at 8, AA 55 at 62–63. The candidate T1 transport routine at 0x44eed0 copies 64 bytes to its report buffer starting at offset 1. Some recovered executable call targets are inconsistent; end-to-end transport association and settings values are not proven. The existing Linux control transaction is unchanged.

The shared packet builder uses flags and Fn = 0, response time = 1 as candidate defaults, not verified factory defaults. Existing settings may be overwritten; no verified readback is available. Do not use if you cannot tolerate this. No firmware flashing is performed. Battery refresh is manual to avoid idle polling. CLI data exchange failures now abort rather than commit.

## Build on CachyOS / Arch

From the extracted project directory:

    sudo pacman -S --needed qt6-base hidapi cmake gcc
    cmake -S app -B app/build -DCMAKE_BUILD_TYPE=Release
    cmake --build app/build -j$(nproc)
    gcc -O2 -Wall -o ak820ctl tools/ak820ctl.c -lhidapi-hidraw

Close existing app. Run `./app/build/ak820-center` as your normal user using existing device permissions. Alternatively `./ak820ctl sleep 1` while wired, then close the GUI, switch to wireless and leave untouched for 90 seconds. Test 5 and 30 minutes only after 1 minute succeeds. Wired standby behavior is unknown. Do not install the original PKGBUILD to test this patch; it downloads upstream source. No permission changes are included.

## Tests

    cc -std=c11 -Wall -Wextra -Werror tests/sleep_packet_test.c -o /tmp/ak820-sleep-test
    /tmp/ak820-sleep-test

Packet tests passed in C and C++ for all four codes and invalid inputs. Full build blocked by missing Qt6 and HIDAPI development libraries in the analysis environment. No physical keyboard available. Keep original software/settings available to restore your preferred options if needed.
