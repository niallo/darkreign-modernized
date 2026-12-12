// Provisional views and helpers for the Aibuild.c command-center placement loop
// at RVA 0x4db40 ([0x4db40, 0x4dd8c), 588 bytes) in GOG 2.1.0.46 DKREIGN.EXE.
// Original function name, struct names, and full struct layouts are unknown;
// only the field offsets observed in the retail routine are modeled here.
#include "aibuild_team_lp64.h"
#include "game_report.h"
#include "linklist.h"
#include <stddef.h>

struct BuildTeam {
    int id;
    unsigned char unknown04[0x288 - 4];
    LinkList unassignedCCs;
#ifdef DR_PORT_LP64
    unsigned char unknown29c[AITEAM_LP64_NEXT_REQUEST_INDEX - (AITEAM_LP64_UNASSIGNED_CCS + sizeof(LinkList))];
#else
    unsigned char unknown29c[0x2f8 - 0x29c];
#endif
    int issuedBuildOrder;
};

struct CommandCenterType {
#ifdef DR_PORT_LP64
    unsigned char unknown0000[4066];
#else
    unsigned char unknown0000[0xfa2];
#endif
    unsigned short buildRequest;
};

struct CommandCenter {
    CommandCenterType *type;
    int id;
    unsigned char unknown08[0x1f8 - 8];
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_504[140];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_504_3[8];
#endif
    int buildPrereq;
    int buildCost;
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_512[8];
#endif
    int unknown200;
    int buildResult;
#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_520[4];
#endif
    int reservation;
};

struct BuildFootprint {
    unsigned int unknownBits : 16;
    signed int width : 4;
    signed int height : 4;
    unsigned int unknownUpperBits : 8;
};

struct PrereqBuildingType {
#ifdef DR_PORT_LP64
    unsigned char unknown000[388];
    int cost;
    unsigned char unknown14c[612 - 392];
    BuildFootprint footprint;
#else
    unsigned char unknown000[0x148];
    int cost;
    unsigned char unknown14c[0x224 - 0x14c];
    BuildFootprint footprint;
#endif
};

struct PrereqUnitType {
#ifdef DR_PORT_LP64
    unsigned char unknown000[440];
#else
    unsigned char unknown000[0x1a8];
#endif
    unsigned short cost;
};

#ifdef DR_PORT_LP64
static_assert(offsetof(BuildTeam, unassignedCCs) == AITEAM_LP64_UNASSIGNED_CCS, "LP64 unassignedCCs");
static_assert(offsetof(BuildTeam, issuedBuildOrder) == AITEAM_LP64_NEXT_REQUEST_INDEX, "LP64 issuedBuildOrder");
static_assert(offsetof(CommandCenterType, buildRequest) == 4066, "LP64 buildRequest");
static_assert(offsetof(CommandCenter, id) == 8, "LP64 CC id");
static_assert(offsetof(CommandCenter, buildPrereq) == 656, "LP64 buildPrereq");
static_assert(offsetof(CommandCenter, unknown200) == 672, "LP64 unknown200");
static_assert(offsetof(CommandCenter, buildResult) == 676, "LP64 buildResult");
static_assert(offsetof(CommandCenter, reservation) == 684, "LP64 reservation");
static_assert(offsetof(PrereqBuildingType, cost) == 388, "LP64 bldg cost");
static_assert(offsetof(PrereqBuildingType, footprint) == 612, "LP64 bldg footprint");
static_assert(offsetof(PrereqUnitType, cost) == 440, "LP64 unit cost");
#endif

struct BuildReservation {
    short x, y, width, height;
};

extern "C" {
int __fastcall Aibuild_EvaluatePlan(BuildTeam *team, int request, int mode,
                                    int *result, int *x, int *y);
int __fastcall Prereq_GetBuildingTypeId(int prereq);
void __fastcall UnitAct_OrderBuild(CommandCenter *center, int order, int x, int y);
unsigned char __fastcall Prereq_IsUnitType(unsigned short prereq);
unsigned char __fastcall Prereq_IsBuilding(unsigned short prereq);
PrereqUnitType *__fastcall Prereq_GetUnitType(unsigned short prereq);
PrereqBuildingType *__fastcall Prereq_GetBuildingType(unsigned short prereq);

extern unsigned char g_buildReservationUsed[][32];
BuildReservation g_buildReservations[9][32] = {};

extern const char aibuildPath701[];
extern const char aibuildPath704[];
extern const char provisional_aibuild_path_1d775c[];
extern const char aibuildPath1624[];
extern const char aibuildGetCC[];
extern const char aibuildNoCC[];
extern const char provisional_aibuild_format_1d7780[];
extern const char aibuildUnknownCost[];
}

static inline CommandCenter *unassignedCC(BuildTeam *team, LinkList *list) {
    CommandCenter *center = static_cast<CommandCenter *>(List_At(list, 0));
    if (center) {
        g_reportFile = aibuildPath701;
        g_reportLine = 701;
        Game_Report(0x100, aibuildGetCC, team->id, center->id);
    } else {
        g_reportFile = aibuildPath704;
        g_reportLine = 704;
        Game_Report(0x100, aibuildNoCC, team->id);
    }
    return center;
}

static inline int reserveBuildSite(int team, short x, short y, short width, short height) {
    int slot = 0;
    while (slot < 32 && g_buildReservationUsed[team][slot])
        ++slot;
    if (slot < 32) {
        g_buildReservations[team][slot].x = x;
        g_buildReservationUsed[team][slot] = 1;
        g_buildReservations[team][slot].y = y;
        g_buildReservations[team][slot].width = width;
        g_buildReservations[team][slot].height = height;
        return slot;
    }
    return -1;
}

static inline int buildCost(int prereq) {
    int cost;
    if (Prereq_IsUnitType(prereq)) {
        cost = Prereq_GetUnitType(prereq)->cost;
    } else if (Prereq_IsBuilding(prereq)) {
        cost = Prereq_GetBuildingType(prereq)->cost;
    } else {
        cost = 1000000000;
        g_reportFile = aibuildPath1624;
        g_reportLine = 1624;
        Game_Report(1, aibuildUnknownCost, prereq);
    }
    return cost;
}

extern "C" void __fastcall sub_4db40(BuildTeam *team) {
    LinkList *unassigned = &team->unassignedCCs;
    int issued;
    do {
        issued = 0;
        CommandCenter *center = unassignedCC(team, unassigned);
        if (center) {
            int result, x, y;
            int prereq = Aibuild_EvaluatePlan(team, center->type->buildRequest, 0, &result, &x, &y);
            if (prereq) {
                UnitAct_OrderBuild(center, Prereq_GetBuildingTypeId(prereq), x, y);
                PrereqBuildingType *type = Prereq_GetBuildingType(prereq);
                int height = type->footprint.height + 4;
                int width = type->footprint.width + 4;
                center->reservation = reserveBuildSite(team->id, x - 2, y - 2, width, height);

                g_reportFile = provisional_aibuild_path_1d775c;
                g_reportLine = 735;
                Game_Report(0x100, provisional_aibuild_format_1d7780, team->id, center->id);
                List_RemoveFirst(unassigned, center);

                center->buildCost = buildCost(prereq);
                issued = 1;
                center->buildPrereq = prereq;
                center->buildResult = result;
                team->issuedBuildOrder = issued;
            }
        }
    } while (issued);
}
