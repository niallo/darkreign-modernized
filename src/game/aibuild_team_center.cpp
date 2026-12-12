// LP64 override for src/aibuild_team_center.cpp (RVA 0x4ef90).
// Uses canonical LP64 Building (tileX=184, tileY=188) and SquadMember (x=400, y=404),
// and AiTeam::baseX/baseY (+640/+644).
#include "aibuild_team_lp64.h"
#include "building_full.h"
#include "game_report.h"
#include <stddef.h>

struct AiCenterTeam {
    int id;
    char unknown04[AITEAM_LP64_BASE_X - 4];
    int centerX, centerY;
};

struct AiCenterUnit {
    unsigned char unknown00[400];
    int x, y; // LP64: 400, 404 (SquadMember::x, y)
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiCenterTeam, centerX) == AITEAM_LP64_BASE_X, "LP64 centerX");
static_assert(offsetof(AiCenterTeam, centerY) == AITEAM_LP64_BASE_Y, "LP64 centerY");
static_assert(offsetof(Building, tileX) == 184, "LP64 Building::tileX");
static_assert(offsetof(Building, tileY) == 188, "LP64 Building::tileY");
static_assert(offsetof(AiCenterUnit, x) == 400, "LP64 SquadMember::x");
static_assert(offsetof(AiCenterUnit, y) == 404, "LP64 SquadMember::y");
#endif

struct BuildTeamIterator { unsigned storage[16]; };
struct UnitTeamIterator { unsigned storage[16]; };

extern "C" {
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *, int, int);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *);
void __fastcall UnitTeamIterator_Start(UnitTeamIterator *, int, int, int);
AiCenterUnit *__fastcall UnitTeamIterator_Next(UnitTeamIterator *);
extern const char source_4ef90[], center_format[];
}

extern "C" void __fastcall provisional_sub_4ef90(AiCenterTeam *team) {
    int x = 0;
    int y = 0;
    int count = 0;
    union { BuildTeamIterator buildings; UnitTeamIterator units; };
    BuildTeamIterator_Start(&buildings, team->id, 0);
    Building *building;
    while ((building = BuildTeamIterator_Next(&buildings)) != 0) {
        x += building->tileX;
        y += building->tileY;
        ++count;
    }
    if (!count) {
        UnitTeamIterator_Start(&units, team->id, 0, 6);
        AiCenterUnit *unit;
        while ((unit = UnitTeamIterator_Next(&units)) != 0) {
            x += unit->x;
            y += unit->y;
            ++count;
        }
        if (!count) {
            team->centerX = 0;
            team->centerY = 0;
            return;
        }
    }
    team->centerX = x / count;
    team->centerY = y / count;
    g_reportFile = source_4ef90;
    g_reportLine = 4933;
    Game_Report(256, center_format, team->id, team->centerX, team->centerY);
}
