// LP64 override for src/unitact_rating.cpp (rating, RVA 0xa29d0).
// Computes threat/priority rating for a candidate unit type against an attacker.
// Uses canonical LP64 SquadMember (unit_state.h), UnitType (unit_type.h),
// PartType/WeaponDefinition (part_type.h), 32-byte TargetRecord, and AiTeam (profile @ 136).

#include <stddef.h>
#include <string.h>
#include "part_type.h"
#include "retail_strings.h"
#include "unit.h"
#include "unit_type.h"

struct alignas(8) TargetRecord {
    unsigned char raw[32];
};

struct AiWeightProfile {
    unsigned char unknown00[0xa0];
    float unitWeights[1];
};

struct AiTeamEntry {
    int number;                       // +0x00
    int active;                       // +0x04
    unsigned char unknown08[136 - 8];
    AiWeightProfile *weights;         // LP64: 136 (i386: 0x48)
};

static_assert(offsetof(UnitType, defenseType) == 268, "UnitType::defenseType LP64 offset");
static_assert(offsetof(UnitType, vulnerability) == 272, "UnitType::vulnerability LP64 offset");
static_assert(offsetof(UnitType, partinfo) == 4032, "UnitType::partinfo LP64 offset");
static_assert(offsetof(WeaponDefinition, damage) == 172, "WeaponDefinition::damage LP64 offset");

static inline int weaponOffenseClass(const WeaponDefinition *w) {
    return *reinterpret_cast<const int *>(w->unknown90);
}
static inline int weaponDamageRadius(const WeaponDefinition *w) {
    return *reinterpret_cast<const int *>(w->unknown98);
}

extern "C" {
extern const char retail_string_001f6610[];
extern const char retail_source_path_001f6618[];
extern const char unitCondition[];
extern const char unitFile[];
extern AiTeamEntry **creditTeams;
extern const float g_ratingWeightScale;

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall Target_InitFromEntity(TargetRecord *target, int mode,
                                      SquadMember *unit, void *building, int x, int y);
int __fastcall canFire(WeaponDefinition *weapon, TargetRecord *target);
int __fastcall Damage_Calculate(int offense, int defense, int baseDamage,
                                int scale, int radius, int distance, int *fullDamage);
}

static inline WeaponDefinition *find_primary_weapon(UnitType *u, TargetRecord *target) {
    if (!u)
        DR_ASSERT_FILE_AT(3087, unitFile, "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
                          unitCondition, "u");
    for (int i = 0; i < u->partinfo.count; i++) {
        PartType *part = u->partinfo.types[i];
        if (!part)
            continue;
        if (target) {
            for (int j = 0; j < part->weaponCount; j++) {
                WeaponDefinition *weapon = part->weapons[j].weapon;
                if (weapon && canFire(weapon, target))
                    return weapon;
            }
        } else if (part->weaponCount > 0) {
            return part->weapons[0].weapon;
        }
    }
    return 0;
}

extern "C" int __fastcall rating(UnitType *utype, SquadMember *unit) {
    int score = 0;
    int weight = 100;
    int fullDamage;
    TargetRecord target;
    memset(&target, 0, sizeof(target));
    WeaponDefinition *weapon;

    if (!utype)
        DR_ASSERT_FILE_AT(3143, retail_source_path_001f6618,
                          "D:\\Dev\\Projects\\DarkReign\\Unitact.c",
                          retail_string_001f6610, "utype");

    if (unit && creditTeams) {
        AiTeamEntry *aiTeam = creditTeams[unit->teamIndex];
        if (aiTeam && aiTeam->weights && aiTeam->active)
            weight = (int)(aiTeam->weights->unitWeights[utype->index] * g_ratingWeightScale);
    }

    if (unit) {
        Target_InitFromEntity(&target, 2, unit, 0, 0, 0);
        weapon = find_primary_weapon(utype, &target);
    } else {
        weapon = find_primary_weapon(utype, 0);
    }

    if (weapon) {
        if (unit && weapon->firingInterval) {
            UnitType *targetDef = unit->type;
            score = (Damage_Calculate(weaponOffenseClass(weapon),
                                      (signed char)targetDef->defenseType,
                                      weapon->damage,
                                      targetDef->vulnerability,
                                      weaponDamageRadius(weapon),
                                      0, &fullDamage)
                     * weight) / weapon->firingInterval;
        } else {
            score = weapon->damage * weight;
        }
    }

    if (score < 30)
        score = 30;
    return score;
}
