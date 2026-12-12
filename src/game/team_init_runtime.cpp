// LP64 override for src/team_init_runtime.cpp (provisional_sub_21c0).
// Uses named LP64 TeamData fields instead of raw i386 byte offsets.

#include <stddef.h>
#include <string.h>
#include "team_data.h"
#include "game_report.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall UnitList_Init(void *list);
void __fastcall provisional_Trail_056520(void *record);
extern int g_viewTeam;
extern const char g_teamInitCondition[];
extern const char retail_source_path_001c23a4[];
extern const char retail_source_path_001c2598[];
extern const char g_teamInfoFormat[];
}

static inline void Team_ResetRuntimeCounters(TeamData *team) {
    if (team < &g_teamData[0] || team >= &g_teamData[9])
        Game_Assert(207, retail_source_path_001c23a4, g_teamInitCondition);

    *reinterpret_cast<int *>(team->unknown254 + 4) = 1;
    *reinterpret_cast<int *>(team->unknown254 + 8) = 1;
    *reinterpret_cast<int *>(team->unknown254 + 0) = 1;

    memset(team->unknown210, 0, sizeof(team->unknown210));
}

extern "C" void __fastcall provisional_sub_21c0() {
    for (int i = 0; i < 9; ++i) {
        TeamData *team = &g_teamData[i];
        unsigned char *base = reinterpret_cast<unsigned char *>(team);

        *reinterpret_cast<int *>(base + 0x1c) = 0;
        memset(team->unknownE0, 0, sizeof(team->unknownE0));
        *reinterpret_cast<int *>(base + 0x18) = i;

        UnitList_Init(team->unknownE0 + 48);

        team->unknown11c[0] = 0;

        for (int j = 0; j < 30; ++j) {
            provisional_Trail_056520(&team->globalTrailPtrs[j * 2]);
        }

        Team_ResetRuntimeCounters(team);

        g_reportFile = retail_source_path_001c2598;
        g_reportLine = 404;
        Game_Report(
            0x1000,
            g_teamInfoFormat,
            i,
            team->type,
            team->side,
            team->palette,
            team->relationships[0],
            team->relationships[1],
            team->relationships[2],
            team->relationships[3],
            team->relationships[4],
            team->relationships[5],
            team->relationships[6],
            team->relationships[7],
            team->relationships[8]
        );
    }

    g_teamData[g_viewTeam].value04 = 1;
    g_teamData[g_viewTeam].type = 1;
}
