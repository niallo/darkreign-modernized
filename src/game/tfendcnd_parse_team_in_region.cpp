// GOG 2.1.0.46 DKREIGN.EXE: RVA [0x9a760, 0x9a86f) (271 bytes).
// Source TU clue: D:\Dev\Projects\DarkReign\Tfendcnd.c (lines 1061, 1067).
// Former queue symbol: @provisional_parse_team_in_region_9a760@8.
// Field names for offsets +0x10..+0x18 describe observed zero-initialization
// during CritTeamInRegion parsing; their exact runtime roles remain unresolved.

#include "game_report.h"
#include "retail_strings.h"
#include "tfparse.h"

struct TfendcndTeamInRegionCriteria {
    unsigned short type;
    unsigned short reserved;
    int team;
    int regionId;
    void *region;
    int runtimeStatePrimary;
    int runtimeStateSecondary;
    int runtimeStateTertiary;
};

extern "C" {
int __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
void *__fastcall Region_FindById(int regionId);

// Externally bound retail .data strings in Tfendcnd.c (0x1f32a8..0x1f331c).
extern const char g_tfendcndTeamInRegionRegionIdExpected[];
extern const char g_tfendcndTeamInRegionTeamExpected[];
extern const char g_tfendcndRegionNotFoundFile[];
extern const char g_tfendcndRegionNotFoundFormat[];
extern const char g_tfendcndInvalidTeamFile[];
extern const char g_tfendcndInvalidTeamFormat[];

int __fastcall Tfendcnd_ParseTeamInRegion(TextReader *reader, TfendcndTeamInRegionCriteria *criteria)
{
    char token[64];

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &criteria->regionId)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndTeamInRegionRegionIdExpected, ""),
            token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &criteria->team)) {
        Tfparse_ReportExpected(
            reader,
            DR_STR(g_tfendcndTeamInRegionTeamExpected, ""),
            token);
        return 0;
    }

    criteria->runtimeStateTertiary = 0;
    criteria->runtimeStatePrimary = 0;
    criteria->runtimeStateSecondary = 0;
    criteria->region = Region_FindById(criteria->regionId);
    if (!criteria->region) {
        g_reportFile = DR_STR(g_tfendcndRegionNotFoundFile, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_reportLine = 1061;
        Game_Report(1, DR_STR(g_tfendcndRegionNotFoundFormat, "Region %d does not exist"), criteria->regionId);
        return 0;
    }

    if (criteria->team < 0 || criteria->team > 9) {
        g_reportFile = DR_STR(g_tfendcndInvalidTeamFile, "D:\\Dev\\Projects\\DarkReign\\Tfendcnd.c");
        g_reportLine = 1067;
        // Retail passes criteria->regionId even though the format string takes no specifiers.
        Game_Report(1, DR_STR(g_tfendcndInvalidTeamFormat, "Invalid team number specified"), criteria->regionId);
        return 0;
    }

    return Tfparse_ExpectCloseParen(reader) != 0;
}
}
