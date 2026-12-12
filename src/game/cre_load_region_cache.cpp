#include <stdio.h>
#include "retail_strings.h"

struct PackedRegionRow {
    int wordCount;
    unsigned short *words;
};

struct PackedRegionGrid {
    int rowCount;
    PackedRegionRow **rows;
};

extern "C" {
extern PackedRegionGrid *g_regionGrids[16];
extern char g_scenarioMapPath[260];
extern const char g_creReadBinaryMode[]; // RVA 0x1c2060 ("rb")

void *__fastcall Game_Allocate(unsigned size);
void __fastcall Game_FreeSlot(void *slot);
void *__fastcall NR_ptr_vector(int first, int last);
void __fastcall NR_FreeSvector(unsigned short *vector, int first, int last);
void __fastcall NR_FreePointerVector(void *vector, int first, int last);
int __fastcall Map_FindChunk(FILE *file, int kind, int id);
void __fastcall RegionGrid_Build();
}

static inline PackedRegionGrid *allocateRegionGrid(int rowCount) {
    PackedRegionGrid *grid = static_cast<PackedRegionGrid *>(Game_Allocate(sizeof(PackedRegionGrid)));
    grid->rowCount = rowCount;
    grid->rows = static_cast<PackedRegionRow **>(NR_ptr_vector(0, rowCount - 1));
    for (int y = 0; y < rowCount; ++y)
        grid->rows[y] = static_cast<PackedRegionRow *>(Game_Allocate(sizeof(PackedRegionRow)));
    return grid;
}

// Retail RVA 0x1670 (size 527, provisional_sub_1670).
extern "C" void __fastcall RegionGrid_LoadFromMapCache() {
    PackedRegionGrid *grid;
    int slotIndex;
    int present;
    int rowCount;
    int loaded = 0;
    for (PackedRegionGrid **clearSlot = g_regionGrids; clearSlot < g_regionGrids + 16; ++clearSlot) {
        if (*clearSlot) {
            grid = *clearSlot;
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
            *clearSlot = 0;
        }
    }

    FILE *file = fopen(g_scenarioMapPath, DR_STR(g_creReadBinaryMode, "rb"));
    if (file) {
        if (Map_FindChunk(file, 1, 0x100)) {
            fread(&slotIndex, 1, sizeof(slotIndex), file);
            if (slotIndex == 2) {
                loaded = 1;
                for (slotIndex = 0; slotIndex < 16; ++slotIndex) {
                    PackedRegionGrid **slot = &g_regionGrids[slotIndex];
                    fread(&present, 1, sizeof(present), file);
                    if (present) {
                        fread(&rowCount, 1, sizeof(rowCount), file);
                        *slot = allocateRegionGrid(rowCount);
                        for (present = 0; present < rowCount; ++present) {
                            PackedRegionRow *row = (*slot)->rows[present];
                            fread(&row->wordCount, 1, sizeof(row->wordCount), file);
                            if (row->wordCount > 0) {
                                row->words = static_cast<unsigned short *>(Game_Allocate(row->wordCount * sizeof(unsigned short)));
                                fread(row->words, row->wordCount, sizeof(unsigned short), file);
                            } else {
                                row->words = 0;
                            }
                        }
                    } else {
                        *slot = 0;
                    }
                }
            }
        }
        fclose(file);
    }

    if (!loaded)
        RegionGrid_Build();
}
