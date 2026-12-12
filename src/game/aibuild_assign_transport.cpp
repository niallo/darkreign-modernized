// LP64 override for src/aibuild_assign_transport.cpp (RVAs 0x4e0a0, 0x4e030).
// Uses canonical LP64 AiTeam::unassignedTransports (+688) & assignedTransports (+728),
// Building/BuildingType (building_full.h: resources=+452, id=+144), and SquadMember
// (id=+8, weights/cargo=+76, resource=+688, producerId=+692, destinationId=+696).
#include "aibuild_team_lp64.h"
#include "building_full.h"
#include "game_report.h"
#include "linklist.h"
#include <stddef.h>

struct AiAssignmentTeam {
    int id;
    char unknown[AITEAM_LP64_UNASSIGNED_TRANSPORTS - 4];
    LinkList unassigned;                // LP64: 688
    LinkList assigned;                  // LP64: 728
};

struct AiAssignmentTransport {
    void *type;
    int id;                             // LP64: 8
    unsigned char gap0c[76 - 12];
    int weights[5];                     // LP64: 76 (SquadMember::cargo[5])
    unsigned char gap60[688 - 96];
    int resource;                       // LP64: 688 (i386 +0x20c)
    int producerId;                     // LP64: 692 (i386 +0x210)
    int destinationId;                  // LP64: 696 (i386 +0x214)
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiAssignmentTeam, unassigned) == AITEAM_LP64_UNASSIGNED_TRANSPORTS,
              "LP64 unassigned");
static_assert(offsetof(AiAssignmentTeam, assigned) == AITEAM_LP64_ASSIGNED_TRANSPORTS,
              "LP64 assigned");
static_assert(offsetof(AiAssignmentTransport, id) == 8, "LP64 id");
static_assert(offsetof(AiAssignmentTransport, weights) == 76, "LP64 cargo/weights");
static_assert(offsetof(AiAssignmentTransport, resource) == 688, "LP64 resource");
static_assert(offsetof(AiAssignmentTransport, producerId) == 692, "LP64 producerId");
static_assert(offsetof(AiAssignmentTransport, destinationId) == 696, "LP64 destinationId");
static_assert(offsetof(BuildingType, resources) == 452, "LP64 BuildingType::resources");
static_assert(offsetof(Building, id) == 144, "LP64 Building::id");
#endif

struct AiAssignmentRequestState { int assigned, needed, score; };
struct AiAssignmentRequest {
    int unknown[2], producerId;
    AiAssignmentRequestState team[9];
};

extern "C" {
extern LinkList g_resourceLists[2];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int List_Contains(LinkList *, void *);
Building *Resource_FindById(int id);
Building *provisional_sub_6dcd0(AiAssignmentTransport *, Building *);
void Unit_AssignTransport(AiAssignmentTransport *, Building *, Building *);
extern const char text_1d7830[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d7854[] = "UnassignedTransportGet team %d transport %d\n";
extern const char text_1d7884[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d78a8[] = "UnassignedTransportGet team %d no transport\n";
extern const char text_1d7934[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d7958[] = "AIBuild_UnassignedTransportRemove team %d transport %d\n";
extern const char text_1d7a10[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d7a34[] = "AIBuild_AssignedTransportAdd team %d Transport %d\n";
extern const char text_1d84e0[] = "producer_type >= 0";
extern const char text_1d84f4[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d8518[] = "producer_type < AIBUILD_RESOURCES";
extern const char text_1d853c[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
extern const char text_1d8560[] = "the_team";
extern const char text_1d856c[] = "D:\\Dev\\Projects\\DarkReign\\Aibuild.c";
}

static inline AiAssignmentTransport *unassignedTransport(AiAssignmentTeam *team, LinkList *unassigned) {
    AiAssignmentTransport *transport = (AiAssignmentTransport *)List_At(unassigned, 0);
    if (transport) {
        g_reportFile = text_1d7830;
        g_reportLine = 813;
        Game_Report(0x100, text_1d7854, team->id, transport->id);
    } else {
        g_reportFile = text_1d7884;
        g_reportLine = 816;
        Game_Report(0x100, text_1d78a8, team->id);
    }
    return transport;
}

extern "C" void provisional_sub_4e0a0(AiAssignmentTeam *team) {
    if (!team) Game_Assert(4198, text_1d856c, text_1d8560);
    int teamId = team->id;
    LinkList *unassigned = &team->unassigned;
    AiAssignmentTransport *transport = unassignedTransport(team, unassigned);
    if (!transport) return;
    AiAssignmentRequest *best = 0;
    int bestScore = 0;
    for (LinkList *list = g_resourceLists; list < g_resourceLists + 2; ++list) {
        int index = 0;
        AiAssignmentRequest *entry;
        do {
            entry = (AiAssignmentRequest *)List_At(list, index);
            if (entry) {
                if (!Resource_FindById(entry->producerId)) entry = 0;
            }
            if (entry) {
                ++index;
                if (entry->team[teamId].needed && !entry->team[teamId].assigned
                        && (!best || entry->team[teamId].score > bestScore)) {
                    bestScore = entry->team[teamId].score;
                    best = entry;
                }
            }
        } while (entry);
    }
    Building *producer = best ? Resource_FindById(best->producerId) : 0;
    if (!producer) return;
    Building *destination = provisional_sub_6dcd0(transport, producer);
    if (!destination) return;
    int resource = -1;
    for (int i = 0; i < 2; ++i)
        if (producer->type->resources[i].rateFlag > 0) resource = i;
    transport->resource = resource;
    if (resource < 0) Game_Assert(4162, text_1d84f4, text_1d84e0);
    if (resource >= 2) Game_Assert(4163, text_1d853c, text_1d8518);
    for (int j = 0; j < 5; ++j)
        if (resource != j) transport->weights[j] = 0;
    Unit_AssignTransport(transport, producer, destination);
    if (List_Contains(unassigned, transport)) {
        g_reportFile = text_1d7934;
        g_reportLine = 851;
        Game_Report(0x100, text_1d7958, team->id, transport->id);
        List_RemoveFirst(unassigned, transport);
    }
    transport->producerId = producer->id;
    transport->destinationId = destination->id;
    g_reportFile = text_1d7a10;
    g_reportLine = 952;
    Game_Report(0x100, text_1d7a34, team->id, transport->id);
    List_Prepend(&team->assigned, transport);
    best->team[teamId].assigned = 1;
}

extern "C" void __fastcall provisional_Aibuild_c_routine_at_0x4e030(
    AiAssignmentTransport *transport, Building *producer)
{
    int resource = -1;
    for (int i = 0; i < 2; ++i)
        if (producer->type->resources[i].rateFlag > 0) resource = i;
    transport->resource = resource;
    if (resource < 0) Game_Assert(4162, text_1d84f4, text_1d84e0);
    if (resource >= 2) Game_Assert(4163, text_1d853c, text_1d8518);
    for (int j = 0; j < 5; ++j)
        if (resource != j) transport->weights[j] = 0;
}
