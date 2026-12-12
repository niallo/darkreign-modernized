// LP64 override for src/recovery_389d0.cpp (UnitType_ParseSoundEffect / SetDeathSfx).
// Uses canonical BuildingType from building_full.h.
#include "building_full.h"

extern "C" {
int __fastcall Tfparse_ExpectOpenParen(void *parser);
int __fastcall Tfparse_ReadStringToken(void *parser, char *buffer, int maxLen);
void __fastcall Tfparse_ReportExpected(void *parser, const char *expected, const char *actual);
int __fastcall Tfparse_ExpectCloseParen(void *parser);
void __fastcall Sound_CreateEffect(void *effectSlot, const char *name, int priority);

int __fastcall UnitType_ParseSoundEffect(BuildingType *owner, void *parser) {
    char token[64];

    if (!Tfparse_ExpectOpenParen(parser)) {
        return 0;
    }

    if (!Tfparse_ReadStringToken(parser, token, sizeof(token))) {
        Tfparse_ReportExpected(parser, "", token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(parser)) {
        return 0;
    }

    Sound_CreateEffect(owner->deathSfx, token, 0x50);
    return 1;
}
}
