// LP64 override for src/ai_building_remove.cpp (AI_BuildingRemove).
// Uses canonical LP64 Building (building_full.h), UnitType (unit_type.h), and TeamData (team_data.h).
#include "building_full.h"
#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"
#include "unit_type.h"

struct AiTeamView;

struct AiContextView {
    AiTeamView *teams[9];
};

extern "C" {
extern int g_aiInitialized;
extern AiContextView *creditTeams;
extern const char g_aiBuildingRemoveSourcePath[];
extern const char g_aiBuildingRemoveFormat[];

void __fastcall Aibuild_CompletePendingUnit(int team, int prereqType);
void __fastcall Ai_CheckBuildingRegionBounds(Building *building);
void __fastcall Aibuild_UnassignTransportsForBuildingThunk(int buildingId);
void __fastcall Aibuild_RemoveTrackedBuilding(AiTeamView *aiTeam, int buildingId);

void __fastcall AI_BuildingRemove(Building *building)
{
    if (!g_aiInitialized || !building || !creditTeams) {
        return;
    }

    int team = building->team;
    if (team < 0 || team >= 9) {
        return;
    }
    AiTeamView *aiTeam = creditTeams->teams[team];
    if (g_teamData[team].type != 2) {
        return;
    }

    g_reportFile = DR_STR(g_aiBuildingRemoveSourcePath, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 1056;
    Game_Report(0x100,
                DR_STR(g_aiBuildingRemoveFormat, "AI_BuildingRemove Team %d Building %d\n"),
                building->team,
                building->id);

    if (building->state == 6) {
        UnitType *ut = reinterpret_cast<UnitType *>(building->unknown40);
        if (ut) {
            Aibuild_CompletePendingUnit(building->team, ut->prereqId);
        }
    }

    Ai_CheckBuildingRegionBounds(building);
    Aibuild_UnassignTransportsForBuildingThunk(building->id);
    Aibuild_RemoveTrackedBuilding(aiTeam, building->id);
}
}
