// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5c510, 0x5c5a8) (152 bytes).
// Queue alias: provisional_sub_5c510 (Tfweapon.c IsEnergyWeapon parser).

#include "retail_strings.h"
#include "tfparse.h"
#include <stddef.h>

struct EnergyWeaponDefinition {
    unsigned char unknown00[0x78];
    int isEnergyWeapon;
};

typedef char EnergyWeaponOffsetCheck[offsetof(EnergyWeaponDefinition, isEnergyWeapon) == 0x78 ? 1 : -1];

extern "C" {
unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *tokenBuffer, int *outValue);

extern char text_1df858[]; // RVA 0x1df858: "IsEnergyWeapon"
extern char text_1df868[]; // RVA 0x1df868: ""
}

extern "C" unsigned __fastcall Tfweapon_ParseIsEnergyWeapon(
    TextReader *reader,
    int keywordRead,
    EnergyWeaponDefinition *weapon) {
    int value;
    char tokenBuffer[64];

    if (!Tfparse_ExpectKeyword(reader, keywordRead, DR_STR(text_1df858, "IsEnergyWeapon"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, tokenBuffer, &value)) {
        Tfparse_ReportExpected(reader, DR_STR(text_1df868, ""), tokenBuffer);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    int clamped = value;
    if (clamped >= 100) {
        clamped = 100;
    }
    if (clamped <= 0) {
        clamped = 0;
    }

    weapon->isEnergyWeapon = clamped;
    return 1;
}
