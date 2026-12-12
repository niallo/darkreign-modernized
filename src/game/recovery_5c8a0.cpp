// LP64 override for src/recovery_5c8a0.cpp: WeaponDefinition flags shifted +24 bytes on LP64 (0x9d -> 0xb5).
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5c8a0, 0x5c8f3) (83 bytes).
// Queue alias: provisional_sub_5c8a0 (Tfweapon.c CanShootFlyer parser).

#include "retail_strings.h"
#include "tfparse.h"
#include <stddef.h>

struct WeaponFlagDefinition {
    unsigned char reserved00[0xb5];
    unsigned char canShootFlyer;
};

typedef char WeaponFlagOffsetCheck[offsetof(WeaponFlagDefinition, canShootFlyer) == 0xb5 ? 1 : -1];

extern "C" {
unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);

extern char text_1df8d4[]; // RVA 0x1df8d4: "CanShootFlyer"
}

extern "C" unsigned __fastcall Tfweapon_ParseCanShootFlyer(
    TextReader *reader,
    int keywordRead,
    WeaponFlagDefinition *weapon) {
    if (!Tfparse_ExpectKeyword(reader, keywordRead, DR_STR(text_1df8d4, "CanShootFlyer"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->canShootFlyer = 1;
    return 1;
}
