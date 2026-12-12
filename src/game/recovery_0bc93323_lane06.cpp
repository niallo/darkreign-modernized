// GOG 2.1.0.46 DKREIGN.EXE pointer-registration callbacks and empty hooks.
// ECX record argument and callee-cleaned tag match Save_RegisterPointer's fastcall ABI.
// Existing provisional bindings for these bodies require parent-side renaming;
// no duplicate-RVA external aliases are proposed here.
#include "genllist_types.h"
#include "unit_id.h"
#include "unitlist_layout.h"
#include "trail.h"
#include "path.h"

// Same Unitlist.c layout as src/unitlist.cpp; header only forward-declares it.
struct UnitListNode { UnitId unitId; UnitListNode *next; };
extern "C" {
extern unsigned g_saveFlags;
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

// RVA 0x81570, formerly @provisional_81570@4; CONDTREEPTR dispatch tag 0x6d.
void __fastcall Save_RegisterConditionTreePointer(void **slot) {
    Save_RegisterPointer(slot, *slot, 0x40);
}
// RVA 0x81970, formerly @provisional_81970@4; RELEASESFGLLNODE tag 0x6a.
void __fastcall Save_RegisterReleaseSpecialForcesNode(GenListNode *node) {
    Save_RegisterPointer(&node->next, node->next, 0x6a);
    Save_RegisterPointer(&node->prev, node->prev, 0x6a);
}
// RVA 0x81af0, formerly @provisional_81af0@4; IDLISTGLLNODE tag 0x6c.
void __fastcall Save_RegisterIdListNode(GenListNode *node) {
    Save_RegisterPointer(&node->next, node->next, 0x6c);
    Save_RegisterPointer(&node->prev, node->prev, 0x6c);
}
// RVA 0x81d40, formerly provisional_sub_81d40; two CNDESTITEMGLLNODE links.
// Diagnostic-only dispatch for this tag does not negate this standalone body.
void __fastcall Save_RegisterDestroyItemNode(GenListNode *node) {
    Save_RegisterPointer(&node->next, node->next, 0x68);
    Save_RegisterPointer(&node->prev, node->prev, 0x68);
}
// RVA 0x81d60, formerly @provisional_81d60@4; CRITNODE_STEALPLAN pointer slot.
void __fastcall Save_RegisterStealPlanPointer(void **slot) {
    Save_RegisterPointer(slot, *slot, 1);
}
// RVA 0x82c70, formerly @provisional_82c70@4; UNITLISTELEM tag 0x23.
void __fastcall Save_RegisterUnitListElement(UnitListNode *node) {
    if (g_saveFlags & 2) UnitId_IsValid(&node->unitId);
    Save_RegisterPointer(&node->unitId.unit, node->unitId.unit, 0x20);
    Save_RegisterPointer(&node->next, node->next, 0x23);
}
// RVA 0x82ca0, formerly @provisional_82ca0@4; UNITLIST tag 0x22.
void __fastcall Save_RegisterUnitListHeader(UnitList *list) {
    Save_RegisterPointer(&list->head, list->head, 0x23);
    Save_RegisterPointer(&list->tail, list->tail, 0x23);
}
// RVA 0x82d00, formerly provisional_sub_82d00; PATHNODE tag 0x2b (distinct from 0x82ce0 Save_RegisterPathNode).
void __fastcall Save_RegisterPathNodeLinks(PathNode *node) {
    Save_RegisterPointer(&node->previous, node->previous, 0x2b);
    Save_RegisterPointer(&node->next, node->next, 0x2b);
}
// RVA 0x838a0, formerly @provisional_838a0@4; WAYPOINT tag 0x26.
void __fastcall Save_RegisterWaypoint(TrailWaypoint *waypoint) {
    Save_RegisterPointer(&waypoint->next, waypoint->next, 0x26);
    Save_RegisterPointer(&waypoint->previous, waypoint->previous, 0x26);
}
// Empty isolated RET bodies; names describe behavior only, ownership unknown.
// RVA 0x8ee50, formerly provisional_sub_8ee50.
void Engine_EmptyHookAfterSaveRegion() {}
// RVA 0x95320, formerly provisional_sub_95320.
void Engine_EmptyHookAfterInterfaceRegion() {}
// RVA 0x97bf0, formerly provisional_sub_97bf0.
void Engine_EmptyHookAfterControlRegion() {}
}
