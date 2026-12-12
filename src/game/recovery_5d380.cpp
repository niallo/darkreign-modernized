// LP64 override for src/recovery_5d380.cpp: WeaponDefinition flags shifted +24 bytes on LP64 (0x9c -> 0xb4).
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5d380, 0x5d3d3) (83 bytes).
// Queue alias: provisional_sub_5d380 (Tfweapon.c IsSmartCollateral parser).

#include "retail_strings.h"
#include "tfparse.h"
#include <stddef.h>

struct WeaponFlagDefinition {
    unsigned char reserved00[0xb4];
    unsigned char isSmartCollateral;
};

typedef char WeaponFlagOffsetCheck[offsetof(WeaponFlagDefinition, isSmartCollateral) == 0xb4 ? 1 : -1];

extern "C" {
unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);

extern char text_1dfab4[]; // RVA 0x1dfab4: "IsSmartCollateral"
}

extern "C" unsigned __fastcall Tfweapon_ParseIsSmartCollateral(
    TextReader *reader,
    int keywordRead,
    WeaponFlagDefinition *weapon) {
    if (!Tfparse_ExpectKeyword(reader, keywordRead, DR_STR(text_1dfab4, "IsSmartCollateral"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->isSmartCollateral = 1;
    return 1;
}
