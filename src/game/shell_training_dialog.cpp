#include "state_views.h"
#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1814a0, 0x181a2c) (1420 bytes;
// switch jump table at [0x181a2c, 0x181aac)).
// Queue symbol: @Shell_TrainingDialogProc@24.
// Semantic name: Shell_TrainingDialogProc.

#include "retail_strings.h"

struct ShellTrainingWindow {
#ifdef DR_PORT_LP64
    unsigned char pad00[0x88];
#else
    unsigned char pad00[0x60];
#endif
    int nextScreen;
};

extern "C" {
// RVA 0x40dd0 (@TextTable_Lookup@16)
int __fastcall provisional_sub_40dd0(const char *key, char *outBuffer, int maxLength, int flags);

// RVA 0x178fd0 (@Shell_ReadBriefing@4)
void __fastcall Shell_ReadBriefing(const char *scenarioBaseName);

// RVA 0x179170 (legacy @provisional_sub_179170@20)
char *__fastcall provisional_sub_179170(
    char *outLine, char *src, int fontIndex, int maxWidth, int maxLength);

// RVA 0x179540 (@Shell_BaseWindowProc@24)
int __fastcall Shell_BaseWindowProc(
    void *window, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x179940 (@Shell_SelectMission@8)
void __fastcall Shell_SelectMission(int missionIndex, int side);

// RVA 0x179cb0 (@Redwin_CreateGraphicButton@40)
void *__fastcall Redwin_CreateGraphicButton(
    void *parent,
    int x,
    int y,
    int width,
    int height,
    int controlId,
    const char *labelText,
    const char *iconName,
    int textX,
    int textY);

// RVA 0x17a1c0 (@Shell_CreateNavigationButtons@20)
void __fastcall Shell_CreateNavigationButtons(
    void *parentWindow,
    const char *topLabelKey,
    const char *bottomLabelKey,
    const char *leftLabelKey,
    const char *rightLabelKey);

// RVA 0x183240 (@Shell_PopulateTextBox@16)
void __fastcall Shell_PopulateTextBox(
    const char *text, void *textBox, int fontIndex, int maxWidth);

// RVA 0x188f80 (@Redwin_SendMessage@24)
int __fastcall Redwin_SendMessage(
    void *control, unsigned long msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

// RVA 0x18ae70 (@RedWin_CreateControl@44)
void *__fastcall RedWin_CreateControl(
    unsigned int classTag, void *parent, int style,
    int x, int y, int w, int h,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);

extern char *g_shellTextCursor;          // RVA 0x20c210
extern int headerSettings;               // RVA 0x20c220
extern int g_shellTrainingBaseMission;   // RVA 0x20c770
extern void *g_shellTrainingButtons[2];  // RVA 0x30ffc8 (0x30ffc8, 0x30ffcc)
extern void *g_shellTrainingTextBox;     // RVA 0x3107f0
extern char g_briefingText[];            // RVA 0x311668
extern char g_shellTextBufferA[];        // RVA 0x312a18
extern char g_shellTextBufferB[];        // RVA 0x312dc0
extern int g_singleByteText;             // RVA 0x32bfe0
extern int g_hasExpansionCd;             // RVA 0x34d6f8
extern char g_scenarioBaseName[];        // RVA 0x34e718

extern const char g_strBasicTrainingIcon1[];      // RVA 0x20e1e4 ("t_one")
extern const char g_strSsBasicTraining1[];        // RVA 0x20e1ec ("SS_BASIC_TRAINING_1")
extern const char g_strBasicTrainingIcon2[];      // RVA 0x20e200 ("t_two")
extern const char g_strSsBasicTraining2[];        // RVA 0x20e208 ("SS_BASIC_TRAINING_2")
extern const char g_strAdvancedTrainingIcon1[];   // RVA 0x20e21c ("t_one")
extern const char g_strSsAdvancedTraining1[];     // RVA 0x20e224 ("SS_ADVANCED_TRAINING_1")
extern const char g_strAdvancedTrainingIcon2[];   // RVA 0x20e23c ("t_two")
extern const char g_strSsAdvancedTraining2[];     // RVA 0x20e244 ("SS_ADVANCED_TRAINING_2")
extern const char g_strSsTrainingArchive[];       // RVA 0x20e25c ("SS_ARCHIVE")
extern const char g_strSsTrainingOptions[];       // RVA 0x20e268 ("SS_OPTIONS")
extern const char g_strSsTrainingMainInterface[]; // RVA 0x20e274 ("SS_MAIN_INTERFACE")
extern const char g_strSsTrainingLaunch[];        // RVA 0x20e288 ("SS_LAUNCH")
}

static inline char *Shell_LookupTrainingText(const char *labelKey) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(labelKey, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

static inline char *Shell_FindTrainingBriefingSection(int sectionIndex) {
    unsigned char target = static_cast<unsigned char>(sectionIndex + '0');
    char *cursor = g_briefingText;
    unsigned char ch;

    do {
        ch = static_cast<unsigned char>(*cursor++);
        if (!g_singleByteText && ch > 0x7f && (ch < 0xa0 || ch > 0xdf)) {
            ++cursor;
        }
        if (ch == '\\') {
            ch = static_cast<unsigned char>(*cursor++);
            if (ch == target) {
                return cursor;
            }
        }
    } while (ch != 0);

    return 0;
}

static inline void Shell_LoadTrainingBriefing(void *textBox) {
    if (!g_singleByteText && !g_hasExpansionCd) {
        Shell_ReadBriefing(g_scenarioBaseName);
        char *text = Shell_FindTrainingBriefingSection(0);
        if (!text) {
            text = g_briefingText;
        }
        Shell_PopulateTextBox(text, textBox, 0, 0x172);
    } else {
        Shell_ReadBriefing(g_scenarioBaseName);
        char *cursor = Shell_FindTrainingBriefingSection(0);
        if (!cursor) {
            cursor = g_briefingText;
        }
        if (cursor) {
            char lineBuf[256];
            for (;;) {
                lineBuf[0] = '\0';
                cursor = provisional_sub_179170(lineBuf, cursor, 0, 0x172, 255);
                if (!cursor || lineBuf[0] == 1) {
                    break;
                }
                Redwin_SendMessage(textBox, 0x60, (dr_iptr)lineBuf, 0, 0, 0);
            }
        }
    }
}

extern "C" int __fastcall Shell_TrainingDialogProc(
    ShellTrainingWindow *window,
    unsigned long msg,
    dr_iptr p1,
    dr_iptr p2,
    dr_iptr p3,
    dr_iptr p4) {
    switch (msg & 0xffffu) {
    case 1: {
        if (headerSettings == 0x1d) {
            g_shellTrainingBaseMission = 0xc8;
            if (g_shellMissionIndex < 0xc8 || g_shellMissionIndex > 0xc9) {
                Shell_SelectMission(0xc8, -1);
            }
            char *label1 = Shell_LookupTrainingText(
                DR_STR(g_strSsBasicTraining1, "SS_BASIC_TRAINING_1"));
            g_shellTrainingButtons[0] = Redwin_CreateGraphicButton(
                window,
                0x6e,
                0x5f,
                0xd2,
                0x37,
                0xc8,
                label1,
                DR_STR(g_strBasicTrainingIcon1, "t_one"),
                0x69,
                0x5f);
            char *label2 = Shell_LookupTrainingText(
                DR_STR(g_strSsBasicTraining2, "SS_BASIC_TRAINING_2"));
            g_shellTrainingButtons[1] = Redwin_CreateGraphicButton(
                window,
                0x145,
                0x5f,
                0xd2,
                0x37,
                0xc9,
                label2,
                DR_STR(g_strBasicTrainingIcon2, "t_two"),
                0x142,
                0x5f);
        } else {
            g_shellTrainingBaseMission = 0xca;
            if (g_shellMissionIndex < 0xca || g_shellMissionIndex > 0xcb) {
                Shell_SelectMission(0xca, -1);
            }
            char *label1 = Shell_LookupTrainingText(
                DR_STR(g_strSsAdvancedTraining1, "SS_ADVANCED_TRAINING_1"));
            g_shellTrainingButtons[0] = Redwin_CreateGraphicButton(
                window,
                0x6e,
                0x5f,
                0xd2,
                0x37,
                0xca,
                label1,
                DR_STR(g_strAdvancedTrainingIcon1, "t_one"),
                0x69,
                0x5f);
            char *label2 = Shell_LookupTrainingText(
                DR_STR(g_strSsAdvancedTraining2, "SS_ADVANCED_TRAINING_2"));
            g_shellTrainingButtons[1] = Redwin_CreateGraphicButton(
                window,
                0x145,
                0x5f,
                0xd2,
                0x37,
                0xcb,
                label2,
                DR_STR(g_strAdvancedTrainingIcon2, "t_two"),
                0x142,
                0x5f);
        }

        Redwin_SendMessage(
            g_shellTrainingButtons[g_shellMissionIndex - g_shellTrainingBaseMission],
            0x70,
            0,
            3,
            3,
            4);

        g_shellTrainingTextBox = RedWin_CreateControl(
            0x53424f58, window, 0, 0x78, 0x9e, 0x18e, 0xf0, 0, 0, 0, 0);
        Shell_LoadTrainingBriefing(g_shellTrainingTextBox);

        Shell_CreateNavigationButtons(
            window,
            DR_STR(g_strSsTrainingLaunch, "SS_LAUNCH"),
            DR_STR(g_strSsTrainingMainInterface, "SS_MAIN_INTERFACE"),
            DR_STR(g_strSsTrainingOptions, "SS_OPTIONS"),
            DR_STR(g_strSsTrainingArchive, "SS_ARCHIVE"));
        return 0;
    }

    case 0x30:
        switch (p1) {
        case 0x64:
            window->nextScreen = 0x1f;
            return 0;
        case 0x65:
            window->nextScreen = 0x19;
            return 0;
        case 0x66:
            window->nextScreen = 0x1a;
            return 0;
        case 0x67:
            window->nextScreen = 0x1b;
            return 0;
        case 0xc8:
        case 0xc9:
        case 0xca:
        case 0xcb:
            Redwin_SendMessage(g_shellTrainingButtons[0], 0x70, 0, 2, 3, 4);
            Redwin_SendMessage(g_shellTrainingButtons[1], 0x70, 0, 2, 3, 4);
            Redwin_SendMessage(
                g_shellTrainingButtons[p1 - g_shellTrainingBaseMission],
                0x70,
                0,
                3,
                3,
                4);
            Shell_SelectMission(p1, -1);
            Redwin_SendMessage(g_shellTrainingTextBox, 0x61, 0, 0, 0, 0);
            Shell_LoadTrainingBriefing(g_shellTrainingTextBox);
            return 0;
        }
        break;
    }

    return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
}
