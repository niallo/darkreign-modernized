/* LP64 override for src/tfscen_parse_set_tact_ai.c (Tfscen_ParseSetTactAI).
 * Fixes TactAIUnit::activeTenacity offset from i386 0xc8 (200) to LP64 272
 * (matching port/include_overrides/unit_state.h).
 */

#include "game_report.h"
#include "retail_strings.h"
#include "text_reader.h"
#include "tfparse.h"

typedef struct TactAIUnit {
    unsigned char unknown_000[272]; /* LP64: SquadMember::activeTenacity @ 272 */
    int tenacityDefault;
    int autonomyDefault;
    int selfPreservationDefault;
    int tenacityCurrent;
    int autonomyCurrent;
    int selfPreservationCurrent;
} TactAIUnit;

unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *outValue);
TactAIUnit *__fastcall Unit_FindByIdAndTeam(int unitId, int team);

extern int g_tfscenCurrentTeam;

extern const char g_tfscenSetTactAIKeyword[];
extern const char g_tfscenSetTactAIExpected[];
extern const char g_tfscenSetTactAIUnitIdExpected[];
extern const char g_tfscenSetTactAITenacityExpected[];
extern const char g_tfscenSetTactAISelfPresExpected[];
extern const char g_tfscenSetTactAIAutonomyExpected[];
extern const char g_tfscenSetTactAIInvalidUnitFile[];
extern const char g_tfscenSetTactAIInvalidUnitFmt[];
extern const char g_tfscenSetTactAITenacityRangeFile[];
extern const char g_tfscenSetTactAITenacityRangeFmt[];
extern const char g_tfscenSetTactAISelfPresRangeFile[];
extern const char g_tfscenSetTactAISelfPresRangeFmt[];
extern const char g_tfscenSetTactAIAutonomyRangeFile[];
extern const char g_tfscenSetTactAIAutonomyRangeFmt[];

int __fastcall Tfscen_ParseSetTactAI(TextReader *reader, int skipKeyword) {
    int autonomy;
    int selfPreservation;
    int tenacity;
    int unitId;
    char token[64];
    TactAIUnit *unit;

    if (!skipKeyword &&
        !Tfparse_ExpectToken(reader, DR_STR(g_tfscenSetTactAIKeyword, "SetTactAI"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfscenSetTactAIExpected, "SetTactAI"), token);
        return 0;
    }

    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &unitId)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfscenSetTactAIUnitIdExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &tenacity)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfscenSetTactAITenacityExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &selfPreservation)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfscenSetTactAISelfPresExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ReadIntegerToken(reader, token, &autonomy)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfscenSetTactAIAutonomyExpected, ""), token);
        return 0;
    }

    if (!Tfparse_ExpectCloseParen(reader)) {
        return 0;
    }

    unit = Unit_FindByIdAndTeam(unitId, g_tfscenCurrentTeam);
    if (!unit) {
        g_reportFile = DR_STR(g_tfscenSetTactAIInvalidUnitFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
        g_reportLine = 1154;
        Game_Report(1, DR_STR(g_tfscenSetTactAIInvalidUnitFmt, "line %d: SetTactAI has invalid unit id [%d]"), reader->line, unitId);
    } else {
        if (tenacity >= 0 && tenacity < 3) {
            unit->tenacityDefault = unit->tenacityCurrent = tenacity;
        } else {
            g_reportFile = DR_STR(g_tfscenSetTactAITenacityRangeFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
            g_reportLine = 1160;
            Game_Report(1, DR_STR(g_tfscenSetTactAITenacityRangeFmt, "line %d: tenacity is out of range [%d]"), reader->line, tenacity);
        }

        if (selfPreservation >= 0 && selfPreservation < 3) {
            unit->selfPreservationDefault = unit->selfPreservationCurrent = selfPreservation;
        } else {
            g_reportFile = DR_STR(g_tfscenSetTactAISelfPresRangeFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
            g_reportLine = 1167;
            Game_Report(1, DR_STR(g_tfscenSetTactAISelfPresRangeFmt, "line %d: self preservation is out of range [%d]"), reader->line, selfPreservation);
        }

        if (autonomy >= 0 && autonomy < 3) {
            unit->autonomyDefault = unit->autonomyCurrent = autonomy;
        } else {
            g_reportFile = DR_STR(g_tfscenSetTactAIAutonomyRangeFile, "D:\\Dev\\Projects\\DarkReign\\Tfscen.c");
            g_reportLine = 1174;
            Game_Report(1, DR_STR(g_tfscenSetTactAIAutonomyRangeFmt, "line %d: autonomy is out of range [%d]"), reader->line, autonomy);
        }
    }
    return 1;
}
