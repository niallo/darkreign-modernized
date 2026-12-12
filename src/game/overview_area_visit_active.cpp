// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0xcb3f0, 0xcb41b) (43 bytes).
// Queue symbol: @OverviewArea_VisitActive@4.
// Walks the doubly-linked OverviewArea list headed at RVA 0x1fa914, caching
// area->next before invoking callback(area) for each node with active != 0.

struct OverviewArea {
    OverviewArea *prev;        // +0x00
    OverviewArea *next;        // +0x04
    unsigned char unknown_08[0x23]; // +0x08..+0x2a (deferred/unlink flags at +0x29/+0x2a)

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_43_0[16];
#endif
    unsigned char active;      // +0x2b
};

typedef void (__fastcall *OverviewAreaCallback)(OverviewArea *area);

extern "C" {
extern OverviewArea *g_overviewAreaListHead; // RVA 0x1fa914 (unbound)
}

extern "C" void __fastcall OverviewArea_VisitActive(OverviewAreaCallback callback) {
    if (callback != 0) {
        OverviewArea *area = g_overviewAreaListHead;
        while (area != 0) {
            OverviewArea *next = area->next;
            if (area->active) {
                callback(area);
            }
            area = next;
        }
    }
}
