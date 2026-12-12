#include "part_type.h"
#include "projectile_layout.h"
#include "unit.h"
#include "unit_type.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Target_IsValid(ProjectileTarget *);
int __fastcall Unit_FogTerrainModifier(SquadMember *);
void __fastcall Target_TilePosition(ProjectileTarget *, AimPoint *);
int __fastcall Target_TerrainModifier(ProjectileTarget *);
int __fastcall Target_VisibleToTeam(ProjectileTarget *, int);
int __fastcall provisional_sub_6c430(int, int, int, int, int, int);
extern const char checkFile388[], checkFile389[], checkFile390[], checkFile391[];
extern const char checkCondition388[], checkCondition389[], checkCondition390[], checkCondition391[];
}

static inline int coordinateDifference(int a, int b) {
    int delta = b - a;
    if (a - b >= 0) delta = a - b;
    return delta;
}

static inline int nearbyLine(SquadMember *unit, const AimPoint &to, int fromHeight, int toHeight) {
    return coordinateDifference(unit->x, to.x) <= unit->type->seeingRange
        && coordinateDifference(unit->y, to.y) <= unit->type->seeingRange
        && provisional_sub_6c430(unit->x, unit->y, fromHeight, to.x, to.y, toHeight);
}

extern "C" int __fastcall checkShot(SquadMember *unit, WeaponDefinition *weapon, ProjectileTarget *target, int adjustment) {
    if (!unit) Game_Assert(388, checkFile388, checkCondition388);
    if (!unit->type) Game_Assert(389, checkFile389, checkCondition389);
    if (!weapon) Game_Assert(390, checkFile390, checkCondition390);
    if (!target) Game_Assert(391, checkFile391, checkCondition391);
    if (!Target_IsValid(target)) return 1;

    // Snapshot the origin for the visible-target line test. The fallback reads
    // the live unit coordinates after the target and visibility queries.
    AimPoint from = *reinterpret_cast<AimPoint *>(&unit->x);
    int fromHeight = Unit_FogTerrainModifier(unit);
    AimPoint to;
    Target_TilePosition(target, &to);
    int toHeight = Target_TerrainModifier(target);
    AimVector delta;
    delta.x = (to.x - from.x) * 24.0f;
    delta.y = (to.y - from.y) * 24.0f;
    float distance = delta.x * delta.x + delta.y * delta.y;
    // Weapon offsets 0x4c and 0x48 hold signed minimum and maximum tile ranges.
    float minimum = toHeight == fromHeight
        ? (weapon->minRangeTiles + 0.5f) * 24.0f
        : float(weapon->minRangeTiles) * 24.0f;
    if (minimum * minimum > distance) return 2;

    float maximum = (weapon->maxRangeTiles - adjustment + 0.5f) * 24.0f;
    if (maximum < 0.0f) maximum = 0.5f;
    maximum *= maximum;

    // The flag at 0xa1 accepts a visible target without the first line test.
    if (weapon->unknown9f[2]) {
        if (!Target_VisibleToTeam(target, unit->teamIndex)) {
            if (unit->flags & 0x40) return 4;
            if (!nearbyLine(unit, to, fromHeight, toHeight)) return 4;
        }
        if (distance > maximum) return 3;
        return 0;
    }
    if (!(Target_VisibleToTeam(target, unit->teamIndex)
          && provisional_sub_6c430(from.x, from.y, fromHeight, to.x, to.y, toHeight))) {
        if (unit->flags & 0x40) return 4;
        if (!nearbyLine(unit, to, fromHeight, toHeight)) return 4;
    }
    if (distance > maximum) return 3;
    return 0;
}
