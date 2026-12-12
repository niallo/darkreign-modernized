// GOG 2.1.0.46 decoded DKREIGN.EXE, Igievnt.c neighbourhood, RVAs
// [0xaeac0,0xaec2b) and [0xaf1e0,0xaf367).
// Queue provenance (provisional names -> semantic names):
//   provisional_sub_aeac0 -> IgiEvnt_ClearSelection
//   provisional_sub_aeb50 -> IgiEvnt_QueueSelectedRecordKind26
//   provisional_sub_aeb90 -> IgiEvnt_QueueSelectedRecordKind27
//   provisional_sub_aebd0 -> IgiEvnt_QueueSelectedRecordKind28
//   provisional_sub_aec10 -> IgiEvnt_SetViewTeamByte
//   @IgiEvnt_ApplyDigitalVol@4 (existing binding)
//   provisional_sub_af1e0 -> IgiEvnt_SetPrimaryBuilding
//   provisional_sub_af240 -> IgiEvnt_GetActionModeClass
//   provisional_sub_af260 -> IgiEvnt_ActivateSelection
//   provisional_sub_af2e0 -> IgiEvnt_SelectTrailListItem

#include <string.h>
#include "building_full.h"
#include "igievnt_button_callbacks.h"

using PrimaryBuilding = Building;

struct SelectedUnitBuildingInfo {
    int index;
};

struct SelectedUnit {
#ifdef DR_PORT_LP64
    unsigned char unknown00[320];
#else
    unsigned char unknown00[0xf8];
#endif
    SelectedUnitBuildingInfo *buildingInfo;
};

extern "C" {
// Bound globals (config/bindings.json)
extern void *g_igiSelectedBuilding;              // RVA 0x343d84
extern int g_igiSelectedBuildingId;              // RVA 0x343d88 (address passed)
extern int g_igiActionMode;                      // RVA 0x343ce4
extern int g_igiOrderMode;                     // RVA 0x343ce0
extern void *g_igiSelectedWaypoint;              // RVA 0x347278
extern unsigned char g_igiViewTeamByte;          // RVA 0x343d90
extern void *g_msgPrimSel;                       // RVA 0x318330
extern unsigned char g_apEnabledFlag;            // RVA 0x34f161
extern unsigned short g_igiSelectedBuildingIndex; // RVA 0x347148
extern unsigned char igi_343da4;                 // RVA 0x343da4
extern unsigned char igi_343daa;                 // RVA 0x343daa
extern void *g_igiTrailListBox;                  // RVA 0x34716c
extern int g_igiSelectedGlobalTrailNum;          // RVA 0x34727c
extern int g_igiSelectedTrailIndex;              // RVA 0x347280
extern char g_igiTrailNameBuf[];                 // RVA 0x347170
extern const char *g_igiDefaultTrailName;        // RVA 0x343cbc

// Callees (claims/bindings)
void __fastcall UnitList_Reset(UnitList *list);                 // RVA 0x540d0
void *__fastcall UnitList_GetFirst(UnitList *list);             // RVA 0x54250
// UnitList_GetCount declared in unitlist.h
void __fastcall provisional_Buildid_064040(int *buildingId);    // RVA 0x64040
void __fastcall IgiEvnt_SetMfdMode(int mode);                   // RVA 0xae2f0
int __fastcall Unit_HasBuildingPackage(void *unit);             // RVA 0x6fd50
void __fastcall Orders_QueueUnphase(int team, UnitList *units); // RVA 0xd2b20
void __fastcall Orders_QueueCommand64(int team, UnitList *units); // RVA 0xd65f0
int __fastcall Ap_AssignPrimaryBuilding(PrimaryBuilding *b, int flag, int arg); // RVA 0x363e0
void __fastcall BuildQueue_StartNextConstructOrder(PrimaryBuilding *b); // RVA 0x36630
void __fastcall Effect_PlayAt(void *effect, int x, int y);      // RVA 0x639c0
void __fastcall IgiDisp_RefreshPrimaryBuilding(int team, int typeId); // RVA 0xc9be0
// Unbound callee RVA 0x33d80 (proposed binding @Sound_SetDigitalVolume@4).
void __fastcall Sound_SetDigitalVolume(int volume);

// RVA 0xaeac0, 133 B
void __fastcall IgiEvnt_ClearSelection(void)
{
    if (g_igiActionMode != 9) {
        if (g_igiOrderMode == 3 && g_igiSelectedWaypoint) {
            g_igiSelectedWaypoint = 0;
        } else if (!g_igiSelectedUnit && !g_igiSelectedBuilding) {
            IgiEvnt_SetMfdMode(1);
        } else {
            UnitList_Reset(&g_igiSelectedUnits);
            g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
            provisional_Buildid_064040(&g_igiSelectedBuildingId);
            g_igiSelectedBuilding = 0;
        }
    }
    IgiEvnt_SetMode(0);
}

// RVA 0xaeb50, 54 B
void __fastcall IgiEvnt_QueueSelectedRecordKind26(int value)
{
    if (g_igiSelectedUnit) {
        if (value >= 2)
            value = 2;
        if (value <= 0)
            value = 0;
        provisional_Orders_c_routine_at_0xd3590(g_viewTeam, &g_igiSelectedUnits, value);
    } else {
        Gamemsg_Play(g_igiTrailErrorEffect);
    }
}

// RVA 0xaeb90, 54 B
void __fastcall IgiEvnt_QueueSelectedRecordKind27(int value)
{
    if (g_igiSelectedUnit) {
        if (value >= 2)
            value = 2;
        if (value <= 0)
            value = 0;
        provisional_Orders_c_routine_at_0xd33d0(g_viewTeam, &g_igiSelectedUnits, value);
    } else {
        Gamemsg_Play(g_igiTrailErrorEffect);
    }
}

// RVA 0xaebd0, 54 B
void __fastcall IgiEvnt_QueueSelectedRecordKind28(int value)
{
    if (g_igiSelectedUnit) {
        if (value >= 2)
            value = 2;
        if (value <= 0)
            value = 0;
        provisional_Orders_c_routine_at_0xd3210(g_viewTeam, &g_igiSelectedUnits, value);
    } else {
        Gamemsg_Play(g_igiTrailErrorEffect);
    }
}

// RVA 0xaec10, 7 B
void __fastcall IgiEvnt_SetViewTeamByte(unsigned char team)
{
    g_igiViewTeamByte = team;
}

// RVA 0xaec20, 11 B (existing binding @IgiEvnt_ApplyDigitalVol@4)
void __fastcall IgiEvnt_ApplyDigitalVol(int volume)
{
    Sound_SetDigitalVolume(volume & 0xffff);
}

// RVA 0xaf1e0, 94 B
void __fastcall IgiEvnt_SetPrimaryBuilding(PrimaryBuilding *building)
{
    if (g_apEnabledFlag) {
        Ap_AssignPrimaryBuilding(building, 1, 0);
    } else {
        IgiDisp_RefreshPrimaryBuilding(g_viewTeam, building->type->prereqId);
        building->isPrimary = 1;
    }
    Effect_PlayAt(g_msgPrimSel, building->tileX, building->tileY);
    if (g_apEnabledFlag)
        BuildQueue_StartNextConstructOrder(building);
}

// RVA 0xaf240, 30 B: action mode 3 -> 0, 4 -> 1, anything else -> 2.
int __fastcall IgiEvnt_GetActionModeClass(void)
{
    switch (g_igiActionMode) {
    case 3:
        return 0;
    case 4:
        return 1;
    default:
        return 2;
    }
}

// RVA 0xaf260, 120 B
void __fastcall IgiEvnt_ActivateSelection(void)
{
    if (!g_igiSelectedUnit)
        return;
    if (UnitList_GetCount(&g_igiSelectedUnits) == 1 &&
        Unit_HasBuildingPackage(g_igiSelectedUnit)) {
        IgiEvnt_SetMode(9);
        g_igiSelectedBuildingIndex = (unsigned short)
            ((SelectedUnit *)g_igiSelectedUnit)->buildingInfo->index;
        return;
    }
    if (igi_343da4) {
        IgiEvnt_SetMode(10);
        return;
    }
    if (igi_343daa)
        Orders_QueueUnphase(g_viewTeam, &g_igiSelectedUnits);
    else
        Orders_QueueCommand64(g_viewTeam, &g_igiSelectedUnits);
}

// RVA 0xaf2e0, 135 B
void __fastcall IgiEvnt_SelectTrailListItem(int index)
{
    ListBox_SetSelectedIndex(g_igiTrailListBox, index);
    g_igiSelectedTrailIndex = ListBox_GetSelectedItem(
        g_igiTrailListBox, 0, 0, &g_igiSelectedGlobalTrailNum);
    if (g_igiSelectedTrailIndex == -1) {
        strcpy(g_igiTrailNameBuf, g_igiDefaultTrailName);
    } else {
        char *selectedTrailName;
        if (ListBox_GetSelectedItem(g_igiTrailListBox, &selectedTrailName, 0, 0) != -1)
            strcpy(g_igiTrailNameBuf, selectedTrailName);
    }
    IgiZone_Invalidate(0x42);
}
}
