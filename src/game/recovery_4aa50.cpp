// GOG 2.1.0.46 DKREIGN.EXE [0x4aa50, 0x4aaca) (122 bytes).
// Aibuild_ReportAssignedTransports (provisional_sub_4aa50, Aibuild.c).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Profile: vc42-squad

#include "aibuild_team_lp64.h"
#include "game_report.h"
#include "linklist.h"
#include "retail_strings.h"
#include <stddef.h>

struct AibuildTeamTransports {
    int teamId;                              // +0x00
    unsigned char unknown04[AITEAM_LP64_ASSIGNED_TRANSPORTS - 4];
    LinkList assigned;                       // LP64: 728
};
#ifdef DR_PORT_LP64
static_assert(offsetof(AibuildTeamTransports, assigned) == AITEAM_LP64_ASSIGNED_TRANSPORTS,
              "LP64 assigned");
#endif

extern "C" {
extern const char g_aibuildAssignedFile1[];   // RVA 0x1d7990 ("D:\\Dev\\Projects\\DarkReign\\Aibuild.c")
extern const char g_aibuildAssignedHeader[];  // RVA 0x1d79b4 ("Assigned Transports's Team %d\n")
extern const char g_aibuildAssignedFile2[];   // RVA 0x1d79d4 ("D:\\Dev\\Projects\\DarkReign\\Aibuild.c")
extern const char g_aibuildAssignedEntry[];   // RVA 0x1d79f8 ("  Assigned #%d %08x\n")

void __fastcall Aibuild_ReportAssignedTransports(AibuildTeamTransports *team) {
    int count = team->assigned.count;
    int index = 0;

    g_reportFile = DR_STR(g_aibuildAssignedFile1, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 908;
    Game_Report(0x100, DR_STR(g_aibuildAssignedHeader, "Assigned Transports's Team %d\n"), team->teamId);

    for (; index < count; ++index) {
        void *entry = List_At(&team->assigned, index);
        g_reportFile = DR_STR(g_aibuildAssignedFile2, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
        g_reportLine = 912;
        Game_Report(0x100, DR_STR(g_aibuildAssignedEntry, "  Assigned #%d %08x\n"), index, entry);
    }
}
}
