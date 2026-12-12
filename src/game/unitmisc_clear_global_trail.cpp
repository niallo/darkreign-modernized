#include "dr_types.h"
#include "retail_strings.h"
#include "team_data_trails.h"
#include "unit_full.h"

struct UnitTeamIterator {
    unsigned storage[16];
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall UnitTeamIterator_Start(
    UnitTeamIterator *iterator, int team, int relationshipMask, int movementType);
SquadMember *__fastcall UnitTeamIterator_Next(UnitTeamIterator *iterator);
void __fastcall provisional_sub_a0e40(SquadMember *unit);

extern const char g_unitMiscTeamRangeCondition[];
extern const char g_unitMiscTeamRangeFile[];
extern const char g_unitMiscGlobalTrailIndexCondition[];
extern const char g_unitMiscGlobalTrailIndexFile[];
}

/*
 * UnitMisc_ClearGlobalTrail (RVA 0x6e2c0, 158 bytes, [0x6e2c0, 0x6e35e))
 * Provisional queue symbol: provisional_sub_6e2c0
 * Source clue: D:\Dev\Projects\DarkReign\Unitmisc.c (lines 1184, 1185)
 *
 * Clears the team's global trail list at index and resets orders for every
 * unit on that team currently following that trail (order == 9 and
 * field6c == (unsigned)trail).
 */
extern "C" void __fastcall UnitMisc_ClearGlobalTrail(int team, int index) {
    UnitTeamIterator iterator;
    TrailList *trail;
    SquadMember *unit;

    if (team < 0 || team >= 9) {
        DR_ASSERT_FILE_AT(
            1184,
            g_unitMiscTeamRangeFile,
            "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c",
            g_unitMiscTeamRangeCondition,
            "team >= 0 && team < TEAM_MAXTEAMS");
    }
    if (index < 0 || index >= TACTICS_GLOBALTRAILS) {
        DR_ASSERT_FILE_AT(
            1185,
            g_unitMiscGlobalTrailIndexFile,
            "D:\\Dev\\Projects\\DarkReign\\Unitmisc.c",
            g_unitMiscGlobalTrailIndexCondition,
            "index >=0 && index < TACTICS_GLOBALTRAILS");
    }

    trail = &g_teamData[team].globalTrails[index];
    provisional_sub_56590(trail);

    UnitTeamIterator_Start(&iterator, team, 0, 6);
    while ((unit = UnitTeamIterator_Next(&iterator)) != 0) {
        if (unit->order == 9 && unit->field6c == (dr_uptr)trail) {
            provisional_sub_a0e40(unit);
        }
    }
}
