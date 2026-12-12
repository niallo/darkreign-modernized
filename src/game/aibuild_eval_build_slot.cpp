// LP64 override for src/aibuild_eval_build_slot.cpp (Aibuild_UnassignTransportsForBuilding, RVA 0x4ac00).
// Uses canonical LP64 AiTeam::unassignedTransports (+688) and assignedTransports (+728),
// and SquadMember (id=+8, teamIndex=+24, resourceType=+688, producerId=+692, destinationId=+696).
#include "aibuild_team_lp64.h"
#include "game_report.h"
#include "linklist.h"
#include "retail_strings.h"
#include <stddef.h>

struct AiBuildResourceSlot {
    int assigned;
    int needed;
    int score;
};

struct AiBuildResourceEntry {
    int x;
    int y;
    int buildingId;
    AiBuildResourceSlot teams[9];
};

struct AiBuildTransport {
    void *unitType;
    int id;                             // LP64: 8
    unsigned char pad0c[24 - 12];
    unsigned char teamIndex;            // LP64: 24
    unsigned char pad19[688 - 25];
    int resourceType;                   // LP64: 688
    int producerId;                     // LP64: 692
    int destinationId;                  // LP64: 696
};

struct AiBuildTeam {
    int id;
    char reserved04[AITEAM_LP64_UNASSIGNED_TRANSPORTS - 4];
    LinkList unassignedTransports;      // LP64: 688
    LinkList assignedTransports;        // LP64: 728
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiBuildTransport, id) == 8, "LP64 id");
static_assert(offsetof(AiBuildTransport, teamIndex) == 24, "LP64 teamIndex");
static_assert(offsetof(AiBuildTransport, resourceType) == 688, "LP64 resourceType");
static_assert(offsetof(AiBuildTransport, producerId) == 692, "LP64 producerId");
static_assert(offsetof(AiBuildTransport, destinationId) == 696, "LP64 destinationId");
static_assert(offsetof(AiBuildTeam, unassignedTransports) == AITEAM_LP64_UNASSIGNED_TRANSPORTS,
              "LP64 unassignedTransports");
static_assert(offsetof(AiBuildTeam, assignedTransports) == AITEAM_LP64_ASSIGNED_TRANSPORTS,
              "LP64 assignedTransports");
#endif

extern "C" {
int __fastcall List_Contains(LinkList *list, void *value);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_sub_a0e40(AiBuildTransport *transport);
void *__fastcall Resource_FindById(int buildingId);

extern AiBuildTeam **creditTeams;
LinkList g_resourceLists[2] = {};

extern const char g_aibuildTransportAssertExpr[];
extern const char g_aibuildTransportAssertFile[];
extern const char g_aibuildAssignedRemoveFile[];
extern const char aibuildRemovalFormat[];
extern const char g_aibuildUnassignedAddFile[];
extern const char g_aibuildUnassignedAddFormat[];
}

static inline AiBuildResourceEntry *GetResourceEntry(int resourceType, int index)
{
    AiBuildResourceEntry *entry =
        (AiBuildResourceEntry *)List_At(&g_resourceLists[resourceType], index);
    if (entry && !Resource_FindById(entry->buildingId))
        entry = 0;
    return entry;
}

static inline void RemoveAssignedTransport(AiBuildTeam *team, AiBuildTransport *transport)
{
    LinkList *assigned = &team->assignedTransports;
    if (List_Contains(assigned, transport)) {
        g_reportFile = DR_STR(
            g_aibuildAssignedRemoveFile,
            "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
        g_reportLine = 975;
        Game_Report(
            0x100,
            DR_STR(
                aibuildRemovalFormat,
                "AIBuild_AssignedTransportRemove team %d transport %d\n"),
            team->id,
            transport->id);
        List_RemoveFirst(assigned, transport);

        int resourceType = transport->resourceType;
        int index = 0;
        int done = 0;
        do {
            AiBuildResourceEntry *entry = GetResourceEntry(resourceType, index);
            if (!entry) {
                done = 1;
            } else {
                if (entry->buildingId == transport->producerId) {
                    entry->teams[team->id].assigned = 0;
                    done = 1;
                }
                ++index;
            }
        } while (!done);
    }
}

static inline void AddUnassignedTransport(AiBuildTeam *team, AiBuildTransport *transport)
{
    g_reportFile = DR_STR(
        g_aibuildUnassignedAddFile,
        "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
    g_reportLine = 833;
    Game_Report(
        0x100,
        DR_STR(
            g_aibuildUnassignedAddFormat,
            "AIBuild_UnassignedTransportAdd team %d Transport %d\n"),
        team->id,
        transport->id);
    List_Prepend(&team->unassignedTransports, transport);
}

extern "C" void __fastcall Aibuild_UnassignTransportsForBuilding(int buildingId)
{
    for (int teamIndex = 0; teamIndex < 9; ++teamIndex) {
        AiBuildTeam *team = creditTeams[teamIndex];
        if (team) {
            for (int index = team->assignedTransports.count - 1; index >= 0; --index) {
                AiBuildTransport *transport =
                    (AiBuildTransport *)List_At(&team->assignedTransports, index);
                if (!transport) {
                    DR_ASSERT_FILE_AT(
                        1030,
                        g_aibuildTransportAssertFile,
                        "D:\\Dev\\Projects\\DarkReign\\Aibuild.c",
                        g_aibuildTransportAssertExpr,
                        "transport");
                }
                if (transport->producerId == buildingId ||
                    transport->destinationId == buildingId) {
                    provisional_sub_a0e40(transport);
                    RemoveAssignedTransport(
                        creditTeams[transport->teamIndex], transport);
                    AddUnassignedTransport(
                        creditTeams[transport->teamIndex], transport);
                }
            }
        }
    }
}
