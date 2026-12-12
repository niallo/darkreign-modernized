// LP64 override for src/tactics_adjust_status.cpp (Tactics_AdjustStatus / provisional_sub_11180).
// Uses canonical TeamData from team_data_full.h instead of hardcoded i386 stride 628.
#include "game_report.h"
#include "team_data_full.h"

extern "C" {
extern char provisional_tactics_path[];
extern char provisional_negative_status_message[];
}

extern "C" void __fastcall provisional_sub_11180(int index, int delta)
{
    if (index >= 0 && index < 9) {
        g_teamData[index].minimapAvailable += delta;
        if (g_teamData[index].minimapAvailable < 0) {
            g_reportFile = provisional_tactics_path;
            g_reportLine = 3155;
            Game_Report(1, provisional_negative_status_message);
        }
    }
}
