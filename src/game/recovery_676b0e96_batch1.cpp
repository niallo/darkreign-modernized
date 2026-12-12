#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x4dad0, 0x4db33) (99 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Aibuild.c (Game_Report line 3790 / 0xece).
// Semantic symbol: @AIBuild_FindFacilityLocation@16 (out-of-line definition of
// AIBuild_FindFacilityLocation, also inlined in Aibuild_EvaluatePlan at 0x4b975).
// Profile: vc42-squad.

#include <stddef.h>
#include "game_report.h"
#include "retail_strings.h"

struct BuildSearchState {
    int radius;
    int cooldown;
    int inProgress;
};

struct AiBuildState {
    unsigned char gap00[0x6bc];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_1724_0[324];
#endif
    BuildSearchState searchState[1];
};

struct AiBuildBuildingType {
    int index;
};

DR_I386_SIZE_CHECK(BuildSearchStateSizeCheck, sizeof(BuildSearchState) == 0xc);
DR_I386_SIZE_CHECK(AiBuildSearchStateOffsetCheck, offsetof(AiBuildState, searchState) == 0x6bc);

extern "C" {
extern const char g_aibuildFindFacilityFile[];
extern const char g_aibuildFindFacilityFormat[];

AiBuildBuildingType *__fastcall Prereq_GetBuildingType(int prereq);
int __fastcall provisional_sub_4d5c0(AiBuildState *state, int buildingPrereq, int *outX, int *outY);

int __fastcall AIBuild_FindFacilityLocation(AiBuildState *state, int prereq, int *outX, int *outY)
{
    g_reportFile = DR_STR(g_aibuildFindFacilityFile, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 3790;
    Game_Report(256, DR_STR(g_aibuildFindFacilityFormat, "AIBuild_FindFacilityLocation Begins\n"));
    int found = 0;
    AiBuildBuildingType *bt = Prereq_GetBuildingType(prereq);
    if (!state->searchState[bt->index].cooldown) {
        found = provisional_sub_4d5c0(state, prereq, outX, outY);
    }
    return found;
}
}
