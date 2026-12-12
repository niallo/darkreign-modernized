// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x388a0, 0x389c4) (292 bytes).
// Queue placeholder: @tfmap_helper_05@12.
// Tfbuild.c 'SetSpyType' parser: reads HQ, RESOURCE, or UNITPLAN and stores
// the corresponding spy type code (1, 2, or 3) into BuildingType+0x278.
#include <string.h>

#include "game_report.h"
#include "retail_strings.h"
#include "tfparse.h"

struct BuildingSpyTypeDef {
    unsigned char unknown00[696];
    int spyType; // arm64: 696 (i386 +0x278)
};

extern "C" {
unsigned __fastcall Tfparse_ReadStringToken(TextReader *reader, char *token, int maxLen);

extern char g_tfbuildSpyTypeToken[];          // RVA 0x1d3060 ("SetSpyType")
extern char g_tfbuildSpyTypeExpectedToken[];  // RVA 0x1d306c ("SetSpyType")
extern char g_tfbuildSpyTypeExpectedValue[];  // RVA 0x1d3078 ("")
extern char g_tfbuildSpyTypeHq[];             // RVA 0x1d307c ("HQ")
extern char g_tfbuildSpyTypeResource[];       // RVA 0x1d3080 ("RESOURCE")
extern char g_tfbuildSpyTypeUnitPlan[];       // RVA 0x1d308c ("UNITPLAN")
extern char g_tfbuildSpyTypeSourcePath[];     // RVA 0x1d3098 ("D:\\Dev\\Projects\\DarkReign\\Tfbuild.c")
extern char g_tfbuildSpyTypeUnknownError[];   // RVA 0x1d30bc ("Unknown SPY TYPE in building type")
}

extern "C" unsigned __fastcall Tfbuild_ParseSpyType(
    BuildingSpyTypeDef *building, TextReader *reader, int keywordRead) {
    char token[64];

    if (!keywordRead && !Tfparse_ExpectToken(reader, DR_STR(g_tfbuildSpyTypeToken, "SetSpyType"), token)) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfbuildSpyTypeExpectedToken, "SetSpyType"), token);
        return 0;
    }
    if (!Tfparse_ExpectOpenParen(reader)) {
        return 0;
    }
    if (!Tfparse_ReadStringToken(reader, token, sizeof(token))) {
        Tfparse_ReportExpected(reader, DR_STR(g_tfbuildSpyTypeExpectedValue, ""), token);
        return 0;
    }

    if (memcmp(token, DR_STR(g_tfbuildSpyTypeHq, "HQ"), 3) == 0) {
        building->spyType = 1;
    } else if (memcmp(token, DR_STR(g_tfbuildSpyTypeResource, "RESOURCE"), 9) == 0) {
        building->spyType = 2;
    } else if (memcmp(token, DR_STR(g_tfbuildSpyTypeUnitPlan, "UNITPLAN"), 9) == 0) {
        building->spyType = 3;
    } else {
        g_reportFile = DR_STR(
            g_tfbuildSpyTypeSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\Tfbuild.c");
        g_reportLine = 661;
        Game_Report(1, DR_STR(g_tfbuildSpyTypeUnknownError, "Unknown SPY TYPE in building type"));
        return 0;
    }

    return Tfparse_ExpectCloseParen(reader) != 0;
}
