#ifndef DR_HEADER_SETTINGS_H
#define DR_HEADER_SETTINGS_H

#include "dr_types.h"
// Reconciled shared settings layout (952 bytes = 0x3b8) unifying
// SaveHeaderSettings (src/save_load_game.cpp), ShellHeaderSettings
// (src/shell_1856c0.cpp), and Tactics launch configuration (RVA 0x188450).
// Unknown gaps preserve retail offsets without asserting original field names.

struct ShellSideStats {
    int pad00[2];
    int waterCollected;     // +0x08
    int taelonCollected;    // +0x0c
    int unitsCreated;       // +0x10
    int buildingsCreated;   // +0x14
    int unitsLost;          // +0x18
    int buildingsLost;      // +0x1c
    int unitsDestroyed;     // +0x20
    int buildingsDestroyed; // +0x24
    int pad28[16];          // +0x28 .. +0x67
};

struct SaveHeaderSettings {
    int currentScreen;                     // +0x00
    int requestedScreen;                   // +0x04
    int transitionMode;                    // +0x08
    int gameType;                          // +0x0c
    unsigned short missionFlag;            // +0x10
    unsigned short expansionCd;            // +0x12
    int selectedMissionId;                 // +0x14
    int maxUnlockedMissionId;              // +0x18
    int missionWon;                        // +0x1c
    unsigned short sideDbCompletedMask;    // +0x20
    unsigned short sideDeMaxCompleted;     // +0x22
    unsigned short sideDcCompletedMask;    // +0x24
    unsigned short sideDdMaxCompleted;     // +0x26
    int currentMissionId;                  // +0x28
    int side;                              // +0x2c
    char missionName[64];                  // +0x30
    int lastMissionCode;                   // +0x70
    int lastMissionSubCode;                // +0x74
    ShellSideStats stats[8];               // +0x78 .. +0x3b7
};

typedef SaveHeaderSettings ShellHeaderSettings;

struct SaveHeader {
    unsigned short major;        // +0x00
    unsigned short minor;        // +0x02
    unsigned short argument;     // +0x04
    unsigned short expansion;    // +0x06
    unsigned directory;          // +0x08
    char name[16];               // +0x0c
    SaveHeaderSettings settings; // +0x1c (952 bytes)
};

static_assert(sizeof(SaveHeaderSettings) == 0x3b8);
static_assert(sizeof(SaveHeader) == 0x3d4);

// Header readers return 0 for success, 1 for invalid data and 3 for
// incompatible versions or editions.
extern "C" int __fastcall Save_ReadAndValidateHeader(void *file);
int readSaveMetadata(const char *path, SaveHeader &header);

#endif
