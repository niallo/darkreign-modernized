// Port LP64 override for src/recovered_17400.cpp.
// Uses canonical LP64 UnitType (unit_type.h) and SquadMember (unit_state.h)
// with controlMaskTimer @ 928, retrainDelay @ 932, retrainTeam @ 936,
// wanderTimer @ 940 (matching unitinit_728f0.cpp).
#include "unit_state.h"
#include "unit_type.h"

extern "C" int __fastcall Provoke_HasTeamTriggerAtPos(int, int, int, int);
extern "C" int __fastcall Provoke_FindRelatedTeamTriggerAtPos(int, int, int, int, int);
extern "C" int __fastcall Random_NextLevelSeeded(int);
extern "C" int __fastcall provisional_Unitproc_c_routine_at_0x16fa0(SquadMember *, int, int);
extern "C" void __fastcall Unitproc_UpdateIdleWander(SquadMember *);

static inline int utInt(const UnitType *t, int i386Off) {
    return *reinterpret_cast<const int *>(t->unknownce8 + (i386Off - 0xce8));
}

static inline int &uInt(SquadMember *u, int lp64Off) {
    return *reinterpret_cast<int *>(reinterpret_cast<unsigned char *>(u) + lp64Off);
}

extern "C" void __fastcall provisional_Unitproc_c_routine_at_0x17400(SquadMember *unit)
{
    int active = 0;
    if (Provoke_HasTeamTriggerAtPos(utInt(unit->type, 0xcf8), unit->teamIndex, unit->x, unit->y) ||
        Provoke_FindRelatedTeamTriggerAtPos(utInt(unit->type, 0xcfc), unit->teamIndex, 4, unit->x, unit->y) != -1)
        active = 1;
    int &ctrlTimer = uInt(unit, 928);
    int &retrainDelay = uInt(unit, 932);
    int &retrainTeam = uInt(unit, 936);
    int &wanderTimer = uInt(unit, 940);

    if ((unit->flags & 0x80) && !active && !ctrlTimer) {
        ctrlTimer = utInt(unit->type, 0xd00);
        if (ctrlTimer <= 0) ctrlTimer = 1;
    } else if ((unit->flags & 0x80) && !active && ctrlTimer) {
        if (!--ctrlTimer) {
            unit->flags &= ~0x80;
            int amount = utInt(unit->type, 0xd1c);
            if (amount) {
                wanderTimer = Random_NextLevelSeeded(amount) - amount / 2 + amount;
                if (wanderTimer <= 0) wanderTimer = 1;
            }
        }
    } else if (!(unit->flags & 0x80) && active) {
        ctrlTimer = 0;
        wanderTimer = 0;
        unit->flags |= 0x80;
    } else if ((unit->flags & 0x80) && active && ctrlTimer) {
        ctrlTimer = 0;
    }
    if (!(unit->flags & 0x80)) {
        if (!provisional_Unitproc_c_routine_at_0x16fa0(unit, utInt(unit->type, 0xd04), 4))
            if (!provisional_Unitproc_c_routine_at_0x16fa0(unit, utInt(unit->type, 0xd08), 2))
                provisional_Unitproc_c_routine_at_0x16fa0(unit, utInt(unit->type, 0xd0c), 1);
        Unitproc_UpdateIdleWander(unit);
    } else if (retrainTeam != 9) {
        retrainTeam = 9;
        retrainDelay = 0;
    }
}
