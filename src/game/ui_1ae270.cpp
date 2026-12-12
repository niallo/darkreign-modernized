// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1ae270, 0x1ae305) (149 bytes primary body;
// full VC4.2 /GX compiler section [0x1ae270, 0x1ae317) = 167 bytes including EH unwind funclet).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Queue provenance: provisional_sub_1ae270 (lane DRAIN-436e6a4c-1ae270).
// Semantic identity: TiScrollBar::TiScrollBar(
//   const char *, void *, const UiBounds &, int, int *, int *, int *, int)
// (Tactic Interface themed IncrementPanel / scrollbar-slider subclass; primary vtable 0x1b2c80,
// secondary bounds vtable 0x1b2c78, Draw override at 0x1ae320; constructed for PlasmaGrain,
// ChatSelectMapListVS, ActiveNetGameListVS, etc.).

extern "C" {
extern const void *g_tiScrollBarBoundsVtable[]; // RVA 0x1b2c78 (unbound .rdata)
extern const void *g_tiScrollBarVtable[];       // RVA 0x1b2c80 (unbound .rdata)
}

struct UiBounds {
    const void **vtable; // +0x00
    int x;               // +0x04
    int y;               // +0x08
    int width;           // +0x0c
    int height;          // +0x10
};

struct IncrementPanel {
    const void **primaryVtable;     // +0x00
    unsigned char linkFields[0x0c]; // +0x04..+0x0f
    const void **boundsVtable;      // +0x10
    int x;                          // +0x14
    int y;                          // +0x18
    int width;                      // +0x1c
    int height;                     // +0x20
    unsigned char panelFields[0x60];// +0x24..+0x83

    IncrementPanel(
        const char *name,
        void *callback,
        const UiBounds &bounds,
        int orientation,
        int *rangeStart,
        int *rangeLimit,
        int *pageSpan,
        int savedValue,
        void *incrementButton,
        void *decrementButton); // RVA 0x1a25c0 (unbound)
    ~IncrementPanel();          // RVA 0xf78d0 (unbound, EH unwind target at 0x1ae312)
};

class TiScrollBar : public IncrementPanel {
public:
    TiScrollBar(
        const char *name,
        void *callback,
        const UiBounds &bounds,
        int orientation,
        int *rangeStart,
        int *rangeLimit,
        int *pageSpan,
        int savedValue);
};

TiScrollBar::TiScrollBar(
    const char *name,
    void *callback,
    const UiBounds &bounds,
    int orientation,
    int *rangeStart,
    int *rangeLimit,
    int *pageSpan,
    int savedValue)
    : IncrementPanel(
          name,
          callback,
          bounds,
          orientation,
          rangeStart,
          rangeLimit,
          pageSpan,
          savedValue,
          0,
          0) {
    boundsVtable = g_tiScrollBarBoundsVtable;
    primaryVtable = g_tiScrollBarVtable;
    x = bounds.x;
    y = bounds.y;
    width = bounds.width;
    height = bounds.height;
}
