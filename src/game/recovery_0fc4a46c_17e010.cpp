#include "state_views.h"
#include "dr_types.h"
// Retail provenance: RVA 0x17e000..0x17eb7e (2942 bytes; queued span was 0x17e010..0x17eb7e,
// 2926 bytes, which started 16 bytes into the prologue after push ebp / mov ebp,esp / sub esp,0x20 / cmp eax,1).
// Referenced as window proc pointer at 0x587c46 (push 0x57e000).
// Creates the stats screen buttons, column headers, and per-side stat bar controls.

#include "retail_strings.h"

extern "C" {

struct ShellSideStats {
    int playerType;         // +0x00 (1 = human, 2 = computer)
    int faction;            // +0x04 (0..5)
    int waterCollected;     // +0x08
    int taelonCollected;    // +0x0c
    int unitsCreated;       // +0x10
    int buildingsCreated;   // +0x14
    int unitsLost;          // +0x18
    int buildingsLost;      // +0x1c
    int unitsDestroyed;     // +0x20
    int buildingsDestroyed; // +0x24
    char playerName[64];    // +0x28 .. +0x67
};

struct ShellHeaderSettings {
    unsigned char pad00[0x78];
    ShellSideStats stats[8]; // +0x78 (0x20c298 .. 0x20c5d7)
};

extern int data_20c0b8;                  // RVA 0x20c0b8
extern int data_20c0bc;                  // RVA 0x20c0bc
extern int data_20c0c0;                  // RVA 0x20c0c0
extern int data_20c0c4;                  // RVA 0x20c0c4
extern char *g_shellTextCursor;          // RVA 0x20c210
extern ShellHeaderSettings headerSettings; // RVA 0x20c220
extern char g_shellTextBufferA[0x3a8];   // RVA 0x312a18
extern char g_shellTextBufferB[0x3a8];   // RVA 0x312dc0
extern unsigned char slot_34f2b8;        // RVA 0x34f2b8

// Externally bound retail .data strings (0x20dc00 .. 0x20dd50)
extern char g_strSsQuit[];               // RVA 0x20dc00 "SS_QUIT"
extern char g_strSsContinueEd[];         // RVA 0x20dc08 "SS_CONTINUE"
extern char g_strSsContinueEe[];         // RVA 0x20dc14 "SS_CONTINUE"
extern char g_strSsContinueEc[];         // RVA 0x20dc20 "SS_CONTINUE"
extern char g_strSsMainMenu[];           // RVA 0x20dc2c "SS_MAIN_MENU"
extern char g_strSsPlayer[];             // RVA 0x20dc3c "SS_PLAYER"
extern char g_strSsSide[];               // RVA 0x20dc48 "SS_SIDE"
extern char g_strSsCollected[];          // RVA 0x20dc50 "SS_COLLECTED"
extern char g_strSsCreated[];            // RVA 0x20dc60 "SS_CREATED"
extern char g_strSsLost[];               // RVA 0x20dc6c "SS_LOST"
extern char g_strSsDestroyed[];          // RVA 0x20dc74 "SS_DESTROYED"
extern char g_strSsWater[];              // RVA 0x20dc84 "SS_WATER"
extern char g_strSsTaelon[];             // RVA 0x20dc90 "SS_TAELON"
extern char g_strSsUnitsCreated[];       // RVA 0x20dc9c "SS_UNITS"
extern char g_strSsBldgsCreated[];       // RVA 0x20dca8 "SS_BLDGS"
extern char g_strSsUnitsLost[];          // RVA 0x20dcb4 "SS_UNITS"
extern char g_strSsBldgsLost[];          // RVA 0x20dcc0 "SS_BLDGS"
extern char g_strSsUnitsDestroyed[];     // RVA 0x20dccc "SS_UNITS"
extern char g_strSsBldgsDestroyed[];     // RVA 0x20dcd8 "SS_BLDGS"
extern char g_strSsHuman[];              // RVA 0x20dce4 "SS_HUMAN"
extern char g_strSsComputer[];           // RVA 0x20dcf0 "SS_COMPUTER"
extern char g_strStatsFreedomGuard[];    // RVA 0x20dcfc "SS_FREEDOM_GUARD"
extern char g_strStatsImperium[];        // RVA 0x20dd10 "SS_IMPERIUM"
extern char g_strSsTogran[];             // RVA 0x20dd1c "SS_TOGRAN"
extern char g_strSsCivilian[];           // RVA 0x20dd28 "SS_CIVILIAN"
extern char g_strSsXenite[];             // RVA 0x20dd34 "SS_XENITE"
extern char g_strSsShadowhand[];         // RVA 0x20dd40 "SS_SHADOWHAND"
extern char g_strSsDashDash[];           // RVA 0x20dd50 "--"

void __fastcall provisional_sub_40dd0(const char *key, char *dst, int maxLen, int flag); // RVA 0x40dd0
int __fastcall Shell_BaseWindowProc(void *window, unsigned int message, dr_iptr param1, dr_iptr param2, dr_iptr param3, dr_iptr param4); // RVA 0x179540
void __fastcall Shell_ComputeMaxSideStats(int *maxStats, int sideCount); // RVA 0x17df60
void *__fastcall RedWin_CreateControl(
    unsigned int typeTag,
    void *parent,
    int style,
    int x,
    int y,
    int width,
    int height,
    dr_iptr arg0,
    dr_iptr arg1,
    dr_iptr arg2,
    dr_iptr arg3); // RVA 0x18ae70

static inline char *Shell_LoadLocalizedString(const char *key) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    *g_shellTextCursor = '\0';
    provisional_sub_40dd0(key, g_shellTextCursor, 0xff, 1);
    return g_shellTextCursor;
}

static inline void Shell_CreateStatsButton(void *parent, int x, int y, int id, const char *label) {
    void *btn = RedWin_CreateControl(
        0x4254544e, // 'BTTN'
        parent,
        0,
        x,
        y,
        160,
        30,
        id,
        0,
        0,
        0);
    if (btn != 0) {
        RedWin_CreateControl(
            0x54455854, // 'TEXT'
            btn,
            0xa3,
            0,
            0,
            160,
            30,
            (dr_iptr)label,
            10,
            11,
            12);
    }
}

int __fastcall Shell_StatsScreenWindowProc(
    void *window,
    unsigned int message,
    dr_iptr param1,
    dr_iptr param2,
    dr_iptr param3,
    dr_iptr param4)
{
    int maxStats[8];
    int rowY;
    int i;

    if ((unsigned short)message != 1) {
        return Shell_BaseWindowProc(window, message, param1, param2, param3, param4);
    }

    if (slot_34f2b8 != 0) {
        Shell_CreateStatsButton(
            window,
            data_20c0b8,
            data_20c0bc,
            4,
            Shell_LoadLocalizedString(DR_STR(g_strSsQuit, "SS_QUIT")));
    } else {
        if (g_shellMode == 0xec) {
            Shell_CreateStatsButton(
                window,
                data_20c0b8,
                data_20c0bc,
                0xb,
                Shell_LoadLocalizedString(DR_STR(g_strSsContinueEc, "SS_CONTINUE")));
        } else if (g_shellMode == 0xed) {
            Shell_CreateStatsButton(
                window,
                data_20c0b8,
                data_20c0bc,
                0x10,
                Shell_LoadLocalizedString(DR_STR(g_strSsContinueEd, "SS_CONTINUE")));
        } else if (g_shellMode == 0xee) {
            Shell_CreateStatsButton(
                window,
                data_20c0b8,
                data_20c0bc,
                3,
                Shell_LoadLocalizedString(DR_STR(g_strSsContinueEe, "SS_CONTINUE")));
        }

        Shell_CreateStatsButton(
            window,
            data_20c0c0,
            data_20c0c4,
            3,
            Shell_LoadLocalizedString(DR_STR(g_strSsMainMenu, "SS_MAIN_MENU")));
    }

    RedWin_CreateControl(0x54455854, window, 0, 0x32, 0x3a, 0, 0,
        (dr_iptr)Shell_LoadLocalizedString(DR_STR(g_strSsPlayer, "SS_PLAYER")), 8, 0, 0);
    RedWin_CreateControl(0x54455854, window, 0, 0xa8, 0x3a, 0, 0,
        (dr_iptr)Shell_LoadLocalizedString(DR_STR(g_strSsSide, "SS_SIDE")), 8, 0, 0);
    RedWin_CreateControl(0x54455854, window, 0x20, 0x10f, 0x26, 0x4e, 0x14,
        (dr_iptr)Shell_LoadLocalizedString(DR_STR(g_strSsCollected, "SS_COLLECTED")), 8, 0, 0);
    RedWin_CreateControl(0x54455854, window, 0x20, 0x165, 0x26, 0x4e, 0x14,
        (dr_iptr)Shell_LoadLocalizedString(DR_STR(g_strSsCreated, "SS_CREATED")), 8, 0, 0);
    RedWin_CreateControl(0x54455854, window, 0x20, 0x1bb, 0x26, 0x4e, 0x14,
        (dr_iptr)Shell_LoadLocalizedString(DR_STR(g_strSsLost, "SS_LOST")), 8, 0, 0);
    RedWin_CreateControl(0x54455854, window, 0x20, 0x211, 0x26, 0x4e, 0x14,
        (dr_iptr)Shell_LoadLocalizedString(DR_STR(g_strSsDestroyed, "SS_DESTROYED")), 8, 0, 0);

    RedWin_CreateControl(0x54455854, window, 0x20, 0x10f, 0x3a, 0x23, 0x14,
        (dr_iptr)Shell_LoadLocalizedString(DR_STR(g_strSsWater, "SS_WATER")), 8, 0, 0);
    RedWin_CreateControl(0x54455854, window, 0x20, 0x13a, 0x3a, 0x23, 0x14,
        (dr_iptr)Shell_LoadLocalizedString(DR_STR(g_strSsTaelon, "SS_TAELON")), 8, 0, 0);
    RedWin_CreateControl(0x54455854, window, 0x20, 0x165, 0x3a, 0x23, 0x14,
        (dr_iptr)Shell_LoadLocalizedString(DR_STR(g_strSsUnitsCreated, "SS_UNITS")), 8, 0, 0);
    RedWin_CreateControl(0x54455854, window, 0x20, 0x190, 0x3a, 0x23, 0x14,
        (dr_iptr)Shell_LoadLocalizedString(DR_STR(g_strSsBldgsCreated, "SS_BLDGS")), 8, 0, 0);
    RedWin_CreateControl(0x54455854, window, 0x20, 0x1bb, 0x3a, 0x23, 0x14,
        (dr_iptr)Shell_LoadLocalizedString(DR_STR(g_strSsUnitsLost, "SS_UNITS")), 8, 0, 0);
    RedWin_CreateControl(0x54455854, window, 0x20, 0x1e6, 0x3a, 0x23, 0x14,
        (dr_iptr)Shell_LoadLocalizedString(DR_STR(g_strSsBldgsLost, "SS_BLDGS")), 8, 0, 0);
    RedWin_CreateControl(0x54455854, window, 0x20, 0x211, 0x3a, 0x23, 0x14,
        (dr_iptr)Shell_LoadLocalizedString(DR_STR(g_strSsUnitsDestroyed, "SS_UNITS")), 8, 0, 0);
    RedWin_CreateControl(0x54455854, window, 0x20, 0x23c, 0x3a, 0x23, 0x14,
        (dr_iptr)Shell_LoadLocalizedString(DR_STR(g_strSsBldgsDestroyed, "SS_BLDGS")), 8, 0, 0);

    Shell_ComputeMaxSideStats(maxStats, 8);

    rowY = 0x4c;
    for (i = 0; i < 8; i++) {
        ShellSideStats *stat = &headerSettings.stats[i];
        const char *playerLabel;
        const char *sideLabel;

        if (stat->playerType == 1) {
            if (g_shellMode == 0xec || g_shellMode == 0xee) {
                playerLabel = stat->playerName;
            } else {
                playerLabel = Shell_LoadLocalizedString(DR_STR(g_strSsHuman, "SS_HUMAN"));
            }
        } else if (stat->playerType == 2) {
            if (g_shellMode == 0xec || g_shellMode == 0xee) {
                playerLabel = stat->playerName;
            } else {
                playerLabel = Shell_LoadLocalizedString(DR_STR(g_strSsComputer, "SS_COMPUTER"));
            }
        } else {
            continue;
        }

        RedWin_CreateControl(0x54455854, window, 0x80, 0x32, rowY, 0, 0x22,
            (dr_iptr)playerLabel, 8, 0, 0);

        switch (stat->faction) {
        case 0:
            sideLabel = Shell_LoadLocalizedString(DR_STR(g_strStatsFreedomGuard, "SS_FREEDOM_GUARD"));
            break;
        case 1:
            sideLabel = Shell_LoadLocalizedString(DR_STR(g_strStatsImperium, "SS_IMPERIUM"));
            break;
        case 2:
            sideLabel = Shell_LoadLocalizedString(DR_STR(g_strSsCivilian, "SS_CIVILIAN"));
            break;
        case 3:
            sideLabel = Shell_LoadLocalizedString(DR_STR(g_strSsTogran, "SS_TOGRAN"));
            break;
        case 4:
            sideLabel = Shell_LoadLocalizedString(DR_STR(g_strSsXenite, "SS_XENITE"));
            break;
        case 5:
            sideLabel = Shell_LoadLocalizedString(DR_STR(g_strSsShadowhand, "SS_SHADOWHAND"));
            break;
        default:
            sideLabel = DR_STR(g_strSsDashDash, "--");
            break;
        }

        RedWin_CreateControl(0x54455854, window, 0x80, 0xa8, rowY, 0, 0x22,
            (dr_iptr)sideLabel, 8, 0, 0);

        RedWin_CreateControl(0x53544154, window, 0, 0x10f, rowY, 0x23, 0x22,
            stat->waterCollected, 8, maxStats[0], 0xaa);
        RedWin_CreateControl(0x53544154, window, 0, 0x13a, rowY, 0x23, 0x22,
            stat->taelonCollected, 8, maxStats[1], 0xaa);
        RedWin_CreateControl(0x53544154, window, 0, 0x165, rowY, 0x23, 0x22,
            stat->unitsCreated, 8, maxStats[2], 0xaa);
        RedWin_CreateControl(0x53544154, window, 0, 0x190, rowY, 0x23, 0x22,
            stat->buildingsCreated, 8, maxStats[3], 0xaa);
        RedWin_CreateControl(0x53544154, window, 0, 0x1bb, rowY, 0x23, 0x22,
            stat->unitsLost, 8, maxStats[4], 0xaa);
        RedWin_CreateControl(0x53544154, window, 0, 0x1e6, rowY, 0x23, 0x22,
            stat->buildingsLost, 8, maxStats[5], 0xaa);
        RedWin_CreateControl(0x53544154, window, 0, 0x211, rowY, 0x23, 0x22,
            stat->unitsDestroyed, 8, maxStats[6], 0xaa);
        RedWin_CreateControl(0x53544154, window, 0, 0x23c, rowY, 0x23, 0x22,
            stat->buildingsDestroyed, 8, maxStats[7], 0xaa);

        rowY += 0x27;
    }

    return 0;
}

} // extern "C"
