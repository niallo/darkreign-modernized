// LP64 override for src/unit_update_helper.cpp (Units_Shutdown).
// Uses LP64 free-list next pointer at offset 736 matching unit_allocate_record.cpp
// and unit_release_record.cpp.

#include "dr_types.h"
#include "game_report.h"
#include "retail_strings.h"
#include "sprite.h"
#include "unit_full.h"
#include "unit_type.h"

namespace UnitShutdownViews {

struct UnitTeamIterator {
    alignas(8) unsigned storage[18];
};

} // namespace UnitShutdownViews

static inline SquadMember *&unitFreeNext(SquadMember *u) {
    return *reinterpret_cast<SquadMember **>(reinterpret_cast<unsigned char *>(u) + 736);
}

extern "C" {

extern int g_unitTypeCount;                                   // RVA 0x1e6ec0
SquadMember *free_units = {};                               // RVA 0x1e6ec4
extern int allocated_units;                                   // RVA 0x1e6ec8
extern UnitType g_unitTypes[200];                             // RVA 0x244f28
extern int g_healthTotal;                                     // RVA 0x3275e8

extern const char g_unitsShutdownFile[];                      // RVA 0x1e7218
extern const char g_unitsShutdownExtraMallocsFormat[];        // RVA 0x1e7240

void __fastcall Game_FreeSlot(void *slot);                    // RVA 0x262e0
void __fastcall UnitTeamIterator_StartAll(
    UnitShutdownViews::UnitTeamIterator *iterator);           // RVA 0x6b570
SquadMember *__fastcall UnitTeamIterator_Next(
    UnitShutdownViews::UnitTeamIterator *iterator);           // RVA 0x6b6f0
void __fastcall Line_ResetBuckets();                          // RVA 0x6cb40
void __fastcall PathRequest_ResetIds();                       // RVA 0x6cb70
void __fastcall provisional_Unitinit_c_routine_at_0x733b0(
    SquadMember *unit, int recycle);                          // RVA 0x733b0

void __fastcall Units_Shutdown() {
    UnitShutdownViews::UnitTeamIterator iterator;
    UnitTeamIterator_StartAll(&iterator);
    SquadMember *unit;
    while ((unit = UnitTeamIterator_Next(&iterator)) != 0) {
        provisional_Unitinit_c_routine_at_0x733b0(unit, 1);
    }

    g_healthTotal = 0;
    for (int i = 0; i < g_unitTypeCount; ++i) {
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
        SquadMember *next = unitFreeNext(free_units);
        Game_FreeSlot(&free_units);
        free_units = next;
        allocated_units--;
    }

    Line_ResetBuckets();
    PathRequest_ResetIds();

    if (allocated_units) {
        g_reportFile = DR_STR(g_unitsShutdownFile, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c");
        g_reportLine = 380;
        Game_Report(4, DR_STR(g_unitsShutdownExtraMallocsFormat, "%d extra mallocs"), allocated_units);
    }
}

} // extern "C"
