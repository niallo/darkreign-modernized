// LP64 override for src/aiteam_counter_requirements.cpp (provisional_sub_78210 & provisional_sub_78090).
// Aligns Building, AiTeam, Aip (Profile), and SquadMember offsets to LP64.

#include "team_data.h"
#include "building_full.h"
#include "unit.h"
#include "unit_type.h"

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
char surveyCondition802[] = "build_gridrow >= 0";
char surveyFile802[] = "D:\\Dev\\Projects\\DarkReign\\Ai_team.c";
char surveyCondition803[] = "build_gridcolumn >= 0";
char surveyFile803[] = "D:\\Dev\\Projects\\DarkReign\\Ai_team.c";
char surveyCondition804[] = "build_gridrow < team->strategic_targets.grid_rows";
char surveyFile804[] = "D:\\Dev\\Projects\\DarkReign\\Ai_team.c";
char surveyCondition805[] = "build_gridcolumn < team->strategic_targets.grid_columns";
char surveyFile805[] = "D:\\Dev\\Projects\\DarkReign\\Ai_team.c";
char surveyCondition814[] = "building->buildingtype->type>=0";
char surveyFile814[] = "D:\\Dev\\Projects\\DarkReign\\Ai_team.c";
char surveyCondition815[] = "building->buildingtype->type<BUILD_MAXTYPES";
char surveyFile815[] = "D:\\Dev\\Projects\\DarkReign\\Ai_team.c";
char surveyCondition836[] = "building->buildingtype->type>=0";
char surveyFile836[] = "D:\\Dev\\Projects\\DarkReign\\Ai_team.c";
char surveyCondition837[] = "building->buildingtype->type<BUILD_MAXTYPES";
char surveyFile837[] = "D:\\Dev\\Projects\\DarkReign\\Ai_team.c";
}

struct SurveyCell {
    char unknown00[0x30];
    float enemyBuildings, myBuildings;
};

struct SurveyProfile {
    char unknown00[0x3d0]; // LP64 Aip::building_match_multiplier
    float multiplier[200];
};

struct SurveyTeam {
    int number;
    char unknown04[136 - 4];
    SurveyProfile *profile;       // LP64: 136
    char unknown90[176 - 144];
    int **coverage;               // LP64: 176 (coverage_mask)
    char unknownb8[208 - 184];
    int rows, columns;            // LP64: 208, 212
    SurveyCell ***cells;          // LP64: 216
};

#define CHECK(line, test) \
    if (!(test)) Game_Assert(line, surveyFile##line, surveyCondition##line)

extern "C" void __fastcall provisional_sub_78210(void *, Building *building,
    SurveyTeam *team, int *count, int *maximum)
{
    int row = building->tileY / 8;
    int column = building->tileX / 8;
    CHECK(802, row >= 0);
    CHECK(803, column >= 0);
    CHECK(804, row < team->rows);
    CHECK(805, column < team->columns);
    SurveyCell *cell = team->cells[row][column];
    if (building->team != team->number &&
        g_teamData[team->number].relationships[building->team] == 1) {
        CHECK(814, building->type->typeIndex >= 0);
        CHECK(815, building->type->typeIndex < 200);
        cell->enemyBuildings += team->profile->multiplier[building->type->typeIndex];
        ++*count;
        if (*maximum < cell->enemyBuildings)
            *maximum = (int)cell->enemyBuildings;
        return;
    }

    if (g_teamData[team->number].relationships[building->team] == 4 ||
        building->team == team->number) {
        int left, right;
        int bottom, top;
        int radius = building->visionRange;
        int centerRow = building->tileY;
        int centerColumn = building->tileX;
        left = (centerColumn - radius) / 8;
        if (left < 0) left = 0;
        right = (centerColumn + radius) / 8;
        if (right >= team->columns) right = team->columns - 1;
        top = (centerRow - radius) / 8;
        if (top < 0) top = 0;
        bottom = (centerRow + radius) / 8;
        if (bottom >= team->rows) bottom = team->rows - 1;
        for (int y = top; y <= bottom; ++y)
            for (int x = left; x <= right; ++x)
                team->coverage[y][x] = 1;
    }

    if (team->number == building->team) {
        CHECK(836, building->type->typeIndex >= 0);
        CHECK(837, building->type->typeIndex < 200);
        cell->myBuildings += team->profile->multiplier[building->type->typeIndex];
    }
}

#undef CHECK

struct CounterProfile {
    char unknown00[0xa10]; // LP64 Aip::matchUpType
    UnitType *counterType[200];
    float amount[200];
    float requirement[200];
};
struct CounterTeam {
    int number;
    char unknown04[136 - 4];
    CounterProfile *profile; // LP64: 136
    char unknown4c[200 - 144];
    int maximum;             // LP64: 200 (matches AiTeamView::maximum)
};
struct UnitTeamIterator { alignas(8) unsigned storage[18]; };
extern "C" {
void __fastcall UnitTeamIterator_StartAll(UnitTeamIterator *);
SquadMember *__fastcall UnitTeamIterator_Next(UnitTeamIterator *);
void __fastcall AiTeam_SurveyUnit(void *, SquadMember *, CounterTeam *, int *, int *);
extern char counterCondition753[], counterFile753[];
extern char counterCondition754[], counterFile754[];
extern char counterCondition761[], counterFile761[];
extern char counterCondition762[], counterFile762[];
extern char counterCondition763[], counterFile763[];
extern char counterCondition764[], counterFile764[];
}
#define CHECK(line, test) \
    if (!(test)) Game_Assert(line, counterFile##line, counterCondition##line)

extern "C" int __fastcall provisional_sub_78090(CounterTeam *team, void *context)
{
    int maximum = 0;
    int count = 0;
    UnitTeamIterator iterator;
    for (int i = 0; i < 200; ++i)
        team->profile->requirement[i] = 0.0f;
    UnitTeamIterator_StartAll(&iterator);
    SquadMember *unit;
    while ((unit = UnitTeamIterator_Next(&iterator)) != 0) {
        AiTeam_SurveyUnit(context, unit, team, &count, &maximum);
        if (!unit->visibleToTeam[team->number])
            continue;
        if (g_teamData[team->number].relationships[unit->teamIndex] != 1)
            continue;
        CHECK(753, unit->type->index >= 0);
        CHECK(754, unit->type->index < 200);
        UnitType *counter = team->profile->counterType[unit->type->index];
        if (!counter) continue;
        CHECK(761, counter->index >= 0);
        CHECK(762, counter->index < 200);
        CHECK(763, unit->type->index >= 0);
        CHECK(764, unit->type->index < 200);
        team->profile->requirement[counter->index] +=
            team->profile->amount[unit->type->index];
    }
    team->maximum = maximum;
    return count;
}
