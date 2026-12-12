// RVA 0xabd70 (21 B, [0xabd70, 0xabd85))
// Queue symbol: @Igievnt_HasSingleSelectedUnit@0

struct UnitList;

extern "C" UnitList g_igiSelectedUnits;
extern "C" int __fastcall UnitList_GetCount(UnitList *list);

extern "C" int __fastcall Igievnt_HasSingleSelectedUnit(void) {
    return UnitList_GetCount(&g_igiSelectedUnits) == 1;
}
