// GOG 2.1.0.46 DKREIGN.EXE: RVA [0xcb310, 0xcb358) (72 bytes).
// Queue symbol: provisional_sub_cb310 (Build.c).
// Unlinks an OverviewArea node from g_overviewAreaListHead, releases its resources,
// and pushes it onto g_overviewAreaFreeList.

struct OverviewArea {
    OverviewArea *prev;
    OverviewArea *next;
};

extern "C" {
void __fastcall provisional_sub_1e180(OverviewArea *area); // RVA 0x1e180

extern OverviewArea *g_overviewAreaListHead; // RVA 0x1fa914
extern OverviewArea *g_overviewAreaFreeList; // RVA 0x1fa918
}

extern "C" void __fastcall OverviewArea_Free(OverviewArea *area)
{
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
    area->next = g_overviewAreaFreeList;
    if (g_overviewAreaFreeList != 0) {
        g_overviewAreaFreeList->prev = area;
    }
    g_overviewAreaFreeList = area;
}
