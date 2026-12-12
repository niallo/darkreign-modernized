#include "dr_types.h"
// Dark Reign (GOG 2.1.0.46 DKREIGN.EXE) reconstruction
// Target span: RVA [0x17bad0, 0x17c13c) (1644 bytes), queue symbol: sub_17bad0.
// Resides in the Shell TU (Shell\shell.c); loads a scenario's .mm header and
// .scn SetTeamSide(...) entry (falling back to TACTICS.mm / TACTICS.scn) and
// updates the map size, player count, and starting side UI text controls.

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "retail_strings.h"

extern "C" {

struct ShellMapHeader {
    short version;                     // +0x00 (must be 1)
    short reserved02;                  // +0x02
    int width;                         // +0x04
    int height;                        // +0x08
    unsigned char reserved0c[0x14];    // +0x0c..+0x1f
    short teamCount;                   // +0x20 (displayed as teamCount - 1)
    unsigned char reserved22[0x21e];   // +0x22..+0x23f (total size 0x240)
};

// Shared engine/shell globals
extern char g_scenarioRoot[];          // RVA 0x34e1fc (_g_scenarioRoot)
extern char *g_shellTextCursor;        // RVA 0x20c210 (ping-pong text cursor; bound as _data_20c210)
extern char g_shellTextBufferA[];      // RVA 0x312a18 (ping-pong text buffer A; bound as _data_312a18)
extern char g_shellTextBufferB[];      // RVA 0x312dc0 (ping-pong text buffer B; bound as _data_312dc0)

// Retail .data string literals (verified via `./dr clues 0x17bad0 1644`)
extern const char g_shellReadBinaryMode[];        // RVA 0x20d490: "rb"
extern const char g_shellSideKeyFreedomGuard[];   // RVA 0x20d7b0: "SS_FREEDOM_GUARD"
extern const char g_shellSideFmtFreedomGuard[];   // RVA 0x20d7c4: "%s"
extern const char g_shellSideKeyImperium[];       // RVA 0x20d7c8: "SS_IMPERIUM"
extern const char g_shellSideFmtImperium[];       // RVA 0x20d7d4: "%s"
extern const char g_shellSideKeyTogran[];         // RVA 0x20d7d8: "SS_TOGRAN"
extern const char g_shellSideFmtTogran[];         // RVA 0x20d7e4: "%s"
extern const char g_shellSideKeyCivilian[];       // RVA 0x20d7e8: "SS_CIVILIAN"
extern const char g_shellSideFmtCivilian[];       // RVA 0x20d7f4: "%s"
extern const char g_shellSideKeyXenite[];         // RVA 0x20d7f8: "SS_XENITE"
extern const char g_shellSideFmtXenite[];         // RVA 0x20d804: "%s"
extern const char g_shellSideKeyShadowhand[];     // RVA 0x20d808: "SS_SHADOWHAND"
extern const char g_shellSideFmtShadowhand[];     // RVA 0x20d818: "%s"
extern const char g_shellSideFmtNumeric[];        // RVA 0x20d81c: "%d"
extern const char g_shellReadTextMode[];          // RVA 0x20d820: "r"
extern const char g_shellScnTokenFmt[];           // RVA 0x20d824: "%255s"
extern const char g_shellSetTeamSidePrefix[];     // RVA 0x20d82c: "SetTeamSide("
extern const char g_shellMapExtPrimary[];         // RVA 0x20d83c: ".mm"
extern const char g_shellMapExtFallback[];        // RVA 0x20d840: ".mm"
extern const char g_shellTacticsMapBase[];        // RVA 0x20d844: "TACTICS"
extern const char g_shellMapDimsFmt[];            // RVA 0x20d84c: "%d, %d"
extern const char g_shellMapPlayersFmt[];         // RVA 0x20d854: "%d"
extern const char g_shellScnExtPrimary[];         // RVA 0x20d858: ".scn"
extern const char g_shellScnExtFallback[];        // RVA 0x20d860: ".scn"
extern const char g_shellTacticsScnBase[];        // RVA 0x20d868: "TACTICS"
extern const char g_shellDashSize[];              // RVA 0x20d870: "--"
extern const char g_shellDashPlayers[];           // RVA 0x20d874: "--"
extern const char g_shellDashSide[];              // RVA 0x20d878: "--"

// External callees
void __fastcall Path_JoinParts(char *outPath, const char *root, const char *dir1,
                               const char *dir2, const char *name, const char *ext); // RVA 0x3f730
int __fastcall provisional_sub_40dd0(const char *key, char *out, int maxLen, int flags);  // RVA 0x40dd0
FILE *__fastcall Game_FOpen(const char *path, const char *mode);                     // RVA 0x62300
int __fastcall Redwin_SendMessage(void *window, unsigned int msg,
                                  dr_iptr p1, dr_iptr p2, dr_iptr p3, dr_iptr p4);                   // RVA 0x188f80

// Out-of-line copy resides at RVA 0x178f90 in Shell\shell.c; VC4.2 /O2 inlines
// early call sites and emits calls to the out-of-line copy once the inline
// budget is reached.
static inline char *__fastcall Shell_LookupText(const char *key) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(key, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

static inline void __fastcall Shell_ReadMapHeader(const char *path, ShellMapHeader *header) {
    int extraWord1;
    int extraWord2;
    FILE *file = Game_FOpen(path, DR_STR(g_shellReadBinaryMode, "rb"));
    if (!file) {
        header->version = 0;
        return;
    }
    fread(header, sizeof(ShellMapHeader), 1, file);
    fread(&extraWord1, 4, 1, file);
    fread(&extraWord2, 4, 1, file);
    fclose(file);
}

static inline void __fastcall Shell_FormatTeamSide(char *outBuf, int teamSide) {
    switch (teamSide) {
    case 0:
        sprintf(outBuf, DR_STR(g_shellSideFmtFreedomGuard, "%s"),
                Shell_LookupText(DR_STR(g_shellSideKeyFreedomGuard, "SS_FREEDOM_GUARD")));
        break;
    case 1:
        sprintf(outBuf, DR_STR(g_shellSideFmtImperium, "%s"),
                Shell_LookupText(DR_STR(g_shellSideKeyImperium, "SS_IMPERIUM")));
        break;
    case 2:
        sprintf(outBuf, DR_STR(g_shellSideFmtTogran, "%s"),
                Shell_LookupText(DR_STR(g_shellSideKeyTogran, "SS_TOGRAN")));
        break;
    case 3:
        sprintf(outBuf, DR_STR(g_shellSideFmtCivilian, "%s"),
                Shell_LookupText(DR_STR(g_shellSideKeyCivilian, "SS_CIVILIAN")));
        break;
    case 4:
        sprintf(outBuf, DR_STR(g_shellSideFmtXenite, "%s"),
                Shell_LookupText(DR_STR(g_shellSideKeyXenite, "SS_XENITE")));
        break;
    case 5:
        sprintf(outBuf, DR_STR(g_shellSideFmtShadowhand, "%s"),
                Shell_LookupText(DR_STR(g_shellSideKeyShadowhand, "SS_SHADOWHAND")));
        break;
    default:
        sprintf(outBuf, DR_STR(g_shellSideFmtNumeric, "%d"), teamSide);
        break;
    }
}

static inline int __fastcall Shell_FindTeamSide(const char *path, int *outSide) {
    int found = 0;
    FILE *file = fopen(path, DR_STR(g_shellReadTextMode, "r"));
    if (!file) {
        return -1;
    }

    char sideDigit[2];
    sideDigit[1] = '\0';

    while (!feof(file) && !found) {
        char token[256];
        fscanf(file, DR_STR(g_shellScnTokenFmt, "%255s"), token);
        sideDigit[0] = token[12];
        token[12] = '\0';
        if (strcmp(token, DR_STR(g_shellSetTeamSidePrefix, "SetTeamSide(")) == 0) {
            found = 1;
        }
    }

    // Retail does not close `file` on either path; preserved intentionally.
    if (!found) {
        return -1;
    }

    *outSide = atoi(sideDigit);
    return 0;
}

void __fastcall Shell_UpdateScenarioInfo(const char *scenarioName,
                                         const char *categoryDir,
                                         void *sideControl,
                                         void *sizeControl,
                                         void *playersControl) {
    char path[256];
    ShellMapHeader mapHeader;
    char textBuf[256];
    int teamSide;

    Path_JoinParts(path, g_scenarioRoot, categoryDir, scenarioName, scenarioName,
                   DR_STR(g_shellMapExtPrimary, ".mm"));
    Shell_ReadMapHeader(path, &mapHeader);
    if (mapHeader.version != 1) {
        Path_JoinParts(path, g_scenarioRoot, categoryDir, scenarioName,
                       DR_STR(g_shellTacticsMapBase, "TACTICS"),
                       DR_STR(g_shellMapExtFallback, ".mm"));
        Shell_ReadMapHeader(path, &mapHeader);
    }

    if (mapHeader.version != 1) {
        Redwin_SendMessage(sizeControl, 0x70, (dr_iptr)DR_STR(g_shellDashSize, "--"), -1, -1, -1);
        Redwin_SendMessage(playersControl, 0x70, (dr_iptr)DR_STR(g_shellDashPlayers, "--"), -1, -1, -1);
        Redwin_SendMessage(sideControl, 0x70, (dr_iptr)DR_STR(g_shellDashSide, "--"), -1, -1, -1);
        return;
    }

    sprintf(textBuf, DR_STR(g_shellMapDimsFmt, "%d, %d"), mapHeader.width, mapHeader.height);
    Redwin_SendMessage(sizeControl, 0x70, (dr_iptr)textBuf, -1, -1, -1);

    sprintf(textBuf, DR_STR(g_shellMapPlayersFmt, "%d"), mapHeader.teamCount - 1);
    Redwin_SendMessage(playersControl, 0x70, (dr_iptr)textBuf, -1, -1, -1);

    Path_JoinParts(path, g_scenarioRoot, categoryDir, scenarioName, scenarioName,
                   DR_STR(g_shellScnExtPrimary, ".scn"));
    if (Shell_FindTeamSide(path, &teamSide) == 0) {
        Shell_FormatTeamSide(textBuf, teamSide);
        Redwin_SendMessage(sideControl, 0x70, (dr_iptr)textBuf, -1, -1, -1);
        return;
    }

    Path_JoinParts(path, g_scenarioRoot, categoryDir, scenarioName,
                   DR_STR(g_shellTacticsScnBase, "TACTICS"),
                   DR_STR(g_shellScnExtFallback, ".scn"));
    if (Shell_FindTeamSide(path, &teamSide) == 0) {
        Shell_FormatTeamSide(textBuf, teamSide);
        Redwin_SendMessage(sideControl, 0x70, (dr_iptr)textBuf, -1, -1, -1);
    }
}

}
