// LP64 override for src/unitmisc_helper.cpp (Unit_ApplyBooster / provisional_070260).
// Matches LP64 WeaponRecord (booster fields at +0xd8..+0xe4) and UnitType (unit_type.h).
#include "retail_strings.h"
#include "unit_type.h"

struct BoosterUnit {
    UnitType *type;
    unsigned char unknown004[0x0e0 - 0x004];
    unsigned char _dr_lp64_align_224_0[36];
    unsigned char _dr_lp64_align_224_2[16];
    unsigned char _dr_lp64_align_224_3[8];
    unsigned char _dr_lp64_align_224_5[8];
    int health;
    unsigned int experience;
    unsigned char unknown0e8[0x0f0 - 0x0e8];
    unsigned int lastDamagedTick;
    unsigned char unknown0f4[0x10c - 0x0f4];
    unsigned char _dr_lp64_align_268_1[4];
    unsigned char _dr_lp64_align_268_4[4];
    unsigned char _dr_lp64_align_268_6[4];
    int boosterActive;
    int boosterRange;
    int boosterScaleFixed;
    int boosterSavedHealth;
};

struct BoosterWeaponDefinition {
    unsigned char unknown000[0x0d8]; // LP64: WeaponRecord fieldC0 is at 216 (0xd8)
    int boosterRange;
    int boosterScaleFixed;
    int boosterHealth;
    unsigned char boosterFlag;
};

extern "C" {
extern unsigned int g_gameTick;
extern const char g_unitmiscSourcePath[];
extern const char g_unitmiscAssertUnitCondition[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall notifyOwner(BoosterUnit *unit, int health);
void __fastcall UnitAct_SetOrder20(BoosterUnit *unit);
}

static inline void Unit_AddExperience(BoosterUnit *u, unsigned int increment) {
    if (!u) {
        DR_ASSERT_FILE_AT(
            284,
            g_unitmiscSourcePath,
            "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c",
            g_unitmiscAssertUnitCondition,
            "u");
    }
    u->experience += increment;
    unsigned int veteranThreshold = *reinterpret_cast<const unsigned int *>(
        reinterpret_cast<const unsigned char *>(&u->type->flags) + (0xee0 - 0xce4));
    if ((u->type->flags & 0x8000u) && veteranThreshold <= u->experience) {
        UnitAct_SetOrder20(u);
    }
}

extern "C" void __fastcall Unit_ApplyBooster(BoosterUnit *unit, BoosterWeaponDefinition *weapon) {
    if (!unit || !weapon || unit->boosterActive != 0) {
        return;
    }

    unit->boosterActive = 1;
    unit->boosterRange = weapon->boosterRange;
    unit->boosterScaleFixed = weapon->boosterScaleFixed;
    if (weapon->boosterFlag) {
        unit->boosterSavedHealth = 0;
    } else {
        unit->boosterSavedHealth = unit->health;
    }

    notifyOwner(unit, weapon->boosterHealth);
    unit->lastDamagedTick = g_gameTick;
    Unit_AddExperience(unit, 1);
}
