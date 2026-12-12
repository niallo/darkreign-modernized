// GOG 2.1.0.46 DKREIGN.EXE [0x4a880, 0x4a8fa) (122 bytes).
// Aibuild_ReportUnassignedTransports (provisional_sub_4a880, Aibuild.c).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Profile: vc42-squad

#include "aibuild_team_lp64.h"
#include "game_report.h"
#include "linklist.h"
#include "retail_strings.h"
#include <stddef.h>

struct AibuildTeamTransports {
    int teamId;                              // +0x00
    unsigned char unknown04[AITEAM_LP64_UNASSIGNED_TRANSPORTS - 4];
    LinkList unassigned;                     // LP64: 688
};
#ifdef DR_PORT_LP64
static_assert(offsetof(AibuildTeamTransports, unassigned) == AITEAM_LP64_UNASSIGNED_TRANSPORTS,
              "LP64 unassigned");
#endif

extern "C" {
extern const char g_aibuildUnassignedFile1[];   // RVA 0x1d77ac ("D:\\Dev\\Projects\\DarkReign\\Aibuild.c")
extern const char g_aibuildUnassignedHeader[];  // RVA 0x1d77d0 ("Unassigned Transports's Team %d\n")
extern const char g_aibuildUnassignedFile2[];   // RVA 0x1d77f4 ("D:\\Dev\\Projects\\DarkReign\\Aibuild.c")
extern const char g_aibuildUnassignedEntry[];   // RVA 0x1d7818 ("  Unassigned #%d %08x\n")

void __fastcall Aibuild_ReportUnassignedTransports(AibuildTeamTransports *team) {
    int count = team->unassigned.count;
    int index = 0;

    g_reportFile = DR_STR(g_aibuildUnassignedFile1, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 789;
    Game_Report(0x100, DR_STR(g_aibuildUnassignedHeader, "Unassigned Transports's Team %d\n"), team->teamId);

    for (; index < count; ++index) {
        void *entry = List_At(&team->unassigned, index);
        g_reportFile = DR_STR(g_aibuildUnassignedFile2, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
        g_reportLine = 793;
        Game_Report(0x100, DR_STR(g_aibuildUnassignedEntry, "  Unassigned #%d %08x\n"), index, entry);
    }
}
}
