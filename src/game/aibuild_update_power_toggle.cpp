// LP64 override for src/aibuild_update_power_toggle.cpp (AiBuild_UpdatePowerToggle, RVA 0x4de80).
// Aligns options (+136) and powerToggleTimer (+4544) with canonical LP64 AiTeam,
// and building->state (+152) with canonical LP64 Building (building_full.h).
#include "aibuild_team_lp64.h"
#include "building_full.h"
#include <stddef.h>

extern "C" {

struct AiBuildOptions {
    int reserved[5];
    int powerToggleDelay;
};

struct AiBuildState {
    int team;
#ifdef DR_PORT_LP64
    char gap04[AITEAM_LP64_OPTIONS - 4];
    AiBuildOptions *options;
    char gap4c[AITEAM_LP64_POWER_TOGGLE_TIMER - (AITEAM_LP64_OPTIONS + 8)];
#else
    char gap04[0x48 - 4];
    AiBuildOptions *options;
    char gap4c[0x101c - 0x4c];
#endif
    int powerToggleTimer;
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiBuildState, options) == AITEAM_LP64_OPTIONS, "LP64 options");
static_assert(offsetof(AiBuildState, powerToggleTimer) == AITEAM_LP64_POWER_TOGGLE_TIMER, "LP64 powerToggleTimer");
#endif

struct BuildTeamIterator {
    unsigned storage[16];
};

void __fastcall BuildTeamIterator_Start(BuildTeamIterator *iterator, int team, int relationshipMask);
Building *__fastcall BuildTeamIterator_Next(BuildTeamIterator *iterator);
int __fastcall Build_TogglePower(Building *building);

void __fastcall AiBuild_UpdatePowerToggle(AiBuildState *state)
{
    BuildTeamIterator scanIter;
    BuildTeamIterator restoreIter;

    if (state->powerToggleTimer) {
        if (--state->powerToggleTimer == 0) {
            Building *building;

            BuildTeamIterator_Start(&restoreIter, state->team, 0);
            while ((building = BuildTeamIterator_Next(&restoreIter)) != 0) {
                if (building->state == 9) {
                    Build_TogglePower(building);
                }
            }
        }
    } else if (state->options) {
        Building *building;
        int found = 0;

        BuildTeamIterator_Start(&scanIter, state->team, 0);
        while (!found && (building = BuildTeamIterator_Next(&scanIter)) != 0) {
            if (building->state == 9) {
                state->powerToggleTimer = state->options->powerToggleDelay;
                found = 1;
            }
        }
    }
}

}
