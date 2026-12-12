// LP64 override for src/unit_part_prepare_firing_state.cpp (UnitPart_PrepareFiringState).
// Preserves the full 32-byte LP64 TargetRecord (including data.building.{x,y} at +24/+28)
// via dr_lp64_firing_state_set_target instead of truncating to 20-byte ProjectileTarget.
#include "part_type.h"
#include "projectile.h"
#include "game_report.h"
#include "retail_strings.h"
#include "firing_part.h"

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
int __fastcall canFire(WeaponDefinition *, void *);
int __fastcall checkShot(SquadMember *, WeaponDefinition *, void *, int);
void dr_lp64_firing_state_set_target(FiringState *state, const void *target32);
extern const char partsFireStateCondition[], partsFireStateFile[];
extern const char partsFirePartCondition[], partsFirePartFile[];
extern const char partsFireTargetCondition[], partsFireTargetFile[];
extern const char partsFireModeFile[], partsFireModeError[];
}

extern "C" int __fastcall UnitPart_PrepareFiringState(
    FiringState *state, FiringPart *part, ProjectileTarget *target, int clearAfterShot) {
    if (!state) DR_ASSERT_AT(1148, partsFireStateFile, partsFireStateCondition, "state");
    if (!part) DR_ASSERT_AT(1149, partsFirePartFile, partsFirePartCondition, "part");
    if (!target) DR_ASSERT_AT(1150, partsFireTargetFile, partsFireTargetCondition, "target");
    PartType *type = part->type;
    if (type->weaponCount <= 0) return 0;
    if (target->words[0] > 0 && target->words[0] < 4) {
        if (!Target_IsValid(target)) return 0;
        int weapon;
        for (weapon = 0; weapon < type->weaponCount; ++weapon) {
            if (canFire(type->weapons[weapon].weapon, target) &&
                !checkShot(part->unit, type->weapons[weapon].weapon, target, 0)) {
                state->state = 2;
                dr_lp64_firing_state_set_target(state, target);
                state->weapon = weapon;
                state->clearAfterShot = clearAfterShot;
                state->frame = -1;
                return 1;
            }
        }
        return 0;
    }
    g_reportFile = DR_STR(partsFireModeFile, "D:\\Dev\\Projects\\DarkReign\\Parts.c");
    g_reportLine = 1161;
    Game_Report(1, DR_STR(partsFireModeError, "Bad fire mode requested [%d]"), target->words[0]);
    return 0;
}
