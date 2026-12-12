// GOG 2.1.0.46 DKREIGN.EXE: RVA [0x9a980, 0x9aa4c) (204 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (line 1161).
// Former queue symbol: provisional_sub_9a980.
// Parses CritBuildUnit(<name> <targetCount>) criteria; also inlined into Tfendcnd_ReadCriteria (0x99190).

#include "retail_strings.h"
#include "tfparse.h"

struct TfendcndBuildUnitCriteria {
    unsigned short type;
    unsigned short reserved;
    int regionId;
    void *region;
    char *name;
    int builtCount;
    int targetCount;
};

extern "C" {
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
int __fastcall Tfparse_ReadStringToken(TextReader *reader, char *buffer, int maxLength);
char *__fastcall Game_DuplicateString(const char *text);
void __fastcall Game_Assert(int line, const char *file, const char *condition);

// Externally bound retail .data strings in Tfendcnd.c (0x1f3378..0x1f3388).
extern const char g_tfendcndBuildUnitNameExpected[];
extern const char g_tfendcndBuildUnitCountExpected[];
extern const char g_tfendcndBuildUnitNameAssert[];
extern const char g_tfendcndBuildUnitAssertFile[];

int __fastcall Tfendcnd_ParseBuildUnit(TextReader *reader, TfendcndBuildUnitCriteria *criteria)
{
    int targetCount;
    char token[64];
    char nameBuffer[64];
    char *name;

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    // Retail passes the uninitialized token buffer to Tfparse_ReportExpected if
    // reading the unit name string token fails.
    if (!Tfparse_ReadStringToken(reader, nameBuffer, 64)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndBuildUnitNameExpected, ""),
            token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &targetCount)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndBuildUnitCountExpected, ""),
            token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    name = Game_DuplicateString(nameBuffer);
    if (!name) {
        DR_ASSERT_FILE_AT(
            1161,
            g_tfendcndBuildUnitAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c",
            g_tfendcndBuildUnitNameAssert,
            "name");
    }

    criteria->regionId = 0;
    criteria->region = 0;
    criteria->targetCount = targetCount;
    criteria->name = name;
    criteria->builtCount = 0;
    return 1;
}
}
