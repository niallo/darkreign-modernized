// Clean-room preservation reconstruction for GOG 2.1.0.46 DKREIGN.EXE
// Decoded SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Target span: [0xcb250, 0xcb304) (180 bytes), symbol: @AddRegistration@4
// Source unit: Build.c (Game_Assert at line 4855, condition "minib")
//
// Allocates or pops an OverviewArea ("minib") node from g_overviewAreaFreeList,
// initializes it with the building's ID, tile coordinates, footprint dimensions,
// team, and initial visibility flags, prepends it to g_overviewAreaListHead,
// inserts it into the mapgrid via Mapgrid_InsertOverviewArea, and returns it.

#include "building_full.h"
#include "retail_strings.h"

extern "C" {

extern OverviewArea *g_overviewAreaListHead;  // RVA 0x1fa914
extern OverviewArea *g_overviewAreaFreeList;  // RVA 0x1fa918

// Externally bound retail .data string symbols (Build.c):
//   0x1fb66c: "minib"
//   0x1fb674: "D:\\Dev\\Projects\\DarkReign\\Build.c"
extern const char g_buildMinibAssertCond[];
extern const char g_buildMinibAssertFile[];

void *__fastcall Game_Allocate(unsigned int size);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_sub_64070(BuildingIdSlot *slot, Building *building);
void __fastcall provisional_insert_1e0d0(OverviewArea *area);  // RVA 0x1e0d0

OverviewArea *__fastcall AddRegistration(Building *building) {
    OverviewArea *minib;

    if (g_overviewAreaFreeList) {
        minib = g_overviewAreaFreeList;
        g_overviewAreaFreeList = minib->next;
        if (g_overviewAreaFreeList) {
            g_overviewAreaFreeList->prev = 0;
        }
    } else {
        minib = (OverviewArea *)Game_Allocate(sizeof(OverviewArea));
        if (!minib) {
            DR_ASSERT_FILE_AT(
                4855,
                g_buildMinibAssertFile,
                "D:\\Dev\\Projects\\DarkReign\\Build.c",
                g_buildMinibAssertCond,
                "minib");
        }
    }

    provisional_sub_64070(&minib->buildingId, building);
    minib->tileX = building->tileX;
    minib->tileY = building->tileY;
    minib->width = building->type->width;
    minib->height = building->type->height;
    minib->team = (unsigned char)building->team;
    minib->pendingAdd = 1;
    minib->pendingRemove = 0;
    minib->active = 0;

    minib->prev = 0;
    minib->next = g_overviewAreaListHead;
    if (minib->next) {
        minib->next->prev = minib;
    }
    g_overviewAreaListHead = minib;
    provisional_insert_1e0d0(minib);

    return minib;
}

}  // extern "C"
