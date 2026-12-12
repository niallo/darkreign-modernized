// RVA 0xabd90 (36 B, [0xabd90, 0xabdb4))
// Queue symbol: @IgiEvnt_RefreshSelectedUnit@0

struct UnitList;
struct UnitListNode;

extern "C" UnitList g_igiSelectedUnits;
extern "C" int g_viewTeam;
extern "C" UnitListNode *g_igiSelectedUnit;

extern "C" void __fastcall UnitList_PurgeInvalidForTeam(UnitList *list, int teamId);
extern "C" UnitListNode * __fastcall UnitList_GetFirst(UnitList *list);
extern "C" void __fastcall Igievnt_UpdateSelectionState(void);

extern "C" void __fastcall IgiEvnt_RefreshSelectedUnit(void) {
    UnitList_PurgeInvalidForTeam(&g_igiSelectedUnits, g_viewTeam);
    g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
    Igievnt_UpdateSelectionState();
}
