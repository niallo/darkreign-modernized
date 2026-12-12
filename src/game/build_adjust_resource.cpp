// LP64 override for src/build_adjust_resource.cpp (Build_AdjustResource).
// Uses canonical LP64 Building, BuildingType, and TeamData layouts.

#include "building_full.h"
#include "team_data_full.h"

namespace BuildResourceViews {

struct Metric {
    int value;
    int limit;
    int percent;
};

static inline int &teamAmount(int team, int index) {
    return reinterpret_cast<int *>(g_teamData[team].unknown210 + (0x228 - 0x210))[index];
}

static inline Metric &teamMetric(int team, int index) {
    return reinterpret_cast<Metric *>(g_teamData[team].unknown90 + 4)[index];
}

static inline Building *teamHead(int team) {
    return *reinterpret_cast<Building **>(g_teamData[team].unknownE0 + 48);
}

extern "C" {
extern char provisional_expr_negative[], provisional_path_negative[];
extern char provisional_expr_positive[], provisional_path_positive[];
extern char provisional_expr_min[], provisional_path_min[];
extern char provisional_expr_max[], provisional_path_max[];
void __fastcall Game_Assert(int line, const char *path, const char *expression);

void __fastcall Build_AdjustResource(Building *object, int index, int delta, int account)
{
    const BuildingResourceDef &resDef = object->type->resources[index];
    int maximum = resDef.unknown08[0]; // i386 +0x18c
    int metricIdx = resDef.unknown08[4]; // i386 +0x19c
    int scale = resDef.unknown08[5]; // i386 +0x1a0

    if (delta < 0) {
        if (-delta > object->resources[index].amount)
            delta = -object->resources[index].amount;
        if (delta > 0)
            Game_Assert(1042, provisional_path_negative, provisional_expr_negative);
    } else {
        if (object->resources[index].amount + delta > maximum)
            delta = maximum - object->resources[index].amount;
        if (delta < 0)
            Game_Assert(1048, provisional_path_positive, provisional_expr_positive);
    }
    if (account)
        teamAmount(object->team, index) += delta;
    object->resources[index].amount += delta;
    if (object->resources[index].amount < 0)
        Game_Assert(1058, provisional_path_min, provisional_expr_min);
    if (maximum < object->resources[index].amount)
        Game_Assert(1059, provisional_path_max, provisional_expr_max);
    if (metricIdx != -1) {
        int team = object->team;
        Metric *metric = &teamMetric(team, metricIdx);
        metric->value += scale * delta / 100;
        if (metric->limit) {
            if (metric->limit > metric->value)
                metric->percent = metric->value * 100 / metric->limit;
            else
                metric->percent = 100;
        } else {
            metric->percent = 0;
        }
        Building *node = teamHead(team);
        while (node) {
            node->healthDirty = -1;
            node = node->nextTeam;
        }
    }
}
}

} // namespace BuildResourceViews
