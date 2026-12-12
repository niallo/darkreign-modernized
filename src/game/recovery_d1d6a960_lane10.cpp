// LP64 override for src/recovery_d1d6a960_lane10.cpp.
// Aligns Ai_MarkUnitBuilding's building marker (+672, i386 +0x200) with LP64 SquadMember.
#include <stddef.h>

struct AiSquadMatching;
struct SquadMatchingSortListElement { AiSquadMatching *match; unsigned char sortData[12]; };
struct SquadMatchingSortListHeader { SquadMatchingSortListElement **list; int count; int capacity; };
struct TeamMapGrid { unsigned char scalarGridState[0x60]; void *squad; unsigned char remainingState[0x10]; };
struct AiCpPriorityLevel;
struct AiCpAccount { int levelCount; AiCpPriorityLevel *levels; };
struct PQElement;
struct PriQueue { int count; int capacity; PQElement *elements; };
struct AiUnitBuildState {
#ifdef DR_PORT_LP64
    unsigned char unknownState[672];
#else
    unsigned char unknownState[0x200];
#endif
    int building;
};
struct AiFsmEntry { char *names[3]; int activeSlot; };

#ifdef DR_PORT_LP64
static_assert(offsetof(AiUnitBuildState, building) == 672, "LP64 SquadMember::isBuilding");
#endif

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
extern AiFsmEntry g_aiTeamFsms[9];
void __fastcall Save_RegisterAi();
void __fastcall AIMatch_RegisterWeights();
void __fastcall AiBuild_RegisterSaveState();
void __fastcall Save_RegisterSquadMatchingSortListHeader(SquadMatchingSortListHeader *list) { Save_RegisterPointer(&list->list, list->list, 1); }
void __fastcall Save_RegisterSquadMatchingSortListElement(SquadMatchingSortListElement *element) { Save_RegisterPointer(&element->match, element->match, 0x86); }
void __fastcall Save_RegisterTeamMapGrid(TeamMapGrid *grid) { Save_RegisterPointer(&grid->squad, grid->squad, 0x29); }
void __fastcall Save_RegisterCpAccount(AiCpAccount *account) { Save_RegisterPointer(&account->levels, account->levels, 0x7d); }
void __fastcall Save_RegisterSpecialForcesPtr(void **slot) { Save_RegisterPointer(slot, *slot, 0x84); }
void __fastcall Save_RegisterStrategyMapPtr(void **slot) { Save_RegisterPointer(slot, *slot, 0x8b); }
void __fastcall Save_RegisterPriorityQueuePointers(PriQueue *queue) { Save_RegisterPointer(&queue->elements, queue->elements, 0x18); }
void __fastcall Ai_MarkUnitBuilding(AiUnitBuildState *unit) { unit->building = 1; }
char *__fastcall Ai_GetTeamFsmSlotName(int team, int slot) { return g_aiTeamFsms[team].names[slot]; }
int __fastcall Ai_GetTeamFsmSlot(int team) { return g_aiTeamFsms[team].activeSlot; }
void __fastcall Ai_RegisterSaveState() { Save_RegisterAi(); AIMatch_RegisterWeights(); AiBuild_RegisterSaveState(); }
void __fastcall Ai_SaveLoadPrepareHook() {}
}
