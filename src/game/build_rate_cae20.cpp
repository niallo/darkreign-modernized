// LP64 override for src/build_rate_cae20.cpp (buildingRate).
// Uses canonical LP64 Building, BuildingType, and TeamData layouts.

#include "building_full.h"
#include "team_data_full.h"

namespace {
struct TeamResourceStats {
    int supply;
    int demand;
    int efficiency;
};
} // namespace

extern "C" {

int __fastcall buildingRate(Building *b) {
    BuildingType *def = b->type;

    if (b->healthDirty == -1) {
        if (b->flags & 2) {
            b->healthDirty = 0;
            return 0;
        }

        int healthPct = (def->maxHealth > 0) ? ((b->health * 100) / def->maxHealth) : 100;

        int healthEffSlope = *reinterpret_cast<const int *>(def->unknown23a + (0x260 - 0x23a));
        int healthEffBase = *reinterpret_cast<const int *>(def->unknown23a + (0x264 - 0x23a));
        int resourceEffSlope = *reinterpret_cast<const int *>(def->unknown23a + (0x26c - 0x23a));
        int resourceEffBase = *reinterpret_cast<const int *>(def->unknown23a + (0x270 - 0x23a));

        int healthFactor = ((healthEffSlope * healthPct) >> 16) + healthEffBase;
        if (healthFactor < 0) {
            healthFactor = 0;
        }
        if (healthFactor > 100) {
            healthFactor = 100;
        }

        const TeamResourceStats *teamRes =
            reinterpret_cast<const TeamResourceStats *>(g_teamData[b->team].unknown90 + 4);

        int rate = 100;
        for (int i = 0; i < 5; ++i) {
            if (def->resources[i].unknown08[3]) { // i386 +0x198 = required
                int resFactor = ((teamRes[i].efficiency * resourceEffSlope) >> 16) + resourceEffBase;
                if (resFactor < 0) {
                    resFactor = 0;
                }
                if (resFactor > 100) {
                    resFactor = 100;
                }
                rate = (rate * resFactor) / 100;
            }
        }

        b->healthDirty = (rate * healthFactor) / 100;
    }

    return b->healthDirty;
}

} // extern "C"
