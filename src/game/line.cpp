extern "C" {
void __fastcall Save_RegisterBlock(int mode, void *data, int tag, unsigned size);

struct MapElement {
    unsigned short words[7];
};

extern int g_mapWidth;
extern int g_mapHeight;
int g_lineInitialized = 0;
int g_reportedMapElementBounds = 0;
int g_reportedHypotenuseBounds = 0;
MapElement **g_mapElementRows;
unsigned **g_distanceRows;
void __fastcall Game_FreeSlot(void *slot);
void __fastcall Game_ReportStack();
extern const char *g_reportFile;
extern int g_reportLine;
unsigned char __cdecl Game_Report(int category, const char *format, ...);

extern const char g_mapElementBoundsFile[] = "D:\\Dev\\Projects\\DarkReign\\Line.c";
extern const char g_mapElementBoundsFormat[] = "Tried to access map element (%d,%d) in file %s, line %d";
extern const char g_hypotenuseBoundsFile[] = "D:\\Dev\\Projects\\DarkReign\\Line.c";
extern const char g_hypotenuseBoundsFormat[] = "Tried to access hyps (%d,%d) in file %s, line %d";

}

#include <math.h>
#include "game_error.h"

extern "C" {
void *__fastcall Game_AllocateZeroed(unsigned count, unsigned elementSize);
extern const char g_lineElementsYFile[] = "D:\\Dev\\Projects\\DarkReign\\Line.c";
extern const char g_lineElementsYFailure[] = "mapelement (y)";
extern const char g_lineElementsXFile[] = "D:\\Dev\\Projects\\DarkReign\\Line.c";
extern const char g_lineElementsXFailure[] = "mapelement (x)";
extern const char g_lineHypsYFile[] = "D:\\Dev\\Projects\\DarkReign\\Line.c";
extern const char g_lineHypsYFailure[] = "hyps (y)";
extern const char g_lineHypsXFile[] = "D:\\Dev\\Projects\\DarkReign\\Line.c";
extern const char g_lineHypsXFailure[] = "hyps (x)";
extern const char g_lineAlreadyFile[] = "D:\\Dev\\Projects\\DarkReign\\Line.c";
extern const char g_lineAlreadyFormat[] = "Line system already initialised";
extern const double g_hypotenuseScale;
}

extern "C" unsigned char __fastcall Line_Initialize() {
    int y, x;
    if (!g_lineInitialized) {
        g_mapElementRows = static_cast<MapElement **>(Game_AllocateZeroed(g_mapHeight, sizeof(MapElement *)));
        if (!g_mapElementRows) {
            g_errorFile = g_lineElementsYFile;
            g_errorLine = 35;
            Game_Error(3, g_lineElementsYFailure);
        }
        for (y = 0; y < g_mapHeight; ++y) {
            g_mapElementRows[y] = static_cast<MapElement *>(Game_AllocateZeroed(g_mapWidth, sizeof(MapElement)));
            if (!g_mapElementRows[y]) {
                g_errorFile = g_lineElementsXFile;
                g_errorLine = 43;
                Game_Error(3, g_lineElementsXFailure);
            }
        }

        g_distanceRows = static_cast<unsigned **>(Game_AllocateZeroed(g_mapHeight, sizeof(unsigned *)));
        if (!g_distanceRows) {
            g_errorFile = g_lineHypsYFile;
            g_errorLine = 51;
            Game_Error(3, g_lineHypsYFailure);
        }
        for (y = 0; y < g_mapHeight; ++y) {
            g_distanceRows[y] = static_cast<unsigned *>(Game_AllocateZeroed(g_mapWidth, sizeof(unsigned)));
            if (!g_distanceRows[y]) {
                g_errorFile = g_lineHypsXFile;
                g_errorLine = 59;
                Game_Error(3, g_lineHypsXFailure);
            }
        }

        for (y = 0; y < g_mapHeight; ++y) {
            for (x = 0; x < g_mapWidth; ++x) {
                int distanceSquared = x * x + y * y;
                double length = sqrt(static_cast<double>(distanceSquared));
                g_distanceRows[y][x] = static_cast<unsigned>(floor(length * g_hypotenuseScale));
            }
        }
        g_lineInitialized = 1;
        return 1;
    }
    g_reportFile = g_lineAlreadyFile;
    g_reportLine = 77;
    return Game_Report(1, g_lineAlreadyFormat);
}

extern "C" {
void __fastcall Line_Shutdown() {
    if (g_lineInitialized == 1) {
        int y;
        for (y = 0; y < g_mapHeight; ++y) {
            Game_FreeSlot(&g_mapElementRows[y]);
            Game_FreeSlot(&g_distanceRows[y]);
        }
        Game_FreeSlot(&g_mapElementRows);
        Game_FreeSlot(&g_distanceRows);
        g_lineInitialized = 0;
    }
}

void __fastcall Line_RegisterMapElements() {
    int y;
    for (y = 0; y < g_mapHeight; ++y)
        Save_RegisterBlock(1, g_mapElementRows[y], 0x2f, g_mapWidth * sizeof(MapElement));
}


void __fastcall Line_ClampCoordinates(int *x, int *y) {
    int xLimit, yLimit;
    *x = *x > 0 ? *x : 0;
    *y = *y > 0 ? *y : 0;

    xLimit = g_mapWidth - 1;
    *x = xLimit < *x ? xLimit : *x;
    yLimit = g_mapHeight - 1;
    *y = yLimit < *y ? yLimit : *y;
}

static inline int inMapBounds(int x, int y) {
    return x >= 0 && x < g_mapWidth && !((y >= g_mapHeight) | (y < 0));
}

MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line) {
    if (inMapBounds(x, y))
        return &g_mapElementRows[y][x];
    if (!g_reportedMapElementBounds) {
        Game_ReportStack();
        g_reportFile = g_mapElementBoundsFile;
        g_reportLine = 228;
        Game_Report(1, g_mapElementBoundsFormat, x, y, file, line);
        g_reportedMapElementBounds = 1;
    }
    return g_mapElementRows[0];
}

unsigned __fastcall Line_HypotenuseAt(int x, int y, const char *file, int line) {
    if (inMapBounds(x, y))
        return g_distanceRows[y][x];
    if (!g_reportedHypotenuseBounds) {
        g_reportFile = g_hypotenuseBoundsFile;
        g_reportLine = 250;
        Game_Report(1, g_hypotenuseBoundsFormat, x, y, file, line);
        g_reportedHypotenuseBounds = 1;
    }
    return g_distanceRows[0][0];
}

}
extern "C" {
unsigned g_pathRequestId = 0;
}

extern "C" void __fastcall PathRequest_ResetIds() {
    g_pathRequestId = 1;
}

extern "C" unsigned __fastcall PathRequest_NextId() {
    unsigned request = g_pathRequestId++;
    if (!g_pathRequestId)
        ++g_pathRequestId;
    return request;
}

extern "C" const double g_hypotenuseScale = 100.0;

// Provisional identity: bounded retail routine at RVA 0x6cb40.
// Independent globals: relationships between these storage objects remain unknown.
#include <string.h>
#include "production_queue.h"
extern "C" {
int g_provisional_lineLimit;
int g_provisional_lineStep;
int g_provisional_lineCount;
unsigned g_provisional_lineBuckets[200];
void __fastcall Line_ResetBuckets() {
    g_provisional_lineLimit = 80;
    g_provisional_lineStep = 10;
    memset(repeatProduction, 0, sizeof(repeatProduction));
    g_provisional_lineCount = 0;
    memset(g_provisional_lineBuckets, 0, sizeof(g_provisional_lineBuckets));
}
extern const char retail_source_path_001e5b9c[];
extern const char retail_source_path_001e5bc0[];
extern const char retail_source_path_001e5be4[];
extern const char retail_source_path_001e5c08[];
extern const char retail_source_path_001e5c2c[];
}

static inline int inMapBounds6c430(int x, int y) {
    return x >= 0 && g_mapWidth > x && !((g_mapHeight <= y) | (y < 0));
}

static inline MapElement *__fastcall lineElement6c430(int x, int y, const char *file, int line) {
    if (inMapBounds6c430(x, y))
        return &g_mapElementRows[y][x];
    if (!g_reportedMapElementBounds) {
        Game_ReportStack();
        g_reportFile = g_mapElementBoundsFile;
        g_reportLine = 228;
        Game_Report(1, g_mapElementBoundsFormat, x, y, file, line);
        g_reportedMapElementBounds = 1;
    }
    return g_mapElementRows[0];
}

static inline unsigned __fastcall lineHypotenuse6c430(int x, int y, const char *file, int line) {
    if (inMapBounds6c430(x, y))
        return g_distanceRows[y][x];
    if (!g_reportedHypotenuseBounds) {
        g_reportFile = g_hypotenuseBoundsFile;
        g_reportLine = 250;
        Game_Report(1, g_hypotenuseBoundsFormat, x, y, file, line);
        g_reportedHypotenuseBounds = 1;
    }
    return g_distanceRows[0][0];
}

// Provisional behavioral recovery of Line.c routine at RVA 0x6c430.
extern "C" int __fastcall provisional_sub_6c430(int x, int y, int z,
                                                int endX, int endY, int endZ) {
    int dx = endX - x, dy = endY - y;
    int error = 0;
    int width = abs(dx), height = abs(dy);
    int offsetX = 0, offsetY = 0;
    int rise = (endZ - z) * 100;
    int distance = lineHypotenuse6c430(width, height, retail_source_path_001e5b9c, 130);
    if (width <= 1 && height <= 1)
        return 1;

    int slope = rise * 100 / distance;
    z *= 100;
    int stepX, stepY;
    if (dx >= 0) {
        stepX = 1;
    } else {
        stepX = -1;
        dx = -dx;
    }
    if (dy >= 0) {
        stepY = 1;
    } else {
        stepY = -1;
        dy = -dy;
    }
    int i = 0;
    if (dx > dy) {
        for (; dx >= i; ++i) {
            int ground = (lineElement6c430(x, y, retail_source_path_001e5bc0, 160)->words[6] & 31) * 100;
            int run = lineHypotenuse6c430(abs(offsetX), abs(offsetY), retail_source_path_001e5be4, 162);
            if (z + slope * run / 100 < ground)
                return 0;
            error += dy;
            if (error > dx) {
                error -= dx;
                y += stepY;
                offsetY += stepY;
            }
            x += stepX;
            offsetX += stepX;
        }
    } else {
        for (; dy >= i; ++i) {
            int ground = (lineElement6c430(x, y, retail_source_path_001e5c08, 182)->words[6] & 31) * 100;
            int run = lineHypotenuse6c430(abs(offsetX), abs(offsetY), retail_source_path_001e5c2c, 184);
            if (z + slope * run / 100 < ground)
                return 0;
            error += dx;
            if (error > 0) {
                error -= dy;
                x += stepX;
                offsetX += stepX;
            }
            y += stepY;
            offsetY += stepY;
        }
    }
    return 1;
}
