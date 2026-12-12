#include "dr_types.h"
#include <stdio.h>
#include "game_report.h"

extern "C" {

// Provisional view of headerSettings (RVA 0x20c220, 952 bytes).
// Offsets verified against GOG 2.1.0.46 DKREIGN.EXE RVA 0x1856c0:
//   +0x1c (0x20c23c): missionWon (int)
//   +0x2c (0x20c24c): side (int; 0xde or 0xdd)
//   +0x78 (0x20c298): 8 entries of 0x68 bytes each (total 0x340, ending at +0x3b8 = 952)
struct ShellSideStats {
    int pad00[2];
    int waterCollected;     // +0x08 (entry 0 at 0x20c2a0)
    int taelonCollected;    // +0x0c (entry 0 at 0x20c2a4)
    int unitsCreated;       // +0x10 (entry 0 at 0x20c2a8)
    int buildingsCreated;   // +0x14 (entry 0 at 0x20c2ac)
    int unitsLost;          // +0x18 (entry 0 at 0x20c2b0)
    int buildingsLost;      // +0x1c (entry 0 at 0x20c2b4)
    int unitsDestroyed;     // +0x20 (entry 0 at 0x20c2b8)
    int buildingsDestroyed; // +0x24 (entry 0 at 0x20c2bc)
    int pad28[16];          // +0x28 .. +0x67
};

struct ShellHeaderSettings {
    unsigned char pad00[0x1c];
    int missionWon;         // +0x1c (0x20c23c)
    unsigned char pad20[0x0c];
    int side;               // +0x2c (0x20c24c)
    unsigned char pad30[0x48];
    ShellSideStats stats[8];// +0x78 (0x20c298 .. 0x20c5d7)
};

// Bound globals
extern ShellHeaderSettings headerSettings;  // RVA 0x20c220 (_headerSettings)
extern char g_briefingText[];               // RVA 0x311668 (_g_briefingText)
extern int g_singleByteText;                // RVA 0x32bfe0 (_g_singleByteText)
extern int g_hasExpansionCd;                // RVA 0x34d6f8 (_g_hasExpansionCd)
extern char g_scenarioBaseName[];           // RVA 0x34e718 (_g_scenarioBaseName)

// Unbound globals (recorded in missing_bindings for integration parent)
extern int data_20bfd4;                     // RVA 0x20bfd4
extern char *g_shellTextCursor;                   // RVA 0x20c210 (current ping-pong text buffer)
extern void *data_310fd4;                   // RVA 0x310fd4 (summary list box handle)
extern char g_shellTextBufferA[];                  // RVA 0x312a18 (ping-pong text buffer A)
extern char g_shellTextBufferB[];                  // RVA 0x312dc0 (ping-pong text buffer B)

// Retail string literals (recorded in missing_bindings for integration parent)
extern const char data_20e868[] = "bx_lnch";
extern const char data_20e870[] = "SS_CONTINUE";
extern const char data_20e87c[] = "SS_REPLAY";
extern const char data_20e888[] = "bs_lnch";
extern const char data_20e890[] = "SS_CONTINUE";
extern const char data_20e89c[] = "SS_REPLAY";
extern const char data_20e8a8[] = "D:\\Dev\\Projects\\DarkReign\\Shell\\shell.c";
extern const char data_20e8d0[] = "Unknown SIDE";
extern const char data_20e8e0[] = "SS_STAT_WATER_COLLECTED";
extern const char data_20e8f8[] = "SS_STAT_TAELON_COLLECTED";
extern const char data_20e914[] = "SS_STAT_UNITS_CREATED";
extern const char data_20e92c[] = "SS_STAT_UNITS_LOST";
extern const char data_20e940[] = "SS_STAT_UNITS_DESTROYED";
extern const char data_20e958[] = "SS_STAT_BUILDINGS_CREATED";
extern const char data_20e974[] = "SS_STAT_BUILDINGS_LOST";
extern const char data_20e98c[] = "SS_STAT_BUILDINGS_DESTROYED";

// Bound callees
int __fastcall provisional_sub_40dd0(const char *key, char *out, int maxLen, int flags); // RVA 0x040dd0
void __fastcall Shell_ReadBriefing(const char *name);                                      // RVA 0x178fd0

// Unbound callees (recorded in missing_bindings for integration parent)
int __fastcall Shell_BaseWindowProc(void *window, unsigned int msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x179540
void __fastcall Shell_CreateGraphicButton(void *parent, int x, int y, int w, int h, int id, const char *text, const char *anim, int animX, int animY); // RVA 0x17a050
void *__fastcall RedWin_CreateControl(unsigned int classTag, void *parent, int style, int x, int y, int w, int h, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x18ae70
void __fastcall Shell_PopulateTextBox(const char *text, void *sbox, int flags, int maxWidth); // RVA 0x183240
const char *__fastcall Shell_WrapBriefingLine(char *outLine, const char *text, int flags, int maxWidth, int maxLen); // RVA 0x179170
int __fastcall Redwin_SendMessage(void *window, unsigned int msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x188f80

static inline char *Shell_LookupText(const char *key) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA) ? g_shellTextBufferB : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(key, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

static inline const char *Shell_FindBriefingSection(const char *text, char sectionTag) {
    unsigned char ch;
    for (;;) {
        ch = (unsigned char)*text++;
        if (!g_singleByteText) {
            if (ch > 0x7f && (ch < 0xa0 || ch > 0xdf)) {
                text++;
            }
        }
        if (ch == '\\') {
            ch = (unsigned char)*text++;
            if ((char)ch == sectionTag) {
                return text;
            }
        }
        if (ch == 0) {
            return 0;
        }
    }
}

static inline void Shell_PopulateBriefingBox(void *sbox, int wrapWidth) {
    char lineBuf[256];
    char sectionTag = (char)(((headerSettings.missionWon != 0) ? 2 : 3) + '0');

    if (!g_singleByteText && !g_hasExpansionCd) {
        Shell_ReadBriefing(g_scenarioBaseName);
        const char *section = Shell_FindBriefingSection(g_briefingText, sectionTag);
        if (!section) {
            section = g_briefingText;
        }
        Shell_PopulateTextBox(section, sbox, 0, wrapWidth);
    } else {
        Shell_ReadBriefing(g_scenarioBaseName);
        const char *section = Shell_FindBriefingSection(g_briefingText, sectionTag);
        if (!section) {
            section = g_briefingText;
        }
        if (section) {
            for (;;) {
                lineBuf[0] = '\0';
                section = Shell_WrapBriefingLine(lineBuf, section, 0, wrapWidth, 255);
                if (!section) {
                    break;
                }
                if (lineBuf[0] == '\x01') {
                    break;
                }
                Redwin_SendMessage(sbox, 0x60, (dr_iptr)lineBuf, 0, 0, 0);
            }
        }
    }
}

int __fastcall provisional_shell_c_routine_at_0x1856c0(void *window, unsigned int msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4) {
    char statBuf[256];

    if ((msg & 0xffff) != 1) {
        return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
    }

    if (headerSettings.side == 0xde) {
        Shell_CreateGraphicButton(window, 250, 405, 160, 60, 17, Shell_LookupText(data_20e870), data_20e868, 250, 410);
        char *replayText = Shell_LookupText(data_20e87c);
        void *btn = RedWin_CreateControl(0x4254544e, window, 0, 25, 416, 81, 40, 5, 0, 0, 0);
        if (btn) {
            RedWin_CreateControl(0x54455854, btn, 0xa3, 0, 0, 81, 40, (dr_iptr)replayText, 15, 16, 17);
        }
        void *sbox = RedWin_CreateControl(0x53424f58, window, 0, 25, 20, 275, 340, 0, 0, 0, 0);
        data_310fd4 = sbox;
        Shell_PopulateBriefingBox(sbox, 255);
    } else if (headerSettings.side == 0xdd) {
        Shell_CreateGraphicButton(window, 145, 348, 105, 75, 17, Shell_LookupText(data_20e890), data_20e888, 138, 350);
        char *replayText = Shell_LookupText(data_20e89c);
        void *btn = RedWin_CreateControl(0x4254544e, window, 0, 10, 400, 80, 65, 5, 0, 0, 0);
        if (btn) {
            RedWin_CreateControl(0x54455854, btn, 0xa3, 0, 0, 80, 65, (dr_iptr)replayText, 15, 16, 17);
        }
        void *sbox = RedWin_CreateControl(0x53424f58, window, 0, 350, 150, 255, 295, 0, 0, 0, 0);
        data_310fd4 = sbox;
        Shell_PopulateBriefingBox(sbox, 235);
    } else {
        g_reportFile = data_20e8a8;
        g_reportLine = 5570;
        Game_Report(1, data_20e8d0);
    }

    if (headerSettings.missionWon != 0) {
        data_20bfd4 = 1;
    }

    if (g_singleByteText != 0) {
        int totalWater = 0;
        int totalTaelon = 0;
        int totalUnitsCreated = 0;
        int totalUnitsLost = 0;
        int totalUnitsDestroyed = 0;
        int totalBuildingsCreated = 0;
        int totalBuildingsLost = 0;
        int totalBuildingsDestroyed = 0;

        for (int i = 1; i < 8; i++) {
            totalWater += headerSettings.stats[i].waterCollected;
            totalTaelon += headerSettings.stats[i].taelonCollected;
            totalUnitsCreated += headerSettings.stats[i].unitsCreated;
            totalUnitsLost += headerSettings.stats[i].unitsLost;
            totalUnitsDestroyed += headerSettings.stats[i].unitsDestroyed;
            totalBuildingsCreated += headerSettings.stats[i].buildingsCreated;
            totalBuildingsLost += headerSettings.stats[i].buildingsLost;
            totalBuildingsDestroyed += headerSettings.stats[i].buildingsDestroyed;
        }

        sprintf(statBuf, Shell_LookupText(data_20e8e0), headerSettings.stats[0].waterCollected, totalWater);
        Redwin_SendMessage(data_310fd4, 0x60, (dr_iptr)statBuf, 0, 0, 0);

        sprintf(statBuf, Shell_LookupText(data_20e8f8), headerSettings.stats[0].taelonCollected, totalTaelon);
        Redwin_SendMessage(data_310fd4, 0x60, (dr_iptr)statBuf, 0, 0, 0);

        sprintf(statBuf, Shell_LookupText(data_20e914), headerSettings.stats[0].unitsCreated, totalUnitsCreated);
        Redwin_SendMessage(data_310fd4, 0x60, (dr_iptr)statBuf, 0, 0, 0);

        sprintf(statBuf, Shell_LookupText(data_20e92c), headerSettings.stats[0].unitsLost, totalUnitsLost);
        Redwin_SendMessage(data_310fd4, 0x60, (dr_iptr)statBuf, 0, 0, 0);

        sprintf(statBuf, Shell_LookupText(data_20e940), headerSettings.stats[0].unitsDestroyed, totalUnitsDestroyed);
        Redwin_SendMessage(data_310fd4, 0x60, (dr_iptr)statBuf, 0, 0, 0);

        sprintf(statBuf, Shell_LookupText(data_20e958), headerSettings.stats[0].buildingsCreated, totalBuildingsCreated);
        Redwin_SendMessage(data_310fd4, 0x60, (dr_iptr)statBuf, 0, 0, 0);

        sprintf(statBuf, Shell_LookupText(data_20e974), headerSettings.stats[0].buildingsLost, totalBuildingsLost);
        Redwin_SendMessage(data_310fd4, 0x60, (dr_iptr)statBuf, 0, 0, 0);

        sprintf(statBuf, Shell_LookupText(data_20e98c), headerSettings.stats[0].buildingsDestroyed, totalBuildingsDestroyed);
        Redwin_SendMessage(data_310fd4, 0x60, (dr_iptr)statBuf, 0, 0, 0);
    }

    return 0;
}

} // extern "C"
