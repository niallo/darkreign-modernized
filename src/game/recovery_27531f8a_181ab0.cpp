#include "dr_types.h"
// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x181ab0, 0x18262c) (2940 bytes;
// includes switch jump tables at [0x1825fc, 0x182614) and [0x182614, 0x182624)).
// Symbol: @Shell_DebriefDialogProc@24 (profile vc42-squad).
//
// Mission debriefing dialog procedure:
//   - msg 0x01: selects the last mission, creates mission title text, faction
//     logo button (Freedom Guard or Imperium), debriefing text scroll box
//     (populated from section \2 on victory or \3 on defeat), statistics table
//     headers, per-side statistics rows for 2 sides, and navigation buttons.
//   - msg 0x30: handles navigation button IDs 0x64..0x67 by setting
//     window->nextScreen and returning 0.
//   - all other messages/IDs: forwarded to Shell_BaseWindowProc.

#include "retail_strings.h"
#include "shell.h"

extern "C" {

struct ShellDebriefSideStats {
    int playerType;         // +0x00
    int faction;            // +0x04 (entry 0 at RVA 0x20c29c)
    int waterCollected;     // +0x08 (entry 0 at RVA 0x20c2a0)
    int taelonCollected;    // +0x0c (entry 0 at RVA 0x20c2a4)
    int unitsCreated;       // +0x10 (entry 0 at RVA 0x20c2a8)
    int buildingsCreated;   // +0x14 (entry 0 at RVA 0x20c2ac)
    int unitsLost;          // +0x18 (entry 0 at RVA 0x20c2b0)
    int buildingsLost;      // +0x1c (entry 0 at RVA 0x20c2b4)
    int unitsDestroyed;     // +0x20 (entry 0 at RVA 0x20c2b8)
    int buildingsDestroyed; // +0x24 (entry 0 at RVA 0x20c2bc)
    char playerName[64];    // +0x28 .. +0x67
};

struct ShellDebriefHeaderSettings {
    unsigned char pad00[0x1c];
    int missionWon;               // +0x1c (RVA 0x20c23c, _g_shellMissionWonFlag)
    unsigned char pad20[0x08];
    int missionIndex;             // +0x28 (RVA 0x20c248, _g_shellMissionIndex)
    unsigned char pad2c[0x04];
    char missionName[0x40];       // +0x30 (RVA 0x20c250, _g_shellMissionName)
    int lastMissionCode;          // +0x70 (RVA 0x20c290, _g_shellLastMissionCode)
    int lastMissionSubCode;       // +0x74 (RVA 0x20c294, _g_shellLastMissionSubCode)
    ShellDebriefSideStats stats[8]; // +0x78 (RVA 0x20c298 .. 0x20c5d7)
};

struct RedwinPixelChunk {
    unsigned char header[0x0c];
    unsigned short width;   // +0x0c
    unsigned short height;  // +0x0e
};

// Existing claimed/bound callees
int __fastcall provisional_sub_40dd0(
    const char *key, char *outBuffer, int maxLength, int flags); // RVA 0x040dd0 (@TextTable_Lookup@16)
void __fastcall Shell_ReadBriefing(const char *scenarioName);    // RVA 0x178fd0 (@Shell_ReadBriefing@4)
const char *__fastcall Shell_WrapBriefingLine(
    char *outLine, const char *text, int flags, int maxWidth, int maxLength); // RVA 0x179170 (@Shell_WrapBriefingLine@20)
void __fastcall Shell_ComputeMaxSideStats(
    int *maxStats, int sideCount);                               // RVA 0x17df60 (@Shell_ComputeMaxSideStats@8)
int __fastcall Redwin_SendMessage(
    void *window, unsigned int msg, dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4); // RVA 0x188f80 (@Redwin_SendMessage@24)
void *__fastcall RedWin_CreateControl(
    unsigned int classTag, void *parent, int style,
    int x, int y, int w, int h,
    dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);                             // RVA 0x18ae70 (@RedWin_CreateControl@44)
void *__fastcall Redwin_LoadResource(
    const char *resourceName, unsigned int extensionTag, int flags); // RVA 0x18c210 (@Redwin_LoadResource@12)
RedwinPixelChunk *__fastcall Redwin_FindChunk(
    void *resourceData, unsigned int chunkTag);                  // RVA 0x18c360 (@Redwin_FindChunk@8)

// Existing bound globals
extern int data_20bfd4;                             // RVA 0x20bfd4 (_data_20bfd4)
extern char *g_shellTextCursor;                     // RVA 0x20c210 (_g_shellTextCursor)
extern ShellDebriefHeaderSettings headerSettings;   // RVA 0x20c220 (_headerSettings)
extern char g_briefingText[];                       // RVA 0x311668 (_g_briefingText)
extern char g_shellTextBufferA[];                   // RVA 0x312a18 (_g_shellTextBufferA)
extern char g_shellTextBufferB[];                   // RVA 0x312dc0 (_g_shellTextBufferB)
extern int g_singleByteText;                        // RVA 0x32bfe0 (_g_singleByteText)
extern int g_hasExpansionCd;                        // RVA 0x34d6f8 (_g_hasExpansionCd)
extern char g_scenarioBaseName[];                   // RVA 0x34e718 (_g_scenarioBaseName)

// Unbound .bss global (proposed binding)
extern void *g_debriefBriefingScrollBox;            // RVA 0x312b48

// Externally bound retail .data strings (RVAs 0x20e294 .. 0x20e3c4; proposed bindings)
extern const char g_strDebriefLogoFg[];             // RVA 0x20e294 "d_logof"
extern const char g_strDebriefLogoImp[];            // RVA 0x20e29c "d_logoi"
extern const char g_strDebriefCollected[];          // RVA 0x20e2a4 "SS_COLLECTED"
extern const char g_strDebriefCreated[];            // RVA 0x20e2b4 "SS_CREATED"
extern const char g_strDebriefLost[];               // RVA 0x20e2c0 "SS_LOST"
extern const char g_strDebriefDestroyed[];          // RVA 0x20e2c8 "SS_DESTROYED"
extern const char g_strDebriefSide[];               // RVA 0x20e2d8 "SS_SIDE"
extern const char g_strDebriefWater[];              // RVA 0x20e2e0 "SS_WATER"
extern const char g_strDebriefTaelon[];             // RVA 0x20e2ec "SS_TAELON"
extern const char g_strDebriefUnitsCreated[];       // RVA 0x20e2f8 "SS_UNITS"
extern const char g_strDebriefBldgsCreated[];       // RVA 0x20e304 "SS_BLDGS"
extern const char g_strDebriefUnitsLost[];          // RVA 0x20e310 "SS_UNITS"
extern const char g_strDebriefBldgsLost[];          // RVA 0x20e31c "SS_BLDGS"
extern const char g_strDebriefUnitsDestroyed[];     // RVA 0x20e328 "SS_UNITS"
extern const char g_strDebriefBldgsDestroyed[];     // RVA 0x20e334 "SS_BLDGS"
extern const char g_strDebriefFreedomGuard[];       // RVA 0x20e340 "SS_FREEDOM_GUARD"
extern const char g_strDebriefImperium[];           // RVA 0x20e354 "SS_IMPERIUM"
extern const char g_strDebriefTogran[];             // RVA 0x20e360 "SS_TOGRAN"
extern const char g_strDebriefCivilian[];           // RVA 0x20e36c "SS_CIVILIAN"
extern const char g_strDebriefXenite[];             // RVA 0x20e378 "SS_XENITE"
extern const char g_strDebriefShadowhand[];         // RVA 0x20e384 "SS_SHADOWHAND"
extern const char g_strDebriefDashDash[];           // RVA 0x20e394 "--"
extern const char g_strDebriefArchive[];            // RVA 0x20e398 "SS_ARCHIVE"
extern const char g_strDebriefOptions[];            // RVA 0x20e3a4 "SS_OPTIONS"
extern const char g_strDebriefReplayMission[];      // RVA 0x20e3b0 "SS_REPLAY_MISSION"
extern const char g_strDebriefMainInterface[];      // RVA 0x20e3c4 "SS_MAIN_INTERFACE"

} // extern "C"

static inline char *Shell_LookupDebriefText(const char *labelKey) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(labelKey, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

static inline const char *Shell_FindDebriefSection(const char *text, char sectionTag) {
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

extern "C" int __fastcall Shell_DebriefDialogProc(
    ShellDialogWindow *window,
    unsigned long msg,
    dr_iptr p1,
    dr_iptr p2,
    dr_iptr p3,
    dr_iptr p4) {
    switch (msg & 0xffff) {
    case 1: {
        Shell_SelectMission(
            headerSettings.lastMissionCode,
            headerSettings.lastMissionSubCode);

        RedWin_CreateControl(
            0x54455854, // 'TEXT'
            window,
            0x20,
            0x140,
            g_singleByteText ? 0x75 : 0x7d,
            0,
            0x1e,
            (dr_iptr)headerSettings.missionName,
            6,
            0,
            0);

        if (headerSettings.stats[0].faction == 0) {
            void *logoBtn = RedWin_CreateControl(
                0x4254544e, // 'BTTN'
                window,
                0,
                0x96,
                0x5f,
                -1,
                -1,
                0,
                0,
                0,
                0);
            if (logoBtn) {
                void *res = Redwin_LoadResource(
                    DR_STR(g_strDebriefLogoFg, "d_logof"), 0x2e464c54, 0);
                Redwin_SendMessage(logoBtn, 0x80, (dr_iptr)res, 0, 0, 0);
                RedwinPixelChunk *pix = Redwin_FindChunk(res, 0x5049584c);
                if (pix) {
                    Redwin_SendMessage(logoBtn, 0x11, (dr_iptr)pix, 0, 0, 0);
                    Redwin_SendMessage(
                        logoBtn, 0x12, 0x96, 0x5f, pix->width, pix->height);
                }
            }
        } else {
            void *logoBtn = RedWin_CreateControl(
                0x4254544e, // 'BTTN'
                window,
                0,
                0x1c7,
                0x5f,
                -1,
                -1,
                0,
                0,
                0,
                0);
            if (logoBtn) {
                void *res = Redwin_LoadResource(
                    DR_STR(g_strDebriefLogoImp, "d_logoi"), 0x2e464c54, 0);
                Redwin_SendMessage(logoBtn, 0x80, (dr_iptr)res, 0, 0, 0);
                RedwinPixelChunk *pix = Redwin_FindChunk(res, 0x5049584c);
                if (pix) {
                    Redwin_SendMessage(logoBtn, 0x11, (dr_iptr)pix, 0, 0, 0);
                    Redwin_SendMessage(
                        logoBtn, 0x12, 0x1c7, 0x5f, pix->width, pix->height);
                }
            }
        }

        void *scrollBox = RedWin_CreateControl(
            0x53424f58, // 'SBOX'
            window,
            0,
            0x79,
            0xa4,
            0x194,
            0x88,
            0,
            0,
            0,
            0);
        g_debriefBriefingScrollBox = scrollBox;

        char sectionTag = (char)(((headerSettings.missionWon != 0) ? 2 : 3) + '0');
        if (!g_singleByteText && !g_hasExpansionCd) {
            Shell_ReadBriefing(g_scenarioBaseName);
            const char *section = Shell_FindDebriefSection(g_briefingText, sectionTag);
            if (!section) {
                section = g_briefingText;
            }
            Shell_PopulateTextBox(section, scrollBox, 0, 0x180);
        } else {
            char lineBuf[256];
            Shell_ReadBriefing(g_scenarioBaseName);
            const char *section = Shell_FindDebriefSection(g_briefingText, sectionTag);
            if (!section) {
                section = g_briefingText;
            }
            if (section) {
                for (;;) {
                    lineBuf[0] = '\0';
                    section = Shell_WrapBriefingLine(lineBuf, section, 0, 0x180, 255);
                    if (!section) {
                        break;
                    }
                    if (lineBuf[0] == '\x01') {
                        break;
                    }
                    Redwin_SendMessage(scrollBox, 0x60, (dr_iptr)lineBuf, 0, 0, 0);
                }
            }
        }

        if (headerSettings.missionWon != 0) {
            data_20bfd4 = 1;
        }

        RedWin_CreateControl(
            0x54455854, window, 0x20, 0x9d, 0x13b, 0x69, 0x14,
            (dr_iptr)Shell_LookupDebriefText(DR_STR(g_strDebriefCollected, "SS_COLLECTED")),
            0, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20, 0x107, 0x13b, 0x69, 0x14,
            (dr_iptr)Shell_LookupDebriefText(DR_STR(g_strDebriefCreated, "SS_CREATED")),
            0, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20, 0x171, 0x13b, 0x69, 0x14,
            (dr_iptr)Shell_LookupDebriefText(DR_STR(g_strDebriefLost, "SS_LOST")),
            0, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20, 0x1db, 0x13b, 0x69, 0x14,
            (dr_iptr)Shell_LookupDebriefText(DR_STR(g_strDebriefDestroyed, "SS_DESTROYED")),
            0, 0, 0);

        RedWin_CreateControl(
            0x54455854, window, 0x20, 0x34, 0x14f, 0x68, 0x14,
            (dr_iptr)Shell_LookupDebriefText(DR_STR(g_strDebriefSide, "SS_SIDE")),
            0, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20, 0x9d, 0x14f, 0x34, 0x14,
            (dr_iptr)Shell_LookupDebriefText(DR_STR(g_strDebriefWater, "SS_WATER")),
            0, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20, 0xd2, 0x14f, 0x34, 0x14,
            (dr_iptr)Shell_LookupDebriefText(DR_STR(g_strDebriefTaelon, "SS_TAELON")),
            0, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20, 0x107, 0x14f, 0x34, 0x14,
            (dr_iptr)Shell_LookupDebriefText(DR_STR(g_strDebriefUnitsCreated, "SS_UNITS")),
            0, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20, 0x13c, 0x14f, 0x34, 0x14,
            (dr_iptr)Shell_LookupDebriefText(DR_STR(g_strDebriefBldgsCreated, "SS_BLDGS")),
            0, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20, 0x171, 0x14f, 0x34, 0x14,
            (dr_iptr)Shell_LookupDebriefText(DR_STR(g_strDebriefUnitsLost, "SS_UNITS")),
            0, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20, 0x1a6, 0x14f, 0x34, 0x14,
            (dr_iptr)Shell_LookupDebriefText(DR_STR(g_strDebriefBldgsLost, "SS_BLDGS")),
            0, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20, 0x1db, 0x14f, 0x34, 0x14,
            (dr_iptr)Shell_LookupDebriefText(DR_STR(g_strDebriefUnitsDestroyed, "SS_UNITS")),
            0, 0, 0);
        RedWin_CreateControl(
            0x54455854, window, 0x20, 0x210, 0x14f, 0x34, 0x14,
            (dr_iptr)Shell_LookupDebriefText(DR_STR(g_strDebriefBldgsDestroyed, "SS_BLDGS")),
            0, 0, 0);

        int maxStats[8];
        Shell_ComputeMaxSideStats(maxStats, 2);

        int rowY = 0x164;
        for (int i = 0; i < 2; i++, rowY += 0x1a) {
            const char *sideLabel;
            switch (headerSettings.stats[i].faction) {
            case 0:
                sideLabel = Shell_LookupDebriefText(
                    DR_STR(g_strDebriefFreedomGuard, "SS_FREEDOM_GUARD"));
                break;
            case 1:
                sideLabel = Shell_LookupDebriefText(
                    DR_STR(g_strDebriefImperium, "SS_IMPERIUM"));
                break;
            case 2:
                sideLabel = Shell_LookupDebriefText(
                    DR_STR(g_strDebriefCivilian, "SS_CIVILIAN"));
                break;
            case 3:
                sideLabel = Shell_LookupDebriefText(
                    DR_STR(g_strDebriefTogran, "SS_TOGRAN"));
                break;
            case 4:
                sideLabel = Shell_LookupDebriefText(
                    DR_STR(g_strDebriefXenite, "SS_XENITE"));
                break;
            case 5:
                sideLabel = Shell_LookupDebriefText(
                    DR_STR(g_strDebriefShadowhand, "SS_SHADOWHAND"));
                break;
            default:
                sideLabel = DR_STR(g_strDebriefDashDash, "--");
                break;
            }

            RedWin_CreateControl(
                0x54455854, window, 0xa0, 0x68, rowY, 0, 0x18,
                (dr_iptr)sideLabel, 0, 0, 0);

            RedWin_CreateControl(
                0x53544154, window, 0, 0x9d, rowY, 0x34, 0x18,
                headerSettings.stats[i].waterCollected, 0, maxStats[0], 0xaa);
            RedWin_CreateControl(
                0x53544154, window, 0, 0xd2, rowY, 0x34, 0x18,
                headerSettings.stats[i].taelonCollected, 0, maxStats[1], 0xaa);
            RedWin_CreateControl(
                0x53544154, window, 0, 0x107, rowY, 0x34, 0x18,
                headerSettings.stats[i].unitsCreated, 0, maxStats[2], 0xaa);
            RedWin_CreateControl(
                0x53544154, window, 0, 0x13c, rowY, 0x34, 0x18,
                headerSettings.stats[i].buildingsCreated, 0, maxStats[3], 0xaa);
            RedWin_CreateControl(
                0x53544154, window, 0, 0x171, rowY, 0x34, 0x18,
                headerSettings.stats[i].unitsLost, 0, maxStats[4], 0xaa);
            RedWin_CreateControl(
                0x53544154, window, 0, 0x1a6, rowY, 0x34, 0x18,
                headerSettings.stats[i].buildingsLost, 0, maxStats[5], 0xaa);
            RedWin_CreateControl(
                0x53544154, window, 0, 0x1db, rowY, 0x34, 0x18,
                headerSettings.stats[i].unitsDestroyed, 0, maxStats[6], 0xaa);
            RedWin_CreateControl(
                0x53544154, window, 0, 0x210, rowY, 0x34, 0x18,
                headerSettings.stats[i].buildingsDestroyed, 0, maxStats[7], 0xaa);
        }

        Shell_CreateNavigationButtons(
            window,
            DR_STR(g_strDebriefMainInterface, "SS_MAIN_INTERFACE"),
            DR_STR(g_strDebriefReplayMission, "SS_REPLAY_MISSION"),
            DR_STR(g_strDebriefOptions, "SS_OPTIONS"),
            DR_STR(g_strDebriefArchive, "SS_ARCHIVE"));
        return 0;
    }

    case 0x30:
        switch (p1) {
        case 0x64:
            window->nextScreen = 0x19;
            return 0;
        case 0x65:
            if (headerSettings.missionIndex <= 0xc9) {
                window->nextScreen = 0x1d;
                return 0;
            }
            if (headerSettings.missionIndex <= 0xcb) {
                window->nextScreen = 0x1e;
                return 0;
            }
            window->nextScreen = 0x20;
            return 0;
        case 0x66:
            window->nextScreen = 0x1a;
            return 0;
        case 0x67:
            window->nextScreen = 0x1b;
            return 0;
        default:
            break;
        }
        break;
    }

    return Shell_BaseWindowProc(window, msg, p1, p2, p3, p4);
}
