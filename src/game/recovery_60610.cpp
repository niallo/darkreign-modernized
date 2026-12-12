#include "overlay_type.h"
#include "tfparse.h"
#include "retail_strings.h"

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *, char *, int *);
extern const char g_tfovlSetLevelToken[];
extern const char g_tfovlSetLevelExpected[];
extern const char g_tfovlLevelExpected[];
}

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x60610, formerly provisional_sub_60610.
// ECX is the overlay type, EDX the reader; the stack argument skips the keyword.
// The shared layout's unknown168[2] is the parsed level slot (+0x170).
extern "C" int __fastcall Tfovl_ParseLevel(OverlayType *type, TextReader *reader, int haveToken) {
    char token[64];
    int level;
    if (!haveToken && !Tfparse_ExpectToken(reader,
            DR_STR(g_tfovlSetLevelToken, "SetLevel"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfovlSetLevelExpected, "SetLevel"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &level)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfovlLevelExpected, ""), token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    type->unknown168[2] = level;
    return 1;
}
