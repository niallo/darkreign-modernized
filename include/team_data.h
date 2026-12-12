#pragma once

struct TeamData {
    int type;
    int value04;
    unsigned char unknown08[0x18];
    int relationships[9];
    int values44[9], values68[9];
    int funds;
    unsigned char unknown90[0x40];
    int valueD0, valueD4, valueD8, valueDC;
    unsigned char unknownE0[0x48];
    int side;
    unsigned char unknown110[0x114 - 0x110];
    unsigned palette;
    unsigned paletteRamp;
    unsigned char unknown11c[0x04];
    struct Trail *globalTrailPtrs[60];
    unsigned char unknown210[0x3c];
    int value24C, value250;
    unsigned char unknown254[0x1c];
    // GOG 2.1.0.46 DKREIGN.EXE RVA 0xe310: last DWORD of each 0x274-byte team.
    int expansionPermission;
};

extern "C" TeamData g_teamData[9];

#include "team.h"
