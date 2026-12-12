#include "state_views.h"
// LP64 override for src/shell_select_mission.cpp (Shell_SelectMission, RVA 0x179940).
// In retail 32-bit code, MSVC folded table[missionIndex - 0xc8] into negative-offset
// symbols (0x20c2f0..0x20c390) overlapping headerSettings.stats. Use real LP64 tables
// matching retail DKREIGN.EXE 0x20c610..0x20c6db.

#include <stdio.h>
#include "retail_strings.h"

extern "C" {
    void __fastcall Scenario_SetDirectoryKind(int kind);
    void __fastcall Tactics_SetScenarioPaths(const char *path);
    void __fastcall provisional_sub_40dd0(const char *key, char *outBuffer, int maxLen, int flags);
    void __cdecl Game_Report(int level, const char *fmt, ...);

    extern const char *g_reportFile;
    extern int g_reportLine;


    extern char retail_source_path_0020d498[];
    extern char g_shellInvalidSideText[];
    extern char g_shellShadowhandFmt[];
    extern char g_shellXeniteFmt[];
    extern char g_shellBasicTraining1Key[];
    extern char g_shellBasicTraining2Key[];
    extern char g_shellAdvancedTraining1Key[];
    extern char g_shellAdvancedTraining2Key[];
    extern char g_shellMissionNameFmt[];
}

namespace {

// 0x20c610..0x20c650: Freedom Guard (side 0xdb), missionIndex 0xc8..0xd8
static const char *const kFreedomGuardMissions[] = {
    "t1", "t2", "t3", "t4",
    "m01f", "m02f", "m03f", "m04f", "m05f", "m06f",
    "m07f", "m08f", "m09f", "m10f", "m11f", "m12f", "m13t",
};

// 0x20c658..0x20c698: Imperium (side 0xdc), missionIndex 0xc8..0xd8
static const char *const kImperiumMissions[] = {
    "t1", "t2", "t3", "t4",
    "m01i", "m02i", "m03i", "m04i", "m05i", "m06i",
    "m07i", "m08i", "m09i", "m10i", "m11i", "m12i", "m13t",
};

// 0x20c6a0..0x20c6b8: Shadowhand (side 0xdd), missionIndex 0xcc..0xd2
static const char *const kShadowhandMissions[] = {
    "sh1", "sh2", "sh3", "sh4", "sh5", "sh6", "sh7",
};

// 0x20c6c0..0x20c6d8: Xenite / Freedom Guard Expansion (side 0xde), missionIndex 0xcc..0xd2
static const char *const kXeniteMissions[] = {
    "fgx1", "fgx2", "fgx3", "fgx4", "fgx5", "fgx6", "fgx7",
};

} // namespace

extern "C" void __fastcall Shell_SelectMission(int missionIndex, int sideId) {
    char keyBuffer[64];

    if (missionIndex >= 0) {
        g_shellMissionIndex = missionIndex;
    }
    if (sideId >= 0) {
        g_shellSideId = sideId;
    }

    Scenario_SetDirectoryKind(g_shellMode == 0xed ? 1 : 0);

    if (g_shellSideId == 0xdb) {
        int idx = g_shellMissionIndex - 0xc8;
        if (idx >= 0 && idx < (int)(sizeof(kFreedomGuardMissions) / sizeof(kFreedomGuardMissions[0]))) {
            Tactics_SetScenarioPaths(kFreedomGuardMissions[idx]);
        }
    } else if (g_shellSideId == 0xdc) {
        int idx = g_shellMissionIndex - 0xc8;
        if (idx >= 0 && idx < (int)(sizeof(kImperiumMissions) / sizeof(kImperiumMissions[0]))) {
            Tactics_SetScenarioPaths(kImperiumMissions[idx]);
        }
    } else if (g_shellSideId == 0xdd) {
        int idx = g_shellMissionIndex - 0xcc;
        if (idx >= 0 && idx < (int)(sizeof(kShadowhandMissions) / sizeof(kShadowhandMissions[0]))) {
            Tactics_SetScenarioPaths(kShadowhandMissions[idx]);
        }
    } else if (g_shellSideId == 0xde) {
        int idx = g_shellMissionIndex - 0xcc;
        if (idx >= 0 && idx < (int)(sizeof(kXeniteMissions) / sizeof(kXeniteMissions[0]))) {
            Tactics_SetScenarioPaths(kXeniteMissions[idx]);
        }
    } else {
        g_reportFile = DR_STR(retail_source_path_0020d498, "D:\\Dev\\Projects\\DarkReign\\Shell\\shell.c");
        g_reportLine = 0x466;
        Game_Report(1, DR_STR(g_shellInvalidSideText, "Invalid side !!!"));
    }

    if (g_shellSideId == 0xdd) {
        sprintf(keyBuffer, DR_STR(g_shellShadowhandFmt, "SS_SHADOWHAND_%02d"), g_shellMissionIndex - 0xcb);
        provisional_sub_40dd0(keyBuffer, g_shellMissionName, 0x3f, 1);
    } else if (g_shellSideId == 0xde) {
        sprintf(keyBuffer, DR_STR(g_shellXeniteFmt, "SS_XENITE_%02d"), g_shellMissionIndex - 0xcb);
        provisional_sub_40dd0(keyBuffer, g_shellMissionName, 0x3f, 1);
    } else {
        switch (g_shellMissionIndex) {
        case 0xc8:
            provisional_sub_40dd0(DR_STR(g_shellBasicTraining1Key, "SS_BASIC_TRAINING_1"), g_shellMissionName, 0x3f, 1);
            break;
        case 0xc9:
            provisional_sub_40dd0(DR_STR(g_shellBasicTraining2Key, "SS_BASIC_TRAINING_2"), g_shellMissionName, 0x3f, 1);
            break;
        case 0xca:
            provisional_sub_40dd0(DR_STR(g_shellAdvancedTraining1Key, "SS_ADVANCED_TRAINING_1"), g_shellMissionName, 0x3f, 1);
            break;
        case 0xcb:
            provisional_sub_40dd0(DR_STR(g_shellAdvancedTraining2Key, "SS_ADVANCED_TRAINING_2"), g_shellMissionName, 0x3f, 1);
            break;
        default:
            sprintf(keyBuffer, DR_STR(g_shellMissionNameFmt, "SS_MISSION_NAME_%02d"), g_shellMissionIndex - 0xcb);
            provisional_sub_40dd0(keyBuffer, g_shellMissionName, 0x3f, 1);
            break;
        }
    }
}
