// GOG 2.1.0.46 DKREIGN.EXE, decoded image, vc42-squad.
// Names describe observed operations; original names and unused stub arguments
// are unknown. Queue provenance: provisional_sub_a0940, provisional_sub_a7530,
// provisional_sub_abd50, provisional_sub_acb30, provisional_sub_ad6e0,
// provisional_sub_c3d10, provisional_sub_cf9a0, provisional_sub_cf9c0,
// provisional_sub_daec0. No source identity is inferred from stub adjacency.
#include "building_full.h"
#include "overlay.h"
#include "orders_payload_views.h"
#include "trail.h"
#include "igizone.h"
// Slist owner layout from src/slist_35510.cpp; header promotion outside scope.
struct Slist {



    void *items; int left, top, right, bottom, flags, scrollStepX, scrollStepY;
    int columns, columnWidth, itemHeight, defaultColumnWidth, selectedPos;
    int scrollX, scrollY;
};
extern "C" {
extern UnitList g_igiSelectedUnits;
extern void *g_igiSelectedUnit;
void *__fastcall UnitList_GetFirst(UnitList *);
extern Slist *g_igiSaveListBox;
extern char g_saveDirectory[];
void __fastcall Slist_Clear(Slist *);
void __fastcall provisional_Slist_c_routine_at_0x34fe0(Slist *, const char *);
int __fastcall Slist_Scroll(Slist *, int, int);
extern int g_runMode;
extern TrailWaypoint *g_igiSelectedWaypoint;
extern TrailList g_igiPendingTrail;
void __fastcall Orders_QueueCommandSixtyOne(unsigned);
int __fastcall provisional_Ovl_c_routine_at_0x75580(Overlay *);
void *__fastcall Resource_FindById(int);
void __fastcall Building_SetControlFlag(void *);
void __fastcall Building_ClearControlFlag(void *);
// RVA 0xa0940: no incoming direct or absolute references found; zero stub.
int __fastcall Recovery_ReturnZeroPrimary() { return 0; }
// RVA 0xa7530: same observable zero result, distinct retail body.
int __fastcall Recovery_ReturnZeroSecondary() { return 0; }
// RVA 0xabd50: reset selection iterator and publish first selected unit.
void __fastcall IgiEvnt_ResetSelectionCursor() {
    UnitList_Reset(&g_igiSelectedUnits);
    g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
}
// RVA 0xacb30: preserve scroll position across rebuilding the save list.
void __fastcall IgiEvnt_RefreshSaveList() {
    int savedScrollY = g_igiSaveListBox->scrollY;
    Slist_Clear(g_igiSaveListBox);
    provisional_Slist_c_routine_at_0x34fe0(g_igiSaveListBox, g_saveDirectory);
    Slist_Scroll(g_igiSaveListBox, 0, savedScrollY);
    IgiZone_Invalidate(9);
}
// RVA 0xad120, existing callback identity.
void __fastcall Igievnt_EndRunModeCallback() { g_runMode = 0; }
// RVA 0xad6e0.
void __fastcall IgiEvnt_ClearPendingTrail() {
    g_igiSelectedWaypoint = 0;
    provisional_sub_56590(&g_igiPendingTrail);
}
// RVA 0xaec40: unsigned low word is forwarded as a DWORD.
void __fastcall IgiEvnt_ApplyGameSpeed(unsigned speed) {
    Orders_QueueCommandSixtyOne(speed & 0xffff);
}
// RVA 0xc3d10; adjacent building palette updates confirm primaryOverlay owner.
int __fastcall Build_GetPrimaryOverlaySetting(Building *building) {
    return provisional_Ovl_c_routine_at_0x75580(building->primaryOverlay);
}
// RVA 0xc5960; callback supplies Building* in ECX, output address in EDX.
void __fastcall Build_CaptureFoundBuilding(Building *building, Building **out) {
    *out = building;
}
// RVAs 0xcf9a0/0xcf9c0; Orders.c resource id in FileRecord payload (+8).
void __fastcall Orders_DispatchSetBuildingControlFlag(FileRecord *order) {
    void *building = Resource_FindById(ORDERS_PAYLOAD(int, order));
    if (building) Building_SetControlFlag(building);
}
void __fastcall Orders_DispatchClearBuildingControlFlag(FileRecord *order) {
    void *building = Resource_FindById(ORDERS_PAYLOAD(int, order));
    if (building) Building_ClearControlFlag(building);
}
// RVA 0xdaec0: empty body; no argument or return-value contract established.
void __fastcall Recovery_NoOperation() {}
}
