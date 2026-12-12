// GOG 2.1.0.46 DKREIGN.EXE, Tfbuild-style unit-definition keyword parsers.
// Spans (RVA): [0x38690,0x3871a) SetOffOnTimes, [0x38720,0x3879c) CanRearm,
// [0x387a0,0x3881c) CanRearmFlyer, [0x38820,0x3889c) CanMake,
// [0x39b50,0x39bcc) SetForbiddenException. Queue symbols provisional_sub_<rva>;
// original names unknown. ABI: ECX=unit definition, EDX=reader, stack=keywordRead
// (callee pops 4). Field names are semantic guesses from the parsed keywords.
#include "retail_strings.h"
#include "tfparse.h"

struct UnitDefinition {
    char reserved0[0x168];
    int offTime;           // +0x168
    int onTime;            // +0x16c
    char reserved1[0x27c - 0x170];
    unsigned parseFlags;   // +0x27c
};

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerPair(TextReader *reader, int *first, int *second);

extern const char g_unitSetOffOnTimesToken[];
extern const char g_unitSetOffOnTimesExpected[];
extern const char g_unitCanRearmToken[];
extern const char g_unitCanRearmExpected[];
extern const char g_unitCanRearmFlyerToken[];
extern const char g_unitCanRearmFlyerExpected[];
extern const char g_unitCanMakeToken[];
extern const char g_unitCanMakeExpected[];
extern const char g_unitSetForbiddenExceptionToken[];
extern const char g_unitSetForbiddenExceptionExpected[];
}

extern "C" unsigned __fastcall UnitDef_ParseSetOffOnTimes(
    UnitDefinition *unit, TextReader *reader, int keywordRead) {
    char token[64];
    int offTime, onTime;

    if (!keywordRead && !Tfparse_ExpectToken(reader, DR_STR(g_unitSetOffOnTimesToken, "SetOffOnTimes"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_unitSetOffOnTimesExpected, "SetOffOnTimes"), token);
        return 0;
    }
    if (!Tfparse_ReadIntegerPair(reader, &offTime, &onTime))
        return 0;
    unit->offTime = offTime > 0 ? offTime : 0;
    unit->onTime = onTime > 0 ? onTime : 0;
    return 1;
}

#define DEFINE_FLAG_PARSER(name, tokSym, tokLit, expSym, expLit, flag)                     \
extern "C" unsigned __fastcall name(UnitDefinition *unit, TextReader *reader, int keywordRead) { \
    char token[64];                                                                        \
    if (!keywordRead && !Tfparse_ExpectToken(reader, DR_STR(tokSym, tokLit), token)) {     \
        Tfparse_ReportExpected(reader, DR_STR(expSym, expLit), token);                     \
        return 0;                                                                          \
    }                                                                                      \
    if (!Tfparse_ExpectOpenParen(reader))                                                  \
        return 0;                                                                          \
    unit->parseFlags |= (flag);                                                            \
    return Tfparse_ExpectCloseParen(reader) != 0;                                          \
}

DEFINE_FLAG_PARSER(UnitDef_ParseCanRearm, g_unitCanRearmToken, "CanRearm",
                   g_unitCanRearmExpected, "CanRearm", 0x10)
DEFINE_FLAG_PARSER(UnitDef_ParseCanRearmFlyer, g_unitCanRearmFlyerToken, "CanRearmFlyer",
                   g_unitCanRearmFlyerExpected, "CanRearmFlyer", 0x20)
DEFINE_FLAG_PARSER(UnitDef_ParseCanMake, g_unitCanMakeToken, "CanMake",
                   g_unitCanMakeExpected, "CanMake", 0x40)
DEFINE_FLAG_PARSER(UnitDef_ParseSetForbiddenException, g_unitSetForbiddenExceptionToken,
                   "SetForbiddenException", g_unitSetForbiddenExceptionExpected,
                   "SetForbiddenException", 0x4)
