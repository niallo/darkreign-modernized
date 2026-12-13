#include "battle_camera.h"
// LP64 override for src/recovery_16d80.cpp (IgiInit_Close).
// Uses full LP64 24-byte UnitList layout for g_igiUnitGroups[10].

#include "unitlist_layout.h"
using IgiUnitList = UnitList;

extern "C" {
    extern int g_igiInitialized;
    extern int g_tacticsDigitalVolume;
    extern short g_igiScrollSpeed;
    extern short g_tacticsScrollSpeed;
    extern IgiUnitList g_igiUnitGroups[10];
    extern IgiUnitList g_igiSelectedUnits;
    extern int g_igiPendingTrail;

    unsigned char __fastcall Sound_HasDigital(void);
    int __fastcall Sound_GetDigitalMasterVolume(void);
    void __fastcall IgiEvnt_DestroyListBoxes(void);
    void __fastcall provisional_sub_324e0(void);
    void __fastcall IgiZone_ClearAll(void);
    void __fastcall UnitList_Clear(IgiUnitList *list);
    void __fastcall provisional_sub_56590(int *trail);
}

extern "C" void __fastcall IgiInit_Close(void) {
    if (g_igiInitialized == 0) {
        return;
    }

    if (Sound_HasDigital()) {
        g_tacticsDigitalVolume = Sound_GetDigitalMasterVolume() + 1;
    }

    g_tacticsScrollSpeed = (short)(g_igiScrollSpeed + 1);

    BattleClose();
    IgiEvnt_DestroyListBoxes();
    provisional_sub_324e0();
    IgiZone_ClearAll();

    for (int i = 0; i < 10; ++i) {
        UnitList_Clear(&g_igiUnitGroups[i]);
    }

    UnitList_Clear(&g_igiSelectedUnits);
    provisional_sub_56590(&g_igiPendingTrail);

    g_igiInitialized = 0;
}
