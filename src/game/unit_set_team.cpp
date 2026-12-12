// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA [0x73e90, 0x73ffc) (364 bytes).
// Provisional symbol: provisional_sub_73e90 (@provisional_sub_73e90@8).
// Source provenance: D:\Dev\Projects\DarkReign\Unitinit.c (lines 1324-1325, with inlined
// team list helpers from lines 63-64 and 85).

#include <string.h>

#include "retail_strings.h"
#include "sortdisp.h"
#include "team_data.h"
#include "unit.h"
#include "unit_part.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern const char g_unitSetTeamCondition[];
extern const char g_unitSetTeamFile[];
extern const char g_unitSetTeamOffMapCondition[];
extern const char g_unitSetTeamOffMapFile[];
extern const char g_unitTeamRemoveCondition[];
extern const char g_unitTeamRemoveFile[];
extern const char g_unitTeamRemoveHeadCondition[];
extern const char g_unitTeamRemoveHeadFile[];
extern const char g_unitTeamInsertCondition[];
extern const char g_unitTeamInsertFile[];
}

static inline SquadMember *&teamNext(SquadMember *unit) {
    return *reinterpret_cast<SquadMember **>(reinterpret_cast<unsigned char *>(unit) + 736);
}

static inline SquadMember *&teamPrevious(SquadMember *unit) {
    return *reinterpret_cast<SquadMember **>(reinterpret_cast<unsigned char *>(unit) + 744);
}

static inline SquadMember **teamOffMapListHead(unsigned team) {
    return reinterpret_cast<SquadMember **>(g_teamData[team].unknownE0);
}

static inline void unlinkTeamUnit(SquadMember *unit, SquadMember **first) {
    if (!unit)
        DR_ASSERT_FILE_AT(63, g_unitTeamRemoveFile, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c",
                          g_unitTeamRemoveCondition, "u");
    if (!*first)
        DR_ASSERT_FILE_AT(64, g_unitTeamRemoveHeadFile, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c",
                          g_unitTeamRemoveHeadCondition, "*first");
    if (teamPrevious(unit))
        teamNext(teamPrevious(unit)) = teamNext(unit);
    if (teamNext(unit))
        teamPrevious(teamNext(unit)) = teamPrevious(unit);
    if (*first == unit)
        *first = teamNext(unit);
    teamNext(unit) = 0;
    teamPrevious(unit) = 0;
}

static inline void linkTeamUnit(SquadMember *unit, SquadMember **first) {
    if (!unit)
        DR_ASSERT_FILE_AT(85, g_unitTeamInsertFile, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c",
                          g_unitTeamInsertCondition, "u");
    SquadMember *next = *first;
    teamPrevious(unit) = 0;
    teamNext(unit) = next;
    if (*first)
        teamPrevious(*first) = unit;
    *first = unit;
}

extern "C" void __fastcall Unit_SetTeam(SquadMember *unit, int team) {
    if (!unit)
        DR_ASSERT_FILE_AT(1324, g_unitSetTeamFile, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c",
                          g_unitSetTeamCondition, "u");
    if (unit->flags & 2)
        DR_ASSERT_FILE_AT(1325, g_unitSetTeamOffMapFile, "D:\\Dev\\Projects\\DarkReign\\Unitinit.c",
                          g_unitSetTeamOffMapCondition, "!u->onmap");

    unlinkTeamUnit(unit, teamOffMapListHead(unit->teamIndex));

    for (UnitPart *part = unit->parts; part; part = part->next)
        part->display->palette = team;

    unit->teamIndex = static_cast<unsigned char>(team);
    memset(unit->displayTeamForViewer, static_cast<unsigned char>(team), sizeof(unit->displayTeamForViewer));

    linkTeamUnit(unit, teamOffMapListHead(unit->teamIndex));
}
