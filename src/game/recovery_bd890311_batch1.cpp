// GOG 2.1.0.46 DKREIGN.EXE [0x4a6c0, 0x4a73a) (122 bytes).
// AiBuild_ReportUnassignedCommandCenters (provisional_sub_4a6c0, Aibuild.c).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Profile: vc42-squad

#include "game_report.h"
#include "linklist.h"
#include "retail_strings.h"

struct AiBuildTeamCommandCenters {
    int teamId;                                  // +0x00
    unsigned char unknown04[0x288 - 0x04];
    LinkList unassignedCommandCenters;           // +0x288 (count at +0x290)
};

extern "C" {
extern const char retail_source_path_001d760c[]; // RVA 0x1d760c ("D:\\Dev\\Projects\\DarkReign\\Aibuild.c")
extern const char g_aibuildUnassignedCCTeamFmt[]; // RVA 0x1d7630 ("Unassigned CC's Team %d\n")
extern const char retail_source_path_001d764c[]; // RVA 0x1d764c ("D:\\Dev\\Projects\\DarkReign\\Aibuild.c")
extern const char g_aibuildUnassignedCCItemFmt[]; // RVA 0x1d7670 ("  Unassigned #%d %08x\n")

void __fastcall AiBuild_ReportUnassignedCommandCenters(AiBuildTeamCommandCenters *team) {
    int count = team->unassignedCommandCenters.count;

    g_reportFile = DR_STR(retail_source_path_001d760c, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 677;
    Game_Report(0x100, DR_STR(g_aibuildUnassignedCCTeamFmt, "Unassigned CC's Team %d\n"), team->teamId);

    for (int index = 0; index < count; ++index) {
        void *entry = List_At(&team->unassignedCommandCenters, index);
        g_reportFile = DR_STR(retail_source_path_001d764c, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
        g_reportLine = 681;
        Game_Report(0x100, DR_STR(g_aibuildUnassignedCCItemFmt, "  Unassigned #%d %08x\n"), index, entry);
    }
}
}
