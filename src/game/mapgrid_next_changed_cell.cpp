// LP64 override for src/mapgrid_next_changed_cell.cpp (Mapgrid_NextChangedCell).
// Places dirtyMask at offset 4092 inside the 4096B LP64 MapgridCell stride.

#include "retail_strings.h"

enum {
    TEAM_MAXTEAMS = 9
};

struct MapgridDirtyCell {
#ifdef DR_PORT_LP64
    unsigned char unknown00[4092];
    unsigned char dirtyMask;
    unsigned char unknownTail[3];
#else
    unsigned char unknown00[0x98];
    unsigned char dirtyMask;
    unsigned char unknown99[0x75c - 0x99];
#endif
};

extern "C" {
extern MapgridDirtyCell **g_mapgridRows;
extern int g_mapgridWidth;
extern int g_mapgridHeight;
extern int g_mapgridState;

extern const char g_mapgridTeamRangeAssert[];
extern const char g_mapgridNextChangedCellFile[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
}

extern "C" int __fastcall Mapgrid_NextChangedCell(int *outX, int *outY, int team) {
    int totalCells = g_mapgridHeight * g_mapgridWidth;
    int startState = g_mapgridState;
    int found = 0;
    unsigned char mask = (unsigned char)(1 << team);
    int cellX;
    int cellY;

    if (!(team >= 0 && team < TEAM_MAXTEAMS)) {
        DR_ASSERT_FILE_AT(
            722,
            g_mapgridNextChangedCellFile,
            "D:\\Dev\\Projects\\DarkReign\\Mapgrid.c",
            g_mapgridTeamRangeAssert,
            "team>=0 && team<TEAM_MAXTEAMS");
    }

    do {
        cellY = g_mapgridState / g_mapgridWidth;
        cellX = g_mapgridState % g_mapgridWidth;
        if (g_mapgridRows[cellY][cellX].dirtyMask & mask) {
            found = 1;
            g_mapgridRows[cellY][cellX].dirtyMask &= (unsigned char)~mask;
        }
        if (g_mapgridState == totalCells - 1) {
            g_mapgridState = 0;
        } else {
            g_mapgridState++;
        }
    } while (!found && g_mapgridState != startState);

    if (found) {
        *outX = cellX;
        *outY = cellY;
    }
    return found;
}
