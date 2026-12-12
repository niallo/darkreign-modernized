// GOG 2.1.0.46 DKREIGN.EXE: RVA [0xcb420, 0xcb476) (86 bytes).
// Symbol: @RemoveRegistration@4 (Build.c).
// Removes a building's OverviewArea registration. If the area is still pending
// addition (pendingAdd != 0), marks pendingRemove = 1 and returns; otherwise
// unlinks it from g_overviewAreaListHead, removes it from the mapgrid via
// provisional_sub_1e180 (0x1e180), and pushes it onto g_overviewAreaFreeList.

#include "building_full.h"

extern "C" {
void __fastcall provisional_sub_1e180(OverviewArea *area); // RVA 0x1e180

extern OverviewArea *g_overviewAreaListHead; // RVA 0x1fa914
extern OverviewArea *g_overviewAreaFreeList; // RVA 0x1fa918
}

extern "C" void __fastcall RemoveRegistration(OverviewArea *area)
{
    if (area->pendingAdd != 0) {
        area->pendingRemove = 1;
        return;
    }

    if (area->prev != 0) {
        area->prev->next = area->next;
    } else {
        g_overviewAreaListHead = area->next;
    }

    if (area->next != 0) {
        area->next->prev = area->prev;
    }

    provisional_sub_1e180(area);

    area->prev = 0;
    OverviewArea *freeHead = g_overviewAreaFreeList;
    area->next = freeHead;
    if (freeHead != 0) {
        freeHead->prev = area;
    }
    g_overviewAreaFreeList = area;
}
