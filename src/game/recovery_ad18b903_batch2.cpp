#include "dr_types.h"
#include "file_record.h"
#include "orders_payload_views.h"
#include "team_data_trails.h"
#include "unit_full.h"
#include <string.h>
// Lane DRAIN-ad18b903-batch2 (GOG 2.1.0.46 DKREIGN.EXE, profile vc42-squad).
//
// Recovered units (RVA, size, queue symbol -> semantic name):
//   0x4a900 119 provisional_sub_4a900 -> Aibuild_UnassignedTransportGet  (Aibuild.c lines 813/816)
//   0x5b470  65 provisional_sub_5b470 -> RegionStats_Reset
//   0x65d80  61 provisional_sub_65d80 -> SaveTree_FindByAddress
//   0x65dc0  68 provisional_sub_65dc0 -> SaveTree_FindById
//   0x710c0  24 provisional_sub_710c0 -> Str_Length
//   0x7e600  63 provisional_sub_7e600 -> Endcond_IsFlagSet
//   0xcde60  42 provisional_sub_cde60 -> Orders_CountUsedSlots
//   0xceea0  48 provisional_sub_ceea0 -> Orders_ExecuteBuild
//   0xcef10  45 provisional_sub_cef10 -> Orders_ResetTeamUnitLists
//   0xceff0  67 provisional_sub_ceff0 -> Orders_ExecuteAddWaypoint
//   0xcf040  43 provisional_sub_cf040 -> Orders_ExecuteUnload
//   0xcfb70  52 provisional_sub_cfb70 -> Orders_ExecuteAttachedOrder
// Field names for the order records are provisional views of fields observed
// in these bodies only; the record owners and original names are unknown.

#include "game_report.h"
#include "linklist.h"
#include "region_stats.h"
#include "retail_strings.h"
#include "save_tree_node.h"
#include "unitlist.h"
#include "unitlist_layout.h"

struct SquadMember;

extern "C" {

// ---- 0x4a900 -------------------------------------------------------------
struct AibuildTransport {
    int unknown00;
    int id;
};

extern const char text_1d7830[]; // RVA 0x1d7830 "D:\\Dev\\Projects\\DarkReign\\Aibuild.c"
extern const char text_1d7854[]; // RVA 0x1d7854 "UnassignedTransportGet team %d transport %d\n"
extern const char text_1d7884[]; // RVA 0x1d7884 "D:\\Dev\\Projects\\DarkReign\\Aibuild.c"
extern const char text_1d78a8[]; // RVA 0x1d78a8 "UnassignedTransportGet team %d no transport\n"
}

struct AibuildTeam {
    int id;
    unsigned char unknown04[0x29c - 4];
    LinkList unassignedTransports; // +0x29c
};

extern "C" {

// RVA 0x4a900: returns the first unassigned transport of the team (or null) and logs it.
AibuildTransport *__fastcall Aibuild_UnassignedTransportGet(AibuildTeam *team)
{
    AibuildTransport *transport =
        (AibuildTransport *)List_At(&team->unassignedTransports, 0);
    if (transport) {
        g_reportFile = DR_STR(text_1d7830, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
        g_reportLine = 813;
        Game_Report(0x100, DR_STR(text_1d7854, "UnassignedTransportGet team %d transport %d\n"),
                    team->id, transport->id);
    } else {
        g_reportFile = DR_STR(text_1d7884, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
        g_reportLine = 816;
        Game_Report(0x100, DR_STR(text_1d78a8, "UnassignedTransportGet team %d no transport\n"),
                    team->id);
    }
    return transport;
}

// ---- 0x5b470 -------------------------------------------------------------
// RVA 0x5b470: initialises the accumulator fields of one region record so that
// the bounding-box search (min = 1000, max = -1) can start from empty.
void __fastcall RegionStats_Reset(int index)
{
    RegionStats *stats = &g_regionStats[index];
    stats->cellCount = 0;
    stats->minRow = 1000;
    stats->maxRow = -1;
    stats->minColumn = 1000;
    stats->maxColumn = -1;
    stats->rowSum = 0;
    stats->columnSum = 0;
}

// ---- 0x65d80 / 0x65dc0 ---------------------------------------------------
extern SaveTreeNode *g_saveTreeHead, *g_saveTreeNil; // RVA 0x235710 / 0x235714

// RVA 0x65d80: binary-search the save tree by block data address (unsigned).
SaveTreeNode *__fastcall SaveTree_FindByAddress(unsigned address)
{
    int found = 0;
    SaveTreeNode *node = g_saveTreeHead;
    while (!found && node != g_saveTreeNil) {
        unsigned key = (dr_uptr)node->data;
        if (address < key)
            node = node->left;
        else if (address == key)
            found = 1;
        else
            node = node->right;
    }
    return found ? node : 0;
}

// RVA 0x65dc0: binary-search the save tree by the 20-bit handle number.
SaveTreeNode *__fastcall SaveTree_FindById(unsigned number)
{
    int found = 0;
    SaveTreeNode *node = g_saveTreeHead;
    while (!found && node != g_saveTreeNil) {
        unsigned key = node->id.number;
        if (number < key)
            node = node->left;
        else if (number == key)
            found = 1;
        else
            node = node->right;
    }
    return found ? node : 0;
}

// ---- 0x710c0 -------------------------------------------------------------
// RVA 0x710c0: strlen-equivalent.
int __fastcall Str_Length(const char *text)
{
    int length = 0;
    while (*text++)
        ++length;
    return length;
}

// ---- 0x7e600 -------------------------------------------------------------
extern int g_endcondBitMasks_1ea3b0[8];          // RVA 0x1ea3b0
extern unsigned char g_endcondFlags_319258[];    // RVA 0x319258

struct EndcondFlagRef {
    unsigned char unknown00[8];
    int index; // +0x08, flag number
};

// RVA 0x7e600: tests flag bit `index` of the endcond flag byte array.
// The first (ECX) argument is unused by the retail body.
int __fastcall Endcond_IsFlagSet(int unused, const EndcondFlagRef *ref)
{
    int index = ref->index;
    int set = 0;
    unsigned char byte = g_endcondFlags_319258[index / 8];
    if (g_endcondBitMasks_1ea3b0[index % 8] & byte)
        set = 1;
    return set != 0;
}

// ---- 0xcde60 -------------------------------------------------------------
struct OrdersSlot {
    int owner;
    int field04;
    int field08;
};
struct OrdersSlotHolder {
    unsigned char unknown00[0x110];
    OrdersSlot slots[4]; // +0x110, stride 0xc
};

// RVA 0xcde60: counts the occupied slot entries (the extra +0x138 test is the
// second word of the last slot).
int __fastcall Orders_CountUsedSlots(OrdersSlotHolder *holder)
{
    int count = 0;
    if (holder->slots[3].field04)
        count = 1;
    OrdersSlot *slot = holder->slots;
    for (int i = 4; i != 0; --i) {
        if (slot->owner)
            ++count;
        ++slot;
    }
    return count;
}

// ---- 0xceea0 / 0xcf040 / 0xcfb70 order handlers --------------------------
SquadMember *__fastcall Unit_FindByIdAndTeam(int unitId, int team); // 0x6cba0
void __fastcall UnitAct_OrderBuild(SquadMember *unit, int selector, int x, int y); // 0xa1830
void __fastcall Unit_UnloadPassengers(SquadMember *unit);          // 0x6e4b0
void __fastcall Unit_UnloadFirstHeldUnit(SquadMember *unit);       // 0x6e6e0
void __fastcall provisional_Unitmisc_c_routine_at_0x6fd10(SquadMember *unit, int x, int y); // 0x6fd10

struct BuildOrderPayload {
    unsigned char selector;      // payload +0x00
    unsigned char unknown01;
    unsigned short unknown02;
    int unitId;                  // payload +0x04
    unsigned short x;            // payload +0x08
    unsigned short y;            // payload +0x0a
};

// RVA 0xceea0
void __fastcall Orders_ExecuteBuild(FileRecord *order)
{
    const BuildOrderPayload *p = &ORDERS_PAYLOAD(const BuildOrderPayload, order);
    SquadMember *unit = Unit_FindByIdAndTeam(p->unitId, order->flags);
    if (unit)
        UnitAct_OrderBuild(unit, p->selector, p->x, p->y);
}

struct UnloadOrderPayload {
    unsigned char passengersOnly; // payload +0x00
    unsigned char unknown01[3];
    int unitId;                   // payload +0x04
};

// RVA 0xcf040: unloads all passengers, or only the first held unit.
void __fastcall Orders_ExecuteUnload(FileRecord *order)
{
    const UnloadOrderPayload *p = &ORDERS_PAYLOAD(const UnloadOrderPayload, order);
    SquadMember *unit = Unit_FindByIdAndTeam(p->unitId, order->flags);
    if (unit) {
        if (p->passengersOnly)
            Unit_UnloadPassengers(unit);
        else
            Unit_UnloadFirstHeldUnit(unit);
    }
}

struct AttachedOrderPayload {
    int unitId;                  // payload +0x00
    unsigned short x;            // payload +0x04
    unsigned short y;            // payload +0x06
};

// RVA 0xcfb70: forwards to the attached-value order when the unit has an attachment.
void __fastcall Orders_ExecuteAttachedOrder(FileRecord *order)
{
    const AttachedOrderPayload *p = &ORDERS_PAYLOAD(const AttachedOrderPayload, order);
    SquadMember *unit = Unit_FindByIdAndTeam(p->unitId, order->flags);
    if (unit) {
        void *attached = 0;
        memcpy(&attached, unit->unknowne4 + (0xf8 - 0xe4), sizeof(attached));
        if (attached)
            provisional_Unitmisc_c_routine_at_0x6fd10(unit, p->x, p->y);
    }
}

// ---- 0xcef10 -------------------------------------------------------------
extern UnitList g_fileRecordLists1[9]; // RVA 0x317830
extern UnitList g_fileRecordLists2[9]; // RVA 0x3178a0

// RVA 0xcef10: empties both unit lists of the record's team.
void __fastcall Orders_ResetTeamUnitLists(FileRecord *order)
{
    UnitList_Reset(&g_fileRecordLists1[order->flags]);
    UnitList_Reset(&g_fileRecordLists2[order->flags]);
}

// ---- 0xceff0 -------------------------------------------------------------
struct WaypointOrderPayload {
    unsigned char trailIndex; // payload +0x00
    unsigned char flags;      // payload +0x01
    unsigned short a;         // payload +0x02
    unsigned short b;         // payload +0x04
    unsigned short c;         // payload +0x06
};

void *__fastcall provisional_Trail_AppendWaypoint(TrailList *trail, int flags, int a, int b, int c); // 0x56710

// RVA 0xceff0
void __fastcall Orders_ExecuteAddWaypoint(FileRecord *order)
{
    const WaypointOrderPayload *p = &ORDERS_PAYLOAD(const WaypointOrderPayload, order);
    provisional_Trail_AppendWaypoint(&g_teamData[order->flags].globalTrails[p->trailIndex],
                         p->flags, p->a, p->b, p->c);
}

} // extern "C"
