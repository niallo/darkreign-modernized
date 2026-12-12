// Dark Reign (GOG 2.1.0.46 DKREIGN.EXE) reconstruction
// Target span: RVA [0x17b7f0, 0x17b9fc) (524 bytes: 497 B code + 3 B pad + 24 B jump table).
// Symbol: @Shell_FormatSideName@8 (declared in include/shell.h).
// Resides in the Shell TU (Shell\shell.c); formats side IDs 0..5 via localized
// text table keys (SS_FREEDOM_GUARD .. SS_SHADOWHAND) and falls back to "%d".

#include <stdio.h>
#include "retail_strings.h"
#include "shell.h"

extern "C" {

// Shared shell ping-pong text lookup buffers
extern char *g_shellTextCursor;                   // RVA 0x20c210 (_g_shellTextCursor)
extern char g_shellTextBufferA[];                 // RVA 0x312a18 (_g_shellTextBufferA)
extern char g_shellTextBufferB[];                 // RVA 0x312dc0 (_g_shellTextBufferB)

// Retail .data string literals (verified via `./dr clues 0x17b7f0 524`)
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

// External callee
int __fastcall provisional_sub_40dd0(const char *key, char *out, int maxLen, int reportMissing); // RVA 0x40dd0

// Out-of-line copy resides at RVA 0x178f90 in Shell\shell.c; VC4.2 /O2 inlines
// it into each case of Shell_FormatSideName.
static inline char *__fastcall Shell_LookupText(const char *key) {
    g_shellTextCursor = (g_shellTextCursor == g_shellTextBufferA)
        ? g_shellTextBufferB
        : g_shellTextBufferA;
    g_shellTextCursor[0] = '\0';
    provisional_sub_40dd0(key, g_shellTextCursor, 255, 1);
    return g_shellTextCursor;
}

void __fastcall Shell_FormatSideName(char *outBuf, int sideId) {
    switch (sideId) {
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
        sprintf(outBuf, DR_STR(g_shellSideFmtNumeric, "%d"), sideId);
        break;
    }
}

} // extern "C"
