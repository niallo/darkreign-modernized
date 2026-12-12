// GOG 2.1.0.46 DKREIGN.EXE, RVA 0x614e0. Provisional names.
// ABI: caller RVA 0x61444 supplies ECX=reader, EDX=1, stack=effect;
// every retail return pops four bytes. No private EffectType layout is inferred.
#include "tfparse.h"
struct EffectType;
extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *, char *, int *);
void __fastcall MoveTable_SetEntry(EffectType *, int, int, int, int);
extern const char g_setEffectToken[];
extern const char g_setEffectExpected[];
extern const char g_setEffectExpectedGroup[];
extern const char g_setEffectExpectedSlot[];
extern const char g_setEffectExpectedFirst[];
extern const char g_setEffectExpectedSecond[];
}
extern "C" int __fastcall provisional_sub_614e0(TextReader *reader, int haveToken, EffectType *effect) {
    int group, slot, first, second;
    char token[64];
    if (!haveToken && !Tfparse_ExpectToken(reader, g_setEffectToken, token)) {
        Tfparse_ReportExpected(reader, g_setEffectExpected, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) return 0;
    if (!Tfparse_ReadIntegerToken(reader, token, &group)) {
        Tfparse_ReportExpected(reader, g_setEffectExpectedGroup, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &slot)) {
        Tfparse_ReportExpected(reader, g_setEffectExpectedSlot, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &first)) {
        Tfparse_ReportExpected(reader, g_setEffectExpectedFirst, token);
        return 0;
    }
    if (!Tfparse_ReadIntegerToken(reader, token, &second)) {
        Tfparse_ReportExpected(reader, g_setEffectExpectedSecond, token);
        return 0;
    }
    if (!Tfparse_ExpectCloseParen(reader)) return 0;
    MoveTable_SetEntry(effect, group, slot, first, second);
    return 1;
}
