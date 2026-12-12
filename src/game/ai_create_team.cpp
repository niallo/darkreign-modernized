// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x87ff0, 0x88215) (549 bytes).
// Original source unit clue: D:\Dev\Projects\DarkReign\Ai.c (lines 209..211, plus inlined
// Ai_PartIntoTeam and building registration helpers at lines 161..190, 1816, 1824).
// Provisional symbol provenance: provisional_sub_87ff0.
// Local struct views (AiTeam, AiUnit, AiBuilding, SpecialForceEntry, TeamIterator) are
// provisional beyond the accessed offsets.

#include "game_report.h"
#include "retail_strings.h"

struct AiTeam;

struct AiUnit {
    void *type;
    void *id;
    unsigned char unknown08[0x10 - 0x08];
    unsigned char teamIndex;
    unsigned char unknown11[0xc8 - 0x11];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_200_0[32];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_200_1[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_200_2[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_200_3[8];
#endif
    int fieldC8;
    int fieldCC;
    int fieldD0;
    int fieldD4;
    int fieldD8;
    int fieldDC;
};

struct AiBuilding {
    unsigned char unknown00[0x4c];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_76_0[68];
#endif
    int id;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_1[4];
#endif
    int teamIndex;
};

struct SpecialForceEntry {
    unsigned char unknown00[0x04];
    unsigned char unitList[0x14];
    int teamIndex;
};

struct TeamIterator {
    int opaque[16];
};

extern "C" {
extern AiTeam **creditTeams; // RVA 0x1eb7e8 (AI_map, starts with AiTeam *team[9])
extern char g_aiSpecialForces[];                   // RVA 0x318a90 (special-force list header)
extern int d_318a98;                      // RVA 0x318a98 (special-force list count)

// Externally bound retail .data string symbols (verified via DR_STR / DR_ASSERT_AT).
extern const char g_aiCreateTeamReportFile[]; // RVA 0x1eb8c4 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiCreateTeamReportFmt[];  // RVA 0x1eb8e4 ("AI   About to create team %d\n")
extern const char g_aiCreateTeamAssertExpr[]; // RVA 0x1eb904 ("AI_map->team[team]")
extern const char g_aiCreateTeamAssertFile[]; // RVA 0x1eb918 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char d_1eb800[];
extern const char d_1eb820[];
extern const char d_1eb838[];
extern const char d_1eb858[];
extern const char d_1eb888[];
extern const char d_1eb8a8[];
extern const char d_1ecb40[];
extern const char g_aiPartUnitAssertFile[];
extern const char d_1ecb68[];
extern const char g_aiPartForceAssertFile[];

void __fastcall Game_Assert(int line, const char *file, const char *expr);
AiTeam * __fastcall AiTeam_Create(void *aiMap, int team, int active); // RVA 0x77870
void __fastcall UnitTeamIterator_Start(TeamIterator *it, int team, int relMask, int moveType);
AiUnit * __fastcall UnitTeamIterator_Next(TeamIterator *it);
void __fastcall BuildTeamIterator_Start(TeamIterator *it, int team, int relMask);
AiBuilding * __fastcall BuildTeamIterator_Next(TeamIterator *it);
SpecialForceEntry * __fastcall List_At(void *list, int index);
int __fastcall List_Contains(void *list, void *item);
void __fastcall Ai_RegisterUnitParticipation(AiUnit *unit);         // RVA 0x89050
void __fastcall AiParts_AddBuilding(AiBuilding *building); // RVA 0x58250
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

    SpecialForceEntry *sf;
    int found = 0;
    for (int i = 0; i < d_318a98 && !found; ++i) {
        sf = List_At(g_aiSpecialForces, i);
        if (!sf)
            DR_ASSERT_AT(1824, g_aiPartForceAssertFile, d_1ecb68, "sf");
        if (static_cast<unsigned int>(unit->teamIndex) == static_cast<unsigned int>(sf->teamIndex) &&
            List_Contains(sf->unitList, unit->id)) {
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

extern "C" void __fastcall Ai_CreateTeam(int team, int active) {
    g_reportFile = DR_STR(g_aiCreateTeamReportFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 209;
    Game_Report(256, DR_STR(g_aiCreateTeamReportFmt, "AI   About to create team %d\n"), team);

    creditTeams[team] = AiTeam_Create(creditTeams, team, active);
    if (!creditTeams[team])
        DR_ASSERT_AT(211, g_aiCreateTeamAssertFile, g_aiCreateTeamAssertExpr, "AI_map->team[team]");

    TeamIterator it;
    UnitTeamIterator_Start(&it, team, 0, 6);
    AiUnit *unit;
    while ((unit = UnitTeamIterator_Next(&it)) != 0)
        Ai_PartIntoTeam(unit);

    BuildTeamIterator_Start(&it, team, 0);
    AiBuilding *building;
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
}
