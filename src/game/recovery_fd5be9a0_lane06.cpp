#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE. Original provisional queue names and RVAs
// are retained in the handoff. Save type tags establish record identities.
#include "save_condition.h"
#include "unit_id.h"
#include "building_full.h"
#include "mouse_poll.h"
#include "tfparse.h"
struct QueueItem { UnitId unitId; unsigned char payload[4]; };
struct QueueNode { QueueItem *item; QueueNode *next; QueueNode *prev; };
struct VortexOwner { void *projectile; };
// Local minimal record prefixes; no additional layout is asserted.
struct UnitPointerSlot { void *unit; };
struct IntegerProperty { int key; int value; };
extern "C" {
extern unsigned g_saveFlags;
extern void *creditTeams;
extern unsigned char g_consoleToken[];
unsigned __fastcall Tfparse_ReadInteger(TextReader *, int *);
// RVA 0x820f0: unit-pointer registration; enclosing record identity unknown.
void __fastcall Save_RegisterUnitPointerSlot(UnitPointerSlot *entry) {
    Save_RegisterPointer(&entry->unit, entry->unit, 0x20);
}
// RVA 0x82a20: QUEUENODE (tag 0x39).
void __fastcall Save_RegisterQueueNodePointers(QueueNode *node) {
    Save_RegisterPointer(&node->next, node->next, 0x39);
    Save_RegisterPointer(&node->prev, node->prev, 0x39);
    Save_RegisterPointer(&node->item, node->item, 0x3a);
}
// RVA 0x82a50: QUEUE_ITEM starts with shared UnitId.
void __fastcall Save_RegisterQueueItemPointers(QueueItem *item) {
    if (g_saveFlags & 2) UnitId_IsValid(&item->unitId);
    Save_RegisterPointer(&item->unitId.unit, item->unitId.unit, 0x20);
}
// RVA 0x82a70: VORTEXGLLHEADER.
void __fastcall Save_RegisterVortexHeaderPointers(GenList *list) {
    Save_RegisterPointer(&list->head, list->head, 0x3c);
    Save_RegisterPointer(&list->curr, list->curr, 0x3c);
    Save_RegisterPointer(&list->tail, list->tail, 0x3c);
}
// RVA 0x82aa0: VORTEXGLLNODE.
void __fastcall Save_RegisterVortexNodePointers(GenListNode *node) {
    Save_RegisterPointer(&node->next, node->next, 0x3c);
    Save_RegisterPointer(&node->prev, node->prev, 0x3c);
    Save_RegisterPointer(&node->data, (void *)(dr_iptr)node->data, 0x3d);
}
// RVA 0x82ad0: VORTEX begins with owner projectile pointer.
void __fastcall Save_RegisterVortexOwner(VortexOwner *vortex) {
    Save_RegisterPointer(&vortex->projectile, vortex->projectile, 0x1a);
}
// RVA 0x82c60: BUILDINGPACKAGE (tag 9).
void __fastcall Save_RegisterBuildingPackagePointers(BuildingPackage *package) {
    Save_RegisterPointer(&package->unitHead, package->unitHead, 0x20);
}
// RVA 0x85590: ALLIANCESET tag 0x57, nominal size 32.
void __fastcall Save_RegisterAllianceSet(void *alliances) {
    Save_RegisterBlock(0, alliances, 0x57, 32);
}
// RVA 0x85b50: 64*28-byte packet array followed by queue metadata.
int __fastcall Mouse_IsEventQueueEmpty(MouseEventQueue *queue) { return queue->count == 0; }
// RVA 0x87e60: returns the existing shared pointer storage unchanged.
void *__fastcall Ai_GetCreditTeams() { return creditTeams; }
// RVA 0x95b70: unsigned byte below 1 is precisely NUL.
int __fastcall Console_IsTokenEmpty() { return g_consoleToken[0] == 0; }
// RVA 0x9ab40: tail dispatch preserves reader and selects +4 integer field.
unsigned __fastcall Tfparse_ReadIntegerProperty(TextReader *reader, IntegerProperty *property) {
    return Tfparse_ReadInteger(reader, &property->value);
}
}
