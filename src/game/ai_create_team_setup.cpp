// LP64 override for src/ai_create_team_setup.cpp (AI_Init, RVA 0x88220).
// Aligns AiParticipationUnit (id=8, teamIndex=24, primaryParticipation=272,
// secondaryParticipation=284) and AiBuilding (id=144, teamIndex=148) with LP64 layouts,
// and passes (void *)(dr_iptr)unit->id to List_Contains for Special Forces lookup.
#include "dr_types.h"
#include "game_report.h"
#include "linklist.h"
#include "retail_strings.h"
#include "team_data.h"
#include <stddef.h>
#include <string.h>

struct AiTeam;

struct AiMap {
    AiTeam *team[9];
    int height;
    int width;
    int cellSize;
    int field30;
    int field34;
};

struct AiParticipationState {
    int enabled;
    int mode;
    int pending;
};

struct AiParticipationUnit {
    void *type;
    int id;                     // LP64: 8
    int field08;
    int moveLevel;
#ifdef DR_PORT_LP64
    unsigned char pad20[4];
    unsigned char teamIndex;    // LP64: 24
    unsigned char pad25[272 - 25];
#else
    unsigned char teamIndex;
    unsigned char unknown11[0xc8 - 0x11];
#endif
    AiParticipationState primaryParticipation;   // LP64: 272
    AiParticipationState secondaryParticipation; // LP64: 284
};

struct AiBuilding {
#ifdef DR_PORT_LP64
    unsigned char unknown00[144];
    int id;                     // LP64: 144
    unsigned char pad148[4];
    int teamIndex;              // LP64: 152
#else
    unsigned char unknown00[0x4c];
    int id;
    int teamIndex;
#endif
};

struct AiSpecialForce {
    int unknownHeader;
    LinkList unitIds;
    int teamIndex;
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiParticipationUnit, id) == 8, "LP64 id");
static_assert(offsetof(AiParticipationUnit, teamIndex) == 24, "LP64 teamIndex");
static_assert(offsetof(AiParticipationUnit, primaryParticipation) == 272, "LP64 activeTenacity");
static_assert(offsetof(AiParticipationUnit, secondaryParticipation) == 284, "LP64 tenacity");
static_assert(offsetof(AiBuilding, id) == 144, "LP64 Building::id");
static_assert(offsetof(AiBuilding, teamIndex) == 152, "LP64 Building::team");
#endif

struct TeamIterator {
    int opaque[16];
};

extern "C" {
extern int g_aiInitialized;
extern int g_mapWidth;
extern int g_mapHeight;
extern AiMap *creditTeams;
extern int g_aiActiveTeamFlags[9];
extern LinkList g_aiSpecialForces;

extern const char g_aiInitBeginsFile[];
extern const char g_aiInitBeginsMessage[];
extern const char g_aiInitNotInitializedExpr[];
extern const char g_aiInitAssertFile[];
extern const char g_aiInitControlFile[];
extern const char g_aiInitControlFormat[];
extern const char g_aiCreateTeamReportFile[];
extern const char g_aiCreateTeamReportFmt[];
extern const char g_aiCreateTeamAssertExpr[];
extern const char g_aiCreateTeamAssertFile[];
extern const char g_aiPartReportFile[];
extern const char g_aiPartReportFormat[];
extern const char g_aiPartUnitExpression[];
extern const char g_aiPartUnitAssertFile[];
extern const char g_aiPartForceExpression[];
extern const char g_aiPartForceAssertFile[];
extern const char g_aiPartIgnoredFile[];
extern const char g_aiPartIgnoredFormat[];
extern const char g_aiBuildingReportFile[];
extern const char g_aiBuildingReportFormat[];
extern const char g_aiInitTeamsCreatedFile[];
extern const char g_aiInitTeamsCreatedMessage[];
extern const char g_aiInitEndsFile[];
extern const char g_aiInitEndsMessage[];

void __fastcall Game_Assert(int line, const char *file, const char *expr);
AiMap * __fastcall provisional_sub_256f0(int width, int height, int cellSize);
void __fastcall Aibuild_DumpResources(void);
void __fastcall AI_Match_Init(void);
void __fastcall provisional_sub_62390(int height, int width);
AiTeam * __fastcall AiTeam_Create(AiMap *aiMap, int team, int active);
void __fastcall UnitTeamIterator_Start(TeamIterator *it, int team, int relMask, int moveType);
AiParticipationUnit * __fastcall UnitTeamIterator_Next(TeamIterator *it);
void __fastcall BuildTeamIterator_Start(TeamIterator *it, int team, int relMask);
AiBuilding * __fastcall BuildTeamIterator_Next(TeamIterator *it);
int __fastcall List_Contains(LinkList *list, void *item);
void __fastcall Ai_RegisterUnitParticipation(AiParticipationUnit *unit);
void __fastcall AiParts_AddBuilding(AiBuilding *building);
int __fastcall NetSession_IsActive(void);
}

static inline void Ai_PartIntoTeamLocal(AiParticipationUnit *unit) {
    g_reportFile = DR_STR(g_aiPartReportFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 161;
    Game_Report(
        256,
        DR_STR(g_aiPartReportFormat, "AI   Team %d Unit %d"),
        static_cast<unsigned int>(unit->teamIndex),
        unit->id);
    if (!unit)
        DR_ASSERT_AT(1816, g_aiPartUnitAssertFile, g_aiPartUnitExpression, "unit");

    AiSpecialForce *sf = 0;
    int i;
    int found = 0;
    for (i = 0; i < g_aiSpecialForces.count && !found; ++i) {
        sf = static_cast<AiSpecialForce *>(List_At(&g_aiSpecialForces, i));
        if (!sf)
            DR_ASSERT_AT(1824, g_aiPartForceAssertFile, g_aiPartForceExpression, "sf");
        if (static_cast<unsigned int>(unit->teamIndex) == static_cast<unsigned int>(sf->teamIndex) &&
            List_Contains(&sf->unitIds, reinterpret_cast<void *>(static_cast<dr_iptr>(unit->id)))) {
            found = 1;
        }
    }

    if (found && sf) {
        unit->primaryParticipation.enabled = 0;
        unit->secondaryParticipation.enabled = 0;
        unit->primaryParticipation.pending = 0;
        unit->secondaryParticipation.pending = 0;
        unit->primaryParticipation.mode = 2;
        unit->secondaryParticipation.mode = 2;
        g_reportFile = DR_STR(g_aiPartIgnoredFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 176;
        Game_Report(
            256,
            DR_STR(g_aiPartIgnoredFormat, "AI_PartIntoTeam: Special Force Unit %d ignored\n"),
            unit->id);
    } else {
        Ai_RegisterUnitParticipation(unit);
    }
}

static inline void Ai_CreateTeamLocal(int team, int active) {
    g_reportFile = DR_STR(g_aiCreateTeamReportFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 209;
    Game_Report(256, DR_STR(g_aiCreateTeamReportFmt, "AI   About to create team %d\n"), team);

    creditTeams->team[team] = AiTeam_Create(creditTeams, team, active);
    if (!creditTeams->team[team])
        DR_ASSERT_AT(211, g_aiCreateTeamAssertFile, g_aiCreateTeamAssertExpr, "AI_map->team[team]");

    TeamIterator it;
    UnitTeamIterator_Start(&it, team, 0, 6);
    AiParticipationUnit *unit;
    while ((unit = UnitTeamIterator_Next(&it)) != 0)
        Ai_PartIntoTeamLocal(unit);

    BuildTeamIterator_Start(&it, team, 0);
    AiBuilding *building;
    while ((building = BuildTeamIterator_Next(&it)) != 0) {
        g_reportFile = DR_STR(g_aiBuildingReportFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 190;
        Game_Report(
            256,
            DR_STR(g_aiBuildingReportFormat, "AI   Team %d Building %d"),
            building->teamIndex,
            building->id);
        AiParts_AddBuilding(building);
    }
}

extern "C" void __fastcall AI_Init(void) {
    g_reportFile = DR_STR(g_aiInitBeginsFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 244;
    Game_Report(256, DR_STR(g_aiInitBeginsMessage, "AI::AI_Init Begins"));

    if (g_aiInitialized)
        DR_ASSERT_AT(249, g_aiInitAssertFile, g_aiInitNotInitializedExpr, "!ai_game_initialised");
    g_aiInitialized = 1;

    int mapWidthCells = (g_mapWidth + 7) / 8;
    int mapHeightCells = (g_mapHeight + 7) / 8;
    creditTeams = provisional_sub_256f0(mapWidthCells, mapHeightCells, 8);

    for (int idx = 0; idx < 9; ++idx) {
        g_reportFile = DR_STR(g_aiInitControlFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 261;
        Game_Report(
            256,
            DR_STR(g_aiInitControlFormat, "aicontrol[%d] = %d\n"),
            idx,
            g_teamData[idx].type == 2);
    }

    Aibuild_DumpResources();
    AI_Match_Init();
    provisional_sub_62390(creditTeams->height, creditTeams->width);
    memset(g_aiActiveTeamFlags, 0, sizeof(g_aiActiveTeamFlags));

    for (int team = 0; team < 9; ++team) {
        if (g_teamData[team].type == 2) {
            Ai_CreateTeamLocal(team, 1);
        } else if (g_teamData[team].type == 1 && NetSession_IsActive()) {
            Ai_CreateTeamLocal(team, 0);
        }
    }

    g_reportFile = DR_STR(g_aiInitTeamsCreatedFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 297;
    Game_Report(256, DR_STR(g_aiInitTeamsCreatedMessage, "AI   All AI Teams created and units added\n"));

    g_reportFile = DR_STR(g_aiInitEndsFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 298;
    Game_Report(256, DR_STR(g_aiInitEndsMessage, "AI::AI_Init Ends"));
}
