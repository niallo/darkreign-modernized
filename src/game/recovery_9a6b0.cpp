// GOG 2.1.0.46 DKREIGN.EXE: RVA [0x9a6b0, 0x9a758) (168 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (line 1022).
// Former queue symbol: provisional_sub_9a6b0.
// Parses CritEnemyInRegion / CritInRegion criteria: expects '(' <regionId> ')',
// resolves the region via Region_FindById, and zero-initializes runtime state
// fields at +0x10..+0x18.

#include "game_report.h"
#include "retail_strings.h"
#include "tfparse.h"

struct TfendcndRegionCriteria {
    unsigned short type;
    unsigned short reserved;
    int unusedField;
    int regionId;
    void *region;
    int runtimeStatePrimary;
    int runtimeStateSecondary;
    int runtimeStateTertiary;
};

extern "C" {
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
void *__fastcall Region_FindById(int regionId);

// Externally bound retail .data strings in Tfendcnd.c (0x1f3260..0x1f328c).
extern const char g_tfendcndRegionCriteriaIdExpected[];
extern const char g_tfendcndRegionCriteriaNotFoundFile[];
extern const char g_tfendcndRegionCriteriaNotFoundFormat[];

int __fastcall Tfendcnd_ParseRegionCriteria(TextReader *reader, TfendcndRegionCriteria *criteria)
{
    char token[64];

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &criteria->regionId)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndRegionCriteriaIdExpected, ""),
            token);
        return 0;
    }

    criteria->runtimeStateTertiary = 0;
    criteria->runtimeStatePrimary = 0;
    criteria->runtimeStateSecondary = 0;
    criteria->region = Region_FindById(criteria->regionId);
    if (!criteria->region) {
        g_reportFile = DR_STR(g_tfendcndRegionCriteriaNotFoundFile, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_reportLine = 1022;
        Game_Report(1, DR_STR(g_tfendcndRegionCriteriaNotFoundFormat, "Region %d does not exist"), criteria->regionId);
        return 0;
    }

    return Tfparse_ExpectCloseParen(reader) != 0;
}
}
