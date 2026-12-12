// LP64 override for src/recovery_5c900.cpp: WeaponDefinition flags shifted +24 bytes on LP64 (0x9e -> 0xb6).
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5c900, 0x5c953) (83 bytes).
// Queue alias: provisional_sub_5c900 (Tfweapon.c CanShootGround parser).

#include "retail_strings.h"
#include "tfparse.h"
#include <stddef.h>

struct WeaponFlagDefinition {
    unsigned char reserved00[0xb6];
    unsigned char canShootGround;
};

typedef char WeaponFlagOffsetCheck[offsetof(WeaponFlagDefinition, canShootGround) == 0xb6 ? 1 : -1];

extern "C" {
unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);

extern char text_1df8e4[]; // RVA 0x1df8e4: "CanShootGround"
}

extern "C" unsigned __fastcall Tfweapon_ParseCanShootGround(
    TextReader *reader,
    int keywordRead,
    WeaponFlagDefinition *weapon) {
    if (!Tfparse_ExpectKeyword(reader, keywordRead, DR_STR(text_1df8e4, "CanShootGround"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->canShootGround = 1;
    return 1;
}
