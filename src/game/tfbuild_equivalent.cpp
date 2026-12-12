#include "tfparse.h"

extern "C" {
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *value, int capacity);
char tfbuildEquivalentToken[] = "SetEquivalentBuilding";
char tfbuildEquivalentExpectedToken[] = "SetEquivalentBuilding";
char tfbuildEquivalentExpectedValue[] = "";
}

extern "C" unsigned __fastcall Tfbuild_ReadEquivalentBuilding(
    TextReader *reader, int keywordRead, char *value, int capacity) {
    // Retail can pass the untouched keyword buffer to the diagnostic when the caller has read the keyword.
    char keyword[64];
    if (!keywordRead && !Tfparse_ExpectToken(reader, tfbuildEquivalentToken, keyword)) {
        Tfparse_ReportExpected(reader, tfbuildEquivalentExpectedToken, keyword);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader))
        return 0;
    if (!Tfparse_ReadStringToken(reader, value, capacity)) {
        Tfparse_ReportExpected(reader, tfbuildEquivalentExpectedValue, keyword);
        return 0;
    }
    return Tfparse_ExpectCloseParen(reader) != 0;
}
