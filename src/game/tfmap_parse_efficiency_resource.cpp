// Clean-room reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Target span: [0x39d20, 0x39e6b) (331 bytes), queue symbol: @tfmap_helper_08@12
// Semantic symbol: Tfmap_ParseEfficiencyResource (@Tfmap_ParseEfficiencyResource@12)
//
// Parses a building's SetEfficiencyResource block:
//   SetEfficiencyResource { (y0 x0) (y1 x1) }
// Stores the two (outputEfficiency, resourceEfficiency) byte pairs in
// BuildingType::resourceEffPoints (+0x268..+0x26b), then computes the linear
// 16.16 fixed-point slope (+0x26c) and integer y-intercept (+0x270) consumed
// by buildingRate (RVA 0xcae20).
#include "retail_strings.h"
#include "tfparse.h"

struct BuildingEfficiencyConfig {
    unsigned char unknown00[680];
    unsigned char resourceEffPoints[2][2]; // arm64: 680 (i386 +0x268)
    int resourceEffSlope;                  // arm64: 684 (16.16 fixed-point)
    int resourceEffBase;                   // arm64: 688
};

extern "C" {
unsigned __fastcall Tfparse_ReadIntegerToken(TextReader *reader, char *token, int *value);
unsigned __fastcall Tfparse_ExpectOpenBrace(TextReader *reader);
unsigned __fastcall Tfparse_ExpectCloseBrace(TextReader *reader);

extern char g_tfmapEfficiencyResourceToken[];              // RVA 0x1d3534 ("SetEfficiencyResource")
extern char g_tfmapEfficiencyResourceExpectedToken[];      // RVA 0x1d354c ("SetEfficiencyResource")
extern char g_tfmapEfficiencyResourceValueExpectedToken[]; // RVA 0x1d3564 ("SetEfficiencyResource")
}

extern "C" unsigned __fastcall Tfmap_ParseEfficiencyResource(
    BuildingEfficiencyConfig *building, TextReader *reader, int keywordRead) {
    char token[64];
    int value;
    int coordIndex;
    int pointIndex;

    if (!keywordRead &&
        !Tfparse_ExpectToken(
            reader, DR_STR(g_tfmapEfficiencyResourceToken, "SetEfficiencyResource"), token)) {
        Tfparse_ReportExpected(
            reader, DR_STR(g_tfmapEfficiencyResourceExpectedToken, "SetEfficiencyResource"), token);
        return 0;
    }

    if (!Tfparse_ExpectOpenBrace(reader))
        return 0;

    for (pointIndex = 0; pointIndex < 2; ++pointIndex) {
        if (!Tfparse_ExpectOpenParen(reader))
            return 0;

        for (coordIndex = 0; coordIndex < 2; ++coordIndex) {
            if (!Tfparse_ReadIntegerToken(reader, token, &value)) {
                Tfparse_ReportExpected(
                    reader,
                    DR_STR(g_tfmapEfficiencyResourceValueExpectedToken, "SetEfficiencyResource"),
                    token);
                return 0;
            }
            building->resourceEffPoints[pointIndex][coordIndex] = static_cast<unsigned char>(value);
        }

        if (!Tfparse_ExpectCloseParen(reader))
            return 0;
    }

    if (!Tfparse_ExpectCloseBrace(reader))
        return 0;

    building->resourceEffSlope =
        ((building->resourceEffPoints[1][0] - building->resourceEffPoints[0][0]) << 16) /
        (building->resourceEffPoints[1][1] - building->resourceEffPoints[0][1]);
    building->resourceEffBase =
        building->resourceEffPoints[0][0] -
        ((building->resourceEffSlope >> 16) * building->resourceEffPoints[0][1]);

    return 1;
}
