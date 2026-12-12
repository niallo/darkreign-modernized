// LP64 override for src/recovery_39940.cpp (ConfigParse_ReadNonNegativeInt / stealTime).
// Uses canonical BuildingType from building_full.h.
#include "building_full.h"

extern "C" {
int __fastcall Tfparse_ExpectOpenParen(void *parser);
int __fastcall Tfparse_ReadIntegerToken(void *parser, char *tokenBuf, int *outValue);
int __fastcall Tfparse_ExpectCloseParen(void *parser);
}

extern "C" int __fastcall ConfigParse_ReadNonNegativeInt(BuildingType *target, void *parser) {
    char tokenBuf[64];
    int value;

    if (!Tfparse_ExpectOpenParen(parser)) {
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(parser, tokenBuf, &value)) {
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(parser)) {
        return 0;
    }

    if (value <= 0) {
        value = 0;
    }
    target->stealTime = value;
    return 1;
}
