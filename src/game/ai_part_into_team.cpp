#include "dr_types.h"
// Independently authored bounded hypothesis for decoded GOG 2.1.0.46
// DKREIGN.EXE RVA [0x87e70,0x87fa2); old queue name provisional_sub_87e70.
// AI_PartIntoTeam is supported by its diagnostic. Not an admitted owner type:
// parent must promote the six AI words into the shared SquadMember declaration.
#include "unit.h"
#include "linklist.h"
#include "game_report.h"
#include "retail_strings.h"
#include <stddef.h>

// Meaning of individual words is provisional. Names describe the observed
// paired state transformation, not recovered original declarations.
struct AiParticipationState { int enabled; int mode; int pending; };
struct AiParticipationUnit {
    UnitType *type;
    int id;
    int field08;
    int moveLevel;
#ifdef DR_PORT_LP64
    unsigned char pad20[4];
    unsigned char teamIndex;
    unsigned char unknown19[272 - 25];
#else
    unsigned char teamIndex;
    unsigned char unknown11[0xc8 - 0x11];
#endif
    AiParticipationState primaryParticipation;
    AiParticipationState secondaryParticipation;
};
#ifdef DR_PORT_LP64
static_assert(offsetof(AiParticipationUnit, id) == 8, "LP64 id");
static_assert(offsetof(AiParticipationUnit, teamIndex) == 24, "LP64 teamIndex");
static_assert(offsetof(AiParticipationUnit, primaryParticipation) == 272, "LP64 activeTenacity");
static_assert(offsetof(AiParticipationUnit, secondaryParticipation) == 284, "LP64 tenacity");
#endif
struct AiSpecialForce {
    int unknownHeader;
    LinkList unitIds;
    int teamIndex;
};
DR_I386_SIZE_CHECK(AiPrimaryOffsetCheck, offsetof(AiParticipationUnit, primaryParticipation) == 0xc8);
DR_I386_SIZE_CHECK(AiSecondaryOffsetCheck, offsetof(AiParticipationUnit, secondaryParticipation) == 0xd4);
DR_I386_SIZE_CHECK(AiSpecialForceTeamCheck, offsetof(AiSpecialForce, teamIndex) == 0x18);
extern "C" {
extern LinkList g_aiSpecialForces; // RVA 0x318a90, count is shared LinkList +8
extern const char g_aiPartReportFile[], g_aiPartReportFormat[];
extern const char g_aiPartUnitExpression[], g_aiPartUnitAssertFile[];
extern const char g_aiPartForceExpression[], g_aiPartForceAssertFile[];
extern const char g_aiPartIgnoredFile[], g_aiPartIgnoredFormat[];
void __fastcall Game_Assert(int line, const char *file, const char *expression);
int __fastcall List_Contains(LinkList *list, void *value);
// Semantic alias proposal for @f_89050@4 / @provisional_sub_89050@4.
// Address and ECX unit argument supported by retail, original name unknown.
void __fastcall Ai_RegisterUnitParticipation(SquadMember *unit);
}
extern "C" void __fastcall Ai_PartIntoTeam(AiParticipationUnit *unit) {
    g_reportFile = DR_STR(g_aiPartReportFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 161;
    Game_Report(256, DR_STR(g_aiPartReportFormat, "AI   Team %d Unit %d"),
                (unsigned int)unit->teamIndex, unit->id);
    // Integer pointer test preserves the observed late null diagnostic under
    // pinned VC4.2 despite the preceding loads. Other profiles unverified.
    if (!(unsigned long)unit)
        DR_ASSERT_AT(1816, g_aiPartUnitAssertFile, g_aiPartUnitExpression, "unit");
    int found = 0;
    AiSpecialForce *force = 0;
    for (int index = 0; index < g_aiSpecialForces.count && !found; ++index) {
        force = (AiSpecialForce *)List_At(&g_aiSpecialForces, index);
        if (!force)
            DR_ASSERT_AT(1824, g_aiPartForceAssertFile, g_aiPartForceExpression, "sf");
        if ((unsigned int)unit->teamIndex == (unsigned int)force->teamIndex &&
            List_Contains(&force->unitIds, (void *)(dr_iptr)unit->id))
            found = 1;
    }
    if (found && force) {
        unit->primaryParticipation.enabled = 0;
        unit->secondaryParticipation.enabled = 0;
        unit->primaryParticipation.pending = 0;
        unit->secondaryParticipation.pending = 0;
        unit->primaryParticipation.mode = 2;
        unit->secondaryParticipation.mode = 2;
        g_reportFile = DR_STR(g_aiPartIgnoredFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
        g_reportLine = 176;
        Game_Report(256, DR_STR(g_aiPartIgnoredFormat,
                    "AI_PartIntoTeam: Special Force Unit %d ignored\n"), unit->id);
    } else {
        Ai_RegisterUnitParticipation((SquadMember *)unit);
    }
}
