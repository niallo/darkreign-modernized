// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x39bd0, 0x39d1b) (331 bytes).
// Parser for the building SetEfficiencyHitPoints block (originally queued as
// @tfmap_helper_07@12; called from Tfbuild_DefineBuildingType at 0x3a400).
// Reads two (efficiency, hitPoints) pairs into BuildingType+0x25c..0x25f and
// computes the 16.16 fixed-point slope (+0x260) and intercept (+0x264).
// Original function name and BuildingEfficiencyDefinition layout outside the
// observed fields remain provisional.
#include "retail_strings.h"
#include "tfparse.h"

struct BuildingEfficiencyDefinition {
    unsigned char unknown00[668];
    unsigned char efficiencyPoints[2][2]; // arm64: 668 (i386 +0x25c)
    int efficiencySlope;                  // arm64: 672
    int efficiencyIntercept;              // arm64: 676
};

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *value);
unsigned __fastcall Tfparse_ExpectOpenBrace(TextReader *reader);
unsigned __fastcall Tfparse_ExpectCloseBrace(TextReader *reader);

extern char g_tfmapEfficiencyHitPointsToken[];
extern char g_tfmapEfficiencyHitPointsExpectedToken[];
extern char g_tfmapEfficiencyHitPointsValueExpectedToken[];
}

extern "C" unsigned __fastcall Tfmap_ParseEfficiencyHitPoints(
    BuildingEfficiencyDefinition *building, TextReader *reader, int keywordRead) {
    char token[64];
    int value;
    int coordIndex;
    int pointIndex;

    if (!keywordRead &&
        !Tfparse_ExpectToken(
            reader, DR_STR(g_tfmapEfficiencyHitPointsToken, "SetEfficiencyHitPoints"), token)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfmapEfficiencyHitPointsExpectedToken, "SetEfficiencyHitPoints"), token);
        return 0;
    }

    if (!Tfparse_ExpectOpenBrace(reader))
        return 0;

    for (pointIndex = 0; pointIndex < 2; pointIndex++) {
        if (!Tfparse_ExpectOpenParen(reader))
            return 0;

        for (coordIndex = 0; coordIndex < 2; coordIndex++) {
            if (!Tfparse_ReadIntegerToken(reader, token, &value)) {
                Tfparse_ReportExpected(
                    reader,
                    DR_STR(g_tfmapEfficiencyHitPointsValueExpectedToken, "SetEfficiencyHitPoints"),
                    token);
                return 0;
            }
            building->efficiencyPoints[pointIndex][coordIndex] = (unsigned char)value;
        }

        if (!Tfparse_ExpectCloseParen(reader))
            return 0;
    }

    if (!Tfparse_ExpectCloseBrace(reader))
        return 0;

    int slope;

    slope = ((building->efficiencyPoints[1][0] - building->efficiencyPoints[0][0]) << 16) /
            (building->efficiencyPoints[1][1] - building->efficiencyPoints[0][1]);
    building->efficiencySlope = slope;
    building->efficiencyIntercept =
        building->efficiencyPoints[0][0] - (slope >> 16) * building->efficiencyPoints[0][1];
    return 1;
}
