// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0xcb360, 0xcb3e2) (130 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Existing binding / queue symbol: @Build_UpdateMiniBuildingVisibility@4.
//
// Checks whether an OverviewArea's tile rectangle [x, x+width] x [y, y+height]
// is visible to g_viewTeam via Fog_IsTileRectVisible. If visible and marked for
// deferred removal (pendingRemoval != 0 at +0x2a), unlinks the node from
// g_overviewAreaListHead, removes it from the mapgrid via Mapgrid_RemoveOverviewArea,
// and pushes it onto g_overviewAreaFreeList. Otherwise updates active (+0x2b) and
// hidden (+0x29) flags.

struct OverviewArea {
    OverviewArea *prev;           // +0x00
    OverviewArea *next;           // +0x04
    unsigned char unknown08[0x10];// +0x08..+0x17

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_24_0[16];
#endif
    int x;                        // +0x18
    int y;                        // +0x1c
    int width;                    // +0x20
    int height;                   // +0x24
    unsigned char unknown28;      // +0x28
    unsigned char hidden;         // +0x29
    unsigned char pendingRemoval; // +0x2a
    unsigned char active;         // +0x2b
};

extern "C" {
extern int g_viewTeam;                       // RVA 0x34d664
OverviewArea *g_overviewAreaListHead = {}; // RVA 0x1fa914
OverviewArea *g_overviewAreaFreeList = {}; // RVA 0x1fa918

int __fastcall Fog_IsTileRectVisible(int x0, int y0, int x1, int y1, int team);
void __fastcall provisional_sub_1e180(OverviewArea *area);
}

extern "C" void __fastcall Build_UpdateMiniBuildingVisibility(OverviewArea *area) {
    if (Fog_IsTileRectVisible(area->x, area->y, area->x + area->width, area->y + area->height, g_viewTeam)) {
        if (area->pendingRemoval) {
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
        } else {
            area->active = 1;
            area->hidden = 0;
        }
    } else {
        area->hidden = 1;
    }
}
