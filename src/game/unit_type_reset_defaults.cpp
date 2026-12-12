#include "dr_types.h"
#include "unit_type.h"
#include <stddef.h>

// Byte views preserve unrecovered fields; the flag word agrees with the shared UnitType.
DR_I386_SIZE_CHECK(UnitTypeFlagOffset, offsetof(UnitType, flags) == 0xce4);
// Provisional Unitinit.c record reset, GOG decoded RVA 0x723d0.
// Only observed scalar accesses are named; no complete record layout is claimed.
extern "C" {
extern char condition_1e7254[];
extern char retail_source_path_001e7258[];
void __fastcall Game_Assert(int, const char *, const char *);
void __fastcall Sound_ResetState(void *);
}
struct UnitTypeDefaultsFlags {
    unsigned bit0 : 1;
    unsigned bit1 : 1;
    unsigned bit2 : 1;
    unsigned bit3 : 1;
    unsigned bit4 : 1;
    unsigned bit5 : 1;
    unsigned bit6 : 1;
    unsigned bit7 : 1;
    unsigned bit8 : 1;
    unsigned bit9 : 1;
    unsigned bit10 : 1;
    unsigned bit11 : 1;
    unsigned bit12 : 1;
    unsigned bit13 : 1;
    unsigned bit14 : 1;
    unsigned bit15 : 1;
    unsigned bit16 : 1;
    unsigned bit17 : 1;
    unsigned bit18 : 1;
    unsigned bit19 : 1;
    unsigned bit20 : 1;
    unsigned bit21 : 1;
    unsigned bit22 : 1;
    unsigned bit23 : 1;
    unsigned bit24 : 1;
    unsigned bit25 : 1;
    unsigned bit26 : 1;
    unsigned bit27 : 1;
    unsigned bit28 : 1;
    unsigned bit29 : 1;
    unsigned bit30 : 1;
    unsigned bit31 : 1;
};
#define BYTE_AT(offset) (*(unsigned char *)(record + (offset)))
#define WORD_AT(offset) (*(unsigned short *)(record + (offset)))
#define DWORD_AT(offset) (*(dr_ulong32 *)(record + (offset)))
#define FLAGS_AT(offset) (*(UnitTypeDefaultsFlags *)(record + (offset)))
extern "C" void __fastcall provisional_Unitinit_c_routine_at_0x723d0(unsigned char *record)
{
    if (!record) Game_Assert(391, retail_source_path_001e7258, condition_1e7254);
    // Scalar defaults grouped by their observed record offsets.
    BYTE_AT(0x4) = 0;
    BYTE_AT(0x44) = 0;
    BYTE_AT(0x84) = 0;
    DWORD_AT(0x94) = 0;
    BYTE_AT(0x98) = 0;
    DWORD_AT(0xa8) = 0;
    BYTE_AT(0xac) = 0;
    DWORD_AT(0xec) = 0;
    DWORD_AT(0xf0) = 3;
    DWORD_AT(0xf4) = 1;
    DWORD_AT(0xf8) = 0;
    BYTE_AT(0xfc) = 255;
    BYTE_AT(0x104) = 0;
    DWORD_AT(0x108) = 0;
    DWORD_AT(0x14c) = 0;
    DWORD_AT(0x190) = 0;
    DWORD_AT(0x194) = 0;
    DWORD_AT(0x198) = 0;
    DWORD_AT(0x19c) = 50;
    DWORD_AT(0x1a0) = 20;
    DWORD_AT(0x1a4) = 200;
    WORD_AT(0x1a8) = 100;
    WORD_AT(0x1aa) = 100;
    BYTE_AT(0x1ac) = 5;
    BYTE_AT(0x1ad) = 10;
    BYTE_AT(0x1ae) = 5;
    BYTE_AT(0x1af) = 0;
    BYTE_AT(0x1b0) = 2;
    DWORD_AT(0x1b4) = 0;
    for (int i = 0; i < 5; ++i) DWORD_AT(0xca8 + 12*i) = 0;
    FLAGS_AT(0xce4).bit0 = 0;
    FLAGS_AT(0xce4).bit2 = 0;
    FLAGS_AT(0xce4).bit1 = 0;
    FLAGS_AT(0xce4).bit3 = 0;
    FLAGS_AT(0xce4).bit4 = 0;
    FLAGS_AT(0xce4).bit7 = 0;
    FLAGS_AT(0xce4).bit8 = 0;
    FLAGS_AT(0xce4).bit10 = 0;
    FLAGS_AT(0xce4).bit12 = 0;
    FLAGS_AT(0xce4).bit13 = 0;
    FLAGS_AT(0xce4).bit15 = 0;
    FLAGS_AT(0xce4).bit22 = 0;
    FLAGS_AT(0xce4).bit16 = 0;
    FLAGS_AT(0xce4).bit28 = 0;
    FLAGS_AT(0xce4).bit30 = 0;
    FLAGS_AT(0xce4).bit31 = 0;
    FLAGS_AT(0xce4).bit11 = 0;
    FLAGS_AT(0xce4).bit23 = 0;
    FLAGS_AT(0xce4).bit24 = 0;
    FLAGS_AT(0xce4).bit6 = 0;
    FLAGS_AT(0xce4).bit5 = 0;
    FLAGS_AT(0xce4).bit17 = 0;
    FLAGS_AT(0xce4).bit18 = 0;
    FLAGS_AT(0xce4).bit19 = 0;
    FLAGS_AT(0xce4).bit21 = 0;
    FLAGS_AT(0xce4).bit20 = 0;
    FLAGS_AT(0xce8).bit0 = 0;
    DWORD_AT(0xd30) = 0;
    DWORD_AT(0xd34) = 0;
    DWORD_AT(0xd38) = 0;
    DWORD_AT(0xcec) = 0;
    DWORD_AT(0xcf0) = 0;
    DWORD_AT(0xcf4) = 0;
    DWORD_AT(0xcf8) = 0;
    DWORD_AT(0xcfc) = 0;
    DWORD_AT(0xd04) = 0;
    DWORD_AT(0xd08) = 0;
    DWORD_AT(0xd0c) = 0;
    DWORD_AT(0xd14) = 0;
    DWORD_AT(0xd18) = 0;
    DWORD_AT(0xd00) = 0;
    DWORD_AT(0xd10) = 0;
    DWORD_AT(0xd1c) = 0;
    DWORD_AT(0xd20) = 0;
    DWORD_AT(0xd24) = 0;
    DWORD_AT(0xd28) = 0;
    DWORD_AT(0xd2c) = 0;
    DWORD_AT(0xd3c) = ~0UL;
    DWORD_AT(0xd40) = ~0UL;
    DWORD_AT(0xd44) = ~0UL;
    DWORD_AT(0xd50) = 0;
    DWORD_AT(0xd4c) = 0;
    DWORD_AT(0xd54) = 0;
    DWORD_AT(0xd48) = 0;
    DWORD_AT(0xd68) = 0;
    DWORD_AT(0xd6c) = 0;
    Sound_ResetState(record + 0xd58);
    DWORD_AT(0xd78) = 0;
    DWORD_AT(0xd7c) = 0;
    DWORD_AT(0xd90) = 0;
    DWORD_AT(0xd94) = 0;
    Sound_ResetState(record + 0xd80);
    DWORD_AT(0xdf0) = 0;
    DWORD_AT(0xdf4) = 0;
    DWORD_AT(0xdf8) = 0;
    DWORD_AT(0xdfc) = 0;
    DWORD_AT(0xd70) = 0;
    DWORD_AT(0xd74) = 0;
    DWORD_AT(0xd98) = 0;
    DWORD_AT(0xddc) = 0;
    DWORD_AT(0xde0) = 0;
    DWORD_AT(0xee8) = 0;
    DWORD_AT(0xeec) = 0;
    DWORD_AT(0xe48) = 0;
    DWORD_AT(0xe4c) = 0;
    DWORD_AT(0xe50) = 0;
    DWORD_AT(0xf74) = 0;
    DWORD_AT(0xf70) = ~0UL;
    DWORD_AT(0xf7c) = 0;
    DWORD_AT(0xf78) = ~0UL;
    DWORD_AT(0xef0) = 0;
    DWORD_AT(0xef4) = 0;
    Sound_ResetState(record + 0xef8);
    WORD_AT(0xfa2) = 0;
    DWORD_AT(0xf90) = 0;
    WORD_AT(0xfa4) = 0;
    BYTE_AT(0xfa0) = 0;
    WORD_AT(0xfb4) = 0;
    WORD_AT(0xfc4) = 0;
    BYTE_AT(0xfc6) = 0;
}
