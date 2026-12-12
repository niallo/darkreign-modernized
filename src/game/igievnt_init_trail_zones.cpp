// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xbee20, 0xbefd2) (434 bytes).
// Provisional Igievnt.c trails-panel zone initialization routine (provisional_sub_bee20).
// Original function name, callback names, and unclassified zone fields remain provisional.
#include "retail_strings.h"

struct ZoneButtonData {
    int state;
    int selector;
    char name[32];
    int active;
};

struct ZoneView {
    int id;
    int secondId;
    int type;
    unsigned char unknown0c[24];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_36_0[12];
    union {
        int listValue;
        ZoneButtonData btn;
        unsigned char raw[88];
    } u;
#else
    union {
        int listValue;
        ZoneButtonData btn;
        unsigned char raw[80];
    } u;
#endif
};

extern "C" {
extern ZoneView zones[98];
extern const char *g_igiDefaultTrailName;
extern char g_igiTrailNameBuf[];

extern char g_igiLabelTrailMove[];
extern char g_igiLabelTrailDeleteAll[];
extern char g_igiLabelTrailDeleteOne[];
extern char g_igiLabelTrailExecute[];
extern char g_igiLabelTrailDeselect[];
extern char g_igiLabelTrailGlobal[];

void __fastcall IgiZone_Init(int, int, unsigned short, unsigned short,
                             unsigned short, unsigned short, unsigned short, void *);
void __fastcall IgiEvnt_InitMenuButton(int, void *, const char *, int,
                                       unsigned short, unsigned short, unsigned short);
void __fastcall IgiEvnt_InitEditBox(int, void *, unsigned short, unsigned short,
                                    unsigned short, unsigned short, unsigned short, unsigned short,
                                    char *, int, const char *, unsigned short, int, unsigned short);

void __fastcall IgiEvnt_OnTrailsTabLeft(int);
void __fastcall IgiEvnt_OnTrailsTabRight(int);
void __fastcall IgiEvnt_OnTrailMoveButton(int);
void __fastcall IgiEvnt_OnTrailDeleteAllButton(int);
void __fastcall IgiEvnt_OnTrailDeleteOneButton(int);
void __fastcall IgiEvnt_OnTrailExecuteButton(int);
void __fastcall IgiEvnt_OnTrailDeselectButton(int);
void __fastcall IgiEvnt_OnTrailGlobalButton(int);
void __fastcall IgiEvnt_OnTrailListZone(int);
void __fastcall IgiEvnt_OnTrailModeZone(int);
void __fastcall IgiEvnt_OnTrailNameEdit(int);
}

extern "C" void __fastcall IgiEvnt_InitTrailZones(void)
{
    // Trails panel top mode/tab zones (zones 0x39..0x3a)
    IgiZone_Init(0x39, 5, 0x1c0, 0x40, 0x21f, 0x5f, 0x30, (void *)IgiEvnt_OnTrailsTabLeft);
    zones[0x39].u.listValue = 0;

    IgiZone_Init(0x3a, 5, 0x220, 0x40, 0x27f, 0x5f, 0x30, (void *)IgiEvnt_OnTrailsTabRight);
    zones[0x3a].u.listValue = 0;

    // Trail command buttons (zones 0x3b..0x3e, 0x43, 0x40)
    IgiEvnt_InitMenuButton(0x3b, (void *)IgiEvnt_OnTrailMoveButton,
                           DR_STR(g_igiLabelTrailMove, "IGI_TRMOVE"), 1, 0x1f6, 0x64, 0x30);
    IgiEvnt_InitMenuButton(0x3c, (void *)IgiEvnt_OnTrailDeleteAllButton,
                           DR_STR(g_igiLabelTrailDeleteAll, "IGI_TRDELA"), 0, 0x1de, 0x7d, 0x30);
    IgiEvnt_InitMenuButton(0x3d, (void *)IgiEvnt_OnTrailDeleteOneButton,
                           DR_STR(g_igiLabelTrailDeleteOne, "IGI_TRDELO"), 0, 0x22f, 0x7d, 0x30);
    IgiEvnt_InitMenuButton(0x3e, (void *)IgiEvnt_OnTrailExecuteButton,
                           DR_STR(g_igiLabelTrailExecute, "IGI_TREXEC"), 1, 0x1f6, 0x96, 0x30);
    IgiEvnt_InitMenuButton(0x43, (void *)IgiEvnt_OnTrailDeselectButton,
                           DR_STR(g_igiLabelTrailDeselect, "IGI_TRDESE"), 0, 0x1d4, 0x118, 0x20);
    IgiEvnt_InitMenuButton(0x40, (void *)IgiEvnt_OnTrailGlobalButton,
                           DR_STR(g_igiLabelTrailGlobal, "IGI_TRGLOB"), 0, 0x1d4, 0x131, 0x20);

    // Trail list and mode zones (zones 0x42, 0x3f)
    IgiZone_Init(0x42, 5, 0x22b, 0x101, 0x27a, 0x14e, 0x20, (void *)IgiEvnt_OnTrailListZone);
    zones[0x42].u.listValue = 0;

    IgiZone_Init(0x3f, 5, 0x1fc, 0xcd, 0x242, 0xe2, 0x20, (void *)IgiEvnt_OnTrailModeZone);
    zones[0x3f].u.listValue = 0;

    // Trail name edit box (zone 0x41)
    IgiEvnt_InitEditBox(0x41, (void *)IgiEvnt_OnTrailNameEdit, 0x1d4, 0x102, 0x50, 0x11, 2, 2,
                        g_igiTrailNameBuf, 0xff, g_igiDefaultTrailName, 0xffff, 1, 0x20);
}
