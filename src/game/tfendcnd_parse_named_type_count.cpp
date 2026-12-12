// GOG 2.1.0.46 DKREIGN.EXE: RVA [0x9ad20, 0x9adef) (207 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (line 1433).
// Former queue symbol: provisional_sub_9ad20.
// Used for both CritDestroyBuildingType and CritKillUnitType criteria parsing.

#include "retail_strings.h"
#include "tfparse.h"

struct TfendcndNamedTypeCountCriteria {
    unsigned short type;
    unsigned short reserved;
    int regionId;
    void *region;
    char *name;
    int currentCount;
    int destroyedCount;
    int targetCount;
};

extern "C" {
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
int __fastcall Tfparse_ReadStringToken(TextReader *reader, char *buffer, int maxLength);
char *__fastcall Game_DuplicateString(const char *text);
void __fastcall Game_Assert(int line, const char *file, const char *condition);

// Externally bound retail .data strings in Tfendcnd.c (0x1f342c..0x1f343c).
extern const char g_tfendcndNamedTypeNameExpected[];
extern const char g_tfendcndNamedTypeCountExpected[];
extern const char g_tfendcndNamedTypeNameAssert[];
extern const char g_tfendcndNamedTypeAssertFile[];

int __fastcall Tfendcnd_ParseNamedTypeCount(TextReader *reader, TfendcndNamedTypeCountCriteria *criteria)
{
    int targetCount;
    char token[64];
    char nameBuffer[64];
    char *name;

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    // Retail passes the uninitialized token buffer to Tfparse_ReportExpected if
    // reading the type name string token fails.
    if (!Tfparse_ReadStringToken(reader, nameBuffer, 64)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndNamedTypeNameExpected, ""),
            token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &targetCount)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndNamedTypeCountExpected, ""),
            token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    name = Game_DuplicateString(nameBuffer);
    if (!name) {
        DR_ASSERT_FILE_AT(
            1433,
            g_tfendcndNamedTypeAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c",
            g_tfendcndNamedTypeNameAssert,
            "name");
    }

    criteria->regionId = 0;
    criteria->region = 0;
    criteria->destroyedCount = 0;
    criteria->name = name;
    criteria->currentCount = 0;
    criteria->targetCount = targetCount;
    return 1;
}
}
