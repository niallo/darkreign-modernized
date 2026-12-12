// LP64 override for src/recovery_c4280.cpp (Build_AdjustTeamResourceLimit, RVA 0xc4280).
// Uses canonical LP64 g_teamData[team] instead of detached 32-bit g_buildTeamResourceMetrics / g_slotListHeads.

#include <string.h>
#include "building_full.h"
#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"

struct BuildTeamResourceMetric {
    int value;
    int limit;
    int percent;
};

static inline BuildTeamResourceMetric &teamResourceMetric(int team, int resource) {
    return reinterpret_cast<BuildTeamResourceMetric *>(g_teamData[team].unknown90 + 4)[resource];
}

static inline Building *teamBuildingHead(int team) {
    Building *b = 0;
    memcpy(&b, g_teamData[team].unknownE0 + 48, sizeof(b));
    return b;
}

extern "C" {
extern const char g_buildWentNegReportFile[];
extern const char g_buildWentNegFmt[];

void __fastcall Build_AdjustTeamResourceLimit(int team, int resource, int delta) {
    BuildTeamResourceMetric *metric = &teamResourceMetric(team, resource);
    int limit = metric->limit + delta;
    metric->limit = limit;
    if (limit) {
        if (limit > metric->value)
            metric->percent = metric->value * 100 / limit;
        else
            metric->percent = 100;
    } else {
        metric->percent = 0;
    }
    Building *building = teamBuildingHead(team);
    while (building) {
        building->healthDirty = -1;
        building = building->nextTeam;
    }
    if (metric->limit < 0) {
        g_reportFile = DR_STR(g_buildWentNegReportFile, "D:\\Dev\\Projects\\DarkReign\\Build.c");
        g_reportLine = 1030;
        Game_Report(1, DR_STR(g_buildWentNegFmt, "Went neg [%d %d %d %d]"),
                    team, resource, delta, metric->limit);
    }
}
}
