// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x38f40, 0x390db) (411 bytes).
// Queue placeholder: @tfmap_helper_06@16.
// Tfbuild.c ActivePart parser: reads up to 4 active unit turret slots
// (unit type name or "none", plus X/Y pixel offsets) into BuildingType::turrets.
#include <string.h>

#include "building_full.h"
#include "game_report.h"
#include "retail_strings.h"
#include "tfparse.h"
#include "unitinit.h"

extern "C" {
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *token, int maxLen);
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *value);

extern char g_tfbuildActivePartExpectedName[];
extern char g_tfbuildActivePartNoneToken[];
extern char g_tfbuildActivePartSourcePath[];
extern char g_tfbuildActivePartUndefinedFmt[];
extern char g_tfbuildActivePartExpectedOffsetX[];
extern char g_tfbuildActivePartExpectedOffsetY[];
}

extern "C" unsigned __fastcall Tfbuild_ReadActivePart(
    BuildingType *building, TextReader *reader, int keywordRead, const char *keyword) {
    int offsetY;
    int offsetX;
    char token[64];
    char unitName[64];

    if (!keywordRead && !Tfparse_ExpectToken(reader, keyword, token)) {
        Tfparse_ReportExpected(reader, keyword, token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }

    for (int i = 0; i < 4; ++i) {
        if (!Tfparse_ReadStringToken(reader, unitName, sizeof(unitName))) {
            Tfparse_ReportExpected(reader, DR_STR(g_tfbuildActivePartExpectedName, ""), unitName);
            return 0;
        }
        if (memcmp(DR_STR(g_tfbuildActivePartNoneToken, "none"), unitName, 5) != 0) {
            UnitType *unitType = Units_FindUnitType(unitName);
            if (!unitType) {
                g_reportFile = DR_STR(
                    g_tfbuildActivePartSourcePath,
                    "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c");
                g_reportLine = 974;
                Game_Report(
                    1,
                    DR_STR(g_tfbuildActivePartUndefinedFmt, "Undefined active unit type [%s]"),
                    unitName);
                return 0;
            }
            building->turrets[i].unitType = unitType;
        }
        if (!Tfparse_ReadIntegerToken(reader, token, &offsetX)) {
            Tfparse_ReportExpected(reader, DR_STR(g_tfbuildActivePartExpectedOffsetX, ""), token);
            return 0;
        }
        if (!Tfparse_ReadIntegerToken(reader, token, &offsetY)) {
            Tfparse_ReportExpected(reader, DR_STR(g_tfbuildActivePartExpectedOffsetY, ""), token);
            return 0;
        }
        building->turrets[i].pixelOffsetX = offsetX;
        building->turrets[i].pixelOffsetY = offsetY;
    }

    return Tfparse_ExpectCloseParen(reader) != 0;
}
