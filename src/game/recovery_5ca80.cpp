// LP64 override for src/recovery_5ca80.cpp: WeaponDefinition flags shifted +24 bytes on LP64 (0xa1 -> 0xb9).
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5ca80, 0x5cad3) (83 bytes).
// Queue alias: provisional_sub_5ca80 (Tfweapon.c CanShootIndirect parser).

#include "retail_strings.h"
#include "tfparse.h"
#include <stddef.h>

struct WeaponFlagDefinition {
    unsigned char reserved00[0xb9];
    unsigned char canShootIndirect;
};

typedef char WeaponFlagOffsetCheck[offsetof(WeaponFlagDefinition, canShootIndirect) == 0xb9 ? 1 : -1];

extern "C" {
unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);

extern char text_1df930[]; // RVA 0x1df930: "CanShootIndirect"
}

extern "C" unsigned __fastcall Tfweapon_ParseCanShootIndirect(
    TextReader *reader,
    int keywordRead,
    WeaponFlagDefinition *weapon) {
    if (!Tfparse_ExpectKeyword(reader, keywordRead, DR_STR(text_1df930, "CanShootIndirect"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->canShootIndirect = 1;
    return 1;
}
