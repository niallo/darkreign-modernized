// LP64 override for src/recovery_41560.cpp (List_FindFirstMatchingEntry / provisional_sub_41560).
// Uses canonical LP64 Unit (unit->parts) and UnitPart (part->next), and preserves
// 64-bit ProjectileTarget* pointer without int truncation.
#include "projectile.h"
#include "unit_full.h"
#include "unit_part.h"

extern "C" {
int __fastcall provisional_sub_68680(UnitPart *node, ProjectileTarget *target);

int __fastcall List_FindFirstMatchingEntry(Unit *owner, ProjectileTarget *target) {
    int result = -1;
    UnitPart *node = owner ? owner->parts : 0;
    while (node != 0) {
        result = provisional_sub_68680(node, target);
        if (result != -1) {
            break;
        }
        node = node->next;
    }
    return result;
}
}
