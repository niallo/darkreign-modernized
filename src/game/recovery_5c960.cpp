// LP64 override for src/recovery_5c960.cpp: WeaponDefinition flags shifted +24 bytes on LP64 (0xa0 -> 0xb8).
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5c960, 0x5c9b3) (83 bytes).
// Queue alias: provisional_sub_5c960 (Tfweapon.c CanShootBuilding parser).

#include "retail_strings.h"
#include "tfparse.h"
#include <stddef.h>

struct WeaponFlagDefinition {
    unsigned char reserved00[0xb8];
    unsigned char canShootBuilding;
};

typedef char WeaponFlagOffsetCheck[offsetof(WeaponFlagDefinition, canShootBuilding) == 0xb8 ? 1 : -1];

extern "C" {
unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);

extern char text_1df8f4[]; // RVA 0x1df8f4: "CanShootBuilding"
}

extern "C" unsigned __fastcall Tfweapon_ParseCanShootBuilding(
    TextReader *reader,
    int keywordRead,
    WeaponFlagDefinition *weapon) {
    if (!Tfparse_ExpectKeyword(reader, keywordRead, DR_STR(text_1df8f4, "CanShootBuilding"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->canShootBuilding = 1;
    return 1;
}
