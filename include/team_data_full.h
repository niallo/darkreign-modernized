#pragma once

#include "dr_types.h"
// Reconciled full TeamData layout (0x274 bytes, matching include/team_data.h)
// promoting proven fields used across minimap, scenario, editor, and orders TUs
// without perturbing VC4.2 symbol-table hashes in legacy include/team_data.h callers.
struct TeamData {
    int type;
    int value04;
    unsigned char unknown08[0x10];
    int group;                    // +0x18: scenario group / editor panel value
    int minimapAvailable;         // +0x1c: positive enables minimap / statusCount
    int relationships[9];         // +0x20
    int values44[9], values68[9]; // +0x44, +0x68
    int funds;                    // +0x8c
    unsigned char unknown90[0x1c];
    int powerSupply;              // +0xac
    int powerDemand;              // +0xb0
    unsigned char unknownB4[0x1c];
    int valueD0, valueD4, valueD8, valueDC; // +0xd0..+0xdf
    unsigned char unknownE0[0x48];
    int side;                     // +0x10c
    unsigned char unknown110[0x114 - 0x110];
    unsigned palette;             // +0x114
    unsigned paletteRamp;         // +0x118
    unsigned char unknown11c[0x04];
    struct Trail *globalTrailPtrs[60];
    unsigned char unknown210[0x3c];
    int value24C, value250;       // +0x24c, +0x250
    int defaultAutonomy;          // +0x254
    int defaultTenacity;          // +0x258
    int defaultSelfPreservation;  // +0x25c
    int minimapRestricted;        // +0x260
    int minimapRestrictionBypass; // +0x264
    unsigned char unknown268[0x08];
    int expansionPermission;      // +0x270
};

DR_I386_SIZE_CHECK(DrTeamDataFullSizeCheck, sizeof(TeamData) == 0x274);

extern "C" TeamData g_teamData[9];

#include "team.h"
