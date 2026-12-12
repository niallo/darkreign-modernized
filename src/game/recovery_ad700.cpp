#include "dr_types.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0xad700, 0xad837) (311 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c (provisional queue symbol provisional_sub_ad700).
// Selects all units on g_viewTeam currently following the selected global trail
// (order == 9 and trail pointer == &g_teamData[g_viewTeam].globalTrails[g_igiSelectedGlobalTrailNum]),
// then plays g_msgUnitSelect if any unit was selected or g_msgNoUnitSelect otherwise.

#include "retail_strings.h"
#include "team_data_trails.h"
#include "unit_full.h"

struct UnitTeamIterator {
    unsigned storage[16];
};

#include "unitlist_layout.h"
using IgiUnitList = UnitList;

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
void __fastcall provisional_ListInsert(IgiUnitList *list, SquadMember *unit,
                                unsigned unitId, int teamIndex);                // RVA 0x53c10
void *__fastcall UnitList_FindById(IgiUnitList *list, unsigned unitId);         // RVA 0x540a0
void __fastcall UnitList_Reset(IgiUnitList *list);                              // RVA 0x540d0
SquadMember *__fastcall UnitList_GetFirst(IgiUnitList *list);                   // RVA 0x54250
void __fastcall Gamemsg_Play(void *messageId);                                    // RVA 0x63940
void __fastcall UnitTeamIterator_Start(UnitTeamIterator *iterator, int team,
                                       int relationshipMask, int movementType); // RVA 0x6b590
SquadMember *__fastcall UnitTeamIterator_Next(UnitTeamIterator *iterator);      // RVA 0x6b6f0
void __fastcall IgiEvnt_SetMode(int mode);                                      // RVA 0xade00

extern void *g_msgUnitSelect;                  // RVA 0x318324
extern void *g_msgNoUnitSelect;                // RVA 0x318328
extern IgiUnitList g_igiSelectedUnits;       // RVA 0x343cfc
extern SquadMember *g_igiSelectedUnit;   // RVA 0x343d80
extern int g_igiSelectedGlobalTrailNum;      // RVA 0x34727c
extern int g_viewTeam;                       // RVA 0x34d664

extern const char g_igiAssertCondGlobalTrailIndex[];     // RVA 0x1f8cb8: "index < TACTICS_GLOBALTRAILS"
extern const char retail_source_path_001f8cd8[];         // RVA 0x1f8cd8: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondAddSelectedUnit[];      // RVA 0x1f867c: "u"
extern const char retail_source_path_001f8680[];         // RVA 0x1f8680: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern const char g_igiAssertCondInsertSelectedUnit[];   // RVA 0x1f8654: "u"
extern const char g_igiEvntAssertFileLine355[];          // RVA 0x1f8658: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
}

static inline void InsertSelectedUnit(SquadMember *u)
{
    if (!u) {
        DR_ASSERT_AT(355, g_igiEvntAssertFileLine355, g_igiAssertCondInsertSelectedUnit, "u");
    }
    provisional_ListInsert(&g_igiSelectedUnits, u, u->id, u->teamIndex);
    g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);
}

static inline void AddSelectedUnitIfAbsent(SquadMember *u)
{
    if (!u) {
        DR_ASSERT_AT(377, retail_source_path_001f8680, g_igiAssertCondAddSelectedUnit, "u");
    }
    if (!UnitList_FindById(&g_igiSelectedUnits, u->id)) {
        InsertSelectedUnit(u);
    }
}

extern "C" void __fastcall IgiEvnt_SelectGlobalTrailUnits(int index)
{
    UnitTeamIterator iterator;
    SquadMember *u;

    if (index >= TACTICS_GLOBALTRAILS) {
        DR_ASSERT_FILE_AT(
            1275,
            retail_source_path_001f8cd8,
            "D:\\Dev\\Projects\\DarkReign\\Igievnt.c",
            g_igiAssertCondGlobalTrailIndex,
            "index < TACTICS_GLOBALTRAILS");
    }

    IgiEvnt_SetMode(0);
    UnitList_Reset(&g_igiSelectedUnits);
    g_igiSelectedUnit = UnitList_GetFirst(&g_igiSelectedUnits);

    UnitTeamIterator_Start(&iterator, g_viewTeam, 0, 6);
    while ((u = UnitTeamIterator_Next(&iterator)) != 0) {
        if (u->order == 9 &&
            *reinterpret_cast<TrailList **>(&u->field6c) == &g_teamData[g_viewTeam].globalTrails[g_igiSelectedGlobalTrailNum]) {
            AddSelectedUnitIfAbsent(u);
        }
    }

    if (g_igiSelectedUnit) {
        Gamemsg_Play(g_msgUnitSelect);
    } else {
        Gamemsg_Play(g_msgNoUnitSelect);
    }
}
