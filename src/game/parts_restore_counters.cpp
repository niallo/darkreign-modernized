// LP64 override for src/parts_restore_counters.cpp (Parts_RestoreCounters / provisional_sub_68790).
// Uses canonical LP64 FiringPart (firing_part.h) and PartType (part_type.h).
#include "firing_part.h"
#include "part_type.h"

extern "C" void __fastcall Game_Assert(int, const char *, const char *);
extern "C" const char condition_687a3[], file_687a8[];
extern "C" const char condition_687bd[], file_687c2[];

extern "C" void __fastcall Parts_RestoreCounters(FiringPart *p, int percent)
{
    if (!p) Game_Assert(1466, file_687a8, condition_687a3);
    if (!p->type) Game_Assert(1467, file_687c2, condition_687bd);
    for (int i = p->type->weaponCount - 1; i >= 0; --i) {
        WeaponDefinition *w = p->type->weapons[i].weapon;
        if (!w) continue;
        int maximum = w->field50;
        int amount = percent * maximum / 100;
        if (amount < 1) amount = 1;
        amount += p->timers[i].remaining;
        if (amount >= maximum) amount = maximum;
        if (amount <= 0) amount = 0;
        p->timers[i].remaining = amount;
    }
}
