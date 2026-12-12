#include <stdarg.h>
#include <stdio.h>
#include <string.h>

#include "building_full.h"
#include "path.h"
#include "retail_strings.h"

struct BuildingDefEntry {
    unsigned char pad00[176];
    char name[64];
    unsigned char padC8[816 - 176 - 64];
};

struct PathStepNode {
    PathStepNode *next;
    PathStepNode *prev;
    unsigned char steps[32];
};

// Matches `struct PathWithEnd : Path { int x, y; };` in src/path.cpp,
// src/path_push_point.cpp, and src/path_push_step.cpp (LP64: Path has 4 bytes
// of tail padding after `count`, so `endX`/`endY` live at offsets 24/28).
struct PathTrack : Path {
    int endX;
    int endY;
};
#ifdef DR_PORT_LP64
static_assert(offsetof(PathTrack, endX) == 24, "PathTrack::endX must match PathWithEnd::x");
static_assert(offsetof(PathTrack, endY) == 28, "PathTrack::endY must match PathWithEnd::y");
#endif

struct MoveTable {
    unsigned char pad00[0x40];
    unsigned char tableA[18][8];
    unsigned char tableB[18][8];
    unsigned char minVal;
    unsigned char maxVal;
};

typedef BuildingType MapBuildingType;
typedef Building MapBuilding;

struct SaveFileWriter {
    FILE *file;
    const char *filename;
    unsigned char pad08[0x0c];
    int isTextMode;
};

extern "C" {
double __fastcall Expressn_EvalEquality(const void *expr, int *pos, int endPos,
                                        void *arg4, void *arg5, void *arg6, void *arg7,
                                        void *arg8, void *arg9, int *outError); // RVA 0x2500
void __fastcall IgiDisp_AddMessage(const char *text);                       // RVA 0x2a1b0
int __fastcall MapTile_IsVisible(int tileX, int tileY, int teamIndex);      // RVA 0x1d020
MapBuilding *__fastcall Build_GetAtPixel(int pixelX, int pixelY);           // RVA 0xc58d0

extern int g_gridBuildingTypeCount;                        // RVA 0x31791c (numBuildingDefinitions)
extern BuildingDefEntry *g_gridBuildingTypes; // RVA 0x31793c
extern char g_igiMsgPadPrefix[3];           // RVA 0x1c3088 ("  ")
extern char g_igiMsgPadSuffix[3];           // RVA 0x1c308c ("  ")
extern int g_igiActionMode;                 // RVA 0x343ce4
extern unsigned char g_igiSelectionHasNonState2; // RVA 0x343da5
extern int g_viewTeam;                        // RVA 0x34d664 (viewTeam)
extern char g_saveFileModeWriteText[];      // RVA 0x1d1734 ("w")
extern char g_saveFileModeWriteBinary[];    // RVA 0x1d1738 ("wb")
}

// RVA 0x24a0..0x24ff (95 B) - queued @ParseIt_EvalExpr@40
extern "C" double __fastcall ParseIt_EvalExpr(const void *expr, int startPos, int endPos,
                                              void *arg4, void *arg5, void *arg6, void *arg7,
                                              void *arg8, void *arg9, int *outError) {
    double result = 0.0;
    *outError = 0;
    if (startPos > endPos) {
        *outError = -1;
        return result;
    }
    result = Expressn_EvalEquality(expr, &startPos, endPos, arg4, arg5, arg6, arg7,
                                   arg8, arg9, outError);
    return result;
}

// RVA 0x4090..0x40e6 (86 B) - queued @FindBuildingDefinition@4
extern "C" int __fastcall FindBuildingDefinition(const char *name) {
    for (int i = 0; i < g_gridBuildingTypeCount; i++) {
        if (strncmp(g_gridBuildingTypes[i].name, name, 64) == 0) {
            return i;
        }
    }
    return -1;
}

// RVA 0x5420..0x5490 (112 B) - queued _IgiMsg_Printf
extern "C" void __cdecl IgiMsg_Printf(const char *fmt, ...) {
    char buf[200];
    va_list args;

    strcpy(buf, DR_STR(g_igiMsgPadPrefix, "  "));
    va_start(args, fmt);
    vsprintf(buf + 2, fmt, args);
    va_end(args);
    strcat(buf, DR_STR(g_igiMsgPadSuffix, "  "));
    IgiDisp_AddMessage(buf);
}

// RVA 0x5e70..0x5edc (108 B) - queued @provisional_sub_5e70@16
extern "C" int __fastcall Path_GetPointFromEnd(const PathTrack *path, int *outX, int *outY,
                                               unsigned int stepsBack) {
    if (stepsBack >= path->count) {
        return 0;
    }

    int idx = (int)((path->count - 1) & 31);
    *outX = path->endX;
    *outY = path->endY;

    const PathNode *node = path->tail;
    while (stepsBack != 0) {
        signed char dx = (signed char)((signed char)(node->unknown08[idx] << 6) >> 6);
        *outX -= dx;
        signed char dy = (signed char)((signed char)(node->unknown08[idx] << 4) >> 6);
        *outY -= dy;

        if (idx == 0) {
            node = node->next;
            idx = 32;
        }
        idx--;
        stepsBack--;
    }

    return 1;
}

// RVA 0x16190..0x16201 (113 B) - queued @provisional_sub_16190@20
extern "C" void __fastcall MoveTable_SetEntry(MoveTable *table, int row, int col,
                                              unsigned char valA, unsigned char valB) {
    if (col == -1) {
        for (int i = 0; i < 8; i++) {
            table->tableA[row][i] = valA;
            table->tableB[row][i] = valB;
        }
    } else {
        table->tableA[row][col] = valA;
        table->tableB[row][col] = valB;
    }

    if (table->minVal >= valA) {
        table->minVal = valA;
    }
    if (table->maxVal <= valA) {
        table->maxVal = valA;
    }
}

// RVA 0x28c80..0x28ceb (107 B) - queued @MapView_FindBuildingAtPixel@8
extern "C" MapBuilding *__fastcall MapView_FindBuildingAtPixel(int pixelX, int pixelY) {
    if (!MapTile_IsVisible((pixelX + 12) / 24, (pixelY + 12) / 24, g_viewTeam)) {
        return 0;
    }

    MapBuilding *building = Build_GetAtPixel(pixelX, pixelY);
    if (!building) {
        return 0;
    }

    if ((building->type->flags & 0x100) && g_igiSelectionHasNonState2 && g_igiActionMode == 0) {
        return 0;
    }

    return building;
}

// RVA 0x326f0..0x32748 (88 B) - queued @provisional_sub_326f0@12
extern "C" int __fastcall SaveFile_OpenWrite(SaveFileWriter *writer, const char *filename,
                                             int isTextMode) {
    if (writer->filename != 0) {
        return 0;
    }

    const char *mode = isTextMode ? DR_STR(g_saveFileModeWriteText, "w")
                                  : DR_STR(g_saveFileModeWriteBinary, "wb");
    writer->file = fopen(filename, mode);
    if (!writer->file) {
        return 0;
    }

    writer->filename = filename;
    writer->isTextMode = isTextMode;
    return 1;
}
