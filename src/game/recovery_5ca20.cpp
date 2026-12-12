// LP64 override for src/recovery_5ca20.cpp: WeaponDefinition flags shifted +24 bytes on LP64 (0xa4 -> 0xbc).
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5ca20, 0x5ca73) (83 bytes).
// Queue alias: provisional_sub_5ca20 (Tfweapon.c CanCancelBoosting parser).

#include "retail_strings.h"
#include "tfparse.h"
#include <stddef.h>

struct WeaponFlagDefinition {
    unsigned char reserved00[0xbc];
    unsigned char canCancelBoosting;
};

typedef char WeaponFlagOffsetCheck[offsetof(WeaponFlagDefinition, canCancelBoosting) == 0xbc ? 1 : -1];

extern "C" {
unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);

extern char text_1df91c[]; // RVA 0x1df91c: "CanCancelBoosting"
}

extern "C" unsigned __fastcall Tfweapon_ParseCanCancelBoosting(
    TextReader *reader,
    int keywordRead,
    WeaponFlagDefinition *weapon) {
    if (!Tfparse_ExpectKeyword(reader, keywordRead, DR_STR(text_1df91c, "CanCancelBoosting"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    weapon->canCancelBoosting = 1;
    return 1;
}
