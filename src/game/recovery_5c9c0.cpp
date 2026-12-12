// LP64 override for src/recovery_5c9c0.cpp: WeaponDefinition flags shifted +24 bytes on LP64 (0x9f -> 0xb7).
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5c9c0, 0x5ca13) (83 bytes).
// Queue alias: provisional_sub_5c9c0 (Tfweapon.c CanShootGroundUnit parser).

#include "retail_strings.h"
#include "tfparse.h"
#include <stddef.h>

struct WeaponFlagDefinition {
    unsigned char reserved00[0xb7];
    unsigned char canShootGroundUnit;
};

typedef char WeaponFlagOffsetCheck[offsetof(WeaponFlagDefinition, canShootGroundUnit) == 0xb7 ? 1 : -1];

extern "C" {
unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);

extern char text_1df908[]; // RVA 0x1df908: "CanShootGroundUnit"
}

extern "C" unsigned __fastcall Tfweapon_ParseCanShootGroundUnit(
    TextReader *reader,
    int keywordRead,
    WeaponFlagDefinition *weapon) {
    if (!Tfparse_ExpectKeyword(reader, keywordRead, DR_STR(text_1df908, "CanShootGroundUnit"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->canShootGroundUnit = 1;
    return 1;
}
