#include "building_full.h"
#include "game_report.h"
#include "retail_strings.h"
#include "team_data_full.h"

namespace BuildUpdateViews {

// GOG 2.1.0.46 decoded RVA 0xc44c0..0xc46a5 (485 bytes, provisional_sub_c44c0,
// bound as @UpdateBuilding@8 in config/bindings.json; source unit Build.c).
// LP64 override using canonical Building / BuildingType from building_full.h.

struct TeamMetric {
    int value;
    int limit;
    int percent;
};

extern "C" {

static inline TeamMetric &teamMetric(int team, int index) {
    return reinterpret_cast<TeamMetric *>(g_teamData[team].unknown90 + 4)[index];
}

static inline Building *teamBuildingHead(int team) {
    return *reinterpret_cast<Building **>(g_teamData[team].unknownE0 + 48);
}

void __fastcall Game_Assert(int line, const char *path, const char *expression);

// Externally bound retail .data string symbols (missing from config/bindings.json):
//   0x1fada8: "dir == -1 || dir == 1"
//   0x1fadc0: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fac68: "D:\\Dev\\Projects\\DarkReign\\Build.c"
//   0x1fac8c: "Went neg [%d %d %d %d]"
extern char g_buildDirAssertCond[];
extern char g_buildDirAssertFile[];
extern char g_buildWentNegReportFile[];
extern char g_buildWentNegFmt[];

static inline void AdjustTeamMetricLimit(int team, int index, int delta) {
    TeamMetric *metric = &teamMetric(team, index);
    int limit = teamMetric(team, index).limit + delta;
    metric->limit = limit;
    if (limit) {
        if (limit > metric->value) {
            metric->percent = metric->value * 100 / limit;
        } else {
            metric->percent = 100;
        }
    } else {
        metric->percent = 0;
    }

    Building *node = teamBuildingHead(team);
    while (node) {
        node->healthDirty = -1;
        node = node->nextTeam;
    }

    if (teamMetric(team, index).limit < 0) {
        g_reportFile = DR_STR(g_buildWentNegReportFile, "D:\\Dev\\Projects\\DarkReign\\Build.c");
        g_reportLine = 1030;
        Game_Report(
            1,
            DR_STR(g_buildWentNegFmt, "Went neg [%d %d %d %d]"),
            team,
            index,
            delta,
            teamMetric(team, index).limit);
    }
}

void __fastcall UpdateBuilding(Building *building, int dir) {
    if (!(dir == -1 || dir == 1)) {
        DR_ASSERT_AT(
            1085,
            g_buildDirAssertFile,
            g_buildDirAssertCond,
            "dir == -1 || dir == 1");
    }

    for (int i = 0; i < 5; i++) {
        const BuildingResourceDef &resDef = building->type->resources[i];
        int limitContribution = resDef.unknown08[3]; // i386 +0x198
        int metricIndex = resDef.unknown08[4];       // i386 +0x19c
        int scale = resDef.unknown08[5];             // i386 +0x1a0

        if (limitContribution > 0) {
            AdjustTeamMetricLimit(
                building->team,
                i,
                dir * limitContribution);
        }

        if (metricIndex != -1) {
            int team = building->team;
            TeamMetric *metric = &teamMetric(team, metricIndex);
            metric->value += scale * building->resources[i].amount * dir / 100;
            if (metric->limit) {
                if (metric->limit > metric->value) {
                    metric->percent = metric->value * 100 / metric->limit;
                } else {
                    metric->percent = 100;
                }
            } else {
                metric->percent = 0;
            }

            Building *node = teamBuildingHead(team);
            while (node) {
                node->healthDirty = -1;
                node = node->nextTeam;
            }
        }
    }
}

}  // extern "C"

}  // namespace BuildUpdateViews
