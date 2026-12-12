#pragma once

#include "dr_types.h"
#include "trail.h"

// LP64 override for include/team_data_trails.h matching port/include_overrides/team_data.h
// (unknownE0 is 0x48 bytes on LP64 due to embedded UnitList, and globalTrails is 30 * 16 bytes).
struct TeamData {
    int type;
    int value04;
    unsigned char unknown08[0x10];
    int group;                    // +0x18: scenario group / editor panel value
    int minimapAvailable;         // +0x1c: positive enables minimap / active team count
    int relationships[9];         // +0x20
    int values44[9], values68[9]; // +0x44, +0x68
    int funds;                    // +0x8c
    unsigned char unknown90[0x1c];
    int powerSupply;              // +0xac: power generated / supply
    int powerDemand;              // +0xb0: power required / demand
    unsigned char unknownB4[0x1c];
    int valueD0, valueD4, valueD8, valueDC; // +0xd0..+0xdf
    unsigned char unknownE0[0x48];
    int side;                     // +0x10c (i386)
    unsigned char unknown110[0x114 - 0x110];
    unsigned palette;             // +0x114 (i386)
    unsigned paletteRamp;         // +0x118 (i386)
    unsigned char unknown11c[0x04];
    TrailList globalTrails[TACTICS_GLOBALTRAILS]; // 30 * 16 = 480 bytes on LP64
    unsigned char unknown210[0x3c];
    int value24C, value250;
    int defaultAutonomy;
    int defaultTenacity;
    int defaultSelfPreservation;
    int minimapRestricted;
    int minimapRestrictionBypass;
    unsigned char unknown268[0x08];
    int expansionPermission;
};

extern "C" TeamData g_teamData[9];

#include "team.h"
