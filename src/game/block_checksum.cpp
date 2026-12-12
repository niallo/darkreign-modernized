// LP64 override for src/block_checksum.cpp (BlockChecksum).
// Uses uint32_t for 32-bit CRC-32 and 32-bit g_crcTable[256] entries.
#include <stdint.h>

extern "C" {
extern uint32_t g_crcTable[256];
}

extern "C" uint32_t __fastcall BlockChecksum(const unsigned char *data, unsigned int length) {
    uint32_t crc = 0xffffffffu;
    if (length) {
        do {
            crc = (crc << 8) ^ g_crcTable[((crc >> 24) ^ *data++) & 0xffu];
        } while (--length);
    }
    return ~crc;
}
