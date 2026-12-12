#include "state_views.h"
// GOG 2.1.0.46 DKREIGN.EXE decoded [0xd0640, 0xd14c8) (3720 bytes).
// Orders.c (@Orders_DispatchNextCommand@0): dequeues the next FileRecord from
// g_fileRecordChain2, logs optional trace and sync checksum fields, discards
// orders from non-human teams, dispatches commands 0..71 via switch, frees the
// record back to g_fileRecordFreeList, and returns 1 (or 0 when queue is empty).

#include "building_full.h"
#include "file_record.h"
#include "game_error.h"
#include "game_report.h"
#include "orders_payload_views.h"
#include "retail_strings.h"
#include "team_data_trails.h"
#include "unit_id.h"
#include "unitlist.h"
#include "unitlist_layout.h"

struct UnitType;

struct UnitListNode {
    UnitId id;
    UnitListNode *next;
};

struct UnitListIterator {
    unsigned char storage[64];
};

// Local view of Unit/SquadMember covering the fields accessed by Orders_DispatchNextCommand
// without modifying shared headers.
struct OrdersUnit {
    UnitType *type;                                   // +0x00
    int id;                                           // +0x04
    int field08;                                      // +0x08
    int moveLevel;                                    // +0x0c

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[4];
#endif
    unsigned char teamIndex;                          // +0x10
    unsigned char unknown11[0xf8 - 0x11];             // +0x11..+0xf7



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_248_1[28];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_248_2[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_248_3[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_248_5[8];
#endif
    BuildingPackage *buildingPackage;                 // +0xf8
    unsigned char unknownfc[0x12c - 0xfc];            // +0xfc..+0x12b

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_4[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_6[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_7[8];
#endif
    int x;                                            // +0x12c
    int y;                                            // +0x130
};

struct OrdersTrailWaypointPayload {
    unsigned char trailIndex;   // +0x08
    unsigned char mode;         // +0x09
    unsigned short x;           // +0x0a
    unsigned short y;           // +0x0c
    unsigned short param;       // +0x0e
};

struct OrdersBuildOrderPayload {
    unsigned char buildingType; // +0x08
    unsigned char pad09[3];
    int unitId;                 // +0x0c
    unsigned short x;           // +0x10
    unsigned short y;           // +0x12
};

struct OrdersProduceUnitPayload {
    unsigned char unitType;     // +0x08
    unsigned char pad09[3];
    int buildingId;             // +0x0c
};

struct OrdersUnloadPayload {
    unsigned char unloadAll;    // +0x08
    unsigned char pad09[3];
    int targetId;               // +0x0c
};

struct OrdersIdPayload {
    int id;                     // +0x08
};

struct OrdersIdXYPayload {
    int id;                     // +0x08
    unsigned short x;           // +0x0c
    unsigned short y;           // +0x0e
};

struct OrdersSpyPayload {
    int unitId;                 // +0x08
    int buildingId;             // +0x0c
    unsigned short mode;        // +0x10
    unsigned short prereqId;    // +0x12
};

typedef void (__fastcall *OrdersUnitHandler)(OrdersUnit *unit, FileRecord *record);

extern "C" {
// Data globals (all existing bindings in config/bindings.json)
extern FileRecordList g_fileRecordChain2;             // RVA 0x317910
extern UnitList g_fileRecordLists1[9];                // RVA 0x317830
extern UnitList g_fileRecordLists2[9];                // RVA 0x3178a0
extern unsigned char slot_34f167;                     // RVA 0x34f167 (order dispatch trace flag)
extern int g_gameTick;                                // RVA 0x3275bc
extern const char *g_ordersCommandNames[];            // RVA 0x1fbc48
extern const char *g_ordersSyncLogFile;               // RVA 0x3182c4
extern int g_ordersSyncLogLine;                       // RVA 0x3182c0
extern void *g_msgUnitReceived;                       // RVA 0x318394
extern void *g_msgUnitTransfer;                       // RVA 0x318398
extern char g_saveDirectory[];                        // RVA 0x34e300

// Externally bound .data string literals
extern const char retail_source_path_001fc740[];      // RVA 0x1fc740 ("D:\\Dev\\Projects\\DarkReign\\Orders.c")
extern const char g_ordersDispatchTraceFormat[];      // RVA 0x1fc764 ("%6d [%d] %3d.(%4d) %s")
extern const char retail_source_path_001fc77c[];      // RVA 0x1fc77c ("D:\\Dev\\Projects\\DarkReign\\Orders.c")
extern const char g_ordersSyncLabelOrder[];           // RVA 0x1fc7a0 ("Order:")
extern const char g_ordersSyncLabelAiCredits[];       // RVA 0x1fc7a8 ("AICredits:")
extern const char g_ordersSyncLabelCredits[];         // RVA 0x1fc7b4 ("Credits:")
extern const char g_ordersSyncLabelTeam[];            // RVA 0x1fc7c0 ("Team:")
extern const char g_ordersSyncLabelRandom[];          // RVA 0x1fc7c8 ("Random:")
extern const char retail_source_path_001fc7d0[];      // RVA 0x1fc7d0 ("D:\\Dev\\Projects\\DarkReign\\Orders.c")
extern const char g_ordersNonHumanTeamDiscardMsg[];   // RVA 0x1fc7f4 ("Order from a non-human team detected : discarding")
extern const char retail_source_path_001fc828[];      // RVA 0x1fc828 ("D:\\Dev\\Projects\\DarkReign\\Orders.c")
extern const char g_ordersUnknownOrderErrorFormat[];  // RVA 0x1fc84c ("Unknown Order : %d")
extern const char g_multiLogExtension[];              // RVA 0x1fc620 ("")
extern const char g_multiLogName[];                   // RVA 0x1fc624 ("SAVE.LOG")
extern const char g_multiLogStem[];                   // RVA 0x1fc630 ("")
extern const char g_multiLogSubdir[];                 // RVA 0x1fc634 ("")
extern const char g_multiSaveExtension[];             // RVA 0x1fc638 ("")
extern const char g_multiSaveName[];                  // RVA 0x1fc63c ("MULTI.SAV")
extern const char g_multiSaveStem[];                  // RVA 0x1fc648 ("")
extern const char g_multiSaveSubdir[];                // RVA 0x1fc64c ("")

// Callees (all existing claims/bindings)
int __fastcall Random_NextLevelSeeded(int range);                                             // RVA 0x94690
const char *__fastcall OrdersSync_FormatInt(int value);                                       // RVA 0xa7400
int __fastcall Ai_GetRepairCredits(int team);                                                 // RVA 0x89dc0
void __cdecl Sim_ChecksumUpdate(const char *first, ...);                                      // RVA 0xa7190
void __fastcall UnitIdList_ResolveForTeam(UnitList *list, int team);                          // RVA 0x54260
void __fastcall Orders_RebuildTeamSelection(int team);                                        // RVA 0xd0530
void __fastcall UnitList_FilterByTeam(UnitList *list, int team);                              // RVA 0x53f80
void __fastcall provisional_sub_6b7d0(UnitListIterator *iter, UnitList *list);                // RVA 0x6b7d0
OrdersUnit *__fastcall provisional_Iterate_06b7e0(UnitListIterator *iter);                         // RVA 0x6b7e0
void __fastcall Orders_DispatchToTeamUnits(FileRecord *record, OrdersUnitHandler handler);    // RVA 0xce720

void __fastcall Orders_ClearUnitStateAndResetOrders(OrdersUnit *unit);                        // RVA 0xce7a0
void __fastcall Orders_MoveTeamSelection(FileRecord *record);                                 // RVA 0xce7b0
void __fastcall Unit_FaceOrderTarget(OrdersUnit *unit, FileRecord *record);                   // RVA 0xce830
void __fastcall Orders_ApplyAttackGround(OrdersUnit *unit, FileRecord *record);               // RVA 0xce850
void __fastcall Orders_ResetActionTimer(OrdersUnit *unit);                                    // RVA 0xce8f0
void __fastcall Orders_ResumeTransport(OrdersUnit *unit);                                     // RVA 0xce900
void __fastcall Orders_ResetOrderTick(OrdersUnit *unit);                                      // RVA 0xce910
void __fastcall UnitAct_DispatchResetMove(OrdersUnit *unit);                                  // RVA 0xce920
void __fastcall Orders_ApplyTeamAttackUnit(OrdersUnit *unit, FileRecord *record);             // RVA 0xce930
void __fastcall Orders_ApplyAttackUnit(FileRecord *record);                                   // RVA 0xcea00
void __fastcall Orders_ApplyAttackBuilding(FileRecord *record);                               // RVA 0xceb20
void __fastcall Order_ScatterUnit(OrdersUnit *unit);                                          // RVA 0xcec10
void __fastcall Order_AppendTrailWaypoint(OrdersUnit *unit, FileRecord *record);              // RVA 0xcec90
void __fastcall Unit_CancelActionAndResetOrders(OrdersUnit *unit);                            // RVA 0xcecc0
void __fastcall Orders_BeginLocalTrail(OrdersUnit *unit, FileRecord *record);                 // RVA 0xcece0
void __fastcall OrderDispatch_HandleMoveToTile(OrdersUnit *unit, FileRecord *record);         // RVA 0xcecf0
void __fastcall Orders_TransferUnitTeam(OrdersUnit *unit, FileRecord *record);                // RVA 0xced10
void __fastcall Order_MorphUnit(OrdersUnit *unit, FileRecord *record);                        // RVA 0xced60
void __fastcall Unitact_DisguiseAsOverlay(OrdersUnit *unit, FileRecord *record);              // RVA 0xced90
void __fastcall UnitAct_DispatchUnmorph(OrdersUnit *unit);                                    // RVA 0xcedb0
void __fastcall OrderDispatch_HandleBoardTransport(OrdersUnit *unit, FileRecord *record);     // RVA 0xcedc0
void __fastcall OrderDispatch_HandleHarvestResource(OrdersUnit *unit, FileRecord *record);    // RVA 0xcedf0
void __fastcall Order_SetUnitTenacity(OrdersUnit *unit, FileRecord *record);                  // RVA 0xcee10
void __fastcall OrderDispatch_HandleSetStance(OrdersUnit *unit, FileRecord *record);          // RVA 0xcee40
void __fastcall OrderDispatch_HandleSetAlert(OrdersUnit *unit, FileRecord *record);           // RVA 0xcee70
void __fastcall UnitOrder_DispatchSabotage(OrdersUnit *unit, FileRecord *record);             // RVA 0xcf0a0
void __fastcall UnitOrder_DispatchMode7(OrdersUnit *unit, FileRecord *record);                // RVA 0xcf0c0
void __fastcall Orders_ApplyUnitOrderMode8(OrdersUnit *unit, FileRecord *record);             // RVA 0xcf0e0
void __fastcall Orders_DumpLists(FileRecord *record);                                         // RVA 0xcf360
void __fastcall Orders_ApplyGiveCredits(FileRecord *record);                                  // RVA 0xcf770
void __fastcall Orders_HandleSyncOrder(FileRecord *record);                                   // RVA 0xcf860
void __fastcall Orders_ApplyRelationship(FileRecord *record);                                 // RVA 0xcfa00
void __fastcall Orders_SetBuildingRallyPoint(FileRecord *record);                             // RVA 0xcfbb0
void __fastcall Orders_TogglePartState(OrdersUnit *unit);                                     // RVA 0xcfc60
void __fastcall Orders_SetOrderNineteen(OrdersUnit *unit);                                    // RVA 0xcfc70
void __fastcall Orders_UnitRepairAtBuilding(OrdersUnit *unit, FileRecord *record);            // RVA 0xcfca0
void __fastcall Orders_RearmAtInstallation(OrdersUnit *unit, FileRecord *record);             // RVA 0xcfd50
void __fastcall Unit_TryAutoRepair(OrdersUnit *unit);                                         // RVA 0xcfdf0
void __fastcall Unit_TryAutoRearm(OrdersUnit *unit);                                          // RVA 0xcfe40
void __fastcall Orders_ApplyUnitTransportBuilding(OrdersUnit *unit, FileRecord *record);      // RVA 0xcfe90
void __fastcall UnitAct_DispatchOrderMode(OrdersUnit *unit, FileRecord *record);              // RVA 0xcff40
void __fastcall Orders_ClearQueuedOrder(OrdersUnit *unit);                                    // RVA 0xcff50
void __fastcall Orders_TriggerSpecialAction(OrdersUnit *unit);                                // RVA 0xcff60
void __fastcall Orders_HandleTeamAiValues(FileRecord *record);                                // RVA 0xcff70
void __fastcall Orders_HandleTeamLeave(FileRecord *record);                                   // RVA 0xd0020

// Reuse existing claim spellings for provisional dependency symbols.
void __fastcall provisional_Trail_AppendWaypoint(TrailList *list, int mode, int x, int y, int param); // RVA 0x56710
void __fastcall UnitMisc_ClearGlobalTrail(int team, int trailIndex);                          // RVA 0x6e2c0
OrdersUnit *__fastcall Unit_FindByIdAndTeam(int unitId, int team);                            // RVA 0x6cba0
void __fastcall UnitAct_OrderBuild(OrdersUnit *unit, int buildingType, int x, int y);         // RVA 0xa1830
Building *__fastcall Resource_FindById(int buildingId);                                       // RVA 0xcb4e0
UnitType *__fastcall Units_GetUnitType(int unitTypeId);                                       // RVA 0x73680
void __fastcall Build_StartUnitProduction(Building *building, UnitType *unitType);            // RVA 0xc55a0
void __fastcall Unit_UnloadPassengers(OrdersUnit *unit);                                      // RVA 0x6e4b0
void __fastcall Unit_UnloadFirstHeldUnit(OrdersUnit *unit);                                   // RVA 0x6e6e0
void __fastcall Build_UnloadAllGarrisonUnits(Building *building);                             // RVA 0xc9fd0
void __fastcall Build_UnloadFirstGarrisonUnit(Building *building);                            // RVA 0xca130
void __fastcall Build_StartDeconstruct(Building *building);                                   // RVA 0xca530
void __fastcall Build_CancelConstruction(Building *building);                                 // RVA 0xca800
void __fastcall Build_TriggerTemporalGate(Building *building, int x, int y);                  // RVA 0xca250
void __fastcall Effect_PlayAt(void *effect, int x, int y);                                    // RVA 0x639c0
void __fastcall Build_ToggleStatusOverride(Building *building);                               // RVA 0xc3fd0
void __fastcall Building_SetControlFlag(Building *building);                                  // RVA 0xcc510
void __fastcall Building_ClearControlFlag(Building *building);                                // RVA 0xcc520
void __fastcall Build_CancelProduction(Building *building);                                   // RVA 0xcc540
void __fastcall Build_StartPack(Building *building);                                          // RVA 0xc6e00
void __fastcall provisional_Unitmisc_c_routine_at_0x6fd10(OrdersUnit *unit, int x, int y);    // RVA 0x6fd10
void __fastcall Build_TogglePower(Building *building);                                        // RVA 0xcb510
void __fastcall Build_LaunchAllResources(Building *building);                                 // RVA 0xc4040
void __fastcall UnitAct_SetSpyOrder(int unitId, int team, Building *building, int mode, unsigned short prereqId); // RVA 0xa1950
void __fastcall Ai_BootTeam(int team);                                                        // RVA 0x887f0
void __fastcall Tactics_SetGameSpeed(int speed);                                              // RVA 0x11280
void __fastcall IgiEvnt_HandleEvent(int eventId, int team);                                   // RVA 0xbf8f0
void __fastcall Path_JoinParts(char *output, const char *root, const char *subdir, const char *name, const char *stem, const char *extension); // RVA 0x3f730
void __fastcall Save_EnableLog(const char *path);                                             // RVA 0x8fd70
int __fastcall provisional_Save_c_routine_at_0x8f6b0(const char *path, int flags);            // RVA 0x8f6b0
void __fastcall Interface_EmptyProgressHook();                                                // RVA 0xad390
void __fastcall IgiEvnt_SetTeamMapFlag(int team, int flag, int x, int y);                     // RVA 0xad3a0
}

static inline FileRecord *Orders_DequeueNextRecord()
{
    FileRecord *record = g_fileRecordChain2.head;
    if (record != 0) {
        g_fileRecordChain2.head = record->next;
        if (g_fileRecordChain2.head == 0) {
            g_fileRecordChain2.tail = 0;
        }
        g_fileRecordChain2.count--;
    }
    return record;
}

static inline void Orders_FreeRecord(FileRecord *record)
{
    if (record->kind == 1) {
        UnitList_Clear(&ORDERS_PAYLOAD(UnitList, record));
    }
    record->next = g_fileRecordFreeList;
    g_fileRecordFreeList = record;
}

#define ORDERS_FOR_EACH_TEAM_UNIT(record, handler) \
    do { \
        UnitListIterator iter; \
        OrdersUnit *unit; \
        UnitList_FilterByTeam(&g_fileRecordLists2[(record)->flags], (record)->flags); \
        provisional_sub_6b7d0(&iter, &g_fileRecordLists2[(record)->flags]); \
        while ((unit = provisional_Iterate_06b7e0(&iter)) != 0) { \
            (handler)(unit, (record)); \
        } \
    } while (0)

extern "C" int __fastcall Orders_DispatchNextCommand()
{
    FileRecord *record = Orders_DequeueNextRecord();
    if (record == 0) {
        return 0;
    }

    Random_NextLevelSeeded(16);

    if (slot_34f167 != 0 && record->kind != 0x17) {
        g_reportFile = DR_STR(retail_source_path_001fc740, "D:\\Dev\\Projects\\DarkReign\\Orders.c");
        g_reportLine = 2187;
        Game_Report(0x2000,
                    DR_STR(g_ordersDispatchTraceFormat, "%6d [%d] %3d.(%4d) %s"),
                    g_gameTick,
                    record->flags,
                    record->kind,
                    record->payloadSize,
                    "ORDER");
    }

    if (record->flags >= 9) {
        Orders_FreeRecord(record);
        return 1;
    }

    g_ordersSyncLogFile = DR_STR(retail_source_path_001fc77c, "D:\\Dev\\Projects\\DarkReign\\Orders.c");
    g_ordersSyncLogLine = 2195;
    Sim_ChecksumUpdate(
        DR_STR(g_ordersSyncLabelRandom, "Random:"), OrdersSync_FormatInt(Random_NextLevelSeeded(999)),
        DR_STR(g_ordersSyncLabelTeam, "Team:"), OrdersSync_FormatInt(record->flags),
        DR_STR(g_ordersSyncLabelCredits, "Credits:"), OrdersSync_FormatInt(g_teamData[record->flags].funds),
        DR_STR(g_ordersSyncLabelAiCredits, "AICredits:"), OrdersSync_FormatInt(Ai_GetRepairCredits(record->flags)),
        DR_STR(g_ordersSyncLabelOrder, "Order:"), OrdersSync_FormatInt(record->kind),
        "ORDER",
        (const char *)0);

    if (g_teamData[record->flags].type != 1) {
        g_reportFile = DR_STR(retail_source_path_001fc7d0, "D:\\Dev\\Projects\\DarkReign\\Orders.c");
        g_reportLine = 2199;
        Game_Report(4, DR_STR(g_ordersNonHumanTeamDiscardMsg, "Order from a non-human team detected : discarding"));
        Orders_FreeRecord(record);
        return 1;
    }

    switch (record->kind) {
    case 0:
        UnitList_Reset(&g_fileRecordLists1[record->flags]);
        UnitList_Reset(&g_fileRecordLists2[record->flags]);
        break;
    case 1:
        UnitIdList_ResolveForTeam(&ORDERS_PAYLOAD(UnitList, record), record->flags);
        UnitList_AppendList(&g_fileRecordLists1[record->flags], &ORDERS_PAYLOAD(UnitList, record));
        Orders_RebuildTeamSelection(record->flags);
        break;
    case 2:
        ORDERS_FOR_EACH_TEAM_UNIT(record, (OrdersUnitHandler)Orders_ClearUnitStateAndResetOrders);
        break;
    case 3:
        Orders_MoveTeamSelection(record);
        break;
    case 4:
        ORDERS_FOR_EACH_TEAM_UNIT(record, Unit_FaceOrderTarget);
        break;
    case 5:
        ORDERS_FOR_EACH_TEAM_UNIT(record, Orders_ApplyAttackGround);
        break;
    case 6:
        Orders_ApplyAttackUnit(record);
        break;
    case 7:
        Orders_ApplyAttackBuilding(record);
        break;
    case 8:
        ORDERS_FOR_EACH_TEAM_UNIT(record, Order_AppendTrailWaypoint);
        break;
    case 9:
        ORDERS_FOR_EACH_TEAM_UNIT(record, (OrdersUnitHandler)Unit_CancelActionAndResetOrders);
        break;
    case 10:
        ORDERS_FOR_EACH_TEAM_UNIT(record, Orders_BeginLocalTrail);
        break;
    case 11: {
        OrdersTrailWaypointPayload *payload = &ORDERS_PAYLOAD(OrdersTrailWaypointPayload, record);
        provisional_Trail_AppendWaypoint(
            &g_teamData[record->flags].globalTrails[payload->trailIndex],
            payload->mode,
            payload->x,
            payload->y,
            payload->param);
        break;
    }
    case 12:
        UnitMisc_ClearGlobalTrail(record->flags, record->payload[0]);
        break;
    case 13:
        ORDERS_FOR_EACH_TEAM_UNIT(record, OrderDispatch_HandleMoveToTile);
        break;
    case 14: {
        OrdersBuildOrderPayload *payload = &ORDERS_PAYLOAD(OrdersBuildOrderPayload, record);
        OrdersUnit *unit = Unit_FindByIdAndTeam(payload->unitId, record->flags);
        if (unit != 0) {
            UnitAct_OrderBuild(unit, payload->buildingType, payload->x, payload->y);
        }
        break;
    }
    case 15: {
        OrdersProduceUnitPayload *payload = &ORDERS_PAYLOAD(OrdersProduceUnitPayload, record);
        Building *building = Resource_FindById(payload->buildingId);
        UnitType *unitType = Units_GetUnitType(payload->unitType);
        if (building != 0 && unitType != 0) {
            if (building->team == g_viewTeam) {
                building->unknown28c = 0;
            }
            Build_StartUnitProduction(building, unitType);
        }
        break;
    }
    case 16: {
        OrdersUnloadPayload *payload = &ORDERS_PAYLOAD(OrdersUnloadPayload, record);
        OrdersUnit *unit = Unit_FindByIdAndTeam(payload->targetId, record->flags);
        if (unit != 0) {
            if (payload->unloadAll != 0) {
                Unit_UnloadPassengers(unit);
            } else {
                Unit_UnloadFirstHeldUnit(unit);
            }
        }
        break;
    }
    case 17: {
        OrdersUnloadPayload *payload = &ORDERS_PAYLOAD(OrdersUnloadPayload, record);
        Building *building = Resource_FindById(payload->targetId);
        if (building != 0) {
            if (payload->unloadAll != 0) {
                Build_UnloadAllGarrisonUnits(building);
            } else {
                Build_UnloadFirstGarrisonUnit(building);
            }
        }
        break;
    }
    case 18: {
        Building *building = Resource_FindById(ORDERS_PAYLOAD(OrdersIdPayload, record).id);
        if (building != 0) {
            Build_StartDeconstruct(building);
        }
        break;
    }
    case 19: {
        Building *building = Resource_FindById(ORDERS_PAYLOAD(OrdersIdPayload, record).id);
        if (building != 0) {
            Build_CancelConstruction(building);
        }
        break;
    }
    case 20: {
        OrdersIdXYPayload *payload = &ORDERS_PAYLOAD(OrdersIdXYPayload, record);
        Building *building = Resource_FindById(payload->id);
        if (building != 0 && g_buildingStateAllowDeploy[building->state] != 0) {
            Build_TriggerTemporalGate(building, payload->x, payload->y);
        }
        break;
    }
    case 21: {
        UnitListNode *head = g_fileRecordLists2[record->flags].head;
        if (head != 0) {
            OrdersUnit *unit = Unit_FindByIdAndTeam(head->id.id, record->flags);
            if (unit != 0) {
                if (record->payload[0] == g_viewTeam) {
                    Effect_PlayAt(g_msgUnitReceived, unit->x, unit->y);
                } else if (unit->teamIndex == g_viewTeam) {
                    Effect_PlayAt(g_msgUnitTransfer, unit->x, unit->y);
                }
            }
        }
        ORDERS_FOR_EACH_TEAM_UNIT(record, Orders_TransferUnitTeam);
        break;
    }
    case 22:
        Orders_ApplyGiveCredits(record);
        break;
    case 23:
        Orders_HandleSyncOrder(record);
        break;
    case 24:
        Orders_ApplyRelationship(record);
        break;
    case 25: {
        Building *building = Resource_FindById(ORDERS_PAYLOAD(OrdersIdPayload, record).id);
        if (building != 0 && (building->flags & 4) == 0) {
            building->flags |= 4;
        }
        break;
    }
    case 26:
        ORDERS_FOR_EACH_TEAM_UNIT(record, Order_SetUnitTenacity);
        break;
    case 27:
        ORDERS_FOR_EACH_TEAM_UNIT(record, OrderDispatch_HandleSetStance);
        break;
    case 28:
        ORDERS_FOR_EACH_TEAM_UNIT(record, OrderDispatch_HandleSetAlert);
        break;
    case 29:
        ORDERS_FOR_EACH_TEAM_UNIT(record, Order_MorphUnit);
        break;
    case 30:
        ORDERS_FOR_EACH_TEAM_UNIT(record, Unitact_DisguiseAsOverlay);
        break;
    case 31:
        ORDERS_FOR_EACH_TEAM_UNIT(record, OrderDispatch_HandleBoardTransport);
        break;
    case 32:
        ORDERS_FOR_EACH_TEAM_UNIT(record, OrderDispatch_HandleHarvestResource);
        break;
    case 33:
        ORDERS_FOR_EACH_TEAM_UNIT(record, (OrdersUnitHandler)Order_ScatterUnit);
        break;
    case 34: {
        Building *building = Resource_FindById(ORDERS_PAYLOAD(OrdersIdPayload, record).id);
        if (building != 0) {
            Build_ToggleStatusOverride(building);
        }
        break;
    }
    case 35: {
        Building *building = Resource_FindById(ORDERS_PAYLOAD(OrdersIdPayload, record).id);
        if (building != 0) {
            Building_SetControlFlag(building);
        }
        break;
    }
    case 36: {
        Building *building = Resource_FindById(ORDERS_PAYLOAD(OrdersIdPayload, record).id);
        if (building != 0) {
            Building_ClearControlFlag(building);
        }
        break;
    }
    case 37: {
        Building *building = Resource_FindById(ORDERS_PAYLOAD(OrdersIdPayload, record).id);
        if (building != 0) {
            Build_CancelProduction(building);
        }
        break;
    }
    case 38: {
        Building *building = Resource_FindById(ORDERS_PAYLOAD(OrdersIdPayload, record).id);
        if (building != 0) {
            Build_StartPack(building);
        }
        break;
    }
    case 39: {
        OrdersIdXYPayload *payload = &ORDERS_PAYLOAD(OrdersIdXYPayload, record);
        OrdersUnit *unit = Unit_FindByIdAndTeam(payload->id, record->flags);
        if (unit != 0 && unit->buildingPackage != 0) {
            provisional_Unitmisc_c_routine_at_0x6fd10(unit, payload->x, payload->y);
        }
        break;
    }
    case 40:
        Orders_SetBuildingRallyPoint(record);
        break;
    case 41: {
        OrdersIdXYPayload *payload = &ORDERS_PAYLOAD(OrdersIdXYPayload, record);
        Building *building = Resource_FindById(payload->id);
        if (building != 0 && building->team == record->flags) {
            building->unknown88 = payload->x;
            building->unknown8c = payload->y;
        }
        break;
    }
    case 42:
        Orders_DumpLists(record);
        break;
    case 43: {
        Building *building = Resource_FindById(ORDERS_PAYLOAD(OrdersIdPayload, record).id);
        if (building != 0) {
            Build_TogglePower(building);
        }
        break;
    }
    case 44:
        ORDERS_FOR_EACH_TEAM_UNIT(record, (OrdersUnitHandler)Orders_TogglePartState);
        break;
    case 45:
        ORDERS_FOR_EACH_TEAM_UNIT(record, (OrdersUnitHandler)Orders_SetOrderNineteen);
        break;
    case 46:
        ORDERS_FOR_EACH_TEAM_UNIT(record, (OrdersUnitHandler)Orders_ResetActionTimer);
        break;
    case 47: {
        Building *building = Resource_FindById(ORDERS_PAYLOAD(OrdersIdPayload, record).id);
        if (building != 0) {
            Build_LaunchAllResources(building);
        }
        break;
    }
    case 48:
        ORDERS_FOR_EACH_TEAM_UNIT(record, (OrdersUnitHandler)Orders_ResetOrderTick);
        break;
    case 49:
        Orders_DispatchToTeamUnits(record, (OrdersUnitHandler)UnitAct_DispatchResetMove);
        break;
    case 50:
        Orders_DispatchToTeamUnits(record, Orders_ApplyTeamAttackUnit);
        break;
    case 51: {
        OrdersSpyPayload *payload = &ORDERS_PAYLOAD(OrdersSpyPayload, record);
        Building *building = Resource_FindById(payload->buildingId);
        if (building != 0) {
            UnitAct_SetSpyOrder(payload->unitId, record->flags, building, payload->mode, payload->prereqId);
        }
        break;
    }
    case 52:
        Orders_DispatchToTeamUnits(record, UnitOrder_DispatchSabotage);
        break;
    case 53:
        Orders_DispatchToTeamUnits(record, (OrdersUnitHandler)UnitAct_DispatchUnmorph);
        break;
    case 54:
        ORDERS_FOR_EACH_TEAM_UNIT(record, (OrdersUnitHandler)Orders_ResumeTransport);
        break;
    case 55:
        Orders_DispatchToTeamUnits(record, Orders_UnitRepairAtBuilding);
        break;
    case 56:
        Orders_DispatchToTeamUnits(record, Orders_RearmAtInstallation);
        break;
    case 57:
        Orders_DispatchToTeamUnits(record, (OrdersUnitHandler)Unit_TryAutoRepair);
        break;
    case 58:
        Orders_DispatchToTeamUnits(record, (OrdersUnitHandler)Unit_TryAutoRearm);
        break;
    case 59:
        Orders_DispatchToTeamUnits(record, Orders_ApplyUnitTransportBuilding);
        break;
    case 60:
        Ai_BootTeam(record->flags);
        break;
    case 61:
        Tactics_SetGameSpeed(ORDERS_PAYLOAD(OrdersIdPayload, record).id);
        IgiEvnt_HandleEvent(0, record->flags);
        break;
    case 62:
        Orders_DispatchToTeamUnits(record, UnitAct_DispatchOrderMode);
        break;
    case 63:
        Orders_DispatchToTeamUnits(record, (OrdersUnitHandler)Orders_ClearQueuedOrder);
        break;
    case 64:
        Orders_DispatchToTeamUnits(record, (OrdersUnitHandler)Orders_TriggerSpecialAction);
        break;
    case 65:
        Orders_HandleTeamAiValues(record);
        break;
    case 66: {
        char path[260];
        Path_JoinParts(path,
                       g_saveDirectory,
                       DR_STR(g_multiLogSubdir, ""),
                       DR_STR(g_multiLogStem, ""),
                       DR_STR(g_multiLogName, "SAVE.LOG"),
                       DR_STR(g_multiLogExtension, ""));
        Save_EnableLog(path);
        Path_JoinParts(path,
                       g_saveDirectory,
                       DR_STR(g_multiSaveSubdir, ""),
                       DR_STR(g_multiSaveStem, ""),
                       DR_STR(g_multiSaveName, "MULTI.SAV"),
                       DR_STR(g_multiSaveExtension, ""));
        provisional_Save_c_routine_at_0x8f6b0(path, 0);
        break;
    }
    case 67:
        Orders_HandleTeamLeave(record);
        break;
    case 68:
        ((void (__fastcall *)(int))Interface_EmptyProgressHook)(ORDERS_PAYLOAD(OrdersIdPayload, record).id);
        break;
    case 69:
        Orders_DispatchToTeamUnits(record, UnitOrder_DispatchMode7);
        break;
    case 70:
        Orders_DispatchToTeamUnits(record, Orders_ApplyUnitOrderMode8);
        break;
    case 71: {
        OrdersIdXYPayload *payload = &ORDERS_PAYLOAD(OrdersIdXYPayload, record);
        IgiEvnt_SetTeamMapFlag(record->flags, payload->id, payload->x, payload->y);
        break;
    }
    default:
        g_errorFile = DR_STR(retail_source_path_001fc828, "D:\\Dev\\Projects\\DarkReign\\Orders.c");
        g_errorLine = 2535;
        Game_Error(4, DR_STR(g_ordersUnknownOrderErrorFormat, "Unknown Order : %d"), record->kind);
        break;
    }

    Orders_FreeRecord(record);
    return 1;
}
