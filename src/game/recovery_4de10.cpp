// Port LP64 override for src/recovery_4de10.cpp (Aibuild_FlagDamagedBuildings).
// Uses canonical LP64 AiTeam::profile @ 136, BuildingType::maxHealth @ 440,
// Building::health @ 176, and Building::statusOverride @ 460 (building_full.h).
#include <stddef.h>
#include "retail_strings.h"
#include "building_full.h"

struct AibuildPersonality {
    unsigned char unknown00[0x98];
    int repairBuildingsEnabled; // +0x98 (Aip fields up to +0x98 are all ints)
};

struct AibuildTeam {
    int teamId;                           // +0
    unsigned char unknown04[136 - 4];
    AibuildPersonality *personality;      // LP64: 136 (AiTeam::profile)
};

static_assert(offsetof(AibuildTeam, personality) == 136, "AibuildTeam::personality LP64");

struct BuildTeamIterator {
    alignas(8) unsigned char storage[0x80];
};

extern "C" {
extern const char text_1d8480[]; // RVA 0x1d8480 ("the_team")
extern const char text_1d848c[]; // RVA 0x1d848c ("D:\\Dev\\Projects\\DarkReign\\Aibuild.c")

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iter, int teamId, int filter);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iter);

void __fastcall Aibuild_FlagDamagedBuildings(AibuildTeam *theTeam) {
    BuildTeamIterator iterator;

    if (!theTeam) {
        DR_ASSERT_AT(3993, text_1d848c, text_1d8480, "the_team");
    }

    if (theTeam->personality && theTeam->personality->repairBuildingsEnabled) {
        BuildTeamIterator_Start(&iterator, theTeam->teamId, 0);
        for (;;) {
            Building *building = BuildTeamIterator_Next(&iterator);
            if (!building) {
                break;
            }
            if (building->type->maxHealth != building->health) {
                building->statusOverride = 1;
            }
        }
    }
}
}
