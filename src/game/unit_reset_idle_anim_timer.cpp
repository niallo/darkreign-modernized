// LP64 override for src/unit_reset_idle_anim_timer.cpp (Unit_ResetIdleAnimTimer).
// Uses canonical LP64 SquadMember and UnitType layouts:
//   - SquadMember::idleAnimTimer at unknown11+3 (+28, i386 +0x14)
//   - UnitType::idleAnimMin0/Max0 at LP64 4012/4016 (i386 +0xf80/+0xf84, matching tfunit_91030.cpp & unitinit_728f0.cpp)

#include <stddef.h>
#include "unit.h"
#include "unit_type.h"

static_assert(offsetof(UnitType, partinfo) == 4032, "UnitType::partinfo LP64 offset");

extern "C" {
int __fastcall Random_NextLevelSeeded(int range);

void __fastcall Unit_ResetIdleAnimTimer(SquadMember *unit) {
    int minDelay = *reinterpret_cast<const int *>(reinterpret_cast<const unsigned char *>(unit->type) + 4012);
    int maxDelay = *reinterpret_cast<const int *>(reinterpret_cast<const unsigned char *>(unit->type) + 4016);
    int span = maxDelay - minDelay + 1;
    int delay = (span > 0) ? (Random_NextLevelSeeded(span) + minDelay) : minDelay;
    *reinterpret_cast<int *>(unit->unknown11 + 3) = delay;
}
}
