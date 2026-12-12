// Retail RVA: 0x15910 (size 37 B)
// Queue symbol: @crc_order@8

#include <string.h>

#pragma intrinsic(strcmp)

extern "C" int __fastcall crc_order(const char* first, const char* second) {
    return strcmp(first, second);
}
