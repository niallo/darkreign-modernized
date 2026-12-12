// Port LP64 override for src/squad_match_score_partner.cpp.
// Aligns StrategyMap (cellSize=80, movementBlocked=84, allRevealed=88),
// Squad (via canonical squad.h), and SquadOwner/AiTeam (profile=136,
// baseDistance=160, coverage=176) to LP64 layout.
#include <math.h>
#include <stddef.h>
#include "squad.h"

struct AiProfile {
    int groundUnitThreat;           // +0x00
    int threatPriority;             // +0x04
    int distancePriority;           // +0x08
    int reconPeriod;                // +0x0c
    int infiltratorPeriod;          // +0x10
    int powerupPeriod;              // +0x14
    int defendBuildingsPriority;    // +0x18
    int attackEnemyBasePriority;    // +0x1c
    int persistencePriority;        // +0x20
    int explorationPriority;        // +0x24
    int scriptedPriority;           // +0x28
    int perimeterPriority;          // +0x2c
    int resourcePriority;           // +0x30
    int dangerPriority;             // +0x34
};

struct StrategyMap {
    void *teams[9];                 // +0
    int rows;                       // +72
    int cols;                       // +76
    int cellSize;                   // +80
    int movementBlocked;            // +84
    int allRevealed;                // +88
};

struct SquadPartnerFull {
    float bestScore;                // +0x00
    unsigned char unknown04[0x08];
    int threat;                     // +0x0c
    unsigned char unknown10[0x04];
    float danger;                   // +0x14
    int enemyUnitCount;             // +0x18
    unsigned char unknown1c[0x10];
    int resourceValue;              // +0x2c
    float enemyBuildings;           // +0x30
    float myBuildings;              // +0x34
    int scriptedValue;              // +0x38
    unsigned char unknown3c[0x08];
    short targetX;                  // +0x44
    short targetY;                  // +0x46
};

struct SquadOwnerFull {
    unsigned char unknown00[136];
    AiProfile *profile;             // LP64: 136
    unsigned char unknown90[16];
    int **baseDistance;             // LP64: 160
    int maxBaseDistance;            // LP64: 168
    int _pad172;
    int **coverage;                 // LP64: 176
};

static_assert(offsetof(StrategyMap, cellSize) == 80, "StrategyMap::cellSize LP64");
static_assert(offsetof(StrategyMap, allRevealed) == 88, "StrategyMap::allRevealed LP64");
static_assert(offsetof(SquadOwnerFull, profile) == 136, "SquadOwner::profile LP64");
static_assert(offsetof(SquadOwnerFull, baseDistance) == 160, "SquadOwner::baseDistance LP64");
static_assert(offsetof(SquadOwnerFull, coverage) == 176, "SquadOwner::coverage LP64");

extern "C" {
extern const float g_squadMatchInvalidScore;
}

extern "C" float __fastcall SquadMatch_ScorePartner(
    StrategyMap *map,
    SquadOwner *ownerRaw,
    Squad *sourceSquad,
    SquadPartner *partnerRaw,
    int targetY,
    int targetX) {
    SquadOwnerFull *owner = reinterpret_cast<SquadOwnerFull *>(ownerRaw);
    SquadPartnerFull *partner = reinterpret_cast<SquadPartnerFull *>(partnerRaw);

    if (partner->enemyUnitCount == 0 &&
        partner->myBuildings == 0.0f &&
        partner->resourceValue == 0 &&
        partner->enemyBuildings == 0.0f &&
        partner->scriptedValue == 0 &&
        owner->baseDistance[targetY][targetX] != 1 &&
        owner->coverage[targetY][targetX] == 1) {
        return g_squadMatchInvalidScore;
    }

    int halfCell = map->cellSize / 2;
    int cellCenterX = partner->targetX * map->cellSize + halfCell;
    int cellCenterY = partner->targetY * map->cellSize + halfCell;
    int dx = sourceSquad->centerX - cellCenterX;
    int dy = sourceSquad->centerY - cellCenterY;
    double distance = sqrt((double)(dx * dx + dy * dy));

    float score;
    if (!map->allRevealed && owner->coverage[targetY][targetX] == 0) {
        score = (float)(
            -(sourceSquad->partner != partnerRaw) * (sourceSquad->partner != 0) * owner->profile->persistencePriority +
            owner->profile->distancePriority * distance +
            owner->profile->explorationPriority);
    } else {
        double total = (owner->coverage[targetY][targetX] == 2) * owner->profile->explorationPriority;
        total += (owner->baseDistance[targetY][targetX] == 1) * owner->profile->perimeterPriority;
        total -= (sourceSquad->partner != partnerRaw) * (sourceSquad->partner != 0) * owner->profile->persistencePriority;
        total += owner->profile->threatPriority * partner->threat;
        total += partner->scriptedValue * owner->profile->scriptedPriority;
        total += owner->profile->dangerPriority * partner->danger;
        total += owner->profile->defendBuildingsPriority * partner->myBuildings;
        total += partner->resourceValue * owner->profile->resourcePriority;
        total += owner->profile->attackEnemyBasePriority * partner->enemyBuildings;
        total += owner->profile->distancePriority * distance;
        score = (float)total;
    }

    if (partner->bestScore < score) {
        partner->bestScore = score;
    }

    return score;
}
