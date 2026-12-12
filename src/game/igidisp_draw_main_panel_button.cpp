#include "dr_types.h"
// Reconstruction of GOG 2.1.0.46 DKREIGN.EXE RVA [0x2c9c0, 0x2cb38) (376 bytes).
// Queue symbol: provisional_sub_2c9c0 -> semantic name: Igidisp_DrawMainPanelButton.
// Source unit evidence: Igidisp.c (lines 626, 627, 2882).
// Compiler profile: vc42-squad.

#include "graph_blit.h"
#include "retail_strings.h"

struct IgiStdBtnZoneRecord {
    int id;
    int state;
    int type;
    unsigned short lx;
    unsigned short ly;
    unsigned short rx;
    unsigned short ry;
    unsigned short value;
    unsigned char dirty;
    unsigned char visible;
    unsigned long argument;
    IgiStdBtnZoneRecord *nextActive;
    IgiStdBtnZoneRecord *prevActive;
    int btnState;
    unsigned char btnSize;
    unsigned char pad29[3];
    char label[32];
    int enabled;
#ifdef DR_PORT_LP64
    unsigned char reserved50[44];
#else
    unsigned char reserved50[36];
#endif
};

DR_I386_SIZE_CHECK(IgiStdBtnZoneSizeCheck, sizeof(IgiStdBtnZoneRecord) == 116);

extern "C" {
/* Bound globals (config/bindings.json) */
extern const char *g_reportFile;                       // RVA 0x327608
extern int g_reportLine;                               // RVA 0x32772c
extern GraphBitmap g_igiInterfaceBitmaps[29];          // RVA 0x33f4b0
extern IgiStdBtnZoneRecord zones[98];                  // RVA 0x343dac
extern int g_igiMouseButtons;                          // RVA 0x346f60
extern int g_igiActiveZone;                            // RVA 0x346f7c

/* Proposed semantic string bindings (externally bound .data strings) */
extern const char proposed_range626[];          // RVA 0x1d0ac0: "zd>=0 && zd<ZD_MAXIMUM"
extern const char proposed_file626[];          // RVA 0x1d0ad8: "D:\\Dev\\Projects\\DarkReign\\Igidisp.c"
extern const char proposed_type627[];           // RVA 0x1d0afc: "igi_nfo.zone.data[zd].type == ZT_STDBTN"
extern const char proposed_file627[];           // RVA 0x1d0b24: "D:\\Dev\\Projects\\DarkReign\\Igidisp.c"
extern const char retail_source_path_001d1224[];               // RVA 0x1d1224: "D:\\Dev\\Projects\\DarkReign\\Igidisp.c"
extern const char g_igiUnknownZoneFmt[];               // RVA 0x1d1248: "Unknown zone [%d]"

/* Bound/claimed callees */
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
void __cdecl Game_Report(int level, const char *fmt, ...);                      // RVA 0x61c90
}

static inline int IgiDisp_GetStdBtnDisplayState(int zd) {
    if (!(zd >= 0 && zd < 98)) {
        DR_ASSERT_FILE_AT(
            626,
            proposed_file626,
            "D:\\Dev\\Projects\\DarkReign\\Igidisp.c",
            proposed_range626,
            "zd>=0 && zd<ZD_MAXIMUM");
    }
    if (!(zones[zd].type == 0)) {
        DR_ASSERT_FILE_AT(
            627,
            proposed_file627,
            "D:\\Dev\\Projects\\DarkReign\\Igidisp.c",
            proposed_type627,
            "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (!zones[zd].enabled) {
        return 3;
    }
    if (zones[zd].btnState != 1) {
        if (zd == g_igiActiveZone) {
            return (g_igiMouseButtons & 1) ? 2 : 1;
        }
        return 0;
    }
    return 2;
}

extern "C" void __fastcall Igidisp_DrawMainPanelButton(int zd) {
    unsigned short srcX;
    unsigned short srcY;

    if (!zones[zd].dirty) {
        return;
    }

    switch (zd) {
    case 30:
        srcX = 0;
        srcY = 0;
        break;
    case 31:
        srcX = 0;
        srcY = 1;
        break;
    case 32:
        srcX = 1;
        srcY = 1;
        break;
    case 33:
        srcY = 0;
        srcX = 1;
        break;
    case 34:
        srcY = 0;
        srcX = 2;
        break;
    case 35:
        srcX = 2;
        srcY = 1;
        break;
    default:
        g_reportFile = DR_STR(retail_source_path_001d1224, "D:\\Dev\\Projects\\DarkReign\\Igidisp.c");
        g_reportLine = 2882;
        Game_Report(1, DR_STR(g_igiUnknownZoneFmt, "Unknown zone [%d]"), zd);
        return;
    }

    srcY <<= 5;
    srcX <<= 6;
    srcX = (unsigned short)(srcX + IgiDisp_GetStdBtnDisplayState(zd) * 192);

    Graph_BlitBitmap(
        Graph_GetDrawBitmap(),
        0,
        0,
        zones[zd].lx,
        zones[zd].ly,
        &g_igiInterfaceBitmaps[3],
        srcX,
        srcY,
        64,
        32);

    zones[zd].dirty = 0;
}
