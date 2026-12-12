// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xbffe0, 0xc035e) (894 bytes).
// Entry symbol: @IgiEvnt_CreateListBoxes@0.
// Source file: D:\Dev\Projects\DarkReign\Igievnt.c.
// Initializes IGI cheat hashes, main/comm/menu/order/trail/build/special UI zones,
// verifies zoneCount >= 0x61, initializes list boxes, sets MFD mode, logs debug mode
// warning if enabled, resets all 10 IGI unit groups, and repopulates groups from all units.

#include "igizone.h"
#include "retail_strings.h"

#define UNITS_IGIGROUPS 10

struct IgiUnitList {
    void *head;
    void *tail;
    int count;
};

struct IgiUnit {
    unsigned char pad00[4];
    unsigned long id;                // +0x04
    unsigned char pad08[8];
    unsigned char teamIndex;         // +0x10
    unsigned char pad11[0x2cb];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_0[80];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_1[40];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_2[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_3[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_4[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_5[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_6[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_7[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_732_8[8];
#endif
    unsigned char igiGroupFlags[10]; // +0x2dc
};

struct UnitTeamIterator {
    unsigned char opaque[0x40];
};

extern "C" {

// Retail .data strings
extern const char g_igiLabelBuildUpgrade[];          // RVA 0x1fa0c4 ("IGI_BUUPGR")
extern const char g_igiLabelBuildDeconstruct[];      // RVA 0x1fa0d0 ("IGI_BUDECO")
extern const char g_igiLabelSpecialMorph[];          // RVA 0x1fa24c ("IGI_SPMORP")
extern const char g_igiLabelSpecialRevert[];         // RVA 0x1fa258 ("IGI_SPREVE")
extern const char g_igiLabelSpecialPhase[];          // RVA 0x1fa264 ("IGI_SPPHAS")
extern const char g_igiLabelSpecialUnphase[];        // RVA 0x1fa270 ("IGI_SPUNPH")
extern const char g_igiLabelSpecialSelfDestruct[];   // RVA 0x1fa27c ("IGI_SPSELF")
extern const char g_igiLabelSpecialForm[];           // RVA 0x1fa288 ("IGI_SPFORM")
extern const char g_igiLabelSpecialWater[];          // RVA 0x1fa294 ("IGI_SPWATE")
extern const char g_igiLabelSpecialPack[];           // RVA 0x1fa2a0 ("IGI_SPPACK")
extern const char g_igiLabelSpecialExit[];           // RVA 0x1fa2ac ("IGI_SPEXIT")
extern const char g_igiEvntUninitZonesFile[];        // RVA 0x1fa2b8
extern const char g_igiEvntUninitZonesError[];       // RVA 0x1fa2dc
extern const char g_igiLogDebugModeOn[];             // RVA 0x1f8be4
extern const char g_igiLogDebugModeWarning[];        // RVA 0x1f8bf8
extern const char g_igiLogDebugModeActivision[];     // RVA 0x1f8c38
extern const char g_igiEvntReportFileLine1223[];     // RVA 0x1f8c74
extern const char g_igiReportDebugNafbt[];           // RVA 0x1f8c98
extern const char g_igiAssertCondAddGroupUnit[];     // RVA 0x1f871c ("u")
extern const char retail_source_path_001f8720[];     // RVA 0x1f8720
extern const char g_igiAssertCondAddGroupNonNeg[];   // RVA 0x1f8744 ("group >= 0")
extern const char retail_source_path_001f8750[];     // RVA 0x1f8750
extern const char g_igiAssertCondAddGroupMax[];      // RVA 0x1f8774 ("group < UNITS_IGIGROUPS")
extern const char retail_source_path_001f878c[];     // RVA 0x1f878c

// Retail .data globals
extern unsigned int zoneCount;                       // RVA 0x346a1c
extern const char *g_errorFile;                      // RVA 0x318ac4
extern int g_errorLine;                              // RVA 0x318ac8
extern const char *g_reportFile;                     // RVA 0x327608
extern int g_reportLine;                             // RVA 0x32772c
extern unsigned char igidisp_debugFlags_347914;      // RVA 0x347914
extern IgiUnitList g_igiUnitGroups[UNITS_IGIGROUPS]; // RVA 0x343d08

// Callees
void __fastcall Igi_InitCheatHashes(void);           // RVA 0xbfea0
void __fastcall IgiEvnt_InitMainZones(void);         // RVA 0xbde70
void __fastcall IgiEvnt_InitButton(int zoneId, void *callback,
    unsigned short x, unsigned short y, unsigned short width,
    unsigned short height, unsigned short value);    // RVA 0xbdb20
void __fastcall IgiEvnt_InitMenuButton(int zoneId, void *callback,
    const char *label, int style, unsigned short x, unsigned short y,
    unsigned short value);                           // RVA 0xbda60
void __fastcall IgiEvnt_InitCommZones(void);         // RVA 0xbe510
void __fastcall IgiEvnt_InitMenuZones(void);         // RVA 0xbe710
void __fastcall IgiEvnt_InitOrderZones(void);        // RVA 0xbec20
void __fastcall IgiEvnt_InitTrailZones(void);        // RVA 0xbee20
void __fastcall IgiEvnt_InitListBoxes(void);         // RVA 0xbf3c0
void __fastcall IgiEvnt_SetMfdMode(int mode);        // RVA 0xae2f0
void __cdecl Game_Error(int code, const char *fmt, ...); // RVA 0x809b0
void __cdecl Debug_Log(const char *msg);             // RVA 0x5490
void __cdecl Game_Report(int level, const char *msg); // RVA 0x61c90
void __fastcall UnitList_Reset(IgiUnitList *list);   // RVA 0x540d0
void __fastcall UnitTeamIterator_StartAll(UnitTeamIterator *iter); // RVA 0x6b570
IgiUnit *__fastcall UnitTeamIterator_Next(UnitTeamIterator *iter); // RVA 0x6b6f0
void __fastcall Game_Assert(int line, const char *file, const char *cond); // RVA 0x28740
void __fastcall provisional_ListInsert(IgiUnitList *list, IgiUnit *u,
    unsigned long id, int teamIndex);                // RVA 0x53c10

// Callbacks
void __fastcall IgiEvnt_OnBuildScrollUp(int);            // RVA 0xb5540
void __fastcall IgiEvnt_OnBuildScrollDown(int);          // RVA 0xb5580
void __fastcall IgiEvnt_OnBuildListZone(int);            // RVA 0xb55c0
void __fastcall IgiEvnt_OnBuildUpgradeButton(int);       // RVA 0xb6c90
void __fastcall IgiEvnt_OnBuildDeconstructButton(int);   // RVA 0xb6950
void __fastcall IgiEvnt_OnSpecialMorphButton(int);       // RVA 0xbaba0
void __fastcall IgiEvnt_OnSpecialRevertButton(int);      // RVA 0xbac10
void __fastcall IgiEvnt_OnSpecialPhaseButton(int);       // RVA 0xbad10
void __fastcall IgiEvnt_OnSpecialUnphaseButton(int);     // RVA 0xbad90
void __fastcall IgiEvnt_OnSpecialSelfDestructButton(int);// RVA 0xbac90
void __fastcall IgiEvnt_OnSpecialFormButton(int);        // RVA 0xbae10
void __fastcall IgiEvnt_OnSpecialWaterButton(int);       // RVA 0xbae80
void __fastcall IgiEvnt_OnSpecialPackButton(int);        // RVA 0xbaef0
void __fastcall IgiEvnt_OnSpecialExitButton(int);        // RVA 0xbb060

} // extern "C"

extern "C" void __fastcall IgiEvnt_CreateListBoxes(void)
{
    UnitTeamIterator iter;
    IgiUnit *u;
    int group;

    Igi_InitCheatHashes();
    IgiEvnt_InitMainZones();

    IgiEvnt_InitButton(0x28, (void *)IgiEvnt_OnBuildScrollUp, 0x1c4, 0x13f, 0x16, 0x16, 2);
    IgiEvnt_InitButton(0x29, (void *)IgiEvnt_OnBuildScrollDown, 0x1da, 0x13f, 0x16, 0x16, 2);
    IgiZone_Init(0x2c, 5, 0x1c0, 0x40, 0x27f, 0x139, 2, (unsigned long)IgiEvnt_OnBuildListZone);
    zones[0x2c].listBox = 0;

    IgiEvnt_InitMenuButton(0x2b, (void *)IgiEvnt_OnBuildUpgradeButton,
        DR_STR(g_igiLabelBuildUpgrade, "IGI_BUUPGR"), 0, 0x1f0, 0x13e, 2);
    IgiEvnt_InitMenuButton(0x2a, (void *)IgiEvnt_OnBuildDeconstructButton,
        DR_STR(g_igiLabelBuildDeconstruct, "IGI_BUDECO"), 0, 0x238, 0x13e, 2);

    IgiEvnt_InitCommZones();
    IgiEvnt_InitMenuZones();
    IgiEvnt_InitOrderZones();
    IgiEvnt_InitTrailZones();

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

    if (zoneCount < 0x61) {
        g_errorFile = DR_STR(g_igiEvntUninitZonesFile, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
        g_errorLine = 0x2902;
        Game_Error(4, DR_STR(g_igiEvntUninitZonesError, "Some zones were not initialised (%d, %d)"),
            zoneCount, 0x61);
    }

    IgiEvnt_InitListBoxes();
    IgiEvnt_SetMfdMode(1);

    if (igidisp_debugFlags_347914 & 1) {
        igidisp_debugFlags_347914 |= 1;
        Debug_Log(DR_STR(g_igiLogDebugModeOn, "Debug mode is on"));
        Debug_Log(DR_STR(g_igiLogDebugModeWarning, "Game processing may now be incorrect - no bug reports please"));
        Debug_Log(DR_STR(g_igiLogDebugModeActivision, "YOU SHOULDN'T BE DOING THIS UNLESS YOU WORK AT ACTIVISION!"));
        g_reportFile = DR_STR(g_igiEvntReportFileLine1223, "D:\\Dev\\Projects\\DarkReign\\Igievnt.c");
        g_reportLine = 0x4c7;
        Game_Report(1, DR_STR(g_igiReportDebugNafbt, "NAFBT on linear input device"));
    }

    for (group = 0; group < UNITS_IGIGROUPS; ++group) {
        UnitList_Reset(&g_igiUnitGroups[group]);
    }

    UnitTeamIterator_StartAll(&iter);
    while ((u = UnitTeamIterator_Next(&iter)) != 0) {
        for (group = 0; group < UNITS_IGIGROUPS; ++group) {
            if (u->igiGroupFlags[group]) {
                if (!u) {
                    DR_ASSERT_AT(465, retail_source_path_001f8720,
                        g_igiAssertCondAddGroupUnit, "u");
                }
                if (group < 0) {
                    DR_ASSERT_AT(466, retail_source_path_001f8750,
                        g_igiAssertCondAddGroupNonNeg, "group >= 0");
                }
                if (group >= UNITS_IGIGROUPS) {
                    DR_ASSERT_AT(467, retail_source_path_001f878c,
                        g_igiAssertCondAddGroupMax, "group < UNITS_IGIGROUPS");
                }
                provisional_ListInsert(&g_igiUnitGroups[group], u, u->id, u->teamIndex);
                u->igiGroupFlags[group] = 1;
            }
        }
    }
}
