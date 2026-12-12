// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x8a750, 0x8a782) (50 bytes).
// Original source unit clue: D:\Dev\Projects\DarkReign\Ai.c (adjacent to Ai_FindSpecialForces at 0x8a8e0).
// Queue / legacy binding provenance: @provisional_sub_8a750@4.
// Local AiSpecialForce view matches src/ai_find_special_forces.cpp (unitIds LinkList at +0x04).

#include "linklist.h"
#include "unit_full.h"

struct AiSpecialForce {
    int id;
    LinkList unitIds;
    int teamIndex;
};

extern "C" {
extern LinkList g_aiSpecialForces;  // RVA 0x318a90 (count at +0x08 -> 0x318a98)
int __fastcall List_RemoveAll(LinkList *list, void *value);
}

extern "C" void __fastcall Ai_RemoveUnitFromSpecialForces(Unit *unit) {
    int unitId = unit->id;
    int i;
    for (i = 0; i < g_aiSpecialForces.count; ++i) {
        AiSpecialForce *sf = static_cast<AiSpecialForce *>(List_At(&g_aiSpecialForces, i));
        List_RemoveAll(&sf->unitIds, reinterpret_cast<void *>(unitId));
    }
}
