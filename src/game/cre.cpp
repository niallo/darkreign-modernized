#include "cre.h"

struct PackedRegionRow {
    int wordCount;
    unsigned short *words;
};

struct PackedRegionGrid {
    int rowCount;
    PackedRegionRow **rows;
};

#ifndef DR_NATIVE_REGION_LOOKUP
extern "C" {
PackedRegionGrid *g_regionGrids[16];
void *__fastcall Game_Allocate(unsigned size);
unsigned short *__fastcall NR_Svector(int first, int last);
void *__fastcall NR_ptr_vector(int first, int last);
void __fastcall NR_FreeSvector(unsigned short *vector, int first, int last);
void __fastcall NR_FreePointerVector(void *vector, int first, int last);
#ifndef DR_PORT_NATIVE
void *__cdecl memcpy(void *destination, const void *source, unsigned count);
#endif
}

extern "C" PackedRegionGrid *__fastcall RegionGrid_Compress(
    const unsigned short *const *cells, int height, int width) {
    PackedRegionGrid *grid = static_cast<PackedRegionGrid *>(Game_Allocate(sizeof(PackedRegionGrid)));
    grid->rowCount = height;
    grid->rows = static_cast<PackedRegionRow **>(NR_ptr_vector(0, height - 1));
    int y;
    for (y = 0; y < height; ++y)
        grid->rows[y] = static_cast<PackedRegionRow *>(Game_Allocate(sizeof(PackedRegionRow)));

    const int lastWord = width * 2 - 1;
    unsigned short *scratch = NR_Svector(0, lastWord);
    for (y = 0; y < height; ++y) {
        int used;
        unsigned short id, run;
        used = 0;
        run = 0;
        id = 0;
        for (int x = 0; x < width; ++x) {
            unsigned short next = cells[y][x];
            if (run) {
                if (id == next && run < 255) {
                    ++run;
                    continue;
                }
                scratch[used] = run;
                ++used;
                scratch[used] = id;
                ++used;
            }
            id = next;
            run = 1;
        }
        scratch[used] = run;
        ++used;
        scratch[used] = id;
        ++used;
        grid->rows[y]->wordCount = used;
        grid->rows[y]->words = NR_Svector(0, used - 1);
        memcpy(grid->rows[y]->words, scratch, used * sizeof(unsigned short));
    }
    NR_FreeSvector(scratch, 0, lastWord);
    return grid;
}
#endif

extern "C" unsigned short __fastcall RegionGrid_Lookup(PackedRegionGrid *grid, int x, int y) {
    PackedRegionRow *row = grid->rows[y];
    if (row->wordCount < 2)
        return 0;

    const unsigned short *words = row->words;
    int end = words[0] - 1;
    unsigned short id = words[1];
    int i = 2;
    while (end < x && i < row->wordCount) {
        end += words[i++];
        id = words[i++];
    }
    return end < x ? 0 : id;
}

#ifndef DR_NATIVE_REGION_LOOKUP
extern "C" unsigned short __fastcall RegionGrid_LookupEffect(int effect, int x, int y) {
    return RegionGrid_Lookup(g_regionGrids[effect], x, y);
}

extern "C" int __fastcall RegionGrid_HasRegion(int effect, int x, int y) {
    return RegionGrid_Lookup(g_regionGrids[effect], x, y) != 0;
}

extern "C" void __fastcall Game_FreeSlot(void *slot);

static inline void clearRegionGrids() {
    for (PackedRegionGrid **slot = g_regionGrids; slot < g_regionGrids + 16; ++slot) {
        if (*slot) {
            PackedRegionGrid *grid = *slot;
            int y = 0;
            for (; y < grid->rowCount; ++y) {
                PackedRegionRow *row = grid->rows[y];
                if (row) {
                    NR_FreeSvector(row->words, 0, row->wordCount - 1);
                    Game_FreeSlot(&grid->rows[y]);
                }
            }
            NR_FreePointerVector(grid->rows, 0, grid->rowCount - 1);
            Game_FreeSlot(&grid);
            *slot = 0;
        }
    }
}

extern "C" void __fastcall RegionGrid_Clear() {
    clearRegionGrids();
}

#include <stdio.h>

struct RegionChunkHeader {
    int kind;
    int type;
    long payloadSize;
};

extern "C" void __fastcall RegionGrid_WriteCache(const char *path) {
    FILE *file = fopen(path, "r+b");
    if (!file)
        return;

    fseek(file, 0, SEEK_END);
    long start = ftell(file);
    RegionChunkHeader header;
    header.kind = 1;
    header.type = 0x100;
    header.payloadSize = 0;
    fwrite(&header, 1, sizeof(header), file);

    int slotIndex = 2;
    fwrite(&slotIndex, 1, sizeof(slotIndex), file);
    for (slotIndex = 0; slotIndex < 16; ++slotIndex) {
        PackedRegionGrid **slot = &g_regionGrids[slotIndex];
        int present;
        if (*slot) {
            present = 1;
            fwrite(&present, 1, sizeof(present), file);
            int rowCount = (*slot)->rowCount;
            fwrite(&rowCount, 1, sizeof(rowCount), file);

            for (present = 0; rowCount > present; ++present) {
                PackedRegionRow *row = (*slot)->rows[present];
                fwrite(&row->wordCount, 1, sizeof(row->wordCount), file);
                if (row->wordCount > 0)
                    fwrite(row->words, row->wordCount, sizeof(unsigned short), file);
            }
        } else {
            present = 0;
            fwrite(&present, 1, sizeof(present), file);
        }
    }

    header.payloadSize = ftell(file) - start - sizeof(header);
    fseek(file, start, SEEK_SET);
    fwrite(&header, 1, sizeof(header), file);
    fclose(file);
}

extern "C" void __fastcall RegionGrid_ClearOnUnload() {
    clearRegionGrids();
}

#include <string.h>

struct MapElement {
    unsigned short words[7];
};

#include "region_effects.h"

extern "C" {
extern int g_mapWidth;
extern int g_mapHeight;
void __fastcall RegionLabels_Init();
void __fastcall RegionLabels_Clear();
unsigned short **__fastcall RegionMatrix_Allocate(int height, int width);
void __fastcall RegionMatrix_Free(unsigned short **matrix, int height, int width);
unsigned short **__fastcall RegionLabels_Label(unsigned short **matrix, int minVal, int maxVal, int shapeFilter, int height, int width);
MapElement *__fastcall Line_MapElementAt(int x, int y, const char *file, int line);
}
extern "C" char g_creBuildFile[] = "D:\\Dev\\Projects\\DarkReign\\CRE.c";

extern "C" void __fastcall RegionGrid_Build() {
    RegionLabels_Init();
    memset(g_regionGrids, 0, sizeof(g_regionGrids));
    unsigned short **passable = RegionMatrix_Allocate(g_mapHeight, g_mapWidth);
    unsigned short **labels = 0;
    int mode, y, x;

    for (mode = 0; g_effectsCount > mode; ++mode) {
        if (labels)
            RegionMatrix_Free(labels, g_mapHeight, g_mapWidth);
        for (y = 0; g_mapHeight > y; ++y) {
            for (x = 0; g_mapWidth > x; ++x) {
                MapElement *tile = Line_MapElementAt(x, y, g_creBuildFile, 400);
                int col = (tile->words[6] & 0x3e0) >> 5;
                int row;
                if (col == 0x1f) {
                    row = tile->words[2] & 0xf;
                    col = (tile->words[2] & 0x1c0) >> 6;
                } else {
                    row = 16;
                }
                passable[y][x] = g_effects[mode].speed[row * 8 + col];
            }
        }
        labels = RegionLabels_Label(passable, 1, 300, 0, g_mapHeight, g_mapWidth);
        g_regionGrids[mode] = RegionGrid_Compress((const unsigned short *const *)labels, g_mapHeight, g_mapWidth);
    }

    if (labels)
        RegionMatrix_Free(labels, g_mapHeight, g_mapWidth);
    RegionMatrix_Free(passable, g_mapHeight, g_mapWidth);
    RegionLabels_Clear();
}

extern "C" void __fastcall RegionGrid_Rebuild() {
    clearRegionGrids();
    RegionGrid_Build();
}
#endif
