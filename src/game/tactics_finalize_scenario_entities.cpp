// LP64 override for src/tactics_finalize_scenario_entities.cpp.
// Uses canonical BuildingType, Building, TeamData, and SquadMember layouts.
#include "unit_full.h"
#include "team_data.h"
#include "game_report.h"
#include "retail_strings.h"

namespace FinalizeBldg {
#include "building_full.h"
}

struct EntityIterator {
    unsigned storage[16];
};

struct PrereqEntry {
    unsigned short unitTypeId;
};

static inline int teamUnitCount(const TeamData *t) {
    return *reinterpret_cast<const int *>(t->unknown210 + 0x10);
}

static inline int teamBuildingCount(const TeamData *t) {
    return *reinterpret_cast<const int *>(t->unknown210 + 0x14);
}

extern "C" {
extern const char g_tacticsDisableTeamSource[];
extern const char g_tacticsDisableTeamFormat[];

void __fastcall provisional_sub_11780();
void __fastcall Palette_BuildPlayerRemaps();
void __fastcall UnitTeamIterator_StartAll(EntityIterator *it);
SquadMember *__fastcall UnitTeamIterator_Next(EntityIterator *it);
int __fastcall provisional_sub_64100(BuildId *ref);
Building *__fastcall BuildId_Get(BuildId *ref);
void __fastcall provisional_Unitmisc_c_routine_at_0x6eef0(SquadMember *unit, Building *building);
void __fastcall Prereq_Init();
void __fastcall BuildTeamIterator_Start(EntityIterator *it, int team, int filter);
FinalizeBldg::Building *__fastcall BuildTeamIterator_Next(EntityIterator *it);
PrereqEntry *__fastcall Prereq_GetForType(unsigned short typeId);
unsigned char __fastcall Prereq_IsUnitType(unsigned short typeId);
void *__fastcall Prereq_GetUnitType(unsigned short typeId);
void *__fastcall provisional_Unitinit_c_routine_at_0x72860(void *unitType, int team, int id);

void __fastcall Tactics_FinalizeScenarioEntities()
{
    EntityIterator it;
    provisional_sub_11780();
    Palette_BuildPlayerRemaps();

    UnitTeamIterator_StartAll(&it);
    SquadMember *u;
    while ((u = UnitTeamIterator_Next(&it)) != 0) {
        if (provisional_sub_64100(&u->sourceBuilding))
            provisional_Unitmisc_c_routine_at_0x6eef0(u, BuildId_Get(&u->sourceBuilding));
    }

    Prereq_Init();
    BuildTeamIterator_Start(&it, 0, 7);
    FinalizeBldg::Building *b;
    while ((b = BuildTeamIterator_Next(&it)) != 0) {
        FinalizeBldg::BuildingType *btype = b->type;
        if (btype->flags & 0x1000)
            continue;
        while (btype->upgradesFrom)
            btype = btype->upgradesFrom;
        PrereqEntry *prereq = Prereq_GetForType(btype->prereqId);
        if (prereq->unitTypeId != 0 && Prereq_IsUnitType(prereq->unitTypeId)) {
            void *utype = Prereq_GetUnitType(prereq->unitTypeId);
            b->builderUnit = provisional_Unitinit_c_routine_at_0x72860(utype, b->team, -1);
        }
    }

    for (int i = 0; i < 9; ++i) {
        TeamData *t = &g_teamData[i];
        if (teamUnitCount(t) == 0 && teamBuildingCount(t) == 0) {
            t->value04 = 0;
            t->type = 0;
            t->funds = 0;
            g_reportFile = DR_STR(g_tacticsDisableTeamSource, "D:\\Dev\\Projects\\DarkReign\\Tactics.c");
            g_reportLine = 2536;
            t->type = 0;
            Game_Report(4, DR_STR(g_tacticsDisableTeamFormat, "Disabling team [%d] (no units or buildings)"), i);
        }
    }
}
}
