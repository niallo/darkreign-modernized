#include "state_views.h"
#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x17eea0, 0x17f6b2) (2066 bytes;
// switch jump table at [0x17f6b4, 0x17f6d8) and index table at [0x17f6d8, 0x17f751)).
// Queue symbol: @Shell_MissionsDialogProc@24.
// Semantic name: Shell_MissionsDialogProc.

#include <stdio.h>
#include "retail_strings.h"

struct ShellMissionsWindow {
#ifdef DR_PORT_LP64
    unsigned char pad00[0x88];
#else
    unsigned char pad00[0x60];
#endif
    int nextScreen;
};

struct ShellMissionRingSlotPos {
    int x;
    int y;
};

extern "C" {
// RVA 0x3f730 (@Path_JoinParts@24)
void __fastcall Path_JoinParts(
    char *outPath,
    const char *baseDir,
    const char *subDir,
    const char *subSubDir,
    const char *fileName,
    const char *ext);

// RVA 0x40dd0 (@TextTable_Lookup@16)
int __fastcall provisional_sub_40dd0(const char *key, char *outBuffer, int maxLength, int flags);

// RVA 0x179540 (@Shell_BaseWindowProc@24)
int __fastcall Shell_BaseWindowProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x179940 (@Shell_SelectMission@8)
void __fastcall Shell_SelectMission(int missionIndex, int sideId);

// RVA 0x179d80 (@Redwin_CreateTwoLineGraphicButton@44)
void *__fastcall Redwin_CreateTwoLineGraphicButton(
    void *parentWindow,
    int x, int y, int w, int h,
    int buttonId,
    const char *line1,
    const char *line2,
    const char *artName,
    int artX, int artY);

// RVA 0x179f70 (@Shell_CreateGraphicButton@44)
void *__fastcall Shell_CreateGraphicButton(
    void *parentWindow,
    int x, int y, int w, int h,
    int buttonId,
    const char *label,
    const char *artName,
    int artX, int artY,
    int frameCount);

// RVA 0x17a1c0 (@Shell_CreateNavigationButtons@20)
void __fastcall Shell_CreateNavigationButtons(
    void *parentWindow,
    const char *topLabelKey,
    const char *bottomLabelKey,
    const char *leftLabelKey,
    const char *rightLabelKey);

// RVA 0x17ec10 (@Shell_UpdateMissionRingSlot@20)
void __fastcall Shell_UpdateMissionRingSlot(
    void *slotControl,
    int ringIndex,
    int slotOffset,
    void *freedomLogoButton,
    void *imperiumLogoButton);

// RVA 0x188f80 (@Redwin_SendMessage@24)
int __fastcall Redwin_SendMessage(
    void *control, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x18ae70 (@RedWin_CreateControl@44)
void *__fastcall RedWin_CreateControl(
    unsigned int classTag, void *parent, int style,
    int x, int y, int w, int h,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x18b6f0 (@RedSmk_CreateAnimControl@40)
void *__fastcall RedSmk_CreateAnimControl(
    void *parent, int flags, int x, int y,
    int w, int h, const char *path,
    int p1, int p2, int p3);

// Existing bound globals
extern int data_20c170;                 // RVA 0x20c170 (_data_20c170)
extern int data_20c178;                 // RVA 0x20c178 (_data_20c178)
extern int data_20c17c;                 // RVA 0x20c17c (_data_20c17c)
extern int data_20c180;                 // RVA 0x20c180 (_data_20c180)
extern int data_20c184;                 // RVA 0x20c184 (_data_20c184)
extern int data_20c188;                 // RVA 0x20c188 (_data_20c188)
extern int data_20c18c;                 // RVA 0x20c18c (_data_20c18c)
extern int data_20c190;                 // RVA 0x20c190 (_data_20c190)
extern int data_20c194;                 // RVA 0x20c194 (_data_20c194)
extern int data_20c198;                 // RVA 0x20c198 (_data_20c198)
extern int data_20c19c;                 // RVA 0x20c19c (_data_20c19c)
extern char g_gameDirectory[];              // RVA 0x34d9d6 (_data_34d9d6)

// Proposed new data bindings
ShellMissionRingSlotPos g_shellMissionRingSlotPos[12] = {
    {0, 0}, // center
    {354, 185},
    {383, 215},
    {393, 258},
    {381, 299},
    {349, 327},
    {307, 339},
    {267, 325},
    {238, 295},
    {228, 252},
    {240, 211},
    {272, 181}
};
static const auto *g_shellMissionRingArtPos = g_shellMissionRingSlotPos + 1;
extern void *g_shellMissionTitleControl;                    // RVA 0x30fbd0
extern void *g_shellMissionRingButtons[12];                 // RVA 0x310040
extern void *g_shellFreedomLogoButton;                      // RVA 0x310e68
extern void *g_shellDebriefingArrowButton;                  // RVA 0x310fe4
extern void *g_shellImperiumLogoButton;                     // RVA 0x312f68

// Proposed string literal bindings
extern const char g_strShellSmkExt[];                // RVA 0x20d47c (".smk")
extern const char g_strShellEmptyPath[];             // RVA 0x20d484 ("")
extern const char g_strShellDirName[];               // RVA 0x20d488 ("shell")
extern const char g_strSsBasicTraining[];            // RVA 0x20dd58 ("SS_BASIC_TRAINING")
extern const char g_strSsBasicTrainingLine2[];       // RVA 0x20dd6c ("SS_BASIC_TRAINING_LINE2")
extern const char g_strMissionBasicArt[];            // RVA 0x20dd84 ("m_basic")
extern const char g_strSsAdvancedTraining[];         // RVA 0x20dd8c ("SS_ADVANCED_TRAINING")
extern const char g_strSsAdvancedTrainingLine2[];    // RVA 0x20dda4 ("SS_ADVANCED_TRAINING_LINE2")
extern const char g_strMissionAdvArt[];              // RVA 0x20ddc0 ("m_adv")
extern const char g_strMissionFreedomLogoArt[];      // RVA 0x20ddc8 ("m_flogo2")
extern const char g_strMissionImperiumLogoArt[];     // RVA 0x20ddd4 ("m_ilogo2")
extern const char g_strMissionNum1[];                // RVA 0x20dde0 ("1")
extern const char g_strMissionStateArt2[];           // RVA 0x20dde4 ("m_state")
extern const char g_strMissionNum2[];                // RVA 0x20ddec ("2")
extern const char g_strMissionStateArt3[];           // RVA 0x20ddf0 ("m_state")
extern const char g_strMissionNum3[];                // RVA 0x20ddf8 ("3")
extern const char g_strMissionStateArt4[];           // RVA 0x20ddfc ("m_state")
extern const char g_strMissionNum4[];                // RVA 0x20de04 ("4")
extern const char g_strMissionStateArt5[];           // RVA 0x20de08 ("m_state")
extern const char g_strMissionNum5[];                // RVA 0x20de10 ("5")
extern const char g_strMissionStateArt6[];           // RVA 0x20de14 ("m_state")
extern const char g_strMissionNum6[];                // RVA 0x20de1c ("6")
extern const char g_strMissionStateArt7[];           // RVA 0x20de20 ("m_state")
extern const char g_strMissionNum7[];                // RVA 0x20de28 ("7")
extern const char g_strMissionStateArt8[];           // RVA 0x20de2c ("m_state")
extern const char g_strMissionNum8[];                // RVA 0x20de34 ("8")
extern const char g_strMissionStateArt9[];           // RVA 0x20de38 ("m_state")
extern const char g_strMissionNum9[];                // RVA 0x20de40 ("9")
extern const char g_strMissionStateArt10[];          // RVA 0x20de44 ("m_state")
extern const char g_strMissionNum10[];               // RVA 0x20de4c ("10")
extern const char g_strMissionStateArt11[];          // RVA 0x20de50 ("m_state")
extern const char g_strMissionNum11[];               // RVA 0x20de58 ("11")
extern const char g_strMissionStateArt12[];          // RVA 0x20de5c ("m_state")
extern const char g_strMissionNum12[];               // RVA 0x20de64 ("12")
extern const char g_strMissionDownArrowArt[];        // RVA 0x20de68 ("dn_arrw")
extern const char g_strMissionNavArchive1[];         // RVA 0x20de70 ("SS_ARCHIVE")
extern const char g_strMissionNavOptions1[];         // RVA 0x20de7c ("SS_OPTIONS")
extern const char g_strMissionNavDebriefing[];       // RVA 0x20de88 ("SS_DEBRIEFING")
extern const char g_strMissionNavMission1[];         // RVA 0x20de98 ("SS_MISSION")
extern const char g_strMissionNavArchive2[];         // RVA 0x20dea4 ("SS_ARCHIVE")
extern const char g_strMissionNavOptions2[];         // RVA 0x20deb0 ("SS_OPTIONS")
extern const char g_strMissionNavMission2[];         // RVA 0x20debc ("SS_MISSION")
extern const char g_strMissionCheatLabel[];          // RVA 0x20dec8 ("CHEAT")
extern const char g_strMissionRingFormat[];          // RVA 0x20ded0 ("m_ring%02d")
extern const char g_strMissionTogranAnim[];          // RVA 0x20dedc ("m_togran")
extern const char g_strMissionEmptyLabel[];          // RVA 0x20dee8 ("")
}

extern "C" int __fastcall Shell_MissionsDialogProc(
    ShellMissionsWindow *window,
    unsigned long msg,
    dr_iptr p1,
    dr_iptr p2,
    dr_iptr p3,
    dr_iptr p4) {
    char ringFileName[32];
    char smkPath[256];
    char line1Text[256];
    char line2Text[256];

    switch (msg & 0xffffu) {
    case 1: {
        provisional_sub_40dd0(DR_STR(g_strSsBasicTraining, "SS_BASIC_TRAINING"), line1Text, 255, 1);
        provisional_sub_40dd0(DR_STR(g_strSsBasicTrainingLine2, "SS_BASIC_TRAINING_LINE2"), line2Text, 255, 1);
        Redwin_CreateTwoLineGraphicButton(
            window,
            data_20c188,
            data_20c18c,
            data_20c190,
            data_20c194,
            0x1d,
            line1Text,
            line2Text,
            DR_STR(g_strMissionBasicArt, "m_basic"),
            0,
            0x46);

        provisional_sub_40dd0(DR_STR(g_strSsAdvancedTraining, "SS_ADVANCED_TRAINING"), line1Text, 255, 1);
        provisional_sub_40dd0(DR_STR(g_strSsAdvancedTrainingLine2, "SS_ADVANCED_TRAINING_LINE2"), line2Text, 255, 1);
        Redwin_CreateTwoLineGraphicButton(
            window,
            data_20c178,
            data_20c17c,
            data_20c180,
            data_20c184,
            0x1e,
            line1Text,
            line2Text,
            DR_STR(g_strMissionAdvArt, "m_adv"),
            0x1e4,
            0x46);

        Shell_SelectMission(g_shellSelectedMissionId, 0xdb);

        g_shellMissionTitleControl = RedWin_CreateControl(
            0x54455854,
            window,
            0x20,
            0x140,
            0x44,
            0,
            0x1e,
            (dr_iptr)g_shellMissionName,
            6,
            0,
            0);

        g_shellFreedomLogoButton = Shell_CreateGraphicButton(
            window,
            0xeb,
            0x69,
            0x2d,
            0x28,
            0xdb,
            0,
            DR_STR(g_strMissionFreedomLogoArt, "m_flogo2"),
            0xeb,
            0x69,
            2);

        g_shellImperiumLogoButton = Shell_CreateGraphicButton(
            window,
            0x16d,
            0x69,
            0x2d,
            0x28,
            0xdc,
            0,
            DR_STR(g_strMissionImperiumLogoArt, "m_ilogo2"),
            0x16d,
            0x69,
            2);

        void *slot0 = RedWin_CreateControl(
            0x4254544e,
            window,
            0,
            0x136,
            0x86,
            0x14,
            0x14,
            0xcc,
            0,
            0,
            0);
        if (slot0) {
            RedWin_CreateControl(
                0x54455854,
                slot0,
                0xa3,
                0,
                0,
                0x14,
                0x14,
                (dr_iptr)DR_STR(g_strMissionNum1, "1"),
                2,
                3,
                4);
        }
        g_shellMissionRingButtons[0] = slot0;
        Redwin_SendMessage(slot0, 0x70, 0, 7, 7, 7);

        g_shellMissionRingButtons[1] = Shell_CreateGraphicButton(
            window, 0x16b, 0xa3, 0x14, 0x14, 0xcd,
            DR_STR(g_strMissionNum2, "2"),
            DR_STR(g_strMissionStateArt2, "m_state"),
            g_shellMissionRingArtPos[0].x, g_shellMissionRingArtPos[0].y, 4);

        g_shellMissionRingButtons[2] = Shell_CreateGraphicButton(
            window, 0x192, 0xc8, 0x14, 0x14, 0xce,
            DR_STR(g_strMissionNum3, "3"),
            DR_STR(g_strMissionStateArt3, "m_state"),
            g_shellMissionRingArtPos[1].x, g_shellMissionRingArtPos[1].y, 4);

        g_shellMissionRingButtons[3] = Shell_CreateGraphicButton(
            window, 0x19f, 0xfd, 0x14, 0x14, 0xcf,
            DR_STR(g_strMissionNum4, "4"),
            DR_STR(g_strMissionStateArt4, "m_state"),
            g_shellMissionRingArtPos[2].x, g_shellMissionRingArtPos[2].y, 4);

        g_shellMissionRingButtons[4] = Shell_CreateGraphicButton(
            window, 0x192, 0x131, 0x14, 0x14, 0xd0,
            DR_STR(g_strMissionNum5, "5"),
            DR_STR(g_strMissionStateArt5, "m_state"),
            g_shellMissionRingArtPos[3].x, g_shellMissionRingArtPos[3].y, 4);

        g_shellMissionRingButtons[5] = Shell_CreateGraphicButton(
            window, 0x16b, 0x159, 0x14, 0x14, 0xd1,
            DR_STR(g_strMissionNum6, "6"),
            DR_STR(g_strMissionStateArt6, "m_state"),
            g_shellMissionRingArtPos[4].x, g_shellMissionRingArtPos[4].y, 4);

        g_shellMissionRingButtons[6] = Shell_CreateGraphicButton(
            window, 0x136, 0x167, 0x14, 0x14, 0xd2,
            DR_STR(g_strMissionNum7, "7"),
            DR_STR(g_strMissionStateArt7, "m_state"),
            g_shellMissionRingArtPos[5].x, g_shellMissionRingArtPos[5].y, 4);

        g_shellMissionRingButtons[7] = Shell_CreateGraphicButton(
            window, 0x101, 0x159, 0x14, 0x14, 0xd3,
            DR_STR(g_strMissionNum8, "8"),
            DR_STR(g_strMissionStateArt8, "m_state"),
            g_shellMissionRingArtPos[6].x, g_shellMissionRingArtPos[6].y, 4);

        g_shellMissionRingButtons[8] = Shell_CreateGraphicButton(
            window, 0xda, 0x131, 0x14, 0x14, 0xd4,
            DR_STR(g_strMissionNum9, "9"),
            DR_STR(g_strMissionStateArt9, "m_state"),
            g_shellMissionRingArtPos[7].x, g_shellMissionRingArtPos[7].y, 4);

        g_shellMissionRingButtons[9] = Shell_CreateGraphicButton(
            window, 0xcd, 0xfd, 0x14, 0x14, 0xd5,
            DR_STR(g_strMissionNum10, "10"),
            DR_STR(g_strMissionStateArt10, "m_state"),
            g_shellMissionRingArtPos[8].x, g_shellMissionRingArtPos[8].y, 4);

        g_shellMissionRingButtons[10] = Shell_CreateGraphicButton(
            window, 0xda, 0xc8, 0x14, 0x14, 0xd6,
            DR_STR(g_strMissionNum11, "11"),
            DR_STR(g_strMissionStateArt11, "m_state"),
            g_shellMissionRingArtPos[9].x, g_shellMissionRingArtPos[9].y, 4);

        g_shellMissionRingButtons[11] = Shell_CreateGraphicButton(
            window, 0x101, 0xa3, 0x14, 0x14, 0xd7,
            DR_STR(g_strMissionNum12, "12"),
            DR_STR(g_strMissionStateArt12, "m_state"),
            g_shellMissionRingArtPos[10].x, g_shellMissionRingArtPos[10].y, 4);

        if (g_shellLastMissionCode != 0) {
            g_shellDebriefingArrowButton = Shell_CreateGraphicButton(
                window,
                data_20c198,
                data_20c19c,
                0x27,
                0x18,
                0xdf,
                0,
                DR_STR(g_strMissionDownArrowArt, "dn_arrw"),
                data_20c198,
                data_20c19c,
                1);
            Shell_CreateNavigationButtons(
                window,
                DR_STR(g_strMissionNavMission1, "SS_MISSION"),
                DR_STR(g_strMissionNavDebriefing, "SS_DEBRIEFING"),
                DR_STR(g_strMissionNavOptions1, "SS_OPTIONS"),
                DR_STR(g_strMissionNavArchive1, "SS_ARCHIVE"));
        } else {
            Shell_CreateNavigationButtons(
                window,
                DR_STR(g_strMissionNavMission2, "SS_MISSION"),
                0,
                DR_STR(g_strMissionNavOptions2, "SS_OPTIONS"),
                DR_STR(g_strMissionNavArchive2, "SS_ARCHIVE"));
        }

        int slotOffset = g_shellSelectedMissionId - 0xcc;
        for (int i = 0; i < 12; ++i) {
            Shell_UpdateMissionRingSlot(
                g_shellMissionRingButtons[i],
                i,
                slotOffset++,
                g_shellFreedomLogoButton,
                g_shellImperiumLogoButton);
            if (slotOffset >= 12) {
                slotOffset = 0;
            }
        }

        if ((data_20c170 * 3 + 9) / 5 == 0x60) {
            void *cheatBtn = RedWin_CreateControl(
                0x4254544e,
                window,
                0,
                0x1e,
                0x1b8,
                0x28,
                0x28,
                0x6a,
                0,
                0,
                0);
            if (cheatBtn) {
                RedWin_CreateControl(
                    0x54455854,
                    cheatBtn,
                    0xa3,
                    0,
                    0,
                    0x28,
                    0x28,
                    (dr_iptr)DR_STR(g_strMissionCheatLabel, "CHEAT"),
                    2,
                    3,
                    4);
            }
        }

        sprintf(
            ringFileName,
            DR_STR(g_strMissionRingFormat, "m_ring%02d"),
            g_shellMaxUnlockedMissionId - 0xcc);

        if (g_shellMaxUnlockedMissionId == 0xd8) {
            Path_JoinParts(
                smkPath,
                g_gameDirectory,
                DR_STR(g_strShellDirName, "shell"),
                DR_STR(g_strShellEmptyPath, ""),
                ringFileName,
                DR_STR(g_strShellSmkExt, ".smk"));
            RedSmk_CreateAnimControl(window, 0, 0xf8, 0xbe, 0, 0, smkPath, 0, 0, 0);

            Path_JoinParts(
                smkPath,
                g_gameDirectory,
                DR_STR(g_strShellDirName, "shell"),
                DR_STR(g_strShellEmptyPath, ""),
                DR_STR(g_strMissionTogranAnim, "m_togran"),
                DR_STR(g_strShellSmkExt, ".smk"));
            RedSmk_CreateAnimControl(window, 0x180000, 0xf8, 0xbe, 0, 0, smkPath, 0, 0, 0);
        } else {
            Path_JoinParts(
                smkPath,
                g_gameDirectory,
                DR_STR(g_strShellDirName, "shell"),
                DR_STR(g_strShellEmptyPath, ""),
                ringFileName,
                DR_STR(g_strShellSmkExt, ".smk"));
            RedSmk_CreateAnimControl(window, 0x80000, 0xf8, 0xbe, 0, 0, smkPath, 0, 0, 0);
        }

        if (g_shellMaxUnlockedMissionId >= 0xd8) {
            void *togranBtn = RedWin_CreateControl(
                0x4254544e,
                window,
                0,
                0xf8,
                0xbe,
                0x90,
                0x8c,
                0xd8,
                0,
                0,
                0);
            if (togranBtn) {
                RedWin_CreateControl(
                    0x54455854,
                    togranBtn,
                    0xa3,
                    0,
                    0,
                    0x90,
                    0x8c,
                    (dr_iptr)DR_STR(g_strMissionEmptyLabel, ""),
                    2,
                    3,
                    4);
            }
        }
        return 0;
    }

    case 0x30:
        switch (p1) {
        case 0x64:
            window->nextScreen = 0x1c;
            return 0;

        case 0x65:
            window->nextScreen = 0x21;
            return 0;

        case 0x66:
            window->nextScreen = 0x1a;
            return 0;

        case 0x67:
            window->nextScreen = 0x1b;
            return 0;

        case 0x6a:
            g_shellMaxUnlockedMissionId = 0xd8;
            return 0;

        case 0xcc:
        case 0xcd:
        case 0xce:
        case 0xcf:
        case 0xd0:
        case 0xd1:
        case 0xd2:
        case 0xd3:
        case 0xd4:
        case 0xd5:
        case 0xd6:
        case 0xd7: {
            if (g_shellMaxUnlockedMissionId < p1) {
                return 0;
            }
            g_shellSelectedMissionId = p1;
            Shell_SelectMission(p1, -1);
            Redwin_SendMessage(
                g_shellMissionTitleControl,
                0x70,
                (dr_iptr)g_shellMissionName,
                -1,
                -1,
                -1);
            int slotOffset = g_shellSelectedMissionId - 0xcc;
            for (int i = 0; i < 12; ++i) {
                Shell_UpdateMissionRingSlot(
                    g_shellMissionRingButtons[i],
                    i,
                    slotOffset++,
                    g_shellFreedomLogoButton,
                    g_shellImperiumLogoButton);
                if (slotOffset >= 12) {
                    slotOffset = 0;
                }
            }
            return 0;
        }

        case 0xd8:
            Shell_SelectMission(p1, -1);
            window->nextScreen = 0x24;
            return 0;

        case 0xdb:
        case 0xdc:
            Shell_SelectMission(-1, p1);
            window->nextScreen = 0x20;
            return 0;
        }
        break;
    }

    return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
}
