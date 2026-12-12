// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xbf130, 0xbf3ba) (650 bytes).
// Provisional Igievnt.c top-level zone initialization routine (provisional_sub_bf130).
// Original function name, callback names, and unclassified zone fields remain provisional.
#include "game_error.h"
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
extern unsigned int zoneCount;

extern const char g_igiLabelBuildUpgrade[];
extern const char g_igiLabelBuildDeconstruct[];
extern const char g_igiLabelSpecialMorph[];
extern const char g_igiLabelSpecialRevert[];
extern const char g_igiLabelSpecialPhase[];
extern const char g_igiLabelSpecialUnphase[];
extern const char g_igiLabelSpecialSelfDestruct[];
extern const char g_igiLabelSpecialForm[];
extern const char g_igiLabelSpecialWater[];
extern const char g_igiLabelSpecialPack[];
extern const char g_igiLabelSpecialExit[];
extern const char g_igiEvntUninitZonesFile[];
extern const char g_igiEvntUninitZonesError[];

void __fastcall IgiZone_Init(int, int, unsigned short, unsigned short,
                             unsigned short, unsigned short, unsigned short, void *);
void __fastcall IgiEvnt_InitMenuButton(int, void *, const char *, int,
                                       unsigned short, unsigned short, unsigned short);

void __fastcall IgiEvnt_InitMainZones(void);
void __fastcall IgiEvnt_InitCommZones(void);
void __fastcall IgiEvnt_InitMenuZones(void);
void __fastcall IgiEvnt_InitOrderZones(void);
void __fastcall IgiEvnt_InitTrailZones(void);

void __fastcall IgiEvnt_OnBuildScrollUp(int);
void __fastcall IgiEvnt_OnBuildScrollDown(int);
void __fastcall IgiEvnt_OnBuildListZone(int);
void __fastcall IgiEvnt_OnBuildUpgradeButton(int);
void __fastcall IgiEvnt_OnBuildDeconstructButton(int);

void __fastcall IgiEvnt_OnSpecialMorphButton(int);
void __fastcall IgiEvnt_OnSpecialRevertButton(int);
void __fastcall IgiEvnt_OnSpecialPhaseButton(int);
void __fastcall IgiEvnt_OnSpecialUnphaseButton(int);
void __fastcall IgiEvnt_OnSpecialSelfDestructButton(int);
void __fastcall IgiEvnt_OnSpecialFormButton(int);
void __fastcall IgiEvnt_OnSpecialWaterButton(int);
void __fastcall IgiEvnt_OnSpecialPackButton(int);
void __fastcall IgiEvnt_OnSpecialExitButton(int);
}

extern "C" void __fastcall IgiEvnt_InitZones(void)
{
    IgiEvnt_InitMainZones();

    // Build panel scroll buttons and item list (zones 0x28, 0x29, 0x2c)
    IgiZone_Init(0x28, 0, 0x1c4, 0x13f, 0x1d9, 0x154, 2, (void *)IgiEvnt_OnBuildScrollUp);
    zones[0x28].u.btn.state = 0;
    zones[0x28].u.btn.selector = 3;
    zones[0x28].u.btn.active = 1;

    IgiZone_Init(0x29, 0, 0x1da, 0x13f, 0x1ef, 0x154, 2, (void *)IgiEvnt_OnBuildScrollDown);
    zones[0x29].u.btn.state = 0;
    zones[0x29].u.btn.selector = 3;
    zones[0x29].u.btn.active = 1;

    IgiZone_Init(0x2c, 5, 0x1c0, 0x40, 0x27f, 0x139, 2, (void *)IgiEvnt_OnBuildListZone);
    zones[0x2c].u.listValue = 0;

    // Build panel upgrade and deconstruct buttons (zones 0x2b, 0x2a)
    IgiEvnt_InitMenuButton(0x2b, (void *)IgiEvnt_OnBuildUpgradeButton,
                           DR_STR(g_igiLabelBuildUpgrade, "IGI_BUUPGR"), 0, 0x1f0, 0x13e, 2);
    IgiEvnt_InitMenuButton(0x2a, (void *)IgiEvnt_OnBuildDeconstructButton,
                           DR_STR(g_igiLabelBuildDeconstruct, "IGI_BUDECO"), 0, 0x238, 0x13e, 2);

    // Remaining panel zone initializers
    IgiEvnt_InitCommZones();
    IgiEvnt_InitMenuZones();
    IgiEvnt_InitOrderZones();
    IgiEvnt_InitTrailZones();

    // Special-action panel buttons (zones 0x59..0x61)
    IgiEvnt_InitMenuButton(0x59, (void *)IgiEvnt_OnSpecialMorphButton,
                           DR_STR(g_igiLabelSpecialMorph, "IGI_SPMORP"), 0, 0x1e2, 0x64, 0x100);
    IgiEvnt_InitMenuButton(0x5a, (void *)IgiEvnt_OnSpecialRevertButton,
                           DR_STR(g_igiLabelSpecialRevert, "IGI_SPREVE"), 0, 0x22f, 0x64, 0x100);
    IgiEvnt_InitMenuButton(0x5c, (void *)IgiEvnt_OnSpecialPhaseButton,
                           DR_STR(g_igiLabelSpecialPhase, "IGI_SPPHAS"), 0, 0x1e2, 0x7d, 0x100);
    IgiEvnt_InitMenuButton(0x5d, (void *)IgiEvnt_OnSpecialUnphaseButton,
                           DR_STR(g_igiLabelSpecialUnphase, "IGI_SPUNPH"), 0, 0x22f, 0x7d, 0x100);
    IgiEvnt_InitMenuButton(0x5b, (void *)IgiEvnt_OnSpecialSelfDestructButton,
                           DR_STR(g_igiLabelSpecialSelfDestruct, "IGI_SPSELF"), 1, 0x1f8, 0x96, 0x100);
    IgiEvnt_InitMenuButton(0x5e, (void *)IgiEvnt_OnSpecialFormButton,
                           DR_STR(g_igiLabelSpecialForm, "IGI_SPFORM"), 1, 0x1f8, 0xaf, 0x100);
    IgiEvnt_InitMenuButton(0x5f, (void *)IgiEvnt_OnSpecialWaterButton,
                           DR_STR(g_igiLabelSpecialWater, "IGI_SPWATE"), 1, 0x1f8, 0xfa, 0x100);
    IgiEvnt_InitMenuButton(0x60, (void *)IgiEvnt_OnSpecialPackButton,
                           DR_STR(g_igiLabelSpecialPack, "IGI_SPPACK"), 1, 0x1f8, 0x113, 0x100);
    IgiEvnt_InitMenuButton(0x61, (void *)IgiEvnt_OnSpecialExitButton,
                           DR_STR(g_igiLabelSpecialExit, "IGI_SPEXIT"), 1, 0x1f8, 0x12c, 0x100);

    if (zoneCount < 97) {
        g_errorFile = DR_STR(g_igiEvntUninitZonesFile, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
        g_errorLine = 10498;
        Game_Error(4, DR_STR(g_igiEvntUninitZonesError, "Some zones were not initialised (%d, %d)"),
                   zoneCount, 97);
    }
}
