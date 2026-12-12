// LP64 override for src/aibuild_unassigned_cc.cpp (RVAs 0x4a7c0, 0x4a810).
// Uses canonical LP64 AiTeam::unassignedCCs (+648) and SquadMember::id (+8).
#include "aibuild_team_lp64.h"
#include "game_report.h"
#include "linklist.h"
#include <stddef.h>

struct ProvisionalOwner {
    int reportValue;
    char unknown04[AITEAM_LP64_UNASSIGNED_CCS - 4];
    LinkList list;
};

struct ProvisionalItem {
    void *type;
    int reportValue; // LP64: 8 (SquadMember::id)
};

#ifdef DR_PORT_LP64
static_assert(offsetof(ProvisionalOwner, list) == AITEAM_LP64_UNASSIGNED_CCS, "LP64 unassignedCCs");
static_assert(offsetof(ProvisionalItem, reportValue) == 8, "LP64 SquadMember::id");
#endif

extern "C" {
extern const char provisional_path_1d7710[];
extern const char provisional_format_1d7734[];

void __fastcall provisional_Aibuild_c_routine_at_0x4a7c0(
    ProvisionalOwner *owner, ProvisionalItem *item)
{
    g_reportFile = provisional_path_1d7710;
    g_reportLine = 721;
    Game_Report(256, provisional_format_1d7734, owner->reportValue,
                item->reportValue);
    List_Prepend(&owner->list, item);
}

extern const char provisional_aibuild_path_1d775c[] =
    "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char provisional_aibuild_format_1d7780[] =
    "AIBuild_UnassignedCCRemove team %d CC %d\n";

void __fastcall provisional_Aibuild_c_routine_at_0x4a810(
    ProvisionalOwner *team, ProvisionalItem *cc)
{
    g_reportFile = provisional_aibuild_path_1d775c;
    g_reportLine = 735;
    Game_Report(256, provisional_aibuild_format_1d7780, team->reportValue, cc->reportValue);
    List_RemoveFirst(&team->list, cc);
}
}
