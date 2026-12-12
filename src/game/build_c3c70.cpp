// LP64 override for src/build_c3c70.cpp (Build_UpdateOverlaySetting, RVA 0xc3c70).
// Uses canonical LP64 Building / BuildingType (building_full.h).

#include "building_full.h"

extern "C" {
void __fastcall Ovl_SetSetting(Overlay *overlay, int setting);

void __fastcall Build_UpdateOverlaySetting(Building *building) {
    int health = building->health;
    int maxHealth = building->type->maxHealth;
    int healthLevel;

    if (maxHealth > 0 && g_healthLevelMedium * maxHealth / 100 >= health) {
        healthLevel = (g_healthLevelLow * maxHealth / 100 >= health) ? 2 : 1;
    } else {
        healthLevel = 0;
    }

    int state = building->state;
    int setting;
    if (state == 2 || state == 12) {
        setting = 0;
    } else if (state == 7 || state == 13) {
        setting = 3;
    } else if (healthLevel == 2) {
        setting = 2;
    } else {
        setting = (state != 3) ? 1 : 0;
    }

    Ovl_SetSetting(building->primaryOverlay, setting);
    Ovl_SetSetting(building->secondaryOverlay, setting);
    if (building->extraOverlay) {
        Ovl_SetSetting(building->extraOverlay, setting);
    }
}
}
