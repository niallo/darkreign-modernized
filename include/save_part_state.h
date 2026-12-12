#ifndef DARKREIGN_SAVE_PART_STATE_H
#define DARKREIGN_SAVE_PART_STATE_H

#include "dr_types.h"
// Shared SaveGet target and PARTSTATEINFO (save tag 0x16) layouts.
// Source unit: D:\Dev\Projects\DarkReign\saveget.c
// Used by Save_RegisterTarget (0x824c0), SaveGet_RegisterPartState (0x83040),
// and SaveGet_RegisterPart (0x831c0).

#include "building_id.h"
#include "unit_id.h"

struct SavePointTarget {
    int x;
    int y;
};

struct SaveBuildTarget {
    BuildId buildId;
    int extra08;
    int extra0c;
};

struct SaveTarget {
    int mode;
    union {
        SavePointTarget point;
        UnitId unitId;
        SaveBuildTarget buildTarget;
        unsigned char raw[0x10];
    } data;
};

struct SavePartStateInfo {
    int state;
    union {
        int value;
        SaveTarget target;
        unsigned char raw[0x20];
    } data;
};

DR_I386_SIZE_CHECK(SaveTargetSizeCheck, sizeof(SaveTarget) == 0x14);
DR_I386_SIZE_CHECK(SavePartStateInfoSizeCheck, sizeof(SavePartStateInfo) == 0x24);

#ifdef __cplusplus
extern "C" {
#endif

extern unsigned g_saveFlags;                     // RVA 0x318a3c
extern const char g_saveGetPartStateErrorFile[]; // RVA 0x1eb1a0 (retail_source_path_001eb1a0)
extern const char g_saveGetPartStateErrorText[]; // RVA 0x1eb1c4
extern const char g_saveGetTargetErrorFile[];    // RVA 0x1eb0e8 (retail_source_path_001eb0e8)
extern const char g_saveGetTargetErrorFormat[];  // RVA 0x1eb10c

void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag); // RVA 0x8e250
void __fastcall Save_RegisterTarget(SaveTarget *target);                      // RVA 0x824c0
void __fastcall SaveGet_RegisterPartState(SavePartStateInfo *state);          // RVA 0x83040

#ifdef __cplusplus
}
#endif

#endif // DARKREIGN_SAVE_PART_STATE_H
