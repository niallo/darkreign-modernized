#define DR_PORT_NO_FOPEN_REDIRECT 1
#include "ai_campaign.h"

#include "building_full.h"
#include "genllist_types.h"
#include "team_data.h"
#include "unit_type.h"

#include <algorithm>
#include <cmath>
#include <cstdint>
#include <cstdio>
#include <cstdlib>
#include <cstring>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <vector>

struct DrLp64SrcDstPair {
    void *srcDef;
    void *dstDef;
    int resource;
};

struct DrUnitList {
    int count;
    void *head;
    void *tail;
};

struct SquadMember;

struct AiEndcondNode {
    unsigned short type;
    unsigned short pad02;
    union {
        struct { void *list; } composite;
        struct { AiEndcondNode *child; int state; int team; } unary;
        struct { int f04; int regionId; void *region; int f10; int f14; int f18; } regionCheck;
        struct { int f04; int f08; void *idList; int f10; int f14; int team; } destroyList;
        struct { int regionId; void *region; void *unitIds; int reqCount; int allowedLosses; } moveUnits;
        struct { int arg0; int arg1; } ints;
    } u;
};

struct AiEndcondTransition {
    int nextState;
    int delayTicks;
    int maxElapsedTicks;
    int reserved0c;
    AiEndcondNode *condition;
};

struct AiEndcondState {
    void *transitions;
};

struct AiEndcondTable {
    GenList *states;
    int currentState;
    int elapsedTicks;
    int timeLimitTicks;
};

extern "C" {
extern AiEndcondTable *g_endcondWinConditions[9];
extern int g_viewTeam;
extern int g_runMode;
extern int g_drMissionWonOutcome;
extern int g_mapWidth;
extern int g_mapHeight;
extern unsigned g_gameTick;
extern TeamData g_teamData[9];
extern int g_unitTypeCount;
extern UnitType g_unitTypes[200];
extern int g_gridBuildingTypeCount;
extern BuildingType *g_gridBuildingTypes;
extern DrLp64SrcDstPair g_drLp64UnitSrcDst[256][20];
extern int g_igiActionMode;
extern UnitList g_igiSelectedUnits;
extern SquadMember *g_igiSelectedUnit;
extern Building *g_igiSelectedBuilding;

int __fastcall Team_GetRelationship(int teamA, int teamB);
int __fastcall IgiEvent_ResolveAction(void *actUnit, void *actBuild, int trailActive, int tileX, int tileY, unsigned int keyFlags);
unsigned char __fastcall Building_CanProduceUnitType(int producerPrereq, int targetPrereq, int team);

// Real game order enqueueing APIs (identical to human UI actions; recorded into orders.rec!)
void __fastcall provisional_Orders_c_routine_at_0xd2270(int team, void *list, int x, int y, int flag);
void __fastcall provisional_Orders_c_routine_at_0xd2e90(int team, void *list, unsigned long unitId, int attackMode);
void __fastcall provisional_Orders_c_routine_at_0xd3050(int team, void *list, unsigned long buildId, int attackMode);
void __fastcall provisional_Orders_c_routine_at_0xd5f50(int team, void *list, int btypeId, int x, int y);
void __fastcall Orders_QueueConstructUnit(int team, int unitTypeIndex, void *building);
void __fastcall Orders_QueueConstructBuilding(int team, unsigned long unitId, int buildingIndex, int x, int y);
void __fastcall Orders_QueueBuildingUpgrade(int team, int buildId);
void __fastcall Orders_QueueBuildingRepair(int team, unsigned long buildId);
int __fastcall Building_CheckUpgradeStatus(Building *building);
int __fastcall Fog_IsTileRectVisible(int left, int top, int right, int bottom, int team);
int __fastcall Build_CanPlaceBuilding(SquadMember *unit, BuildingType *building, int tileX, int tileY, unsigned char *outMask);
}

namespace {

struct AiCampaignConfig {
    bool enabled = false;
    std::string dumpPath;
    unsigned dumpInterval = 50;
    bool enableOrderRec = false;
    FILE *dumpFile = nullptr;
    unsigned lastTick = 0xFFFFFFFFu;
    bool cursorAuditDone = false;
    bool initLogged = false;

    int initialCredits = -1;
    int maxCreditsSeen = 0;
    int totalMoveOrders = 0;
    int totalHarvestOrders = 0;
    int totalAttackUnitOrders = 0;
    int totalAttackBuildOrders = 0;
    int totalTrainOrders = 0;
    int totalUpgradeOrders = 0;
    int totalRepairOrders = 0;
    int initialEnemyUnits = -1;
    int initialEnemyBuildings = -1;
    int minEnemyUnits = 999999;
    int minEnemyBuildings = 999999;
    std::unordered_map<int, std::pair<int, int>> firstUnitPos;
    int unitsObservedMoving = 0;
    std::unordered_map<int, unsigned> unitLastOrderTick;
    std::unordered_map<int, unsigned> buildLastOrderTick;
    int trackedTargetId = -1;
    int trackedTargetHp = -1;
    unsigned trackedTargetSince = 0;
    std::unordered_map<int, unsigned> deprioritizedUntil;
};

AiCampaignConfig g_ai;

static SquadMember *teamUnitListHead(int team, int listIdx) {
    if (team < 0 || team >= 9 || listIdx < 0 || listIdx >= 6) return nullptr;
    SquadMember *ptr = nullptr;
    std::memcpy(&ptr, g_teamData[team].unknownE0 + listIdx * sizeof(void *), sizeof(ptr));
    return ptr;
}

static SquadMember *unitTeamNext(const SquadMember *u) {
    SquadMember *next = nullptr;
    std::memcpy(&next, reinterpret_cast<const unsigned char *>(u) + 736, sizeof(next));
    return next;
}

static UnitType *unitTypePtr(const SquadMember *u) {
    UnitType *t = nullptr;
    std::memcpy(&t, reinterpret_cast<const unsigned char *>(u) + 0, sizeof(t));
    return t;
}

static int unitIdField(const SquadMember *u) {
    int id = -1;
    std::memcpy(&id, reinterpret_cast<const unsigned char *>(u) + 8, sizeof(id));
    return id;
}

static int unitHealthField(const SquadMember *u) {
    int hp = 0;
    std::memcpy(&hp, reinterpret_cast<const unsigned char *>(u) + 296, sizeof(hp));
    return hp;
}

static int unitXField(const SquadMember *u) {
    int x = 0;
    std::memcpy(&x, reinterpret_cast<const unsigned char *>(u) + 400, sizeof(x));
    return x;
}

static int unitYField(const SquadMember *u) {
    int y = 0;
    std::memcpy(&y, reinterpret_cast<const unsigned char *>(u) + 404, sizeof(y));
    return y;
}

static int unitOrderField(const SquadMember *u) {
    int ord = 0;
    std::memcpy(&ord, reinterpret_cast<const unsigned char *>(u) + 112, sizeof(ord));
    return ord;
}

static unsigned short unitTypeCost(const UnitType *ut) {
    unsigned short c = 0;
    std::memcpy(&c, reinterpret_cast<const unsigned char *>(ut) + 440, sizeof(c));
    return c;
}

static int buildingTypeMaxHealth(const BuildingType *bt) {
    int mh = 0;
    std::memcpy(&mh, reinterpret_cast<const unsigned char *>(bt) + 392, sizeof(mh));
    return mh;
}

static Building *teamBuildingListHead(int team) {
    if (team < 0 || team >= 9) return nullptr;
    Building *ptr = nullptr;
    std::memcpy(&ptr, g_teamData[team].unknownE0 + 48, sizeof(ptr));
    return ptr;
}

static int teamWonFlag(int team) {
    if (team < 0 || team >= 9) return 0;
    int val = 0;
    std::memcpy(&val, g_teamData[team].unknown210 + 0x2c, sizeof(val));
    return val;
}

static std::vector<SquadMember *> collectTeamUnits(int team) {
    std::vector<SquadMember *> out;
    if (team < 0 || team >= 9) return out;
    for (int cls = 1; cls < 6; ++cls) {
        SquadMember *u = teamUnitListHead(team, cls);
        int guard = 0;
        while (u && guard++ < 2048) {
            if (unitTypePtr(u) != nullptr && unitHealthField(u) > 0 && unitIdField(u) >= 0) {
                out.push_back(u);
            }
            u = unitTeamNext(u);
        }
    }
    return out;
}

static std::vector<Building *> collectTeamBuildings(int team) {
    std::vector<Building *> out;
    if (team < 0 || team >= 9) return out;
    Building *b = teamBuildingListHead(team);
    int guard = 0;
    while (b && guard++ < 512) {
        if (b->type != nullptr && b->health > 0 && b->id >= 0) {
            out.push_back(b);
        }
        b = b->nextTeam;
    }
    return out;
}

static bool isHarvesterUnit(const SquadMember *u) {
    UnitType *ut = u ? unitTypePtr(u) : nullptr;
    if (!ut) return false;
    int tid = ut->index;
    if (tid < 0 || tid >= 256) return false;
    return g_drLp64UnitSrcDst[tid][0].srcDef != nullptr;
}

static bool isConstructionRig(const SquadMember *u) {
    UnitType *ut = u ? unitTypePtr(u) : nullptr;
    if (!ut) return false;
    const char *n = ut->name;
    return std::strstr(n, "Rig") != nullptr || std::strstr(n, "rig") != nullptr ||
           std::strstr(n, "Constr") != nullptr;
}

static bool isNonCombatSupport(const SquadMember *u) {
    if (!u || !unitTypePtr(u)) return true;
    const char *n = unitTypePtr(u)->name;
    if (std::strstr(n, "Spy") || std::strstr(n, "Medic") || std::strstr(n, "Mover") ||
        std::strstr(n, "Sabot") || std::strstr(n, "Infil") || std::strstr(n, "Transporter")) {
        return true;
    }
    return isHarvesterUnit(u) || isConstructionRig(u);
}

static int distSq(int x1, int y1, int x2, int y2) {
    int dx = x1 - x2;
    int dy = y1 - y2;
    return dx * dx + dy * dy;
}

struct AiObjectives {
    std::unordered_set<int> unitIds;
    std::unordered_set<int> buildIds;
    int targetCredits = 0;
    bool hasRegion = false;
    int regionTileX = 0;
    int regionTileY = 0;
};

static void walkEndcondNode(AiEndcondNode *n, AiObjectives &obj, int depth) {
    if (!n || depth > 12) return;
    switch (n->type) {
    case 0x00: // CritOR
    case 0x01: // CritAND
    {
        auto *gl = static_cast<GenList *>(n->u.composite.list);
        if (!gl) break;
        int guard = 0;
        for (GenListNode *it = gl->head; it && guard++ < 64; it = it->next) {
            walkEndcondNode(reinterpret_cast<AiEndcondNode *>(static_cast<intptr_t>(it->data)), obj, depth + 1);
        }
        break;
    }
    case 0x02: // CritNOT
    case 0x1f: // CritONCE
    case 0x21:
        walkEndcondNode(n->u.unary.child, obj, depth + 1);
        break;
    case 0x08: // CritDestroyBuilding
    {
        auto *gl = static_cast<GenList *>(n->u.destroyList.idList);
        if (!gl) break;
        int guard = 0;
        for (GenListNode *it = gl->head; it && guard++ < 64; it = it->next) {
            int id = static_cast<int>(it->data);
            if (id > 0) obj.buildIds.insert(id);
        }
        break;
    }
    case 0x09: // CritDestroyUnit
    {
        auto *gl = static_cast<GenList *>(n->u.destroyList.idList);
        if (!gl) break;
        int guard = 0;
        for (GenListNode *it = gl->head; it && guard++ < 64; it = it->next) {
            int id = static_cast<int>(it->data);
            if (id > 0) obj.unitIds.insert(id);
        }
        break;
    }
    case 0x1c: // CritHaveCredits
        if (n->u.ints.arg0 > obj.targetCredits) obj.targetCredits = n->u.ints.arg0;
        break;
    case 0x07: // CritMoveUnitsToRegion
    case 0x1a: // CritInRegion
    {
        void *reg = (n->type == 0x07) ? n->u.moveUnits.region : n->u.regionCheck.region;
        if (reg && !obj.hasRegion) {
            int rect[4] = {};
            std::memcpy(rect, static_cast<const unsigned char *>(reg) + 8, sizeof(rect));
            obj.regionTileX = ((rect[0] + rect[2]) / 2) / 24;
            obj.regionTileY = ((rect[1] + rect[3]) / 2) / 24;
            obj.hasRegion = true;
        }
        break;
    }
    default:
        break;
    }
}

static AiObjectives collectObjectives(int team) {
    AiObjectives obj;
    if (team < 0 || team >= 9) return obj;
    AiEndcondTable *tbl = g_endcondWinConditions[team];
    if (!tbl || !tbl->states) return obj;
    GenList *states = tbl->states;
    int idx = 1;
    int guard = 0;
    for (GenListNode *sn = states->head; sn && guard++ < 32; sn = sn->next, ++idx) {
        if (idx != tbl->currentState) continue;
        auto *st = reinterpret_cast<AiEndcondState *>(static_cast<intptr_t>(sn->data));
        if (!st || !st->transitions) break;
        auto *trans = static_cast<GenList *>(st->transitions);
        int tguard = 0;
        for (GenListNode *tn = trans->head; tn && tguard++ < 32; tn = tn->next) {
            auto *tr = reinterpret_cast<AiEndcondTransition *>(static_cast<intptr_t>(tn->data));
            if (tr && tr->condition) {
                walkEndcondNode(tr->condition, obj, 0);
            }
        }
        break;
    }
    return obj;
}

static Building *findNearestResourceForHarvester(const SquadMember *harv) {
    UnitType *ut = harv ? unitTypePtr(harv) : nullptr;
    if (!ut) return nullptr;
    int tid = ut->index;
    if (tid < 0 || tid >= 256) return nullptr;
    int hx = unitXField(harv);
    int hy = unitYField(harv);
    Building *best = nullptr;
    int bestD = 0x7fffffff;
    for (int t = 0; t < 9; ++t) {
        auto bldgs = collectTeamBuildings(t);
        for (Building *b : bldgs) {
            for (int k = 0; k < 20; ++k) {
                if (g_drLp64UnitSrcDst[tid][k].srcDef == nullptr) break;
                if (g_drLp64UnitSrcDst[tid][k].srcDef == b->type) {
                    int d = distSq(hx, hy, b->tileX, b->tileY);
                    if (d < bestD) {
                        bestD = d;
                        best = b;
                    }
                }
            }
        }
    }
    return best;
}

static void runCursorAudit(unsigned tick, int myTeam,
                           const std::vector<SquadMember *> &myUnits,
                           const std::vector<SquadMember *> &enemyUnits,
                           const std::vector<Building *> &enemyBldgs) {
    if (g_ai.cursorAuditDone || myUnits.empty()) return;
    g_ai.cursorAuditDone = true;

    int savedMode = g_igiActionMode;
    SquadMember *savedUnit = g_igiSelectedUnit;
    Building *savedBuild = g_igiSelectedBuilding;

    g_igiActionMode = 0;
    g_igiSelectedBuilding = nullptr;

    SquadMember *combatU = nullptr;
    SquadMember *harvU = nullptr;
    for (SquadMember *u : myUnits) {
        if (isHarvesterUnit(u) && !harvU) harvU = u;
        UnitType *ut = unitTypePtr(u);
        if (!isNonCombatSupport(u) && ut && ut->speed > 0 && !combatU) combatU = u;
    }
    if (!combatU) combatU = myUnits[0];

    auto testHover = [&](SquadMember *sel, void *actUnit, void *actBuild, int tx, int ty) -> int {
        UnitList_Clear(&g_igiSelectedUnits);
        g_igiSelectedUnit = sel;
        if (sel) {
            UnitList_Append(&g_igiSelectedUnits, reinterpret_cast<dr_uptr>(sel),
                            static_cast<unsigned>(unitIdField(sel)));
        }
        return IgiEvent_ResolveAction(actUnit, actBuild, 0, tx, ty, 0);
    };

    int actGround = testHover(combatU, nullptr, nullptr, unitXField(combatU) + 2, unitYField(combatU) + 2);
    int actSelf = testHover(nullptr, combatU, nullptr, unitXField(combatU), unitYField(combatU));
    int actEnemyUnit = enemyUnits.empty()
        ? -1
        : testHover(combatU, enemyUnits[0], nullptr, unitXField(enemyUnits[0]), unitYField(enemyUnits[0]));
    int actEnemyBuild = enemyBldgs.empty()
        ? -1
        : testHover(combatU, nullptr, enemyBldgs[0], enemyBldgs[0]->tileX, enemyBldgs[0]->tileY);
    int actHarvest = -1;
    if (harvU) {
        Building *res = findNearestResourceForHarvester(harvU);
        if (res) {
            actHarvest = testHover(harvU, nullptr, res, res->tileX, res->tileY);
        }
    }

    UnitList_Clear(&g_igiSelectedUnits);
    g_igiActionMode = savedMode;
    g_igiSelectedUnit = savedUnit;
    g_igiSelectedBuilding = savedBuild;

    std::printf("[ai-campaign] CURSOR_AUDIT tick=%u team=%d selfSelect=%d groundMove=%d harvest=%d attackUnit=%d attackBuild=%d\n",
                tick, myTeam, actSelf, actGround, actHarvest, actEnemyUnit, actEnemyBuild);
    std::fflush(stdout);
}

static void dumpStateSnapshot(unsigned tick, int myTeam,
                              const std::vector<SquadMember *> &myUnits,
                              const std::vector<Building *> &myBldgs,
                              const std::vector<SquadMember *> &enemyUnits,
                              const std::vector<Building *> &enemyBldgs) {
    if (!g_ai.dumpFile) return;
    std::fprintf(g_ai.dumpFile,
                 "{\"tick\":%u,\"team\":%d,\"credits\":%d,\"myUnits\":%zu,\"myBuildings\":%zu,"
                 "\"enemyUnits\":%zu,\"enemyBuildings\":%zu,\"moved\":%d,"
                 "\"orders\":{\"move\":%d,\"harvest\":%d,\"atkU\":%d,\"atkB\":%d,\"train\":%d,\"upg\":%d,\"rep\":%d},"
                 "\"won\":%d,\"runMode\":%d}\n",
                 tick, myTeam, g_teamData[myTeam].funds,
                 myUnits.size(), myBldgs.size(),
                 enemyUnits.size(), enemyBldgs.size(),
                 g_ai.unitsObservedMoving,
                 g_ai.totalMoveOrders, g_ai.totalHarvestOrders,
                 g_ai.totalAttackUnitOrders, g_ai.totalAttackBuildOrders,
                 g_ai.totalTrainOrders, g_ai.totalUpgradeOrders, g_ai.totalRepairOrders,
                 teamWonFlag(myTeam), g_runMode);
    std::fflush(g_ai.dumpFile);
}

} // namespace

void dr_ai_campaign_configure(bool enableAi,
                              const std::string &dumpStatePath,
                              unsigned dumpIntervalTicks,
                              bool enableOrderRec) {
    g_ai = AiCampaignConfig{};
    g_ai.enabled = enableAi;
    g_ai.dumpPath = dumpStatePath;
    g_ai.dumpInterval = dumpIntervalTicks > 0 ? dumpIntervalTicks : 50;
    g_ai.enableOrderRec = enableOrderRec;
    if (!dumpStatePath.empty()) {
        g_ai.dumpFile = std::fopen(dumpStatePath.c_str(), "w");
    }
}

void dr_ai_campaign_on_tick(unsigned tick) {
    if (!g_ai.enabled && !g_ai.dumpFile) return;
    if (tick == g_ai.lastTick) return;
    g_ai.lastTick = tick;

    if (tick < 5) return;
    int myTeam = g_viewTeam;
    if (myTeam < 0 || myTeam >= 8) return;

    auto myUnits = collectTeamUnits(myTeam);
    auto myBldgs = collectTeamBuildings(myTeam);
    std::vector<SquadMember *> enemyUnits;
    std::vector<Building *> enemyBldgs;
    for (int t = 0; t < 8; ++t) {
        if (t == myTeam) continue;
        if (Team_GetRelationship(myTeam, t) == 1) {
            auto eu = collectTeamUnits(t);
            enemyUnits.insert(enemyUnits.end(), eu.begin(), eu.end());
            auto eb = collectTeamBuildings(t);
            enemyBldgs.insert(enemyBldgs.end(), eb.begin(), eb.end());
        }
    }

    int credits = g_teamData[myTeam].funds;
    if (g_ai.initialCredits < 0) {
        g_ai.initialCredits = credits;
        g_ai.initialEnemyUnits = static_cast<int>(enemyUnits.size());
        g_ai.initialEnemyBuildings = static_cast<int>(enemyBldgs.size());
    }
    if (credits > g_ai.maxCreditsSeen) g_ai.maxCreditsSeen = credits;
    if (static_cast<int>(enemyUnits.size()) < g_ai.minEnemyUnits)
        g_ai.minEnemyUnits = static_cast<int>(enemyUnits.size());
    if (static_cast<int>(enemyBldgs.size()) < g_ai.minEnemyBuildings)
        g_ai.minEnemyBuildings = static_cast<int>(enemyBldgs.size());

    for (SquadMember *u : myUnits) {
        int uid = unitIdField(u);
        int ux = unitXField(u);
        int uy = unitYField(u);
        auto it = g_ai.firstUnitPos.find(uid);
        if (it == g_ai.firstUnitPos.end()) {
            g_ai.firstUnitPos[uid] = {ux, uy};
        } else if (it->second.first != -999 &&
                   (std::abs(ux - it->second.first) >= 2 || std::abs(uy - it->second.second) >= 2)) {
            g_ai.unitsObservedMoving++;
            it->second = {-999, -999};
        }
    }

    if (!g_ai.initLogged && tick >= 10) {
        g_ai.initLogged = true;
        std::string ulist;
        for (SquadMember *u : myUnits) {
            if (!ulist.empty()) ulist += ",";
            ulist += unitTypePtr(u)->name;
        }
        std::string blist;
        for (Building *b : myBldgs) {
            if (!blist.empty()) blist += ",";
            blist += b->type->name;
        }
        std::printf("[ai-campaign] INIT tick=%u team=%d credits=%d myUnits=%zu(%s) myBldgs=%zu(%s) enemyUnits=%zu enemyBldgs=%zu\n",
                    tick, myTeam, credits, myUnits.size(), ulist.c_str(),
                    myBldgs.size(), blist.c_str(), enemyUnits.size(), enemyBldgs.size());
        std::fflush(stdout);
    }

    if (g_ai.enabled && tick >= 15 && !g_ai.cursorAuditDone) {
        runCursorAudit(tick, myTeam, myUnits, enemyUnits, enemyBldgs);
    }

    if (g_ai.dumpFile && (tick % g_ai.dumpInterval == 0 || tick == 10)) {
        dumpStateSnapshot(tick, myTeam, myUnits, myBldgs, enemyUnits, enemyBldgs);
    }

    if (!g_ai.enabled) return;
    if (tick < 20 || (tick % 20) != 0) return;

    UnitList tmpList = {};
    UnitList_Init(&tmpList);

    if (tick == 2000 || tick == 4000 || tick == 6000 || tick == 10000) {
        std::printf("[ai-campaign] STATUS tick=%u myUnits=%zu myBldgs=%zu enemyUnits=%zu enemyBldgs=%zu credits=%d\n",
                    tick, myUnits.size(), myBldgs.size(), enemyUnits.size(), enemyBldgs.size(), credits);
        if (tick == 4000) {
            int shown = 0;
            for (SquadMember *u : myUnits) {
                if (isNonCombatSupport(u)) continue;
                if (shown++ < 4) {
                    std::printf("  MY_COMBAT %s id=%d pos=(%d,%d) order=%d hp=%d\n",
                                unitTypePtr(u)->name, unitIdField(u), unitXField(u), unitYField(u),
                                unitOrderField(u), unitHealthField(u));
                }
            }
            if (!enemyUnits.empty()) {
                SquadMember *eu = enemyUnits[0];
                std::printf("  ENEMY_U %s id=%d pos=(%d,%d) hp=%d\n",
                            unitTypePtr(eu)->name, unitIdField(eu), unitXField(eu), unitYField(eu),
                            unitHealthField(eu));
            }
            if (!enemyBldgs.empty()) {
                Building *eb = enemyBldgs[0];
                std::printf("  ENEMY_B %s id=%d pos=(%d,%d) hp=%d\n",
                            eb->type->name, eb->id, eb->tileX, eb->tileY, eb->health);
            }
        }
        std::fflush(stdout);
    }

    // 1. Keep IDLE Harvesters harvesting (do not interrupt mid-trip!)
    for (SquadMember *u : myUnits) {
        if (!isHarvesterUnit(u)) continue;
        int uid = unitIdField(u);
        int ord = unitOrderField(u);
        unsigned lastOrd = g_ai.unitLastOrderTick[uid];
        if (ord != 0 || (lastOrd != 0 && tick - lastOrd < 120)) continue;
        Building *res = findNearestResourceForHarvester(u);
        if (res && res->type) {
            UnitList_Clear(&tmpList);
            UnitList_Append(&tmpList, reinterpret_cast<dr_uptr>(u), static_cast<unsigned>(uid));
            provisional_Orders_c_routine_at_0xd5f50(
                myTeam, &tmpList, res->type->typeIndex,
                res->tileX + res->type->assocOffsetX,
                res->tileY + res->type->assocOffsetY);
            g_ai.unitLastOrderTick[uid] = tick;
            g_ai.totalHarvestOrders++;
        }
    }

    // Count existing rigs & production buildings
    int rigCount = 0;
    SquadMember *idleRig = nullptr;
    for (SquadMember *u : myUnits) {
        if (isConstructionRig(u)) {
            rigCount++;
            if (unitOrderField(u) == 0 && !idleRig) idleRig = u;
        }
    }

    // 1b. If we have an idle Construction Rig and enough credits, build a Training Facility (or Assembly Plant)
    if (idleRig && credits >= 600 && !myBldgs.empty()) {
        int rigId = unitIdField(idleRig);
        unsigned lastOrd = g_ai.unitLastOrderTick[rigId];
        if (tick - lastOrd >= 120) {
            // Check if we have Training Facility (fu1/iu1), Assembly Plant (fc1/ic1), and >=2 Power Plants (fgpp/imppp)
            bool hasTF = false;
            bool hasAP = false;
            int ppCount = 0;
            for (Building *b : myBldgs) {
                if (!b->type) continue;
                if (std::strcmp(b->type->name, "fu1") == 0 || std::strcmp(b->type->name, "fu2") == 0 ||
                    std::strcmp(b->type->name, "iu1") == 0 || std::strcmp(b->type->name, "iu2") == 0) hasTF = true;
                if (std::strcmp(b->type->name, "fc1") == 0 || std::strcmp(b->type->name, "fc2") == 0 ||
                    std::strcmp(b->type->name, "ic1") == 0 || std::strcmp(b->type->name, "ic2") == 0) hasAP = true;
                if (std::strcmp(b->type->name, "fgpp") == 0 || std::strcmp(b->type->name, "imppp") == 0) ppCount++;
            }
            // Pick desired building type we can build: PP -> TF -> PP -> AP -> PP
            int desiredBt = -1;
            for (int bt = 0; bt < g_gridBuildingTypeCount && g_gridBuildingTypes != nullptr; ++bt) {
                BuildingType *bDef = &g_gridBuildingTypes[bt];
                if (bDef->cost <= 0 || bDef->cost > credits) continue;
                if (bDef->upgradesFrom || bDef->original) continue;
                bool isPP = (std::strcmp(bDef->name, "fgpp") == 0 || std::strcmp(bDef->name, "imppp") == 0);
                bool isTF = (std::strcmp(bDef->name, "fu1") == 0 || std::strcmp(bDef->name, "iu1") == 0);
                bool isAP = (std::strcmp(bDef->name, "fc1") == 0 || std::strcmp(bDef->name, "ic1") == 0);
                bool want = (!hasTF && isTF) || (hasTF && ppCount < 2 && isPP) ||
                            (hasTF && ppCount >= 2 && !hasAP && isAP) ||
                            (hasTF && hasAP && ppCount < 3 && isPP);
                if (want && Prereq_IsAvailable(bDef->prereqId, myTeam)) {
                    desiredBt = bt;
                    break;
                }
            }
            if (desiredBt >= 0) {
                int bx0 = myBldgs[0]->tileX;
                int by0 = myBldgs[0]->tileY;
                unsigned char maskBuf[256] = {};
                for (int r = 3; r <= 20; r += 1) {
                    bool placed = false;
                    for (int dy = -r; dy <= r && !placed; dy += 2) {
                        for (int dx = -r; dx <= r && !placed; dx += 2) {
                            if (std::abs(dx) != r && std::abs(dy) != r) continue;
                            int tx = bx0 + dx;
                            int ty = by0 + dy;
                            if (tx > 3 && ty > 3 && tx < 120 && ty < 120 &&
                                Build_CanPlaceBuilding(idleRig, &g_gridBuildingTypes[desiredBt], tx, ty, maskBuf)) {
                                Orders_QueueConstructBuilding(myTeam, static_cast<unsigned long>(rigId), desiredBt, tx, ty);
                                g_ai.unitLastOrderTick[rigId] = tick;
                                std::printf("[ai-campaign] BUILD_ORDER tick=%u btype=%s(%d) at (%d,%d)\n",
                                            tick, g_gridBuildingTypes[desiredBt].name, desiredBt, tx, ty);
                                std::fflush(stdout);
                                placed = true;
                            }
                        }
                    }
                    if (placed) break;
                }
            }
        }
    }

    // Collect active mission objectives (CritDestroyUnit, CritDestroyBuilding, CritHaveCredits, regions)
    AiObjectives obj = collectObjectives(myTeam);

    // Count our harvesters and combat units
    int harvCount = 0;
    int liveCombatCount = 0;
    for (SquadMember *u : myUnits) {
        if (isHarvesterUnit(u)) harvCount++;
        else if (!isNonCombatSupport(u)) liveCombatCount++;
    }
    int desiredHarvs = (obj.targetCredits >= 15000) ? 5 : 3;
    int combatCap = (obj.targetCredits > 0 && credits < obj.targetCredits)
                        ? 8
                        : ((enemyUnits.size() <= 4 && enemyBldgs.size() <= 4) ? 12 : 20);

    // 2. Repair damaged buildings, upgrade HQ/factories, & train units (only when building is idle: state == 0!)
    for (Building *b : myBldgs) {
        if (!b->type) continue;
        unsigned lastOrd = g_ai.buildLastOrderTick[b->id];
        int maxHp = buildingTypeMaxHealth(b->type);
        if (maxHp > 0 && b->health < maxHp && credits >= 200 && tick - lastOrd >= 120) {
            Orders_QueueBuildingRepair(myTeam, static_cast<unsigned long>(b->id));
            g_ai.buildLastOrderTick[b->id] = tick;
            g_ai.totalRepairOrders++;
        }
        // Upgrade HQ / production buildings when idle and affordable
        if (b->state == 0 && b->type->upgradeType != nullptr && !(b->flags & 4) &&
            tick >= 300 && tick - lastOrd >= 100 &&
            Prereq_IsAvailable(b->type->upgradeType->prereqId, myTeam)) {
            int upgStatus = Building_CheckUpgradeStatus(b);
            int upgCost = b->type->upgradeType->cost;
            if ((upgStatus == 0 || upgStatus == 2) && credits >= upgCost) {
                Orders_QueueBuildingUpgrade(myTeam, b->id);
                g_ai.buildLastOrderTick[b->id] = tick;
                g_ai.totalUpgradeOrders++;
                credits -= upgCost;
                continue;
            }
        }
        if (b->state == 0 && credits >= 200 && tick - lastOrd >= 20 && b->type->prereqId > 0) {
            int bestUt = -1;
            int bestCost = 0;
            bool wantHarv = (harvCount < desiredHarvs);
            bool wantCombat = (liveCombatCount < combatCap);
            if (!wantHarv && !wantCombat && rigCount >= 1) continue;
            for (int ut = 0; ut < g_unitTypeCount && ut < 200; ++ut) {
                UnitType *uType = &g_unitTypes[ut];
                unsigned short uCost = unitTypeCost(uType);
                if (uCost < 50 || uCost > credits) continue;
                if (!Prereq_IsAvailable(uType->prereqId, myTeam)) continue;
                bool isHarv = (g_drLp64UnitSrcDst[ut][0].srcDef != nullptr);
                if (isHarv) {
                    if (!wantHarv) continue;
                    if (Building_CanProduceUnitType(b->type->prereqId, uType->prereqId, myTeam)) {
                        bestUt = ut;
                        bestCost = uCost;
                        break; // Prioritize building harvesters up to 3
                    }
                    continue;
                }
                if (std::strstr(uType->name, "Spy") || std::strstr(uType->name, "Medic") ||
                    std::strstr(uType->name, "Mover") || std::strstr(uType->name, "Sabot") ||
                    std::strstr(uType->name, "Infil") || std::strstr(uType->name, "Transporter")) {
                    continue;
                }
                bool isRig = (std::strstr(uType->name, "Rig") != nullptr ||
                              std::strstr(uType->name, "rig") != nullptr ||
                              std::strstr(uType->name, "Constr") != nullptr);
                if (isRig && rigCount >= 1) continue;
                if (!isRig && !wantCombat) continue;
                if (Building_CanProduceUnitType(b->type->prereqId, uType->prereqId, myTeam)) {
                    if (uCost > bestCost) {
                        bestCost = uCost;
                        bestUt = ut;
                    }
                }
            }
            if (bestUt >= 0) {
                Orders_QueueConstructUnit(myTeam, bestUt, b);
                g_ai.buildLastOrderTick[b->id] = tick;
                g_ai.totalTrainOrders++;
                if (g_drLp64UnitSrcDst[bestUt][0].srcDef != nullptr) harvCount++;
                else if (std::strstr(g_unitTypes[bestUt].name, "Rig") || std::strstr(g_unitTypes[bestUt].name, "Constr"))
                    rigCount++;
                else
                    liveCombatCount++;
                credits -= bestCost;
            }
        }
    }

    // 3. Mass an attack wave (>= 6 combat units if we have production buildings, else attack immediately).
    //    Only command IDLE units (or refresh every 180 ticks) so we don't cancel active paths!
    std::vector<SquadMember *> allCombat;
    std::vector<SquadMember *> attackers;
    for (SquadMember *u : myUnits) {
        if (isNonCombatSupport(u)) continue;
        allCombat.push_back(u);
        int uid = unitIdField(u);
        int ord = unitOrderField(u);
        unsigned lastOrd = g_ai.unitLastOrderTick[uid];
        if (ord != 0 && tick - lastOrd < 600) continue;
        if (ord == 0 && lastOrd != 0 && tick - lastOrd < 30) continue;
        attackers.push_back(u);
    }

    auto clampX = [](int x) {
        int maxX = (g_mapWidth > 4) ? (g_mapWidth - 2) : 60;
        return std::max(2, std::min(maxX, x));
    };
    auto clampY = [](int y) {
        int maxY = (g_mapHeight > 4) ? (g_mapHeight - 2) : 60;
        return std::max(2, std::min(maxY, y));
    };

    bool readyToAttack = !attackers.empty() &&
                         (myBldgs.empty() || allCombat.size() >= 6 ||
                          (enemyUnits.size() + enemyBldgs.size() <= 8) || tick >= 2000);
    if (!readyToAttack && !attackers.empty() && !myBldgs.empty()) {
        // Rally idle combat units 6 tiles away from base center to keep factory exits clear
        int rx = clampX(myBldgs[0]->tileX + 6);
        int ry = clampY(myBldgs[0]->tileY + 8);
        UnitList_Clear(&tmpList);
        int movedCount = 0;
        for (SquadMember *u : attackers) {
            if (unitOrderField(u) == 0 && distSq(unitXField(u), unitYField(u), rx, ry) > 25) {
                int uid = unitIdField(u);
                UnitList_Append(&tmpList, reinterpret_cast<dr_uptr>(u), static_cast<unsigned>(uid));
                g_ai.unitLastOrderTick[uid] = tick;
                movedCount++;
            }
        }
        if (movedCount > 0) {
            provisional_Orders_c_routine_at_0xd2270(myTeam, &tmpList, rx, ry, 0);
            g_ai.totalMoveOrders++;
        }
    }
    if (readyToAttack) {
        int cx = 0, cy = 0;
        for (SquadMember *u : attackers) {
            cx += unitXField(u);
            cy += unitYField(u);
        }
        cx /= static_cast<int>(attackers.size());
        cy /= static_cast<int>(attackers.size());

        SquadMember *bestEU = nullptr;
        int bestEUD = 0x7fffffff;
        for (SquadMember *eu : enemyUnits) {
            int eid = unitIdField(eu);
            auto itDep = g_ai.deprioritizedUntil.find(eid);
            int penalty = (itDep != g_ai.deprioritizedUntil.end() && tick < itDep->second) ? 100000 : 0;
            int bonus = obj.unitIds.count(eid) ? -50000 : 0;
            int d = distSq(cx, cy, unitXField(eu), unitYField(eu)) + penalty + bonus;
            if (d < bestEUD) {
                bestEUD = d;
                bestEU = eu;
            }
        }
        Building *bestEB = nullptr;
        int bestEBD = 0x7fffffff;
        for (Building *eb : enemyBldgs) {
            auto itDep = g_ai.deprioritizedUntil.find(eb->id);
            int penalty = (itDep != g_ai.deprioritizedUntil.end() && tick < itDep->second) ? 100000 : 0;
            int bonus = obj.buildIds.count(eb->id) ? -50000 : 0;
            int d = distSq(cx, cy, eb->tileX, eb->tileY) + penalty + bonus;
            if (d < bestEBD) {
                bestEBD = d;
                bestEB = eb;
            }
        }
        // Track whether a non-objective target is taking damage; if stuck for 1200 ticks, deprioritize it!
        bool pickUnit = (bestEU && (!bestEB || bestEUD <= bestEBD + 64));
        int curTargetId = pickUnit ? unitIdField(bestEU) : (bestEB ? bestEB->id : -1);
        int curTargetHp = pickUnit ? unitHealthField(bestEU) : (bestEB ? bestEB->health : -1);
        bool isObjTarget = pickUnit ? (obj.unitIds.count(curTargetId) != 0)
                                    : (obj.buildIds.count(curTargetId) != 0);
        if (curTargetId >= 0 && !isObjTarget) {
            if (curTargetId != g_ai.trackedTargetId || curTargetHp < g_ai.trackedTargetHp) {
                g_ai.trackedTargetId = curTargetId;
                g_ai.trackedTargetHp = curTargetHp;
                g_ai.trackedTargetSince = tick;
            } else if (tick - g_ai.trackedTargetSince >= 1200) {
                g_ai.deprioritizedUntil[curTargetId] = tick + 2400;
                g_ai.trackedTargetId = -1;
            }
        }

        // Rotating scout offsets around target so units clear fog and don't jam on impassable building tiles
        static const int kOffsets[8][2] = {
            {3, 0}, {-3, 0}, {0, 3}, {0, -3}, {3, 3}, {-3, 3}, {3, -3}, {-3, -3}
        };
        int offIdx = static_cast<int>((tick / 40) & 7);
        int ox = kOffsets[offIdx][0];
        int oy = kOffsets[offIdx][1];

        UnitList nearList;
        UnitList farList;
        std::memset(&nearList, 0, sizeof(nearList));
        std::memset(&farList, 0, sizeof(farList));

        if (obj.hasRegion && obj.unitIds.empty() && obj.buildIds.empty() &&
            (!bestEU || bestEUD > 100)) {
            int tx = clampX(obj.regionTileX);
            int ty = clampY(obj.regionTileY);
            UnitList_Clear(&tmpList);
            for (SquadMember *u : attackers) {
                int uid = unitIdField(u);
                UnitList_Append(&tmpList, reinterpret_cast<dr_uptr>(u), static_cast<unsigned>(uid));
                g_ai.unitLastOrderTick[uid] = tick;
            }
            provisional_Orders_c_routine_at_0xd2270(myTeam, &tmpList, tx, ty, 0);
            g_ai.totalMoveOrders++;
        } else if (bestEU && (!bestEB || bestEUD <= bestEBD + 64)) {
            int tx = unitXField(bestEU);
            int ty = unitYField(bestEU);
            bool vis = Fog_IsTileRectVisible(clampX(tx - 1), clampY(ty - 1), clampX(tx + 1), clampY(ty + 1), myTeam) != 0;
            int nearCount = 0, farCount = 0;
            for (SquadMember *u : attackers) {
                int uid = unitIdField(u);
                g_ai.unitLastOrderTick[uid] = tick;
                int d = distSq(unitXField(u), unitYField(u), tx, ty);
                if (vis && d <= 81) {
                    UnitList_Append(&nearList, reinterpret_cast<dr_uptr>(u), static_cast<unsigned>(uid));
                    nearCount++;
                } else {
                    UnitList_Append(&farList, reinterpret_cast<dr_uptr>(u), static_cast<unsigned>(uid));
                    farCount++;
                }
            }
            if (nearCount > 0) {
                provisional_Orders_c_routine_at_0xd2e90(myTeam, &nearList,
                                                        static_cast<unsigned long>(unitIdField(bestEU)), 0);
                g_ai.totalAttackUnitOrders++;
            }
            if (farCount > 0) {
                int mx = clampX(vis ? tx : (tx + ox));
                int my = clampY(vis ? ty : (ty + oy));
                provisional_Orders_c_routine_at_0xd2270(myTeam, &farList, mx, my, 0);
                g_ai.totalMoveOrders++;
            }
        } else if (bestEB) {
            int tx = bestEB->tileX;
            int ty = bestEB->tileY;
            int bw = (bestEB->type && bestEB->type->width > 0) ? bestEB->type->width : 2;
            int bh = (bestEB->type && bestEB->type->height > 0) ? bestEB->type->height : 2;
            bool vis = Fog_IsTileRectVisible(clampX(tx), clampY(ty), clampX(tx + bw), clampY(ty + bh), myTeam) != 0;
            int nearCount = 0, farCount = 0;
            for (SquadMember *u : attackers) {
                int uid = unitIdField(u);
                g_ai.unitLastOrderTick[uid] = tick;
                int d = distSq(unitXField(u), unitYField(u), tx, ty);
                if (vis && d <= 100) {
                    UnitList_Append(&nearList, reinterpret_cast<dr_uptr>(u), static_cast<unsigned>(uid));
                    nearCount++;
                } else {
                    UnitList_Append(&farList, reinterpret_cast<dr_uptr>(u), static_cast<unsigned>(uid));
                    farCount++;
                }
            }
            if (nearCount > 0) {
                provisional_Orders_c_routine_at_0xd3050(myTeam, &nearList, static_cast<unsigned long>(bestEB->id), 0);
                g_ai.totalAttackBuildOrders++;
            }
            if (farCount > 0) {
                int mx = clampX(tx + ox);
                int my = clampY(ty + oy);
                provisional_Orders_c_routine_at_0xd2270(myTeam, &farList, mx, my, 0);
                g_ai.totalMoveOrders++;
            }
        } else {
            // No remaining enemy units/buildings: sweep corners to clear fog / trigger region endconds
            int mapW = (g_mapWidth > 8) ? g_mapWidth : 64;
            int mapH = (g_mapHeight > 8) ? g_mapHeight : 64;
            int sector = static_cast<int>((tick / 120) % 9);
            int tx = clampX((sector % 3) * (mapW / 3) + mapW / 6);
            int ty = clampY((sector / 3) * (mapH / 3) + mapH / 6);
            UnitList_Clear(&tmpList);
            for (SquadMember *u : attackers) {
                int uid = unitIdField(u);
                UnitList_Append(&tmpList, reinterpret_cast<dr_uptr>(u), static_cast<unsigned>(uid));
                g_ai.unitLastOrderTick[uid] = tick;
            }
            provisional_Orders_c_routine_at_0xd2270(myTeam, &tmpList, tx, ty, 0);
            g_ai.totalMoveOrders++;
        }
        UnitList_Clear(&nearList);
        UnitList_Clear(&farList);
    }

    UnitList_Clear(&tmpList);
}

void dr_ai_campaign_on_shutdown() {
    if (g_ai.enabled || g_ai.dumpFile) {
        int myTeam = (g_viewTeam >= 0 && g_viewTeam < 8) ? g_viewTeam : 0;
        std::printf(
            "[ai-campaign] SUMMARY tick=%u team=%d credits=%d->%d(max=%d) moved=%d "
            "enemyUnits=%d->min%d enemyBldgs=%d->min%d "
            "orders(move=%d,harv=%d,atkU=%d,atkB=%d,train=%d,upg=%d,rep=%d) won=%d\n",
            g_gameTick, myTeam, g_ai.initialCredits, g_teamData[myTeam].funds, g_ai.maxCreditsSeen,
            g_ai.unitsObservedMoving,
            g_ai.initialEnemyUnits, g_ai.minEnemyUnits,
            g_ai.initialEnemyBuildings, g_ai.minEnemyBuildings,
            g_ai.totalMoveOrders, g_ai.totalHarvestOrders,
            g_ai.totalAttackUnitOrders, g_ai.totalAttackBuildOrders,
            g_ai.totalTrainOrders, g_ai.totalUpgradeOrders, g_ai.totalRepairOrders,
            g_drMissionWonOutcome ? 1 : 0);
        std::fflush(stdout);
    }
    if (g_ai.dumpFile) {
        std::fclose(g_ai.dumpFile);
        g_ai.dumpFile = nullptr;
    }
}
