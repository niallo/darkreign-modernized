// Port LP64 override for src/fog_unit_coverage_16e30.cpp (Unitproc_UpdateFogCoverage).
// Uses canonical LP64 UnitType (unit_type.h) for losMaskRequired/Ally/Lasts
// (+0xcec..+0xcf4 shifted +16 on LP64) and canonical SquadMember (unit_state.h)
// with losMaskTimer @ 924 (matching unitinit_728f0.cpp).
#include "unit_state.h"
#include "unit_type.h"

extern "C" {
int __fastcall Provoke_HasTeamTriggerAtPos(int mask, int team, int x, int y);
int __fastcall Provoke_FindRelatedTeamTriggerAtPos(int mask, int team, int relationship, int x, int y);
void __fastcall Fog_AddUnitCoverage(SquadMember *unit);
void __fastcall Fog_RemoveUnitCoverage(SquadMember *unit);
}

static inline int losMaskRequired(const UnitType *type) {
    return *reinterpret_cast<const int *>(type->unknownce8 + (0xcec - 0xce8));
}

static inline int losMaskRequiredAlly(const UnitType *type) {
    return *reinterpret_cast<const int *>(type->unknownce8 + (0xcf0 - 0xce8));
}

static inline int losMaskLasts(const UnitType *type) {
    return *reinterpret_cast<const int *>(type->unknownce8 + (0xcf4 - 0xce8));
}

static inline int &losMaskTimer(SquadMember *unit) {
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(unit) + 924);
}

extern "C" void __fastcall Unitproc_UpdateFogCoverage(SquadMember *unit) {
    int hasLosSupport = 0;
    if (Provoke_HasTeamTriggerAtPos(losMaskRequired(unit->type), unit->teamIndex, unit->x, unit->y) ||
        Provoke_FindRelatedTeamTriggerAtPos(losMaskRequiredAlly(unit->type), unit->teamIndex, 4, unit->x, unit->y) != -1) {
        hasLosSupport = 1;
    }

    if ((unit->flags & 0x40) && !hasLosSupport && !losMaskTimer(unit)) {
        losMaskTimer(unit) = losMaskLasts(unit->type);
        if (losMaskTimer(unit) <= 0) {
            losMaskTimer(unit) = 1;
        }
    } else if ((unit->flags & 0x40) && !hasLosSupport && losMaskTimer(unit)) {
        if (--losMaskTimer(unit) == 0) {
            unit->flags &= ~0x40;
            Fog_RemoveUnitCoverage(unit);
        }
    } else if (!(unit->flags & 0x40) && hasLosSupport) {
        losMaskTimer(unit) = 0;
        unit->flags |= 0x40;
        Fog_AddUnitCoverage(unit);
    } else if ((unit->flags & 0x40) && hasLosSupport && losMaskTimer(unit)) {
        losMaskTimer(unit) = 0;
    }
}
