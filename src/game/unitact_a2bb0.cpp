// LP64 override for src/unitact_a2bb0.cpp (provisional_sub_a2bb0).
// Auto-acquire enemy unit target selector within seeingRange.
// Uses canonical LP64 SquadMember (unit_state.h), UnitType (unit_type.h),
// PartType/WeaponDefinition (part_type.h), TeamData (team_data.h),
// and AiTeam (profile @ LP64 136).

#include <stddef.h>
#include "part_type.h"
#include "team_data.h"
#include "unit_state.h"
#include "unit_type.h"

struct ProjectileTarget;
typedef ProjectileTarget TargetRecord;

struct UnitAreaIterator {
    alignas(8) int words[18];
};

struct CreditTeamSub {
    unsigned char unknown000[0x80];
    int aiLevel; // Aip::tactical_ai (+0x80 on both i386 and LP64)
};

struct CreditTeam {
    unsigned char unknown000[136];
    CreditTeamSub *sub; // AiTeam::profile (LP64: 136, i386: 0x48)
};

static_assert(sizeof(TeamData) == 904, "TeamData LP64 stride");
static_assert(offsetof(SquadMember, activeTenacity) == 272, "SquadMember::activeTenacity LP64 offset");
static_assert(offsetof(SquadMember, health) == 296, "SquadMember::health LP64 offset");
static_assert(offsetof(SquadMember, x) == 400, "SquadMember::x LP64 offset");
static_assert(offsetof(SquadMember, destinationBuilding) == 488, "SquadMember::destinationBuilding LP64 offset");
static_assert(offsetof(UnitType, maxHealth) == 428, "UnitType::maxHealth LP64 offset");
static_assert(offsetof(UnitType, seeingRange) == 446, "UnitType::seeingRange LP64 offset");
static_assert(offsetof(UnitType, flags) == 3316, "UnitType::flags LP64 offset");
static_assert(offsetof(UnitType, partinfo) == 4032, "UnitType::partinfo LP64 offset");

static inline int unitTypeDecoyMode(const UnitType *t) {
    // unitinit_resolve_unit_types.cpp: decoyMode @ LP64 3512.
    return *reinterpret_cast<const int *>(reinterpret_cast<const unsigned char *>(t) + 3512);
}
static inline UnitType *unitTypeDecoyLink(const UnitType *t) {
    // unitinit_resolve_unit_types.cpp: decoyLink @ LP64 3584.
    return *reinterpret_cast<UnitType *const *>(reinterpret_cast<const unsigned char *>(t) + 3584);
}
static inline int weaponSplashRange(const WeaponDefinition *w) {
    // i386 +0x98 (immediately after damage @ +0x94) -> LP64 weapon->unknown98 (offset 176).
    return *reinterpret_cast<const int *>(w->unknown98);
}

extern "C" {
extern const char unitCondition[];
extern const char unitFile[];
extern const char distanceFile1[];
extern const char distanceFile2[];
extern const char distanceFile3[];
extern const double radiusFactor;
extern const double tickFactor;
extern CreditTeam **creditTeams;

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall UnitAreaIterator_Start(UnitAreaIterator *iterator, int team,
    int arg2, int arg3, int minX, int minY, int maxX, int maxY);
SquadMember *__fastcall UnitAreaIterator_Next(UnitAreaIterator *iterator);
int __fastcall Team_GetRelationship(int teamA, int teamB);
int __fastcall provisional_sub_64100(void *sub);
int __fastcall UnitAct_CanEngageTarget(SquadMember *unit, TargetRecord *target);
int __fastcall Unit_CheckShotCandidateDefault(SquadMember *unit, TargetRecord *target);
int __fastcall Line_HypotenuseAt(int dx, int dy, const char *file, int line);
int __fastcall rating(UnitType *def, SquadMember *unit);
}

static inline int absolute(int value) {
    return value < 0 ? -value : value;
}

static inline WeaponDefinition *find_primary_weapon(UnitType *def) {
    if (!def)
        Game_Assert(3087, unitFile, unitCondition);
    int count = def->partinfo.count;
    for (int i = 0; i < count; i++) {
        PartType *part = def->partinfo.types[i];
        if (part && part->weaponCount > 0)
            return part->weapons[0].weapon;
    }
    return 0;
}

extern "C" TargetRecord *__fastcall provisional_sub_a2bb0(SquadMember *unit, TargetRecord *target) {
    UnitType *def = unit->type;
    SquadMember *bestUnit = 0;
    int bestScore = 0;
    int searchRadius = def->seeingRange;
    int maxDist = searchRadius * 100;
    int bestDist = maxDist;
    int x = unit->x;
    int y = unit->y;
    int minX = x - searchRadius;
    int maxX = x + searchRadius;
    int minY = y - searchRadius;
    int maxY = y + searchRadius;

    WeaponDefinition *weapon = find_primary_weapon(def);
    int splashRadius = 0;
    if (weapon)
        splashRadius = (int)((double)weaponSplashRange(weapon) * radiusFactor * tickFactor);

    UnitAreaIterator iter1;
    UnitAreaIterator iter2;

    for (int team = 0; team < 9; team++) {
        if (unit->teamIndex == team)
            continue;

        UnitAreaIterator_Start(&iter1, team, 0, 6, minX, minY, maxX, maxY);
        SquadMember *candidate;
        while ((candidate = UnitAreaIterator_Next(&iter1)) != 0) {
            if (Team_GetRelationship(unit->teamIndex, candidate->displayTeamForViewer[unit->teamIndex]) != 1)
                continue;

            if (candidate->specialMode == 3 && candidate->order == 0)
                continue;

            if (provisional_sub_64100(&candidate->destinationBuilding) != 0)
                continue;

            if ((unit->type->flags & 0x200u) != 0) {
                if ((candidate->type->maxHealth * 2) / 3 > candidate->health)
                    continue;
            }

            Target_InitFromEntity(target, 2, candidate, 0, 0, 0);
            if (!UnitAct_CanEngageTarget(unit, target))
                continue;

            int aiLevel;
            if (g_teamData[unit->teamIndex].type == 2) {
                CreditTeamSub *sub = (creditTeams && creditTeams[unit->teamIndex])
                    ? creditTeams[unit->teamIndex]->sub : 0;
                aiLevel = sub ? sub->aiLevel : 0;
            } else {
                aiLevel = 2;
            }

            if (aiLevel == 2) {
                int dist = Line_HypotenuseAt(
                    absolute(x - candidate->x),
                    absolute(y - candidate->y),
                    distanceFile1, 3328);

                if (candidate->health <= 0)
                    continue;

                UnitType *candDef = candidate->type;
                UnitType *decoyLink = unitTypeDecoyLink(candDef);
                UnitType *ratedDef = (unitTypeDecoyMode(candDef) == 1 && decoyLink != 0)
                    ? decoyLink : candDef;
                int r = rating(ratedDef, unit);
                int score = (candidate->type->maxHealth * r) / candidate->health
                    + (50 * (maxDist - dist)) / 100;

                if (splashRadius != 0) {
                    int sMinX = candidate->x - splashRadius;
                    int sMaxX = candidate->x + splashRadius;
                    int sMinY = candidate->y - splashRadius;
                    int sMaxY = candidate->y + splashRadius;

                    for (int splashTeam = 0; splashTeam < 9; splashTeam++) {
                        UnitAreaIterator_Start(&iter2, splashTeam, 0, 6, sMinX, sMinY, sMaxX, sMaxY);
                        SquadMember *nearby;
                        while ((nearby = UnitAreaIterator_Next(&iter2)) != 0) {
                            int splashDist = Line_HypotenuseAt(
                                absolute(nearby->x - candidate->x),
                                absolute(nearby->y - candidate->y),
                                distanceFile2, 3369);

                            if (splashTeam != unit->teamIndex &&
                                Team_GetRelationship(unit->teamIndex, nearby->displayTeamForViewer[unit->teamIndex]) == 1) {
                                if (nearby->specialMode == 3)
                                    continue;
                                if (splashDist != 0)
                                    score += 300 / (splashDist / 100);
                                else
                                    score += 300;
                            } else {
                                if (splashDist != 0)
                                    score += (-300) / (splashDist / 100);
                                else
                                    score -= 300;
                            }
                        }
                    }
                }

                if (score < 0) {
                    score = 0;
                } else if (!Unit_CheckShotCandidateDefault(unit, target)) {
                    score += 1000;
                }

                if (dist < maxDist && score > bestScore) {
                    bestScore = score;
                    bestUnit = candidate;
                }
            } else {
                int dist = Line_HypotenuseAt(
                    absolute(x - candidate->x),
                    absolute(y - candidate->y),
                    distanceFile3, 3426);

                if (dist < bestDist) {
                    bestDist = dist;
                    bestUnit = candidate;
                }
            }
        }
    }

    if (!bestUnit)
        return 0;

    Target_InitFromEntity(target, 2, bestUnit, 0, 0, 0);
    if (!unit->activeTenacity && Unit_CheckShotCandidateDefault(unit, target))
        return 0;

    return target;
}
