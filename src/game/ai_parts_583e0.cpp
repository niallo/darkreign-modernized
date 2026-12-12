#include "dr_types.h"
// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x583e0, 0x584c4) (228 bytes), source unit Ai_parts.c.
// Queue symbol: @provisional_sub_583e0@4.
// Semantic name AiParts_SubtractUnit is derived from the Ai_parts.c source path
// strings, the subtract_unit/team/the_squad assertions (lines 179, 183, 263, 201),
// and the extra-squad diagnostic at line 206.

#include <stddef.h>
#include "game_report.h"
#include "linklist.h"
#include "retail_strings.h"
#include "squad.h"
#include "unit.h"

struct ListCell {
    void *value;
    ListCell *next;
    ListCell *previous;
};

// Local view of the AI team record (corresponds to SquadOwner in include/squad.h,
// exposing the LinkList at +0x08 that is currently opaque in SquadOwner::unknown04).
struct AiPartsTeamView {
    int index;
    int unknown04;
    LinkList unassignedUnits;
    LinkList list1c;
    LinkList squads;
};

DR_I386_SIZE_CHECK(AiPartsTeamUnassignedOffsetCheck, offsetof(AiPartsTeamView, unassignedUnits) == 0x08);
DR_I386_SIZE_CHECK(AiPartsTeamSquadsHeadOffsetCheck, offsetof(AiPartsTeamView, squads) + offsetof(LinkList, head) == 0x3c);
DR_I386_SIZE_CHECK(AiPartsUnitTeamIndexOffsetCheck, offsetof(SquadMember, teamIndex) == 0x10);
DR_I386_SIZE_CHECK(AiPartsUnitSquadOffsetCheck, offsetof(SquadMember, squad) == 0x1ec);
DR_I386_SIZE_CHECK(AiPartsSquadMembersOffsetCheck, offsetof(Squad, members) == 0x08);

extern "C" {
extern AiPartsTeamView **creditTeams; // RVA 0x1eb7e8

extern const char g_aiPartsSubtractUnitExpr[];         // RVA 0x1de9dc
extern const char g_aiPartsSubtractUnitFile[];         // RVA 0x1de9ec
extern const char g_aiPartsTeamExpr[];                 // RVA 0x1dea14
extern const char g_aiPartsTeamFile[];                 // RVA 0x1dea1c
extern const char g_aiPartsDetachUnitExpr[];           // RVA 0x1deafc
extern const char g_aiPartsDetachUnitFile[];           // RVA 0x1deb0c
extern const char g_aiPartsSquadExpr[];                // RVA 0x1dea44
extern const char g_aiPartsSquadFile[];                // RVA 0x1dea50
extern const char g_aiPartsExtraSquadReportFile[];     // RVA 0x1dea78
extern const char g_aiPartsExtraSquadReportFormat[];   // RVA 0x1deaa0

void __fastcall Game_Assert(int line, const char *file, const char *expression);
int __fastcall List_RemoveAll(LinkList *list, void *value);
}

static inline void detachUnitFromSquad(SquadMember *subtract_unit) {
    if (!(unsigned long)subtract_unit) {
        DR_ASSERT_FILE_AT(
            263,
            g_aiPartsDetachUnitFile,
            "D:\\Dev\\Projects\\DarkReign\\Ai_parts.c",
            g_aiPartsDetachUnitExpr,
            "subtract_unit");
    }
    if (subtract_unit->squad) {
        List_RemoveFirst(&subtract_unit->squad->members, subtract_unit);
        subtract_unit->squad = 0;
    }
}

extern "C" void __fastcall AiParts_SubtractUnit(SquadMember *subtract_unit) {
    if (!subtract_unit) {
        DR_ASSERT_FILE_AT(
            179,
            g_aiPartsSubtractUnitFile,
            "D:\\Dev\\Projects\\DarkReign\\Ai_parts.c",
            g_aiPartsSubtractUnitExpr,
            "subtract_unit");
    }

    AiPartsTeamView *team = creditTeams[subtract_unit->teamIndex];
    if (!team) {
        DR_ASSERT_FILE_AT(
            183,
            g_aiPartsTeamFile,
            "D:\\Dev\\Projects\\DarkReign\\Ai_parts.c",
            g_aiPartsTeamExpr,
            "team");
    }

    detachUnitFromSquad(subtract_unit);
    List_RemoveFirst(&team->unassignedUnits, subtract_unit);

    for (ListCell *cell = team->squads.head; cell != 0; cell = cell->next) {
        Squad *the_squad = (Squad *)cell->value;
        if (!the_squad) {
            DR_ASSERT_FILE_AT(
                201,
                g_aiPartsSquadFile,
                "D:\\Dev\\Projects\\DarkReign\\Ai_parts.c",
                g_aiPartsSquadExpr,
                "the_squad");
        }

        int removedCount = List_RemoveAll(&the_squad->members, subtract_unit);
        if (removedCount) {
            g_reportFile = DR_STR(g_aiPartsExtraSquadReportFile, "D:\\Dev\\Projects\\DarkReign\\Ai_parts.c");
            g_reportLine = 206;
            Game_Report(
                1,
                DR_STR(g_aiPartsExtraSquadReportFormat, "Unit %6d appears in extra squad %d times."),
                subtract_unit->id,
                removedCount);
        }
    }
}
