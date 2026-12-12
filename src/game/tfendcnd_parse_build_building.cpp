// GOG 2.1.0.46 DKREIGN.EXE: RVA [0x9a870, 0x9a972) (258 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (line 1117).
// Former queue symbol: @provisional_parse_build_building_9a870@8.
// Used for both CritBuildBuilding and CritBeginBuildBuilding criteria parsing.

#include "retail_strings.h"
#include "tfparse.h"

struct TfendcndBuildBuildingCriteria {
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
void *__fastcall Region_FindById(int regionId);

// Externally bound retail .data strings in Tfendcnd.c (0x1f333c..0x1f3350).
extern const char g_tfendcndBuildBuildingNameExpected[];
extern const char g_tfendcndBuildBuildingRegionIdExpected[];
extern const char g_tfendcndBuildBuildingCountExpected[];
extern const char g_tfendcndBuildBuildingNameAssert[];
extern const char g_tfendcndBuildBuildingAssertFile[];

int __fastcall Tfendcnd_ParseBuildBuilding(TextReader *reader, TfendcndBuildBuildingCriteria *criteria)
{
    int regionId;
    int targetCount;
    char token[64];
    char nameBuffer[64];
    char *name;

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    // Retail passes the uninitialized token buffer to Tfparse_ReportExpected if
    // reading the building name string token fails.
    if (!Tfparse_ReadStringToken(reader, nameBuffer, 64)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndBuildBuildingNameExpected, ""),
            token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &regionId)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndBuildBuildingRegionIdExpected, ""),
            token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &targetCount)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndBuildBuildingCountExpected, ""),
            token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    name = Game_DuplicateString(nameBuffer);
    if (!name) {
        DR_ASSERT_FILE_AT(
            1117,
            g_tfendcndBuildBuildingAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c",
            g_tfendcndBuildBuildingNameAssert,
            "name");
    }

    criteria->regionId = regionId;
    criteria->region = Region_FindById(regionId);
    criteria->name = name;
    criteria->builtCount = 0;
    criteria->targetCount = targetCount;
    return 1;
}
}
