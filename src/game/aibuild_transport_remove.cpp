// LP64 override for src/aibuild_transport_remove.cpp (RVAs 0x4a9d0, 0x4a980).
// Uses canonical LP64 AiTeam::unassignedTransports (+688) and SquadMember::id (+8).
#include "aibuild_team_lp64.h"
#include "game_report.h"
#include "linklist.h"
#include <stddef.h>

extern "C" {
int __fastcall List_Contains(LinkList *, void *);
extern const char aibuildTransportRemoveFile[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char aibuildTransportRemoveFormat[] =
    "AIBuild_UnassignedTransportRemove team %d transport %d\n";

struct AibuildUnassignedTeamView {
    int number;
    unsigned char pad04[AITEAM_LP64_UNASSIGNED_TRANSPORTS - 4];
    LinkList unassignedTransports;
};

struct AibuildTransportIdView {
    void *type;
    int id; // LP64: 8 (SquadMember::id)
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AibuildUnassignedTeamView, unassignedTransports) == AITEAM_LP64_UNASSIGNED_TRANSPORTS,
              "LP64 unassignedTransports");
static_assert(offsetof(AibuildTransportIdView, id) == 8, "LP64 SquadMember::id");
#endif

void __fastcall provisional_sub_4a9d0(AibuildUnassignedTeamView *team, AibuildTransportIdView *transport)
{
    LinkList *list = &team->unassignedTransports;
    if (List_Contains(list, transport)) {
        g_reportFile = aibuildTransportRemoveFile;
        g_reportLine = 851;
        Game_Report(0x100, aibuildTransportRemoveFormat, team->number, transport->id);
        List_RemoveFirst(list, transport);
    }
}

extern const char provisional_path_1d78d8[];
extern const char provisional_format_1d78fc[];

void __fastcall provisional_Aibuild_c_routine_at_0x4a980(AibuildUnassignedTeamView *team, AibuildTransportIdView *transport)
{
    g_reportFile = provisional_path_1d78d8;
    g_reportLine = 833;
    Game_Report(256, provisional_format_1d78fc,
                team->number, transport->id);
    List_Prepend(&team->unassignedTransports, transport);
}
}
