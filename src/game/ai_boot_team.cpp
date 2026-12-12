// LP64 override for src/ai_boot_team.cpp (Ai_BootTeam, RVA 0x887f0).
// Aligns AiTeam::prespent_credits (+236) & credits (+248), AiUnit (id=8, teamIndex=24,
// fieldC8..DC=272..292), AiBuilding (id=144, teamIndex=148, state=152), and
// SpecialForceEntry (LinkList unitIds).
#include "aibuild_team_lp64.h"
#include "dr_types.h"
#include "game_report.h"
#include "linklist.h"
#include "retail_strings.h"
#include "team_data.h"
#include <stddef.h>

struct AiTeam {
    int team;
    int active;
#ifdef DR_PORT_LP64
    unsigned char unknown08[AITEAM_LP64_PRESPENT - 8];
    int prespent_credits;   // LP64: 236
    void *accounts;         // LP64: 240..247
    int credits;            // LP64: 248
#else
    unsigned char unknown08[0xf4 - 0x08];
    int prespent_credits;
    int credits;
#endif
};

struct AiUnit {
    void *type;
    int id;                 // LP64: 8
    int field08;
    int moveLevel;
#ifdef DR_PORT_LP64
    unsigned char pad20[4];
    unsigned char teamIndex;// LP64: 24
    unsigned char pad25[272 - 25];
#else
    unsigned char teamIndex;
    unsigned char unknown11[0xc8 - 0x11];
#endif
    int fieldC8;
    int fieldCC;
    int fieldD0;
    int fieldD4;
    int fieldD8;
    int fieldDC;
};

struct AiBuilding {
#ifdef DR_PORT_LP64
    unsigned char unknown00[144];
    int id;                 // LP64: 144
    unsigned char pad148[4];
    int teamIndex;          // LP64: 152
    int state;              // LP64: 156
#else
    unsigned char unknown00[0x4c];
    int id;
    int teamIndex;
    int state;
#endif
};

struct SpecialForceEntry {
    int unknown00;
    LinkList unitList;
    int teamIndex;
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiTeam, prespent_credits) == AITEAM_LP64_PRESPENT, "LP64 prespent");
static_assert(offsetof(AiTeam, credits) == AITEAM_LP64_CREDIT, "LP64 credits");
static_assert(offsetof(AiUnit, id) == 8, "LP64 id");
static_assert(offsetof(AiUnit, teamIndex) == 24, "LP64 teamIndex");
static_assert(offsetof(AiUnit, fieldC8) == 272, "LP64 activeTenacity");
static_assert(offsetof(AiBuilding, id) == 144, "LP64 Building::id");
static_assert(offsetof(AiBuilding, teamIndex) == 152, "LP64 Building::team");
static_assert(offsetof(AiBuilding, state) == 156, "LP64 Building::state");
#endif

struct TeamIterator {
    int opaque[16];
};

extern "C" {
extern int g_gameTick;
extern AiTeam **creditTeams;
extern int g_aiActiveTeamFlags[];
extern LinkList g_aiSpecialForces;

extern const char d_1eb800[];
extern const char d_1eb820[];
extern const char d_1eb838[];
extern const char d_1eb858[];
extern const char d_1eb888[];
extern const char d_1eb8a8[];
extern const char d_1eba58[];
extern const char d_1eba78[];
extern const char d_1eba98[];
extern const char d_1ebab8[];
extern const char d_1ebad8[];
extern const char d_1ebae4[];
extern const char d_1ebb04[];
extern const char d_1ebb24[];
extern const char d_1ebb50[];
extern const char d_1ebb70[];
extern const char d_1ebb98[];
extern const char d_1ebbc0[];
extern const char d_1ebda4[];
extern const char g_aiSourceFilePath[];
extern const char d_1ebe34[];
extern const char g_aiTeamValidSourceFilePath[];
extern const char d_1ecb40[];
extern const char g_aiPartUnitAssertFile[];
extern const char d_1ecb68[];
extern const char g_aiPartForceAssertFile[];

void __fastcall Game_Assert(int line, const char *file, const char *expr);
void __fastcall BuildQueue_Clear();
void __fastcall BuildTeamIterator_Start(TeamIterator *it, int team, int relMask);
AiBuilding * __fastcall BuildTeamIterator_Next(TeamIterator *it);
void __fastcall Building_Destroy(AiBuilding *building);
void __fastcall Build_CancelProduction(AiBuilding *building);
void __fastcall UnitTeamIterator_Start(TeamIterator *it, int team, int relMask, int moveType);
AiUnit * __fastcall UnitTeamIterator_Next(TeamIterator *it);
void __fastcall provisional_sub_a0e40(AiUnit *unit);
int __fastcall List_Contains(LinkList *list, void *item);
void __fastcall Ai_RegisterUnitParticipation(AiUnit *unit);
void __fastcall AiParts_AddBuilding(AiBuilding *building);
void __fastcall provisional_sub_4e880(int team);
void __fastcall Igievnt_NotifyEvent(int mode);
}

static inline void Ai_Trace(const char *file, int line, int category, const char *msg) {
    g_reportFile = file;
    g_reportLine = line;
    Game_Report(category, msg);
}

static inline void Ai_MarkTeamActive(int team, TeamData *teamRow) {
    if (team < 0 || team >= 9)
        DR_ASSERT_AT(576, g_aiSourceFilePath, d_1ebda4, "(team >= 0) && (team < TEAM_MAXTEAMS)");
    if (team < 0 || team >= 9)
        DR_ASSERT_AT(603, g_aiTeamValidSourceFilePath, d_1ebe34, "(team >= 0) && (team < TEAM_MAXTEAMS)");
    if (creditTeams[team] && teamRow->type == 2 && !g_aiActiveTeamFlags[team])
        g_aiActiveTeamFlags[team] = 1;
}

static inline void Ai_PartIntoTeam(AiUnit *unit) {
    g_reportFile = DR_STR(d_1eb800, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 161;
    Game_Report(
        256,
        DR_STR(d_1eb820, "AI   Team %d Unit %d"),
        static_cast<unsigned int>(unit->teamIndex),
        unit->id);
    if (!unit)
        DR_ASSERT_AT(1816, g_aiPartUnitAssertFile, d_1ecb40, "unit");

    SpecialForceEntry *sf = 0;
    int found = 0;
    for (int i = 0; i < g_aiSpecialForces.count && !found; ++i) {
        sf = static_cast<SpecialForceEntry *>(List_At(&g_aiSpecialForces, i));
        if (!sf)
            DR_ASSERT_AT(1824, g_aiPartForceAssertFile, d_1ecb68, "sf");
        if (static_cast<unsigned int>(unit->teamIndex) == static_cast<unsigned int>(sf->teamIndex) &&
            List_Contains(&sf->unitList, reinterpret_cast<void *>(static_cast<dr_iptr>(unit->id)))) {
            found = 1;
        }
    }

    if (found && sf) {
        unit->fieldC8 = 0;
        unit->fieldD4 = 0;
        unit->fieldD0 = 0;
        unit->fieldDC = 0;
        unit->fieldCC = 2;
        unit->fieldD8 = 2;
        g_reportFile = DR_STR(d_1eb838, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 176;
        Game_Report(
            256,
            DR_STR(d_1eb858, "AI_PartIntoTeam: Special Force Unit %d ignored\n"),
            unit->id);
    } else {
        Ai_RegisterUnitParticipation(unit);
    }
}

extern "C" void __fastcall Ai_BootTeam(int team) {
    g_reportFile = DR_STR(d_1eba58, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 320;
    Game_Report(4, DR_STR(d_1eba78, "AI Booting team %d on cycle %d"), team, g_gameTick);

    TeamData *teamRow = &g_teamData[team];
    if (teamRow->type != 1)
        DR_ASSERT_AT(324, d_1ebab8, d_1eba98, "teamdata[team].type == TT_HUMAN");

    AiTeam *the_team = creditTeams[team];
    if (!the_team)
        DR_ASSERT_AT(326, d_1ebae4, d_1ebad8, "the_team");

    BuildQueue_Clear();

    TeamIterator it;
    BuildTeamIterator_Start(&it, team, 0);
    AiBuilding *building;
    while ((building = BuildTeamIterator_Next(&it)) != 0) {
        if (building->state == 2) {
            Ai_Trace(
                DR_STR(d_1ebb04, "D:\\Dev\\Projects\\DarkReign\\Ai.c"),
                339,
                4,
                DR_STR(d_1ebb24, "  AI removing building under construction"));
            Building_Destroy(building);
        } else if (building->state == 7) {
            Ai_Trace(
                DR_STR(d_1ebb50, "D:\\Dev\\Projects\\DarkReign\\Ai.c"),
                344,
                4,
                DR_STR(d_1ebb70, "  AI removing building under upgrade"));
            Building_Destroy(building);
        } else if (building->state == 6) {
            Build_CancelProduction(building);
        }
    }

    UnitTeamIterator_Start(&it, team, 0, 6);
    AiUnit *unit;
    while ((unit = UnitTeamIterator_Next(&it)) != 0)
        provisional_sub_a0e40(unit);

    teamRow->type = 2;
    the_team->active = 1;
    Ai_MarkTeamActive(team, teamRow);

    UnitTeamIterator_Start(&it, team, 0, 6);
    while ((unit = UnitTeamIterator_Next(&it)) != 0)
        Ai_PartIntoTeam(unit);

    BuildTeamIterator_Start(&it, team, 0);
    while ((building = BuildTeamIterator_Next(&it)) != 0) {
        g_reportFile = DR_STR(d_1eb888, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 190;
        Game_Report(
            256,
            DR_STR(d_1eb8a8, "AI   Team %d Building %d"),
            building->teamIndex,
            building->id);
        AiParts_AddBuilding(building);
    }

    if (the_team->prespent_credits)
        DR_ASSERT_AT(379, d_1ebbc0, d_1ebb98, "the_team->aibuild.prespent_credits == 0");

    the_team->credits = g_teamData[the_team->team].funds;
    provisional_sub_4e880(team);
    Igievnt_NotifyEvent(2);
}
