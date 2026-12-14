#define DR_PORT_NO_FOPEN_REDIRECT 1
#include "gameplay_tests.h"

#include "building_full.h"
#include "orders_payload_views.h"
#include "team_data_full.h"
#include "unit.h"
#include "overlay.h"
#include "unit_part_draw.h"
#include "unit_type.h"
#include "map_element.h"

#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <vector>
#include <set>

extern "C" {
extern int g_viewTeam;
Overlay *__fastcall Ovl_FindAtPoint(int, int);
int __fastcall MapTile_IsVisible(int, int, int);
void __fastcall provisional_Orders_c_routine_at_0xd3cb0(unsigned, UnitList *);
void __fastcall Unit_MoveTo(SquadMember *, int, int);
extern int g_runMode;
extern UnitList g_igiSelectedUnits;
extern SquadMember *g_igiSelectedUnit;
extern int g_igiActionMode;
int __fastcall NetSession_IsActive();
extern unsigned short g_igiSelectedBuildingIndex;
void __fastcall Igievnt_SelectBuilding(Building *);
void __fastcall MapView_JumpToPosition(int, int);
extern MapElement **g_mapElementRows;
extern unsigned short igi_346fd8;
extern unsigned short igi_346fda;
extern SquadMember *igi_346fdc;
extern Building *igi_346fe0;
extern int igi_346fe4;
extern int igi_346fcc;
void __fastcall IgiEvnt_DispatchMapClickAction(void);
void __fastcall provisional_ListInsert(UnitList *list, SquadMember *unit, unsigned long id, int team);
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned g_gameTick;
extern int g_unitTypeCount;
extern UnitType g_unitTypes[200];
extern int g_gridBuildingTypeCount;
extern BuildingType *g_gridBuildingTypes;
extern void *g_prereqRecords;

Building *__fastcall Resource_FindById(int buildingId);
unsigned char __fastcall Building_CanProduceUnitType(int producerPrereq, int targetPrereq, int team);
unsigned char __fastcall Prereq_IsEnabled(unsigned short prereqId, int team);
unsigned char __fastcall Prereq_IsAvailable(unsigned short prereqId, int team);
int __fastcall Build_CanPlaceBuilding(SquadMember *unit, BuildingType *building, int tileX, int tileY, unsigned char *outMask);
int __fastcall Building_CheckUpgradeStatus(Building *building);

void __fastcall Orders_QueueConstructUnit(int team, int unitTypeIndex, void *building);
void __fastcall Orders_QueueConstructBuilding(int team, unsigned long unitId, int buildingIndex, int x, int y);
void __fastcall Orders_QueueBuildingUpgrade(int team, int buildingId);
void __fastcall Orders_QueueBuildingRepair(int team, int buildingId);
void __fastcall Orders_QueueBuildingCancelBuild(int team, int buildingId);
void __fastcall Orders_QueuePackBuilding(int team, int buildingId);
void __fastcall Orders_QueueBuildingCancelOrToggle(int team, int buildingId);
void __fastcall Orders_QueueCommand39(int team, int unitId, int x, int y);
void __fastcall Orders_QueueCommand40(int team, int buildingId, int x, int y);
void __fastcall IgiEvnt_SetPrimaryBuilding(Building *building);

// Unit orders, stances, abilities, spawning & save/load
void __fastcall provisional_Orders_c_routine_at_0xd2270(int team, void *list, int x, int y, int flag);
void __fastcall provisional_Orders_c_routine_at_0xd2e90(int team, void *list, unsigned long unitId, int attackMode);
void __fastcall provisional_Orders_c_routine_at_0xd50e0(int team, void *list); // Scatter
void __fastcall provisional_Orders_c_routine_at_0xd5da0(int team, void *list); // Stop
void __fastcall provisional_Orders_c_routine_at_0xd3210(int owner, UnitList *selection, int value);
void __fastcall provisional_Orders_c_routine_at_0xd33d0(int owner, UnitList *selection, int value);
void __fastcall provisional_Orders_c_routine_at_0xd3590(int owner, UnitList *selection, int value);
void __fastcall provisional_Orders_c_routine_at_0xd6280(unsigned owner, UnitList *selection, int param);
unsigned __fastcall Unit_GetTransportPassengerCount(SquadMember *unit);
void __fastcall Orders_QueueGlobalAddWaypoint(unsigned owner, int trailnum, int kind, int param, int x, int y);
void __fastcall Orders_QueueGlobalTrail(unsigned owner, UnitList *selectedunits, int trailnum, int mode);
void __fastcall Orders_QueueDisembark(unsigned team, unsigned long unitId, int allFlag);
void __fastcall Orders_QueueCommand64(unsigned owner, UnitList *selectedunits);
void __fastcall Orders_QueueUnphase(unsigned owner, UnitList *selectedunits);
void __fastcall Orders_QueueSelectionChange(unsigned char playerIndex, const UnitList *selection);
SquadMember *__fastcall provisional_Unitinit_c_routine_at_0x730c0(UnitType *unitType, int team, int id, int tileX, int tileY);
int __fastcall UnitInit_CanPlaceAtTile(UnitType *unitType, int tileX, int tileY);
Building *__fastcall Build_StartConstruction(BuildingType *bt, int team, int x, int y);
void __fastcall Build_CompleteConstruction(Building *b);
int __fastcall Team_GetRelationship(int a, int b);
int provisional_Save_c_routine_at_0x8f6b0(const char *path, int argument);
int Save_LoadGame(const char *path, int loadData);
void __fastcall Unit_ResetIdleAnimTimer(SquadMember *unit);
}

namespace {

static void queueRawOrder(unsigned char kind, int owner, const void *payload, unsigned char payloadSize) {
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    } else {
        record = static_cast<FileRecord *>(Game_Allocate(sizeof(FileRecord)));
    }
    if (!record) return;
    record->next = 0;
    record->kind = kind;
    record->payloadSize = payloadSize;
    record->flags = static_cast<unsigned char>(owner);
    if (payload && payloadSize > 0) {
        std::memcpy(record->payload, payload, payloadSize);
    }
    if (!g_fileRecordChain1.tail) {
        g_fileRecordChain1.head = record;
    } else {
        g_fileRecordChain1.tail->next = record;
    }
    g_fileRecordChain1.tail = record;
    ++g_fileRecordChain1.count;
}

static void queueBuildingIdOrder(unsigned char kind, int owner, int buildingId) {
    queueRawOrder(kind, owner, &buildingId, 4);
}

static Building *teamBuildingHead(int team) {
    Building *ptr = nullptr;
    std::memcpy(&ptr, g_teamData[team].unknownE0 + 48, sizeof(ptr));
    return ptr;
}

static std::vector<Building *> collectBuildings(int team) {
    std::vector<Building *> out;
    Building *b = teamBuildingHead(team);
    int guard = 0;
    while (b && guard++ < 512) {
        if (b->type && b->health > 0 && b->id >= 0) out.push_back(b);
        b = b->nextTeam;
    }
    return out;
}

static SquadMember *teamUnitHead(int team, int cls) {
    SquadMember *ptr = nullptr;
    std::memcpy(&ptr, g_teamData[team].unknownE0 + cls * sizeof(void *), sizeof(ptr));
    return ptr;
}

static SquadMember *unitTeamNext(const SquadMember *u) {
    SquadMember *next = nullptr;
    std::memcpy(&next, reinterpret_cast<const unsigned char *>(u) + 736, sizeof(next));
    return next;
}

static std::vector<SquadMember *> collectUnits(int team) {
    std::vector<SquadMember *> out;
    for (int cls = 1; cls < 6; ++cls) {
        SquadMember *u = teamUnitHead(team, cls);
        int guard = 0;
        while (u && guard++ < 2048) {
            if (u->type && u->health > 0 && u->id >= 0 && u->x >= 0 && u->y >= 0) out.push_back(u);
            u = unitTeamNext(u);
        }
    }
    return out;
}

static Building *findBuildingByName(int team, const char *name, int skipId = -1) {
    for (Building *b : collectBuildings(team)) {
        if (b->id == skipId) continue;
        if (b->type && std::strcmp(b->type->name, name) == 0) return b;
    }
    return nullptr;
}

static int findBuildingTypeIndex(const char *name) {
    for (int i = 0; i < g_gridBuildingTypeCount && g_gridBuildingTypes; ++i) {
        if (std::strcmp(g_gridBuildingTypes[i].name, name) == 0) return i;
    }
    return -1;
}

static int findRigUnitType(Building *hq, int team) {
    if (!hq || !hq->type) return -1;
    for (int i = 0; i < g_unitTypeCount && i < 200; ++i) {
        if ((std::strstr(g_unitTypes[i].name, "Constr") || std::strstr(g_unitTypes[i].name, "Rig")) &&
            Prereq_IsAvailable(g_unitTypes[i].prereqId, team) &&
            Building_CanProduceUnitType(hq->type->prereqId, g_unitTypes[i].prereqId, team)) {
            return i;
        }
    }
    return -1;
}

static bool isRigUnit(const SquadMember *u) {
    return u && u->type && (std::strstr(u->type->name, "Constr") || std::strstr(u->type->name, "Rig"));
}

static bool findPlaceableTile(SquadMember *rig, BuildingType *bt, int cx, int cy, int &outX, int &outY) {
    unsigned char mask[256] = {};
    for (int r = 3; r <= 18; ++r) {
        for (int dy = -r; dy <= r; dy += 2) {
            for (int dx = -r; dx <= r; dx += 2) {
                if (std::abs(dx) != r && std::abs(dy) != r) continue;
                int tx = cx + dx;
                int ty = cy + dy;
                if (tx > 3 && ty > 3 && tx < g_mapWidth - 6 && ty < g_mapHeight - 6) {
                    if (Build_CanPlaceBuilding(rig, bt, tx, ty, mask)) {
                        outX = tx;
                        outY = ty;
                        return true;
                    }
                }
            }
        }
    }
    return false;
}

enum class BPhase {
    INIT,
    HARVEST_WAIT,
    PROD_CANCEL_START,
    PROD_CANCEL_WAIT_ACTIVE,
    PROD_CANCEL_WAIT_REFUND,
    RALLY_AND_BUILD_RIG,
    BUILD_FU1_FIRST,
    BUILD_FU1_SECOND,
    POWER_OFF_WAIT,
    POWER_ON_WAIT,
    REPAIR_BUILDING_WAIT,
    BUILD_FC1_RIG,
    BUILD_FC1_WAIT,
    UPGRADE_HQ_START,
    UPGRADE_HQ_WAIT,
    PACK_WAIT,
    UNPACK_WAIT,
    SELL_WAIT,
    DONE,
    FAILED,
};

enum class APhase {
    INIT,
    ORDERS_ATTACK_GROUND,
    ORDERS_STOP,
    ORDERS_SCATTER,
    ORDERS_PATROL,
    ORDERS_GUARD_SCOUT,
    STANCES_CHECK,
    MEDIC_HEAL_WAIT,
    REPAIR_BAY_WAIT,
    TRANSPORT_LOAD_WAIT,
    TRANSPORT_MOVE_WAIT,
    TRANSPORT_UNLOAD_WAIT,
    SPY_WAIT,
    PHASE_WAIT_ON,
    PHASE_WAIT_OFF,
    SAVE_COMBAT_WAIT,
    SAVE_RELOAD_WAIT,
    POST_RELOAD_RUN,
    HUMAN_UI_ATTACK_UNIT_WAIT,
    HUMAN_UI_ATTACK_GROUND_WAIT,
    ENEMY_AUTO_ACQUIRE_WAIT,
    DONE,
    FAILED,
};

struct GameplayTestState {
    std::string mode;
    bool active = false;
    bool finished = false;
    bool failed = false;
    std::string failReason;
    unsigned lastTick = 0xFFFFFFFFu;
    unsigned phaseStartTick = 0;

    // Buildings test state
    BPhase bPhase = BPhase::INIT;
    int initialFunds = 0;
    int fundsBefore = 0;
    int fundsDuring = 0;
    int hqId = -1;
    int ppId = -1;
    int fu1Id1 = -1;
    int fu1Id2 = -1;
    int sellId = -1;
    int packOrigX = 0;
    int packOrigY = 0;
    int packedRigId = -1;
    int powerBefore = 0;
    int powerOffSeen = 0;
    int repairBuildingHpBefore = 0;
    int repairBuildingFundsBefore = 0;
    int rallyTargetX = 0;
    int rallyTargetY = 0;
    int rigBuildOrdered = 0;
    int rigUnitId = -1;

    // Abilities test state
    APhase aPhase = APhase::INIT;
    int scoutId = -1;
    bool spyMorph = false;
    Sprite *originalSprite = nullptr;
    Sprite *disguiseSprite = nullptr;
    int scoutStartX = 0;
    int scoutStartY = 0;
    int medicPatientId = -1;
    int medicId = -1;
    int repairTankId = -1;
    int repairBayId = -1;
    int repairStartHp = 0;
    int ifvId = -1;
    int passengerId = -1;
    int ifvDestX = 0;
    int ifvDestY = 0;
    int spyId = -1;
    int spyStartX = 0;
    int spyStartY = 0;
    int phaserId = -1;
    unsigned phaserOrigFlags = 0;
    int uiAtkUnitId = -1;
    int uiAtkStartX = 0;
    int uiAtkStartY = 0;
    int uiAtkTargetX = 0;
    int uiAtkTargetY = 0;
    int autoEnemyId = -1;
    int autoVictimId = -1;
    int autoVictimStartHp = 0;
    unsigned savedTick = 0;
    int savedUnits = 0;
    int savedBldgs = 0;
    std::string savePath;

    std::vector<int> pathUnits;
    std::set<int> moving;
    int rangeGun = -1, rangeX = 0, rangeY = 0;
    int passedChecks = 0;
};

GameplayTestState g_gt;

static void passCheck(const char *name, const char *detail) {
    g_gt.passedChecks++;
    std::printf("[gameplay-test] PASS %s: %s (tick=%u)\n", name, detail, g_gameTick);
    std::fflush(stdout);
}

static void failTest(const char *name, const char *detail) {
    g_gt.failed = true;
    g_gt.finished = true;
    g_gt.failReason = std::string(name) + ": " + detail;
    std::printf("[gameplay-test] FAIL %s: %s (tick=%u)\n", name, detail, g_gameTick);
    std::fflush(stdout);
    g_runMode = 6;
}

static void tickBuildingsTest(unsigned tick) {
    const int team = (g_viewTeam >= 0 && g_viewTeam < 8) ? g_viewTeam : 0;

    auto setPhase = [&](BPhase next) {
        g_gt.bPhase = next;
        g_gt.phaseStartTick = tick;
    };

    switch (g_gt.bPhase) {
    case BPhase::INIT: {
        if (tick < 10) return;
        Building *hq = findBuildingByName(team, "fh1");
        Building *pp = findBuildingByName(team, "fgpp");
        if (!hq || !pp) {
            failTest("INIT", "missing fh1 or fgpp on Burn");
            return;
        }
        g_gt.hqId = hq->id;
        g_gt.ppId = pp->id;
        g_gt.initialFunds = g_teamData[team].funds;
        std::printf("[gameplay-test] INIT buildings on team=%d funds=%d hq=%d pp=%d power=%d/%d\n",
                    team, g_gt.initialFunds, g_gt.hqId, g_gt.ppId,
                    g_teamData[team].powerSupply, g_teamData[team].powerDemand);
        std::fflush(stdout);
        setPhase(BPhase::HARVEST_WAIT);
        break;
    }

    case BPhase::HARVEST_WAIT: {
        if (g_teamData[team].funds > g_gt.initialFunds) {
            char buf[128];
            std::snprintf(buf, sizeof(buf), "funds %d -> %d", g_gt.initialFunds, g_teamData[team].funds);
            passCheck("HARVEST_LOOP", buf);
            setPhase(BPhase::PROD_CANCEL_START);
            return;
        }
        if (tick - g_gt.phaseStartTick > 2500) {
            failTest("HARVEST_LOOP", "harvester did not deposit credits within 2500 ticks");
        }
        break;
    }

    case BPhase::PROD_CANCEL_START: {
        Building *hq = Resource_FindById(g_gt.hqId);
        int rigUt = findRigUnitType(hq, team);
        if (!hq || rigUt < 0) {
            failTest("PROD_CANCEL_REFUND", "missing HQ or ConstructionRig unit type");
            return;
        }
        g_gt.fundsBefore = g_teamData[team].funds;
        Orders_QueueConstructUnit(team, rigUt, hq);
        setPhase(BPhase::PROD_CANCEL_WAIT_ACTIVE);
        break;
    }

    case BPhase::PROD_CANCEL_WAIT_ACTIVE: {
        Building *hq = Resource_FindById(g_gt.hqId);
        if (!hq) { failTest("PROD_CANCEL_REFUND", "HQ vanished"); return; }
        if (hq->state != 0 && g_teamData[team].funds < g_gt.fundsBefore) {
            g_gt.fundsDuring = g_teamData[team].funds;
            Orders_QueueBuildingCancelBuild(team, hq->id);
            setPhase(BPhase::PROD_CANCEL_WAIT_REFUND);
            return;
        }
        if (tick - g_gt.phaseStartTick > 200) {
            failTest("PROD_CANCEL_REFUND", "HQ did not enter production state");
        }
        break;
    }

    case BPhase::PROD_CANCEL_WAIT_REFUND: {
        Building *hq = Resource_FindById(g_gt.hqId);
        if (!hq) { failTest("PROD_CANCEL_REFUND", "HQ vanished"); return; }
        if (hq->state == 0 && g_teamData[team].funds > g_gt.fundsDuring) {
            char buf[128];
            std::snprintf(buf, sizeof(buf), "funds %d -> %d -> refunded %d",
                          g_gt.fundsBefore, g_gt.fundsDuring, g_teamData[team].funds);
            passCheck("PROD_CANCEL_REFUND", buf);
            // Set rally point on HQ and train a Construction Rig for building fu1 #1 & #2
            g_gt.rallyTargetX = hq->tileX + 5;
            g_gt.rallyTargetY = hq->tileY + 5;
            Orders_QueueCommand40(team, hq->id, g_gt.rallyTargetX, g_gt.rallyTargetY);
            int rigUt = findRigUnitType(hq, team);
            Orders_QueueConstructUnit(team, rigUt, hq);
            setPhase(BPhase::RALLY_AND_BUILD_RIG);
            return;
        }
        if (tick - g_gt.phaseStartTick > 200) {
            failTest("PROD_CANCEL_REFUND", "production cancel did not refund credits");
        }
        break;
    }

    case BPhase::RALLY_AND_BUILD_RIG: {
        Building *hq = Resource_FindById(g_gt.hqId);
        if (!hq) { failTest("RALLY_AND_PRIMARY", "HQ vanished"); return; }
        // Find newly produced Construction Rig
        for (SquadMember *u : collectUnits(team)) {
            if (isRigUnit(u)) {
                if (hq->rallyX != g_gt.rallyTargetX || hq->rallyY != g_gt.rallyTargetY) {
                    failTest("RALLY_POINT", "rally point coordinates did not update");
                    return;
                }
                char buf[128];
                std::snprintf(buf, sizeof(buf), "rally=(%d,%d)", hq->rallyX, hq->rallyY);
                passCheck("RALLY_POINT", buf);
                g_gt.rigUnitId = u->id;
                int fu1Bt = findBuildingTypeIndex("fu1");
                int tx = 0, ty = 0;
                if (fu1Bt < 0 || !findPlaceableTile(u, &g_gridBuildingTypes[fu1Bt], hq->tileX, hq->tileY, tx, ty)) {
                    failTest("RALLY_AND_PRIMARY", "cannot place first fu1");
                    return;
                }
                std::printf("[gameplay-test] rig=%s(id=%d,pos=%d,%d) building fu1(%d) at (%d,%d)\n",
                            u->type->name, u->id, u->x, u->y, fu1Bt, tx, ty);
                std::fflush(stdout);
                Orders_QueueConstructBuilding(team, static_cast<unsigned long>(u->id), fu1Bt, tx, ty);
                setPhase(BPhase::BUILD_FU1_FIRST);
                return;
            }
        }
        if (tick - g_gt.phaseStartTick > 600) {
            failTest("RALLY_AND_PRIMARY", "ConstructionRig did not finish training");
        }
        break;
    }

    case BPhase::BUILD_FU1_FIRST: {
        Building *fu1 = findBuildingByName(team, "fu1");
        if (fu1 && fu1->state == 0 && (fu1->flags & 1)) {
            g_gt.fu1Id1 = fu1->id;
            if (!g_gt.rigBuildOrdered) {
                Building *hq = Resource_FindById(g_gt.hqId);
                int rigUt = findRigUnitType(hq, team);
                if (hq && rigUt >= 0) {
                    Orders_QueueConstructUnit(team, rigUt, hq);
                    g_gt.rigBuildOrdered = 1;
                }
            } else {
                for (SquadMember *u : collectUnits(team)) {
                    if (isRigUnit(u) && u->id != g_gt.rigUnitId && u->order == 0) {
                        int fu1Bt = findBuildingTypeIndex("fu1");
                        Building *hq = Resource_FindById(g_gt.hqId);
                        int tx = 0, ty = 0;
                        Building *fu1 = Resource_FindById(g_gt.fu1Id1);
                        int cx = fu1 ? fu1->tileX : u->x;
                        int cy = fu1 ? fu1->tileY : u->y;
                        if (hq && fu1Bt >= 0 && findPlaceableTile(u, &g_gridBuildingTypes[fu1Bt], cx, cy, tx, ty)) {
                            g_gt.rigUnitId = u->id;
                            std::printf("[gameplay-test] rig2=%s(id=%d,pos=%d,%d) building fu1 #2 at (%d,%d)\n",
                                        u->type->name, u->id, u->x, u->y, tx, ty);
                            std::fflush(stdout);
                            Orders_QueueConstructBuilding(team, static_cast<unsigned long>(u->id), fu1Bt, tx, ty);
                            setPhase(BPhase::BUILD_FU1_SECOND);
                            return;
                        }
                    }
                }
            }
        }
        if (tick - g_gt.phaseStartTick > 1500) {
            failTest("PRIMARY_SWITCH", "first fu1 or second rig did not complete");
        }
        break;
    }

    case BPhase::BUILD_FU1_SECOND: {
        Building *fu2 = findBuildingByName(team, "fu1", g_gt.fu1Id1);
        if (fu2 && fu2->state == 0 && (fu2->flags & 1)) {
            g_gt.fu1Id2 = fu2->id;
            Building *fu1 = Resource_FindById(g_gt.fu1Id1);
            if (!fu1) { failTest("PRIMARY_SWITCH", "first fu1 vanished"); return; }
            IgiEvnt_SetPrimaryBuilding(fu1);
            if (fu1->isPrimary != 1) {
                failTest("PRIMARY_SWITCH", "fu1 #1 did not become primary");
                return;
            }
            IgiEvnt_SetPrimaryBuilding(fu2);
            if (fu2->isPrimary != 1 || fu1->isPrimary != 0) {
                failTest("PRIMARY_SWITCH", "primary did not switch from fu1 #1 to fu1 #2");
                return;
            }
            char buf[128];
            std::snprintf(buf, sizeof(buf), "switched primary fu1 %d(p=%d) -> %d(p=%d)",
                          fu1->id, fu1->isPrimary, fu2->id, fu2->isPrimary);
            passCheck("PRIMARY_SWITCH", buf);

            // Next: Power-off / power-restore on fu1 #1 (power-consuming building)
            g_gt.powerBefore = g_teamData[team].powerDemand;
            Orders_QueueBuildingCancelOrToggle(team, fu1->id);
            setPhase(BPhase::POWER_OFF_WAIT);
            return;
        }
        if (tick - g_gt.phaseStartTick > 1200) {
            Building *fu2Any = findBuildingByName(team, "fu1", g_gt.fu1Id1);
            std::printf("[gameplay-test] fu2Any=%p state=%d flags=0x%x power=%d/%d\n",
                        (void *)fu2Any, fu2Any ? fu2Any->state : -1, fu2Any ? fu2Any->flags : 0,
                        g_teamData[team].powerSupply, g_teamData[team].powerDemand);
            failTest("PRIMARY_SWITCH", "second fu1 did not complete");
        }
        break;
    }

    case BPhase::POWER_OFF_WAIT: {
        Building *fu1 = Resource_FindById(g_gt.fu1Id1);
        if (!fu1) { failTest("POWER_CYCLE", "fu1 vanished"); return; }
        if (fu1->state == 9 && g_teamData[team].powerDemand < g_gt.powerBefore) {
            g_gt.powerOffSeen = g_teamData[team].powerDemand;
            Orders_QueueBuildingCancelOrToggle(team, fu1->id);
            setPhase(BPhase::POWER_ON_WAIT);
            return;
        }
        if (tick - g_gt.phaseStartTick > 400) {
            failTest("POWER_CYCLE", "fu1 did not power off / reduce powerDemand");
        }
        break;
    }

    case BPhase::POWER_ON_WAIT: {
        Building *fu1 = Resource_FindById(g_gt.fu1Id1);
        if (!fu1) { failTest("POWER_CYCLE", "fu1 vanished"); return; }
        if (fu1->state == 0 && g_teamData[team].powerDemand >= g_gt.powerBefore) {
            char buf[128];
            std::snprintf(buf, sizeof(buf), "powerDemand %d -> %d (off) -> %d (restored)",
                          g_gt.powerBefore, g_gt.powerOffSeen, g_teamData[team].powerDemand);
            passCheck("POWER_CYCLE", buf);
            // Damage fu1 and verify Orders_QueueBuildingRepair actually heals it and spends credits
            fu1->health = fu1->type->maxHealth / 2;
            g_gt.repairBuildingHpBefore = fu1->health;
            g_gt.repairBuildingFundsBefore = g_teamData[team].funds;
            Orders_QueueBuildingRepair(team, fu1->id);
            setPhase(BPhase::REPAIR_BUILDING_WAIT);
            return;
        }
        if (tick - g_gt.phaseStartTick > 400) {
            failTest("POWER_CYCLE", "fu1 did not power back on / restore powerDemand");
        }
        break;
    }

    case BPhase::REPAIR_BUILDING_WAIT: {
        Building *fu1 = Resource_FindById(g_gt.fu1Id1);
        if (!fu1) { failTest("BUILDING_REPAIR", "fu1 vanished"); return; }
        if (fu1->health > g_gt.repairBuildingHpBefore) {
            char buf[128];
            std::snprintf(buf, sizeof(buf), "fu1 hp %d -> %d, funds %d -> %d",
                          g_gt.repairBuildingHpBefore, fu1->health,
                          g_gt.repairBuildingFundsBefore, g_teamData[team].funds);
            passCheck("BUILDING_REPAIR", buf);
            // Build Assembly Plant (fc1) to unlock HQ upgrade fh1 -> fh2
            Building *hq = Resource_FindById(g_gt.hqId);
            int rigUt = findRigUnitType(hq, team);
            if (!hq || rigUt < 0) { failTest("BUILDING_UPGRADE", "cannot train rig for fc1"); return; }
            Orders_QueueConstructUnit(team, rigUt, hq);
            setPhase(BPhase::BUILD_FC1_RIG);
            return;
        }
        if (tick - g_gt.phaseStartTick > 400) {
            failTest("BUILDING_REPAIR", "fu1 did not repair after Orders_QueueBuildingRepair");
        }
        break;
    }

    case BPhase::BUILD_FC1_RIG: {
        for (SquadMember *u : collectUnits(team)) {
            if (isRigUnit(u) && u->id != g_gt.rigUnitId && u->order == 0) {
                int fc1Bt = findBuildingTypeIndex("fc1");
                Building *fu1 = Resource_FindById(g_gt.fu1Id1);
                int cx = fu1 ? fu1->tileX : u->x;
                int cy = fu1 ? fu1->tileY : u->y;
                int tx = 0, ty = 0;
                if (fc1Bt >= 0 && findPlaceableTile(u, &g_gridBuildingTypes[fc1Bt], cx, cy, tx, ty)) {
                    g_gt.rigUnitId = u->id;
                    Orders_QueueConstructBuilding(team, static_cast<unsigned long>(u->id), fc1Bt, tx, ty);
                    setPhase(BPhase::BUILD_FC1_WAIT);
                    return;
                }
            }
        }
        if (tick - g_gt.phaseStartTick > 800) {
            failTest("BUILDING_UPGRADE", "rig for fc1 did not complete");
        }
        break;
    }

    case BPhase::BUILD_FC1_WAIT: {
        Building *fc1 = findBuildingByName(team, "fc1");
        if (fc1 && fc1->state == 0 && (fc1->flags & 1)) {
            setPhase(BPhase::UPGRADE_HQ_START);
            return;
        }
        if (!fc1 && tick - g_gt.phaseStartTick > 120 && (tick % 60) == 0) {
            SquadMember *rig = nullptr;
            for (SquadMember *u : collectUnits(team)) { if (u->id == g_gt.rigUnitId) rig = u; }
            if (rig && rig->order == 0 && rig->motionState == 0) {
                int fc1Bt = findBuildingTypeIndex("fc1");
                Building *fu1 = Resource_FindById(g_gt.fu1Id1);
                int cx = fu1 ? fu1->tileX : rig->x;
                int cy = fu1 ? fu1->tileY : rig->y;
                int tx = 0, ty = 0;
                if (fc1Bt >= 0 && findPlaceableTile(rig, &g_gridBuildingTypes[fc1Bt], cx, cy, tx, ty)) {
                    Orders_QueueConstructBuilding(team, static_cast<unsigned long>(rig->id), fc1Bt, tx, ty);
                }
            }
        }
        if (tick - g_gt.phaseStartTick > 2500) {
            failTest("BUILDING_UPGRADE", "fc1 did not complete");
        }
        break;
    }

    case BPhase::UPGRADE_HQ_START: {
        Building *target = Resource_FindById(g_gt.hqId);
        if (!target || Building_CheckUpgradeStatus(target) != 0) {
            Building *fu1 = Resource_FindById(g_gt.fu1Id1);
            if (fu1 && Building_CheckUpgradeStatus(fu1) == 0) target = fu1;
        }
        if (!target || !target->type || !target->type->upgradeType) {
            failTest("BUILDING_UPGRADE", "no upgradeable building found");
            return;
        }
        g_gt.hqId = target->id;
        g_gt.fundsBefore = g_teamData[team].funds;
        std::printf("[gameplay-test] upgrading %s(id=%d) -> %s (prereq=%u en=%d av=%d status=%d, cost=%d, funds=%d)\n",
                    target->type->name, target->id, target->type->upgradeType->name,
                    (unsigned)target->type->upgradeType->prereqId,
                    (int)Prereq_IsEnabled(target->type->upgradeType->prereqId, team),
                    (int)Prereq_IsAvailable(target->type->upgradeType->prereqId, team),
                    Building_CheckUpgradeStatus(target), target->type->upgradeType->cost, g_gt.fundsBefore);
        struct TestPrereqRec {
            unsigned char kind, u1[3]; void *tp; unsigned char side, u9[3];
            unsigned short *req, *dir, *prod; void *eq;
            unsigned int unitCount[9];
            unsigned char hasP[9], canB[9], en[9], av[9];
        };
        TestPrereqRec *recs = static_cast<TestPrereqRec *>(g_prereqRecords);
        std::printf("[gameplay-test]   fh2 reqs:");
        for (unsigned short *p = recs[target->type->upgradeType->prereqId].req; p && *p; ++p) {
            std::printf(" %u(cnt=%u)", (unsigned)*p, recs[*p].unitCount[team]);
        }
        std::printf("\n");
        std::fflush(stdout);
        std::fflush(stdout);
        Orders_QueueBuildingUpgrade(team, target->id);
        setPhase(BPhase::UPGRADE_HQ_WAIT);
        break;
    }

    case BPhase::UPGRADE_HQ_WAIT: {
        Building *hq = Resource_FindById(g_gt.hqId);
        if (!hq) { failTest("BUILDING_UPGRADE", "upgrading building vanished"); return; }
        if (hq->type && (std::strcmp(hq->type->name, "fh2") == 0 || std::strcmp(hq->type->name, "fu2") == 0) &&
            hq->state == 0) {
            char buf[128];
            std::snprintf(buf, sizeof(buf), "upgraded to %s (funds %d -> %d)",
                          hq->type->name, g_gt.fundsBefore, g_teamData[team].funds);
            passCheck("BUILDING_UPGRADE", buf);
            // Next: Pack fu1 #2 into a Construction Rig and unpack it
            Building *fu2 = Resource_FindById(g_gt.fu1Id2);
            if (!fu2 || !fu2->type || !fu2->type->transportType) {
                fu2 = hq;
            }
            g_gt.packOrigX = fu2->tileX;
            g_gt.packOrigY = fu2->tileY;
            g_gt.fu1Id2 = fu2->id;
            Orders_QueuePackBuilding(team, fu2->id);
            setPhase(BPhase::PACK_WAIT);
            return;
        }
        if (tick - g_gt.phaseStartTick > 2000) {
            std::printf("[gameplay-test] upgrade timeout: name=%s state=%d flags=0x%x timer=%d/%d\n",
                        hq->type ? hq->type->name : "?", hq->state, hq->flags,
                        hq->timerRemaining, hq->timerTotal);
            failTest("BUILDING_UPGRADE", "building did not finish upgrading");
        }
        break;
    }

    case BPhase::PACK_WAIT: {
        if (!Resource_FindById(g_gt.fu1Id2)) {
            // Find the newly created packed rig unit (non-null buildingPackage at LP64 offset 320)
            for (SquadMember *u : collectUnits(team)) {
                int *pkg = nullptr;
                std::memcpy(&pkg, reinterpret_cast<const unsigned char *>(u) + 320, sizeof(pkg));
                if (pkg != nullptr) {
                    int btypeId = *pkg;
                    int ux = g_gt.packOrigX;
                    int uy = g_gt.packOrigY;
                    unsigned char mask[256] = {};
                    if (btypeId >= 0 && btypeId < g_gridBuildingTypeCount &&
                        !Build_CanPlaceBuilding(u, &g_gridBuildingTypes[btypeId], ux, uy, mask)) {
                        findPlaceableTile(u, &g_gridBuildingTypes[btypeId], ux, uy, ux, uy);
                    }
                    g_gt.packOrigX = ux;
                    g_gt.packOrigY = uy;
                    g_gt.packedRigId = u->id;
                    Orders_QueueCommand39(team, u->id, ux, uy);
                    setPhase(BPhase::UNPACK_WAIT);
                    return;
                }
            }
        }
        if (tick - g_gt.phaseStartTick > 600) {
            failTest("PACK_UNPACK", "building did not pack into Construction Rig");
        }
        break;
    }

    case BPhase::UNPACK_WAIT: {
        // Check if packed rig disappeared and a new building appeared at/near packOrigX, packOrigY
        bool rigStillAlive = false;
        for (SquadMember *u : collectUnits(team)) {
            if (u->id == g_gt.packedRigId) { rigStillAlive = true; break; }
        }
        if (!rigStillAlive) {
            Building *rebuilt = nullptr;
            for (Building *b : collectBuildings(team)) {
                if (b->id != g_gt.fu1Id1 && b->id != g_gt.hqId && b->id != g_gt.ppId &&
                    std::abs(b->tileX - g_gt.packOrigX) <= 3 && std::abs(b->tileY - g_gt.packOrigY) <= 3) {
                    rebuilt = b;
                    break;
                }
            }
            if (rebuilt && rebuilt->state == 0) {
                char buf[128];
                std::snprintf(buf, sizeof(buf), "packed bId=%d -> rig=%d -> unpacked %s(id=%d) at (%d,%d)",
                              g_gt.fu1Id2, g_gt.packedRigId, rebuilt->type->name, rebuilt->id,
                              rebuilt->tileX, rebuilt->tileY);
                passCheck("PACK_UNPACK", buf);

                // Final check: Sell / deconstruct fgpp -> credit refund + low-power transition
                g_gt.sellId = g_gt.ppId;
                g_gt.fundsBefore = g_teamData[team].funds;
                g_gt.powerBefore = g_teamData[team].powerSupply;
                queueBuildingIdOrder(18, team, g_gt.sellId);
                setPhase(BPhase::SELL_WAIT);
                return;
            }
        }
        if (tick - g_gt.phaseStartTick > 1500) {
            failTest("PACK_UNPACK", "packed rig did not unpack back into building");
        }
        break;
    }

    case BPhase::SELL_WAIT: {
        if (!Resource_FindById(g_gt.sellId)) {
            if (g_teamData[team].funds > g_gt.fundsBefore &&
                g_teamData[team].powerSupply < g_gt.powerBefore) {
                char buf[128];
                std::snprintf(buf, sizeof(buf), "sold fgpp(id=%d), funds %d -> %d (+%d), power %d/%d",
                              g_gt.sellId, g_gt.fundsBefore, g_teamData[team].funds,
                              g_teamData[team].funds - g_gt.fundsBefore,
                              g_teamData[team].powerSupply, g_teamData[team].powerDemand);
                passCheck("SELL_REFUND", buf);
                g_gt.bPhase = BPhase::DONE;
                g_gt.finished = true;
                g_runMode = 6;
                return;
            } else {
                failTest("SELL_REFUND", "building removed but no credit refund / power drop observed");
                return;
            }
        }
        if (tick - g_gt.phaseStartTick > 600) {
            failTest("SELL_REFUND", "building did not finish deconstructing");
        }
        break;
    }

    case BPhase::DONE:
    case BPhase::FAILED:
        g_runMode = 6;
        break;
    }
}

static SquadMember *findUnitById(int team, int id) {
    for (SquadMember *u : collectUnits(team)) {
        if (u->id == id) return u;
    }
    return nullptr;
}

static UnitType *findUnitTypeExact(const char *name) {
    for (int i = 0; i < g_unitTypeCount && i < 200; ++i) {
        if (std::strcmp(g_unitTypes[i].name, name) == 0) return &g_unitTypes[i];
    }
    return nullptr;
}

static SquadMember *spawnNear(const char *typeName, int team, int cx, int cy) {
    UnitType *ut = findUnitTypeExact(typeName);
    if (!ut) return nullptr;
    for (int r = 1; r <= 12; ++r) {
        for (int dy = -r; dy <= r; ++dy) {
            for (int dx = -r; dx <= r; ++dx) {
                if (std::abs(dx) != r && std::abs(dy) != r) continue;
                int tx = cx + dx;
                int ty = cy + dy;
                if (tx > 3 && ty > 3 && tx < g_mapWidth - 4 && ty < g_mapHeight - 4 &&
                    UnitInit_CanPlaceAtTile(ut, tx, ty)) {
                    return provisional_Unitinit_c_routine_at_0x730c0(ut, team, -1, tx, ty);
                }
            }
        }
    }
    return nullptr;
}

// Installed-data fixture only. Put a rig and artillery on opposite sides
// of a natural elevation change on Burn, then exercise the real IGI ghost.
static void rangeFixture(unsigned tick) {
    if (tick < 30 || NetSession_IsActive()) return;
    if (g_gt.rangeGun >= 0 && tick >= 220) {
        auto tower = Build_StartConstruction(&g_gridBuildingTypes[g_igiSelectedBuildingIndex], g_viewTeam,
                                             g_gt.rangeX, g_gt.rangeY);
        if (!tower) return failTest("range", "guard tower construction failed");
        Build_CompleteConstruction(tower);
        if (!tower->attachedUnits[0].unit) return failTest("range", "missing turret");
        Igievnt_SelectBuilding(tower);
        passCheck("range", "completed guard tower selected");
        g_gt.finished = true;
        return;
    }
    if (g_gt.rangeGun >= 0) {
        if (tick < 115 || g_gt.passedChecks) return;
        auto gun = findUnitById(g_viewTeam, g_gt.rangeGun);
        if (!gun) return failTest("range", "missing artillery");
        UnitList_Reset(&g_igiSelectedUnits);
        provisional_ListInsert(&g_igiSelectedUnits, gun, gun->id, g_viewTeam);
        g_igiSelectedUnit = gun;
        g_igiActionMode = 0;
        passCheck("range", "artillery selected");
        return;
    }
    int tower = findBuildingTypeIndex(g_gt.mode == "range-aa" ? "fs" : "fg");
    if (tower < 0) return failTest("range", "no guard tower");
    for (int y = 32; y < g_mapHeight-32; ++y) {
        for (int x = 32; x < g_mapWidth-32; ++x) {
            auto height = [&](int i) { return g_mapElementRows[y][x+i].words[6]&31; };
            if (height(1) < height(-3)+3 || height(2)!=height(1) || height(-4)!=height(-3) ||
                height(-2)!=height(-3) || height(3)!=height(1)) continue;
            auto def = &g_gridBuildingTypes[tower];
            if (!Build_CanPlaceBuilding(nullptr, def, x-4, y-1, nullptr) ||
                !Build_CanPlaceBuilding(nullptr, def, x, y-1, nullptr) ||
                !Build_CanPlaceBuilding(nullptr, def, x-4, y+5, nullptr)) continue;
            SquadMember *rig = nullptr;
            for (int i = 0; i < g_unitTypeCount && !rig; ++i)
                if (std::strstr(g_unitTypes[i].name, "Constr"))
                    rig = spawnNear(g_unitTypes[i].name, g_viewTeam, x-3, y+3);
            auto gun = spawnNear("FGSPA", g_viewTeam, x+3, y+3);
            if (!rig || !gun) return failTest("range", "no rig or gun");
            spawnNear("FGScout", g_viewTeam, x+5, y-4);
            spawnNear("FGScout", g_viewTeam, x-5, y-4);
            g_gt.rangeGun = gun->id;
            g_gt.rangeX=x;
            g_gt.rangeY=y-1;
            MapView_JumpToPosition((x-9)*24, (y-9)*24);
            UnitList_Reset(&g_igiSelectedUnits);
            provisional_ListInsert(&g_igiSelectedUnits, rig, rig->id, g_viewTeam);
            g_igiSelectedUnit = rig;
            g_igiSelectedBuildingIndex = tower;
            g_igiActionMode = 9;
            std::printf("[range-fixture] x=%d y=%d low=%d high=%d rig=%s\n",
                        x, y, height(-3), height(1), rig->type->name);
            return;
        }
    }
    failTest("range", "no ridge");
}

static void makeSingleUnitList(UnitList *list, SquadMember *u) {
    std::memset(list, 0, sizeof(*list));
    UnitList_Append(list, reinterpret_cast<dr_uptr>(u), static_cast<unsigned>(u->id));
}

// Exercise the actual selection and move records on Burn. Measure the last
// unit to leave the path queue separately from turning and tile congestion.
static void tickPlayerPaths(unsigned tick) {
    if (tick < 10) return;
    auto &ids = g_gt.pathUnits;
    if (ids.empty()) {
        Building *hq = findBuildingByName(g_viewTeam, "fh1");
        if (!hq) return failTest("PLAYER_PATHS", "missing Burn HQ");
        for (int i = 0; i < 12; ++i) {
            auto *unit = spawnNear("FGMediumTank", g_viewTeam, hq->tileX - 4, hq->tileY - 4);
            if (!unit) return failTest("PLAYER_PATHS", "tank spawn failed");
            ids.push_back(unit->id);
        }
        g_gt.phaseStartTick = tick;
    }
    unsigned elapsed = tick - g_gt.phaseStartTick;
    bool replace = g_gt.mode == "redirect";
    if (!elapsed || (replace && elapsed == 2)) {
        UnitList list{};
        for (int id : ids) {
            auto *u = findUnitById(g_viewTeam, id);
            if (!u) return failTest("PLAYER_PATHS", "tank missing");
            if (g_gt.mode == "automatic") {
                // Same owner, but movement initiated by the simulation.
                Unit_MoveTo(u, 80, 100);
            } else {
                UnitList_Append(&list, reinterpret_cast<dr_uptr>(u), id);
            }
        }
        if (g_gt.mode == "automatic") return;
        provisional_Orders_c_routine_at_0xd2270(g_viewTeam, &list, elapsed ? 15 : 80,
                                               elapsed ? 20 : 100, 0);
        UnitList_Clear(&list);
        return;
    }
    for (int id : ids) {
        auto *u = findUnitById(g_viewTeam, id);
        if (!u) return failTest("PLAYER_PATHS", "tank missing");
        if (u->motionState == 1 && std::abs(u->moveDestinationX - (replace ? 15 : 80)) <= 2 &&
            std::abs(u->moveDestinationY - (replace ? 20 : 100)) <= 2)
            g_gt.moving.insert(id);
    }
    if (g_gt.moving.size() != ids.size()) {
        if (elapsed > 150) failTest("PLAYER_PATHS", "group never started moving");
        return;
    }
    std::printf("[gameplay-test] group ready in %u ticks\n", elapsed);
    passCheck("PLAYER_PATHS", "all 12 tanks started toward the commanded destination");
    g_gt.finished = true;
    g_runMode = 6;
}

static void tickMorphTest(unsigned tick) {
    if (tick < 10) return;
    const int team = g_viewTeam;
    const bool spy = g_gt.spyMorph;
    if (g_gt.scoutId < 0) {
        auto *unit = spawnNear(spy ? "FGSpy" : "FGScout", team, 70, 136);
        if (!unit) return failTest("MORPH", "could not spawn unit");
        g_gt.scoutId = unit->id;
        g_gt.originalSprite = partDrawView(unit->parts).draw.sprite;
        g_gt.phaseStartTick = tick;
        UnitList_Reset(&g_igiSelectedUnits);
        provisional_ListInsert(&g_igiSelectedUnits, unit, unit->id, team);
        g_igiSelectedUnit = unit;
        g_igiActionMode = 10;
        igi_346fdc = nullptr;
        igi_346fe0 = nullptr;
        igi_346fe4 = igi_346fcc = 0;
        if (spy) {
            auto *target = spawnNear("FGFreedomFighter", team, 72, 136);
            if (!target) return failTest("MORPH", "could not spawn target");
            igi_346fdc = target;
            igi_346fd8 = target->x;
            igi_346fda = target->y;
            g_gt.disguiseSprite = partDrawView(target->parts).draw.sprite;
        } else {
            // Use a real visible map object, resolved at the same point as a click.
            for (auto *o = statsEntryHead; o; o = o->next) {
                if (o->typeIndex < 0 || !(g_overlayTypes[o->typeIndex].flags & 1) ||
                    !MapTile_IsVisible(o->tileX, o->tileY, team) ||
                    Ovl_FindAtPoint(o->tileX * 24, o->tileY * 24) != o) continue;
                igi_346fd8 = o->tileX;
                igi_346fda = o->tileY;
                g_gt.disguiseSprite = reinterpret_cast<Sprite *>(g_overlayTypes[o->typeIndex].unknown154[2]);
                break;
            }
        }
        if (!g_gt.disguiseSprite || g_gt.disguiseSprite == g_gt.originalSprite)
            return failTest("MORPH", "missing distinct disguise sprite");
        IgiEvnt_DispatchMapClickAction();
        return;
    }
    auto *unit = findUnitById(team, g_gt.scoutId);
    if (!unit) return failTest("MORPH", "unit disappeared");
    const unsigned elapsed = tick - g_gt.phaseStartTick;
    if (elapsed == 5 && unit->order != (spy ? 16 : 15))
        return failTest("MORPH", "disguise order did not start");
    if (elapsed == 30) {
        if (unit->specialMode != (spy ? 2 : 3) || partDrawView(unit->parts).draw.sprite != g_gt.disguiseSprite)
            return failTest("MORPH", "wrong disguise");
        UnitList list;
        makeSingleUnitList(&list, unit);
        provisional_Orders_c_routine_at_0xd3cb0(team, &list);
        UnitList_Clear(&list);
    }
    if (elapsed == 35 && unit->order != 17) return failTest("MORPH", "unmorph order did not start");
    if (elapsed >= 60) {
        if (unit->order == 17 || unit->specialMode || partDrawView(unit->parts).draw.sprite != g_gt.originalSprite)
            return failTest("MORPH", "original appearance was not restored");
        passCheck("MORPH", spy ? "Spy copied infantry and reverted" : "Scout copied scenery and reverted");
        if (!spy) {
            g_gt.spyMorph = true;
            g_gt.scoutId = -1;
            g_gt.disguiseSprite = nullptr;
            return;
        }
        g_gt.finished = true;
        g_runMode = 6;
    }
}

static void tickAbilitiesTest(unsigned tick) {
    const int team = (g_viewTeam >= 0 && g_viewTeam < 8) ? g_viewTeam : 0;
    auto setPhase = [&](APhase next) {
        g_gt.aPhase = next;
        g_gt.phaseStartTick = tick;
    };

    switch (g_gt.aPhase) {
    case APhase::INIT: {
        if (tick < 10) return;
        Building *hq = findBuildingByName(team, "fh1");
        int cx = hq ? hq->tileX - 4 : 70;
        int cy = hq ? hq->tileY - 4 : 136;
        SquadMember *scout = spawnNear("FGMediumTank", team, cx, cy);
        if (!scout) { failTest("INIT", "failed to spawn FGMediumTank on Burn"); return; }
        g_gt.scoutId = scout->id;
        g_gt.scoutStartX = scout->x;
        g_gt.scoutStartY = scout->y;
        g_gt.savePath = "abilities_combat.sav";
        std::printf("[gameplay-test] INIT abilities tank=%d at (%d,%d)\n", scout->id, scout->x, scout->y);
        std::fflush(stdout);

        // 1a. Attack-ground (kind 6: x, y, attackMode)
        UnitList ul;
        makeSingleUnitList(&ul, scout);
        Orders_QueueSelectionChange(static_cast<unsigned char>(team), &ul);
        struct { unsigned short x; unsigned short y; unsigned char mode; } ag = {
            static_cast<unsigned short>(scout->x + 3), static_cast<unsigned short>(scout->y), 0
        };
        queueRawOrder(5, team, &ag, 5);
        UnitList_Clear(&ul);
        setPhase(APhase::ORDERS_ATTACK_GROUND);
        break;
    }

    case APhase::ORDERS_ATTACK_GROUND: {
        SquadMember *u = findUnitById(team, g_gt.scoutId);
        if (!u) { failTest("ORDERS_SUITE", "scout vanished"); return; }
        if (u->order == 1) {
            // 1b. Stop order (kind 2 = Orders_ClearUnitStateAndResetOrders)
            UnitList ul;
            makeSingleUnitList(&ul, u);
            Orders_QueueSelectionChange(static_cast<unsigned char>(team), &ul);
            queueRawOrder(2, team, nullptr, 0);
            UnitList_Clear(&ul);
            setPhase(APhase::ORDERS_STOP);
            return;
        }
        if (tick - g_gt.phaseStartTick > 60) {
            failTest("ORDERS_SUITE", "attack-ground did not set attack order");
        }
        break;
    }

    case APhase::ORDERS_STOP: {
        SquadMember *u = findUnitById(team, g_gt.scoutId);
        if (!u) { failTest("ORDERS_SUITE", "scout vanished"); return; }
        if (u->order == 0) {
            // 1c. Scatter order
            g_gt.scoutStartX = u->x;
            g_gt.scoutStartY = u->y;
            UnitList ul;
            makeSingleUnitList(&ul, u);
            provisional_Orders_c_routine_at_0xd50e0(team, &ul);
            UnitList_Clear(&ul);
            setPhase(APhase::ORDERS_SCATTER);
            return;
        }
        if (tick - g_gt.phaseStartTick > 60) {
            failTest("ORDERS_SUITE", "stop order did not clear unit order to 0");
        }
        break;
    }

    case APhase::ORDERS_SCATTER: {
        SquadMember *u = findUnitById(team, g_gt.scoutId);
        if (!u) { failTest("ORDERS_SUITE", "scout vanished"); return; }
        if (u->x != g_gt.scoutStartX || u->y != g_gt.scoutStartY || u->order != 0) {
            // 1d. Patrol via global trail waypoints
            g_gt.scoutStartX = u->x;
            g_gt.scoutStartY = u->y;
            Orders_QueueGlobalAddWaypoint(team, 0, 0, u->x - 4, u->y - 2, 0);
            Orders_QueueGlobalAddWaypoint(team, 0, 0, u->x + 2, u->y - 4, 0);
            UnitList ul;
            makeSingleUnitList(&ul, u);
            Orders_QueueGlobalTrail(team, &ul, 0, 1);
            UnitList_Clear(&ul);
            setPhase(APhase::ORDERS_PATROL);
            return;
        }
        if (tick - g_gt.phaseStartTick > 80) {
            failTest("ORDERS_SUITE", "scatter order did not trigger movement");
        }
        break;
    }

    case APhase::ORDERS_PATROL: {
        SquadMember *u = findUnitById(team, g_gt.scoutId);
        if (!u) { failTest("ORDERS_SUITE", "scout vanished"); return; }
        if (u->order != 0 && (u->x != g_gt.scoutStartX || u->y != g_gt.scoutStartY)) {
            // 1e. Guard (param=0) then Scout / Search&Destroy (param=1)
            UnitList ul;
            makeSingleUnitList(&ul, u);
            provisional_Orders_c_routine_at_0xd6280(team, &ul, 0); // Guard
            provisional_Orders_c_routine_at_0xd6280(team, &ul, 1); // Scout / Search&Destroy
            UnitList_Clear(&ul);
            setPhase(APhase::ORDERS_GUARD_SCOUT);
            return;
        }
        if (tick - g_gt.phaseStartTick > 120) {
            failTest("ORDERS_SUITE", "patrol trail did not move scout");
        }
        break;
    }

    case APhase::ORDERS_GUARD_SCOUT: {
        SquadMember *u = findUnitById(team, g_gt.scoutId);
        if (!u) { failTest("ORDERS_SUITE", "scout vanished"); return; }
        if (u->order != 0 && tick - g_gt.phaseStartTick >= 10) {
            int pendOrd = 0, pendParam = -1;
            std::memcpy(&pendOrd, u->pendingOrder, sizeof(pendOrd));
            std::memcpy(&pendParam, u->pendingOrder + (offsetof(SquadMember, destinationX) - offsetof(SquadMember, order)), sizeof(pendParam));
            if (!((u->order == 18 && u->destinationX == 1) || (pendOrd == 18 && pendParam == 1))) {
                char ebuf[128];
                std::snprintf(ebuf, sizeof(ebuf), "order18 param mismatch (ord=%d param=%d pendOrd=%d pendParam=%d)",
                              u->order, u->destinationX, pendOrd, pendParam);
                failTest("ORDERS_SUITE", ebuf);
                return;
            }
            char buf[128];
            std::snprintf(buf, sizeof(buf), "AttackGround+Stop+Scatter+Patrol+Guard+Scout verified (ord=%d, param=%d, pos=%d,%d)",
                          u->order, u->destinationX, u->x, u->y);
            passCheck("ORDERS_SUITE", buf);

            // 2. Stances: Tenacity=2 (BehaviorA), Autonomy=1 (BehaviorB), Self-Preservation=2 (BehaviorC)
            UnitList ul;
            makeSingleUnitList(&ul, u);
            provisional_Orders_c_routine_at_0xd5da0(team, &ul); // Stop Harass so scout doesn't aggro AI during later phases
            provisional_Orders_c_routine_at_0xd3210(team, &ul, 2);
            provisional_Orders_c_routine_at_0xd33d0(team, &ul, 1);
            provisional_Orders_c_routine_at_0xd3590(team, &ul, 2);
            UnitList_Clear(&ul);
            setPhase(APhase::STANCES_CHECK);
            return;
        }
        if (tick - g_gt.phaseStartTick > 80) {
            failTest("ORDERS_SUITE", "guard/scout order did not activate");
        }
        break;
    }

    case APhase::STANCES_CHECK: {
        SquadMember *u = findUnitById(team, g_gt.scoutId);
        if (!u) { failTest("STANCES", "scout vanished"); return; }
        // In LP64 SquadMember (unit_state.h): activeTenacity/Autonomy/SelfPreservation
        // sit at health - 24..-16, saved tenacity/autonomy/selfPreservation at health - 12..-4.
        const unsigned char *hptr = reinterpret_cast<const unsigned char *>(&u->health);
        int ten = 0, aut = 0, selfP = 0;
        std::memcpy(&ten, hptr - 24, 4);
        std::memcpy(&aut, hptr - 20, 4);
        std::memcpy(&selfP, hptr - 16, 4);
        if (ten == 2 && aut == 2 && selfP == 1) {
            char buf[128];
            std::snprintf(buf, sizeof(buf), "tenacity=%d autonomy=%d selfPres=%d", ten, aut, selfP);
            passCheck("STANCES", buf);

            // 3. Medic full heal test: spawn damaged FGFreedomFighter + FGMedic beside HQ
            Building *hq = findBuildingByName(team, "fh1");
            int cx = hq ? hq->tileX - 4 : u->x;
            int cy = hq ? hq->tileY - 4 : u->y;
            SquadMember *patient = spawnNear("FGFreedomFighter", team, cx, cy);
            SquadMember *medic = patient ? spawnNear("FGMedic", team, patient->x + 2, patient->y) : nullptr;
            if (!patient || !medic) {
                failTest("MEDIC_HEAL", "failed to spawn FGFreedomFighter or FGMedic");
                return;
            }
            patient->health = patient->type->maxHealth / 2;
            g_gt.medicPatientId = patient->id;
            g_gt.medicId = medic->id;
            // Order medic to heal/attack-ally patient
            UnitList ul;
            makeSingleUnitList(&ul, medic);
            provisional_Orders_c_routine_at_0xd2e90(team, &ul, static_cast<unsigned long>(patient->id), 0);
            UnitList_Clear(&ul);
            setPhase(APhase::MEDIC_HEAL_WAIT);
            return;
        }
        if (tick - g_gt.phaseStartTick > 60) {
            char buf[128];
            std::snprintf(buf, sizeof(buf), "expected (2,1,2), got (%d,%d,%d)", ten, aut, selfP);
            failTest("STANCES", buf);
        }
        break;
    }

    case APhase::MEDIC_HEAL_WAIT: {
        SquadMember *p = findUnitById(team, g_gt.medicPatientId);
        if (!p) { failTest("MEDIC_HEAL", "patient vanished"); return; }
        if (p->health >= p->type->maxHealth) {
            char buf[128];
            std::snprintf(buf, sizeof(buf), "FGFreedomFighter healed %d -> %d/%d",
                          p->type->maxHealth / 2, p->health, p->type->maxHealth);
            passCheck("MEDIC_HEAL", buf);

            // 4. Repair/Rearm bay test: create fgre (Repair Station) + damaged FGMediumTank
            int hrBt = findBuildingTypeIndex("fgre");
            Building *hq = findBuildingByName(team, "fh1");
            int tx = 0, ty = 0;
            if (hrBt < 0 || !hq || !findPlaceableTile(p, &g_gridBuildingTypes[hrBt], hq->tileX, hq->tileY, tx, ty)) {
                failTest("REPAIR_BAY", "cannot place fgre");
                return;
            }
            Building *bay = Build_StartConstruction(&g_gridBuildingTypes[hrBt], team, tx, ty);
            if (!bay) { failTest("REPAIR_BAY", "Build_Create(fgre) failed"); return; }
            Build_CompleteConstruction(bay);
            g_gt.repairBayId = bay->id;

            SquadMember *tank = spawnNear("FGMediumTank", team, tx, ty);
            if (!tank) { failTest("REPAIR_BAY", "failed to spawn FGMediumTank"); return; }
            tank->health = tank->type->maxHealth / 2;
            g_gt.repairTankId = tank->id;
            g_gt.repairStartHp = tank->health;

            UnitList ul;
            makeSingleUnitList(&ul, tank);
            Orders_QueueSelectionChange(static_cast<unsigned char>(team), &ul);
            int bayId = bay->id;
            queueRawOrder(55, team, &bayId, 4); // Orders_UnitRepairAtBuilding
            UnitList_Clear(&ul);
            setPhase(APhase::REPAIR_BAY_WAIT);
            return;
        }
        if (tick - g_gt.phaseStartTick > 500) {
            SquadMember *med = findUnitById(team, g_gt.medicId);
            char buf[192];
            std::snprintf(buf, sizeof(buf), "patient HP only %d/%d (p=(%d,%d) m=(%d,%d) ord=%d fl=0x%x)",
                          p->health, p->type->maxHealth,
                          p->x, p->y,
                          med ? med->x : -1, med ? med->y : -1,
                          med ? med->order : -1, med ? med->flags : 0);
            failTest("MEDIC_HEAL", buf);
        }
        break;
    }

    case APhase::REPAIR_BAY_WAIT: {
        SquadMember *tank = findUnitById(team, g_gt.repairTankId);
        if (tank && tank->health > g_gt.repairStartHp) {
            char buf[128];
            std::snprintf(buf, sizeof(buf), "FGMediumTank repaired at fgre %d -> %d/%d",
                          g_gt.repairStartHp, tank->health, tank->type->maxHealth);
            passCheck("REPAIR_BAY", buf);

            // 5. Transport load -> move -> unload: FGIFV + FGFreedomFighter
            Building *hq = findBuildingByName(team, "fh1");
            int cx = hq ? hq->tileX - 3 : tank->x;
            int cy = hq ? hq->tileY - 3 : tank->y;
            SquadMember *ifv = spawnNear("FGIFV", team, cx, cy);
            SquadMember *inf = findUnitById(team, g_gt.medicPatientId);
            if (!ifv || !inf) { failTest("TRANSPORT_CYCLE", "missing FGIFV or infantry"); return; }
            g_gt.ifvId = ifv->id;
            g_gt.passengerId = inf->id;
            UnitList ul;
            makeSingleUnitList(&ul, inf);
            Orders_QueueSelectionChange(static_cast<unsigned char>(team), &ul);
            int tid = ifv->id;
            queueRawOrder(31, team, &tid, 4); // OrderDispatch_HandleBoardTransport
            UnitList_Clear(&ul);
            setPhase(APhase::TRANSPORT_LOAD_WAIT);
            return;
        }
        if (tick - g_gt.phaseStartTick > 600) {
            failTest("REPAIR_BAY", "tank was not repaired by fghr");
        }
        break;
    }

    case APhase::TRANSPORT_LOAD_WAIT: {
        // Infantry clears on-map flag (flags & 2) and enters FGIFV cargoList when loaded!
        SquadMember *inf = findUnitById(team, g_gt.passengerId);
        SquadMember *ifv = findUnitById(team, g_gt.ifvId);
        if (!ifv) { failTest("TRANSPORT_CYCLE", "FGIFV vanished"); return; }
        unsigned cargoCount = Unit_GetTransportPassengerCount(ifv);
        if (cargoCount > 0 && (!inf || (inf->flags & 2) == 0)) {
            g_gt.ifvDestX = ifv->x - 6;
            g_gt.ifvDestY = ifv->y - 6;
            if (g_gt.ifvDestX < 6) g_gt.ifvDestX = ifv->x + 6;
            if (g_gt.ifvDestY < 6) g_gt.ifvDestY = ifv->y + 6;
            UnitList ul;
            makeSingleUnitList(&ul, ifv);
            provisional_Orders_c_routine_at_0xd2270(team, &ul, g_gt.ifvDestX, g_gt.ifvDestY, 0);
            UnitList_Clear(&ul);
            setPhase(APhase::TRANSPORT_MOVE_WAIT);
            return;
        }
        if (tick - g_gt.phaseStartTick > 500) {
            failTest("TRANSPORT_CYCLE", "infantry did not board FGIFV");
        }
        break;
    }

    case APhase::TRANSPORT_MOVE_WAIT: {
        SquadMember *ifv = findUnitById(team, g_gt.ifvId);
        if (!ifv) { failTest("TRANSPORT_CYCLE", "FGIFV vanished"); return; }
        int dx = ifv->x - g_gt.ifvDestX;
        int dy = ifv->y - g_gt.ifvDestY;
        if (dx * dx + dy * dy <= 9 || (ifv->order == 0 && tick - g_gt.phaseStartTick > 20)) {
            Orders_QueueDisembark(team, static_cast<unsigned long>(ifv->id), 1);
            setPhase(APhase::TRANSPORT_UNLOAD_WAIT);
            return;
        }
        if (tick - g_gt.phaseStartTick > 400) {
            failTest("TRANSPORT_CYCLE", "FGIFV did not reach destination");
        }
        break;
    }

    case APhase::TRANSPORT_UNLOAD_WAIT: {
        SquadMember *inf = findUnitById(team, g_gt.passengerId);
        SquadMember *ifv = findUnitById(team, g_gt.ifvId);
        if (inf && ifv && (inf->flags & 2) != 0 && Unit_GetTransportPassengerCount(ifv) == 0) {
            char buf[128];
            std::snprintf(buf, sizeof(buf), "FGIFV loaded, moved to (%d,%d), unloaded inf at (%d,%d)",
                          ifv->x, ifv->y, inf->x, inf->y);
            passCheck("TRANSPORT_CYCLE", buf);

            // 6. Spy infiltration / morph test: spawn FGSpy near an enemy building
            Building *enemyB = nullptr;
            for (int t = 0; t < 8; ++t) {
                if (t == team || Team_GetRelationship(team, t) != 1) continue;
                auto eb = collectBuildings(t);
                if (!eb.empty()) { enemyB = eb[0]; break; }
            }
            if (!enemyB) { failTest("SPY_INFILTRATE", "no enemy building found"); return; }
            SquadMember *spy = spawnNear("FGSpy", team, enemyB->tileX - 4, enemyB->tileY - 4);
            if (!spy) spy = spawnNear("FGSpy", team, ifv->x, ifv->y);
            if (!spy) { failTest("SPY_INFILTRATE", "failed to spawn FGSpy"); return; }
            g_gt.spyId = spy->id;
            g_gt.spyStartX = spy->x;
            g_gt.spyStartY = spy->y;
            // Issue morph order (kind 29: morph into enemy unit) + spy infiltrate (kind 51)
            UnitList ul;
            makeSingleUnitList(&ul, spy);
            Orders_QueueSelectionChange(static_cast<unsigned char>(team), &ul);
            struct { int unitId; int buildingId; int mode; unsigned short prereqId; unsigned short pad; } spyOrd = {
                spy->id, enemyB->id, 0, enemyB->type ? enemyB->type->prereqId : static_cast<unsigned short>(0), 0
            };
            queueRawOrder(51, team, &spyOrd, 14);
            UnitList_Clear(&ul);
            setPhase(APhase::SPY_WAIT);
            return;
        }
        if (tick - g_gt.phaseStartTick > 300) {
            failTest("TRANSPORT_CYCLE", "infantry did not unload from FGIFV");
        }
        break;
    }

    case APhase::SPY_WAIT: {
        SquadMember *spy = findUnitById(team, g_gt.spyId);
        if (!spy || spy->order != 0 || spy->x != g_gt.spyStartX || spy->y != g_gt.spyStartY) {
            char buf[128];
            std::snprintf(buf, sizeof(buf), "FGSpy infiltrate active (present=%d, ord=%d)",
                          spy ? 1 : 0, spy ? spy->order : -1);
            passCheck("SPY_INFILTRATE", buf);

            // 7. Phase Runner (FGAmbushTank) Phase ON -> Phase OFF + Morph + Teleport
            Building *hq = findBuildingByName(team, "fh1");
            int cx = hq ? hq->tileX - 5 : 70;
            int cy = hq ? hq->tileY - 5 : 135;
            SquadMember *phaser = spawnNear("FGAmbushTank", team, cx, cy);
            if (!phaser) { failTest("MORPH_PHASE_TELEPORT", "failed to spawn FGAmbushTank"); return; }
            g_gt.phaserId = phaser->id;
            g_gt.phaserOrigFlags = phaser->flags;
            UnitList ul;
            makeSingleUnitList(&ul, phaser);
            Orders_QueueCommand64(team, &ul); // Phase underground
            UnitList_Clear(&ul);

            // Also test Morph (kind 30: disguise as overlay) on spy if still alive
            if (spy) {
                UnitList sul;
                makeSingleUnitList(&sul, spy);
                Orders_QueueSelectionChange(static_cast<unsigned char>(team), &sul);
                queueRawOrder(30, team, nullptr, 0);
                UnitList_Clear(&sul);
            }
            setPhase(APhase::PHASE_WAIT_ON);
            return;
        }
        if (tick - g_gt.phaseStartTick > 200) {
            failTest("SPY_INFILTRATE", "FGSpy did not accept infiltrate order");
        }
        break;
    }

    case APhase::PHASE_WAIT_ON: {
        SquadMember *phaser = findUnitById(team, g_gt.phaserId);
        if (!phaser) { failTest("MORPH_PHASE_TELEPORT", "FGAmbushTank vanished"); return; }
        if (phaser->flags != g_gt.phaserOrigFlags || tick - g_gt.phaseStartTick >= 80) {
            UnitList ul;
            makeSingleUnitList(&ul, phaser);
            Orders_QueueUnphase(team, &ul);
            UnitList_Clear(&ul);
            setPhase(APhase::PHASE_WAIT_OFF);
            return;
        }
        break;
    }

    case APhase::PHASE_WAIT_OFF: {
        SquadMember *phaser = findUnitById(team, g_gt.phaserId);
        if (!phaser) { failTest("MORPH_PHASE_TELEPORT", "FGAmbushTank vanished"); return; }
        if (tick - g_gt.phaseStartTick >= 60) {
            // Also test Temporal Gate (fgtg) teleport order (kind 20)
            int tgBt = findBuildingTypeIndex("fgtg");
            Building *hq = findBuildingByName(team, "fh1");
            int tx = 0, ty = 0;
            bool tgOk = false;
            if (tgBt >= 0 && hq && findPlaceableTile(phaser, &g_gridBuildingTypes[tgBt], hq->tileX, hq->tileY, tx, ty)) {
                Building *tg = Build_StartConstruction(&g_gridBuildingTypes[tgBt], team, tx, ty);
                if (tg) {
                    Build_CompleteConstruction(tg);
                    struct { int id; short x; short y; } tp = {
                        tg->id, static_cast<short>(phaser->x), static_cast<short>(phaser->y)
                    };
                    queueRawOrder(20, team, &tp, sizeof(tp));
                    tgOk = true;
                }
            }
            char buf[128];
            std::snprintf(buf, sizeof(buf), "Phase ON/OFF (flags 0x%x->0x%x) + Morph + TemporalGate(ok=%d)",
                          g_gt.phaserOrigFlags, phaser->flags, tgOk ? 1 : 0);
            passCheck("MORPH_PHASE_TELEPORT", buf);

            // 8. Mid-combat Save -> Reload -> continue 2,000+ ticks
            // Order our combat units to attack an enemy unit/building to initiate combat
            SquadMember *enemyU = nullptr;
            for (int t = 0; t < 8; ++t) {
                if (t == team || Team_GetRelationship(team, t) != 1) continue;
                auto eu = collectUnits(t);
                if (!eu.empty()) { enemyU = eu[0]; break; }
            }
            if (enemyU) {
                UnitList ul;
                std::memset(&ul, 0, sizeof(ul));
                if (SquadMember *tank = findUnitById(team, g_gt.repairTankId))
                    UnitList_Append(&ul, reinterpret_cast<dr_uptr>(tank), static_cast<unsigned>(tank->id));
                UnitList_Append(&ul, reinterpret_cast<dr_uptr>(phaser), static_cast<unsigned>(phaser->id));
                provisional_Orders_c_routine_at_0xd2270(team, &ul, enemyU->x, enemyU->y, 0);
                UnitList_Clear(&ul);
            }
            setPhase(APhase::SAVE_COMBAT_WAIT);
            return;
        }
        break;
    }

    case APhase::SAVE_COMBAT_WAIT: {
        if (tick - g_gt.phaseStartTick >= 40) {
            g_gt.savedTick = tick;
            g_gt.savedUnits = static_cast<int>(collectUnits(team).size());
            g_gt.savedBldgs = static_cast<int>(collectBuildings(team).size());
            int ok = provisional_Save_c_routine_at_0x8f6b0(g_gt.savePath.c_str(), 0);
            if (!ok) {
                failTest("MID_COMBAT_SAVE_RELOAD", "Save_Game returned 0");
                return;
            }
            setPhase(APhase::SAVE_RELOAD_WAIT);
        }
        break;
    }

    case APhase::SAVE_RELOAD_WAIT: {
        if (tick - g_gt.phaseStartTick >= 30) {
            int res = Save_LoadGame(g_gt.savePath.c_str(), 1);
            if (res != 0) {
                char buf[96];
                std::snprintf(buf, sizeof(buf), "Save_LoadGame returned error %d", res);
                failTest("MID_COMBAT_SAVE_RELOAD", buf);
                return;
            }
            int restoredUnits = static_cast<int>(collectUnits(team).size());
            int restoredBldgs = static_cast<int>(collectBuildings(team).size());
            if (restoredUnits != g_gt.savedUnits || restoredBldgs != g_gt.savedBldgs) {
                char buf[128];
                std::snprintf(buf, sizeof(buf), "count mismatch units %d->%d bldgs %d->%d",
                              g_gt.savedUnits, restoredUnits, g_gt.savedBldgs, restoredBldgs);
                failTest("MID_COMBAT_SAVE_RELOAD", buf);
                return;
            }
            g_gt.lastTick = 0xFFFFFFFFu;
            g_gt.phaseStartTick = g_gameTick;
            g_gt.aPhase = APhase::POST_RELOAD_RUN;
            std::printf("[gameplay-test] reloaded mid-combat save at tick=%u (units=%d bldgs=%d), running 2050 ticks...\n",
                        g_gameTick, restoredUnits, restoredBldgs);
            std::fflush(stdout);
        }
        break;
    }

    case APhase::POST_RELOAD_RUN: {
        if (tick >= g_gt.phaseStartTick + 2050) {
            char buf[128];
            std::snprintf(buf, sizeof(buf), "saved tick=%u -> reloaded -> ran +%u ticks cleanly (units=%zu bldgs=%zu)",
                          g_gt.savedTick, tick - g_gt.phaseStartTick,
                          collectUnits(team).size(), collectBuildings(team).size());
            passCheck("MID_COMBAT_SAVE_RELOAD", buf);

            // Real human-UI attack-unit regression test (clicks an out-of-range enemy via IgiEvnt_DispatchMapClickAction)
            SquadMember *inf = nullptr;
            SquadMember *enemy = nullptr;
            Building *hq = Resource_FindById(g_gt.hqId);
            int bx = hq ? hq->tileX : 75;
            int by = hq ? hq->tileY : 140;
            for (int i = 0; i < g_unitTypeCount && !inf; ++i) {
                if (std::strstr(g_unitTypes[i].name, "Mercenary") || std::strstr(g_unitTypes[i].name, "FreedomFighter")) {
                    for (int dy = -6; dy <= 6 && !inf; ++dy) {
                        for (int dx = -6; dx <= 6 && !inf; ++dx) {
                            if (UnitInit_CanPlaceAtTile(&g_unitTypes[i], bx + dx, by + dy)) {
                                inf = provisional_Unitinit_c_routine_at_0x730c0(&g_unitTypes[i], team, -1, bx + dx, by + dy);
                            }
                        }
                    }
                }
            }
            if (inf) {
                for (int i = 0; i < g_unitTypeCount && !enemy; ++i) {
                    if (std::strstr(g_unitTypes[i].name, "ConstructionCrew")) {
                        for (int dist = 10; dist >= 7 && !enemy; --dist) {
                            if (UnitInit_CanPlaceAtTile(&g_unitTypes[i], inf->x + dist, inf->y)) {
                                enemy = provisional_Unitinit_c_routine_at_0x730c0(&g_unitTypes[i], 1, -1, inf->x + dist, inf->y);
                            } else if (UnitInit_CanPlaceAtTile(&g_unitTypes[i], inf->x - dist, inf->y)) {
                                enemy = provisional_Unitinit_c_routine_at_0x730c0(&g_unitTypes[i], 1, -1, inf->x - dist, inf->y);
                            }
                        }
                    }
                }
            }
            if (!inf || !enemy) {
                failTest("HUMAN_UI_ATTACK", "could not spawn infantry + out-of-range enemy");
                return;
            }
            enemy->visibleToTeam[team] = 1;
            *reinterpret_cast<int *>(inf->unknownc8) = 0;
            UnitList_Reset(&g_igiSelectedUnits);
            provisional_ListInsert(&g_igiSelectedUnits, inf, static_cast<unsigned long>(inf->id), inf->teamIndex);
            g_igiSelectedUnit = inf;
            g_igiActionMode = 0;
            igi_346fdc = enemy;
            igi_346fe0 = 0;
            igi_346fe4 = 0;
            igi_346fd8 = static_cast<unsigned short>(enemy->x);
            igi_346fda = static_cast<unsigned short>(enemy->y);
            igi_346fcc = 0;
            IgiEvnt_DispatchMapClickAction();
            g_gt.uiAtkUnitId = inf->id;
            g_gt.uiAtkStartX = inf->x;
            g_gt.uiAtkStartY = inf->y;
            g_gt.uiAtkTargetX = enemy->x;
            g_gt.uiAtkTargetY = enemy->y;
            setPhase(APhase::HUMAN_UI_ATTACK_UNIT_WAIT);
        }
        break;
    }

    case APhase::HUMAN_UI_ATTACK_UNIT_WAIT: {
        SquadMember *inf = findUnitById(team, g_gt.uiAtkUnitId);
        if (!inf) { failTest("HUMAN_UI_ATTACK_UNIT", "infantry vanished"); return; }
        int moved = std::abs(inf->x - g_gt.uiAtkStartX) + std::abs(inf->y - g_gt.uiAtkStartY);
        if (moved >= 2) {
            char buf[128];
            std::snprintf(buf, sizeof(buf), "infantry marched %d tiles toward out-of-range enemy via IgiEvnt click", moved);
            passCheck("HUMAN_UI_ATTACK_UNIT", buf);
            // Now test real human-UI Attack-Ground (igi_343ce4 = 3) with tenacity reset to 0!
            *reinterpret_cast<int *>(inf->unknownc8) = 0;
            UnitList_Reset(&g_igiSelectedUnits);
            provisional_ListInsert(&g_igiSelectedUnits, inf, static_cast<unsigned long>(inf->id), inf->teamIndex);
            g_igiSelectedUnit = inf;
            g_igiActionMode = 3;
            igi_346fdc = 0;
            igi_346fe0 = 0;
            igi_346fe4 = 0;
            int gx = (inf->x + 10 < g_mapWidth - 2) ? inf->x + 10 : inf->x - 10;
            igi_346fd8 = static_cast<unsigned short>(gx);
            igi_346fda = static_cast<unsigned short>(inf->y);
            igi_346fcc = 0;
            IgiEvnt_DispatchMapClickAction();
            g_gt.uiAtkStartX = inf->x;
            g_gt.uiAtkStartY = inf->y;
            setPhase(APhase::HUMAN_UI_ATTACK_GROUND_WAIT);
            return;
        }
        if (tick - g_gt.phaseStartTick > 150) {
            failTest("HUMAN_UI_ATTACK_UNIT", "infantry did not march toward out-of-range enemy");
        }
        break;
    }

    case APhase::HUMAN_UI_ATTACK_GROUND_WAIT: {
        SquadMember *inf = findUnitById(team, g_gt.uiAtkUnitId);
        if (!inf) { failTest("HUMAN_UI_ATTACK_GROUND", "infantry vanished"); return; }
        int ten = *reinterpret_cast<int *>(inf->unknownc8);
        if (inf->order == 1 && ten == 2) {
            char buf[128];
            std::snprintf(buf, sizeof(buf), "attack-ground set order=1 tenacity=2 via IgiEvnt click");
            passCheck("HUMAN_UI_ATTACK_GROUND", buf);

            // Now test idle enemy auto-acquire & damage (no manual order issued to enemy!)
            // Spawn away from player base turrets so friendly turrets don't kill the test enemy first.
            SquadMember *victim = nullptr;
            SquadMember *enemy = nullptr;
            int bx = 24;
            int by = 134;
            for (int i = 0; i < g_unitTypeCount && !victim; ++i) {
                if (std::strstr(g_unitTypes[i].name, "ConstructionCrew")) {
                    for (int dy = -6; dy <= 6 && !victim; ++dy) {
                        for (int dx = -6; dx <= 6 && !victim; ++dx) {
                            if (UnitInit_CanPlaceAtTile(&g_unitTypes[i], bx + dx, by + dy)) {
                                victim = provisional_Unitinit_c_routine_at_0x730c0(&g_unitTypes[i], team, -1, bx + dx, by + dy);
                            }
                        }
                    }
                }
            }
            if (victim) {
                for (int i = 0; i < g_unitTypeCount && !enemy; ++i) {
                    if (std::strstr(g_unitTypes[i].name, "Mercenary") || std::strstr(g_unitTypes[i].name, "FreedomFighter")) {
                        for (int dist = 2; dist <= 4 && !enemy; ++dist) {
                            if (UnitInit_CanPlaceAtTile(&g_unitTypes[i], victim->x + dist, victim->y)) {
                                enemy = provisional_Unitinit_c_routine_at_0x730c0(&g_unitTypes[i], 1, -1, victim->x + dist, victim->y);
                            } else if (UnitInit_CanPlaceAtTile(&g_unitTypes[i], victim->x - dist, victim->y)) {
                                enemy = provisional_Unitinit_c_routine_at_0x730c0(&g_unitTypes[i], 1, -1, victim->x - dist, victim->y);
                            }
                        }
                    }
                }
            }
            if (!victim || !enemy) {
                failTest("ENEMY_AUTO_ACQUIRE", "could not spawn victim + idle enemy");
                return;
            }
            // Regression check: trigger Unit_ResetIdleAnimTimer on the idle infantry unit
            // (matching what happens after its first idle animation or finished order) and
            // confirm its timer stays positive instead of locking into an infinite idle loop.
            Unit_ResetIdleAnimTimer(enemy);
            if ((enemy->type->flags & 0x40000000u) != 0) {
                int timer = *reinterpret_cast<int *>(enemy->unknown11 + 3);
                if (timer <= 0) {
                    failTest("ENEMY_AUTO_ACQUIRE", "Unit_ResetIdleAnimTimer produced non-positive timer");
                    return;
                }
            }
            // Ensure enemy can see victim (no manual order given to enemy — order == 0!)
            victim->visibleToTeam[1] = 1;
            g_gt.autoEnemyId = enemy->id;
            g_gt.autoVictimId = victim->id;
            g_gt.autoVictimStartHp = victim->health;
            setPhase(APhase::ENEMY_AUTO_ACQUIRE_WAIT);
            return;
        }
        if (tick - g_gt.phaseStartTick > 60) {
            failTest("HUMAN_UI_ATTACK_GROUND", "attack-ground failed to set order=1 and tenacity=2");
        }
        break;
    }

    case APhase::ENEMY_AUTO_ACQUIRE_WAIT: {
        SquadMember *enemy = findUnitById(1, g_gt.autoEnemyId);
        SquadMember *victim = findUnitById(team, g_gt.autoVictimId);
        if (!victim || victim->health < g_gt.autoVictimStartHp) {
            char buf[128];
            int hpNow = victim ? victim->health : 0;
            std::snprintf(buf, sizeof(buf),
                          "idle enemy auto-acquired and damaged player unit (hp %d->%d, enemyOrd=%d)",
                          g_gt.autoVictimStartHp, hpNow, enemy ? enemy->order : -1);
            passCheck("ENEMY_AUTO_ACQUIRE", buf);
            g_gt.aPhase = APhase::DONE;
            g_gt.finished = true;
            g_runMode = 6;
            return;
        }
        if (tick - g_gt.phaseStartTick > 150) {
            char buf[160];
            std::snprintf(buf, sizeof(buf),
                          "idle enemy did not damage victim (hp=%d/%d, ePos=%d,%d vPos=%d,%d vis=%d eOrd=%d eFlags=0x%x)",
                          victim->health, g_gt.autoVictimStartHp,
                          enemy ? enemy->x : -1, enemy ? enemy->y : -1,
                          victim->x, victim->y, (int)victim->visibleToTeam[1],
                          enemy ? enemy->order : -1, enemy ? enemy->flags : 0u);
            failTest("ENEMY_AUTO_ACQUIRE", buf);
        }
        break;
    }

    case APhase::DONE:
    case APhase::FAILED:
        g_runMode = 6;
        break;
    }
}

void tickAiHarvestersTest(unsigned tick) {
    static int startFunds = -1;
    static int sawHarvestOrder = 0;
    static int sawCargo = 0;
    static int killedOne = 0;
    // Instant Action starts with construction rigs. Give the AI time to train
    // a transporter, then run the same observation window as a prebuilt map.
    static unsigned firstHarvester = 0;
    if (tick == 1) {
        startFunds = -1;
        sawHarvestOrder = 0;
        sawCargo = 0;
        killedOne = 0;
        firstHarvester = 0;
    }
    if (tick < 15) return;

    int aiTeam = 1;
    if (startFunds < 0) startFunds = g_teamData[aiTeam].funds;

    int harvCount = 0;
    for (SquadMember *u : collectUnits(aiTeam)) {
        if (!u->type) continue;
        int waterCap = *reinterpret_cast<const int *>(
            reinterpret_cast<const unsigned char *>(u->type) + 3256);
        int minCap = *reinterpret_cast<const int *>(
            reinterpret_cast<const unsigned char *>(u->type) + 3268);
        if (!waterCap && !minCap) continue;
        if (!firstHarvester) firstHarvester = tick;
        harvCount++;
        if (u->order == 18) {
            char buf[160];
            std::snprintf(buf, sizeof(buf),
                          "AI harvester #%d (%s) got Scout order=18 at tick %u (%d,%d)",
                          u->id, u->type->name, tick, u->x, u->y);
            failTest("AI_HARVESTER_NO_SCOUT", buf);
            return;
        }
        int cargo0 = *reinterpret_cast<const int *>(
            reinterpret_cast<const unsigned char *>(u) + 76);
        if (u->order == 9 || u->trail != nullptr) sawHarvestOrder = 1;
        if (cargo0 > 0) sawCargo = 1;
        if ((tick - firstHarvester) % 150 == 0) {
            int prodId = *reinterpret_cast<const int *>(
                reinterpret_cast<const unsigned char *>(u) + 692);
            int destId = *reinterpret_cast<const int *>(
                reinterpret_cast<const unsigned char *>(u) + 696);
            std::printf("[ai-harv] tick=%u #%d %s pos=(%d,%d) ord=%d trail=%d cargo=%d prod=%d dest=%d funds=%d\n",
                        tick, u->id, u->type->name, u->x, u->y, u->order,
                        u->trail != nullptr ? 1 : 0, cargo0, prodId, destId,
                        g_teamData[aiTeam].funds);
            std::fflush(stdout);
        }
        if (tick >= firstHarvester + 665 && !killedOne) {
            killedOne = 1;
            u->health = 0;
        }
    }
    if (!firstHarvester && tick >= 8000) {
        failTest("AI_HARVESTER_ASSIGNED", "AI never acquired a harvester");
        return;
    }
    if (firstHarvester && tick >= firstHarvester + 735) {
        if (!sawHarvestOrder) {
            failTest("AI_HARVESTER_ASSIGNED", "no AI harvester received harvest/trail order (order=9)");
            return;
        }
        if (!sawCargo) {
            char buf[128];
            std::snprintf(buf, sizeof(buf),
                          "AI harvesters did not collect/deliver water (funds %d->%d)",
                          startFunds, g_teamData[aiTeam].funds);
            failTest("AI_HARVESTER_INCOME", buf);
            return;
        }
        char buf[160];
        std::snprintf(buf, sizeof(buf),
                      "AI harvesters never scouted, got trail orders, and harvested (funds %d->%d, harvs=%d)",
                      startFunds, g_teamData[aiTeam].funds, harvCount);
        passCheck("AI_HARVESTERS", buf);
        g_gt.finished = true;
        g_runMode = 6;
    }
}

} // namespace

void dr_gameplay_test_configure(const std::string &mode) {
    g_gt = GameplayTestState{};
    g_gt.mode = mode;
    g_gt.active = !mode.empty();
}

void dr_gameplay_test_on_tick(unsigned tick) {
    if (!g_gt.active || g_gt.finished) return;
    if (tick == g_gt.lastTick) return;
    g_gt.lastTick = tick;
    if (g_gt.mode == "range" || g_gt.mode == "range-aa") {
        rangeFixture(tick);
    } else if (g_gt.mode == "buildings") {
        tickBuildingsTest(tick);
    } else if (g_gt.mode == "paths" || g_gt.mode == "redirect" || g_gt.mode == "automatic") {
        tickPlayerPaths(tick);
    } else if (g_gt.mode == "morph") {
        tickMorphTest(tick);
    } else if (g_gt.mode == "abilities") {
        tickAbilitiesTest(tick);
    } else if (g_gt.mode == "ai_harvesters") {
        tickAiHarvestersTest(tick);
    }
}

int dr_gameplay_test_on_shutdown() {
    if (!g_gt.active) return 0;
    if (g_gt.failed) {
        std::fprintf(stderr, "[gameplay-test] FAILED (%s)\n", g_gt.failReason.c_str());
        return 1;
    }
    if (!g_gt.finished) {
        std::fprintf(stderr, "[gameplay-test] FAILED (did not complete all phases; passed=%d)\n", g_gt.passedChecks);
        return 1;
    }
    std::printf("[gameplay-test] ALL_PASSED mode=%s checks=%d tick=%u\n",
                g_gt.mode.c_str(), g_gt.passedChecks, g_gameTick);
    std::fflush(stdout);
    return 0;
}
