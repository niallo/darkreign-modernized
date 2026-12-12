// LP64 override for src/recovery_38dc0.cpp (UnitType_ParseGivesMiniMap).
// Uses canonical BuildingType from building_full.h.
#include "building_full.h"

extern "C" {
int __fastcall Tfparse_ExpectToken(void *parser, const char *expected, char *actual);
void __fastcall Tfparse_ReportExpected(void *parser, const char *expected, const char *actual);
int __fastcall Tfparse_ExpectOpenParen(void *parser);
int __fastcall Tfparse_ExpectCloseParen(void *parser);

int __fastcall UnitType_ParseGivesMiniMap(void *parser, int skipKeyword, BuildingType *unitType) {
    char token[64];

    if (!skipKeyword) {
        if (!Tfparse_ExpectToken(parser, "GivesMiniMap", token)) {
            Tfparse_ReportExpected(parser, "GivesMiniMap", token);
            return 0;
        }
    }

    if (!Tfparse_ExpectOpenParen(parser)) {
        return 0;
    }

    unitType->flags |= 0x800u;

    if (!Tfparse_ExpectCloseParen(parser)) {
        return 0;
    }

    return 1;
}
}
