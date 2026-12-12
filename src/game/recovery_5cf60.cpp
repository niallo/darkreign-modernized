// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x5cf60, 0x5d02f) (207 bytes).
// Queue alias: provisional_sub_5cf60 (Tfparse SetFireSound parser in Tfweapon.c).

#include "part_type.h"
#include "retail_strings.h"
#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ExpectKeyword(TextReader *reader, int keywordRead, const char *keyword);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *tokenBuffer, int *outValue);
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *tokenBuffer, int capacity);
void __fastcall Sound_CreateEffect(void *soundEffect, const char *filename, int volume);

extern char text_1df9c0[]; // RVA 0x1df9c0: "SetFireSound"
extern char text_1df9d0[]; // RVA 0x1df9d0: ""
extern char text_1df9d4[]; // RVA 0x1df9d4: "_Volume_"
}

extern "C" unsigned __fastcall Tfweapon_ParseSetFireSound(
    TextReader *reader,
    int keywordRead,
    WeaponDefinition *weapon) {
    int volume;
    char soundName[64];
    char volumeToken[64];

    if (!Tfparse_ExpectKeyword(reader, keywordRead, DR_STR(text_1df9c0, "SetFireSound"))) {
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadStringToken(reader, soundName, sizeof(soundName))) {
        Tfparse_ReportExpected(reader, DR_STR(text_1df9d0, ""), soundName);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, volumeToken, &volume)) {
        Tfparse_ReportExpected(reader, DR_STR(text_1df9d4, "_Volume_"), volumeToken);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    Sound_CreateEffect(&weapon->sound, soundName, volume < 0 ? 80 : volume);
    return 1;
}
