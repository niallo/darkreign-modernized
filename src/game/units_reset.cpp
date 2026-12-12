#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA 0x72240..0x722d5 (149 bytes).
// Retail source unit: D:\Dev\Projects\DarkReign\Unitinit.c (immediately precedes
// Units_Shutdown at RVA 0x722e0).
// Legacy binding: @provisional_sub_72240@0. Semantic name: Units_Reset.
// Resets g_healthTotal, releases menu/secondary sprites for all loaded UnitTypes,
// resets g_unitTypeCount, frees the unit free-list pool, and resets line/path state.

#include "sprite.h"
#include "unit_full.h"
#include "unit_type.h"

namespace UnitResetViews {

struct UnitFreeListNode {
    SquadMember base;
    UnitFreeListNode *nextFree;
};

DR_I386_SIZE_CHECK(UnitFreeListNextOffsetCheck, sizeof(SquadMember) == 0x21c);

} // namespace UnitResetViews

extern "C" {

extern int g_unitTypeCount;                             // RVA 0x1e6ec0
extern UnitResetViews::UnitFreeListNode *free_units;    // RVA 0x1e6ec4
extern int allocated_units;                             // RVA 0x1e6ec8
extern UnitType g_unitTypes[200];                       // RVA 0x244f28
extern int g_healthTotal;                               // RVA 0x3275e8

void __fastcall Game_FreeSlot(void *slot);              // RVA 0x262e0
void __fastcall Line_ResetBuckets();                    // RVA 0x6cb40 (legacy: @provisional_sub_6cb40@0)
void __fastcall PathRequest_ResetIds();                 // RVA 0x6cb70

void __fastcall Units_Reset()
{
    int i;

    g_healthTotal = 0;
    for (i = 0; i < g_unitTypeCount; i++) {
        if (g_unitTypes[i].menuSprite) {
            Sprite_Release(g_unitTypes[i].menuSprite);
            g_unitTypes[i].menuSprite = 0;
        }
        if (g_unitTypes[i].fielda8Sprite) {
            Sprite_Release(g_unitTypes[i].fielda8Sprite);
            g_unitTypes[i].fielda8Sprite = 0;
        }
    }
    g_unitTypeCount = 0;

    while (free_units) {
        UnitResetViews::UnitFreeListNode *next = free_units->nextFree;
        Game_FreeSlot(&free_units);
        free_units = next;
        allocated_units--;
    }

    Line_ResetBuckets();
    PathRequest_ResetIds();
}

} // extern "C"
