#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE save pointer callbacks; inferred semantic names.
#include "save_condition.h"
struct HaveSpecialForcesRecord { unsigned char headerData[0x44]; void *unitType; int reserved48; };

// RVA 0x818d0; provenance: provisional_818d0. Specialized criteria variants use +4/+8.
extern "C" void __fastcall Save_RegisterHaveSpecialForcesPointers(HaveSpecialForcesRecord *record) {
    Save_RegisterPointer(&record->unitType, record->unitType, 0x24);
}

// RVA 0x81910; provenance: provisional_81910. Specialized criteria variants use +4/+8.
extern "C" void __fastcall Save_RegisterTriggerSpecialForcesNodePointers(GenListNode *record) {
    Save_RegisterPointer(&record->next, record->next, 0x4b);
    Save_RegisterPointer(&record->prev, record->prev, 0x4b);
    Save_RegisterPointer(&record->data, (const void *)(dr_iptr)record->data, 0x4c);
}

// RVA 0x819c0; provenance: provisional_819c0. Specialized criteria variants use +4/+8.
extern "C" void __fastcall Save_RegisterGiveSpecialForcesNodePointers(GenListNode *record) {
    Save_RegisterPointer(&record->next, record->next, 0x4e);
    Save_RegisterPointer(&record->prev, record->prev, 0x4e);
    Save_RegisterPointer(&record->data, (const void *)(dr_iptr)record->data, 0x4f);
}

// RVA 0x81ab0; provenance: provisional_81ab0. Specialized criteria variants use +4/+8.
extern "C" void __fastcall Save_RegisterRegionIdPointers(void * *record) {
    Save_RegisterPointer(record, *record, 0x5a);
}

// RVA 0x81ac0; provenance: provisional_81ac0. Specialized criteria variants use +4/+8.
extern "C" void __fastcall Save_RegisterIdListHeaderPointers(GenList *record) {
    Save_RegisterPointer(&record->head, record->head, 0x6c);
    Save_RegisterPointer(&record->curr, record->curr, 0x6c);
    Save_RegisterPointer(&record->tail, record->tail, 0x6c);
}

// RVA 0x81c50; provenance: provisional_81c50. Specialized criteria variants use +4/+8.
extern "C" void __fastcall Save_RegisterCriteriaBooleanListHeaderPointers(GenList *record) {
    Save_RegisterPointer(&record->head, record->head, 0x66);
    Save_RegisterPointer(&record->curr, record->curr, 0x66);
    Save_RegisterPointer(&record->tail, record->tail, 0x66);
}

// RVA 0x81c80; provenance: provisional_81c80. Specialized criteria variants use +4/+8.
extern "C" void __fastcall Save_RegisterCriteriaBooleanListNodePointers(GenListNode *record) {
    Save_RegisterPointer(&record->next, record->next, 0x66);
    Save_RegisterPointer(&record->prev, record->prev, 0x66);
    Save_RegisterPointer(&record->data, (const void *)(dr_iptr)record->data, 0x58);
}

// RVA 0x81cb0; provenance: provisional_81cb0. Specialized criteria variants use +4/+8.
extern "C" void __fastcall Save_RegisterUnaryCriteriaPointers(void * *record) {
    Save_RegisterPointer(record, *record, 0x58);
}

// RVA 0x81cc0; provenance: provisional_81cc0. Specialized criteria variants use +4/+8.
extern "C" void __fastcall Save_RegisterRegionCriteriaPointers(CriteriaNode *record) {
    Save_RegisterPointer(&record->regionSlot, record->regionSlot, 0x5a);
}

// RVA 0x81cd0; provenance: provisional_81cd0. Specialized criteria variants use +4/+8.
extern "C" void __fastcall Save_RegisterBuildItemCriteriaPointers(CriteriaNode *record) {
    Save_RegisterPointer(&record->childSlot, record->childSlot, 0x5a);
    Save_RegisterPointer(&record->regionSlot, record->regionSlot, 0x1);
}

// RVA 0x81cf0; provenance: provisional_81cf0. Specialized criteria variants use +4/+8.
extern "C" void __fastcall Save_RegisterDestroyItemCriteriaPointers(CriteriaNode *record) {
    Save_RegisterPointer(&record->childSlot, record->childSlot, 0x5a);
    Save_RegisterPointer(&record->regionSlot, record->regionSlot, 0x67);
}

// RVA 0x81d10; provenance: provisional_81d10. Specialized criteria variants use +4/+8.
extern "C" void __fastcall Save_RegisterCriteriaDestroyItemListHeaderPointers(GenList *record) {
    Save_RegisterPointer(&record->head, record->head, 0x68);
    Save_RegisterPointer(&record->curr, record->curr, 0x68);
    Save_RegisterPointer(&record->tail, record->tail, 0x68);
}
