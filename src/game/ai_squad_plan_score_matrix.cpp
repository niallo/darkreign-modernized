// LP64 override for src/ai_squad_plan_score_matrix.cpp (AiSquadPlan_ScoreMatrix).
// Aligns SquadOwner (AiTeam) LP64 offsets with port/overrides/ai_team_update.cpp
// and port/overrides/ai_team_init_grassfire_grids.cpp:
// profile=136, baseDistance=160, coverage=176; StrategyMap::allRevealed=88.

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
#ifdef DR_PORT_LP64
    unsigned char unknown00[88];    // 9 * 8 (teams) + 16
#else
    unsigned char unknown00[0x34];
#endif
    int allRevealed;                // i386 +0x34, LP64 +88
};

struct SquadPartner {
    float bestScore;                // +0x00
    float rawScore;                 // +0x04
    unsigned char unknown08[0x04];
    int threat;                     // +0x0c
    unsigned char unknown10[0x04];
    float danger;                   // +0x14
    int enemyUnitCount;             // +0x18
    unsigned char unknown1c[0x10];
    int resourceValue;              // +0x2c
    float enemyBuildings;           // +0x30
    float myBuildings;              // +0x34
    int scriptedValue;              // +0x38
    unsigned char unknown3c[0x24];
    void *assignedSquad;            // +0x60
    int priorityLevel;              // +0x68
};

struct SquadOwner {
#ifdef DR_PORT_LP64
    unsigned char unknown00[136];
    AiProfile *profile;             // LP64: 136
    unsigned char unknown4c[160 - 144];
    int **baseDistance;             // LP64: 160
    unsigned char unknown98[8];
    int **coverage;                 // LP64: 176
#else
    unsigned char unknown00[0x48];
    AiProfile *profile;             // +0x48
    unsigned char unknown4c[0x48];
    int **baseDistance;             // +0x94
    unsigned char unknown98[0x04];
    int **coverage;                 // +0x9c
#endif
};

extern "C" {
extern const float g_squadMatchInvalidScore;
}

extern "C" float __fastcall AiSquadPlan_ScoreMatrix(
    StrategyMap *map,
    SquadOwner *owner,
    SquadPartner *cell,
    int row,
    int col) {
    double baseDist = owner->baseDistance[row][col];

    if (cell->enemyUnitCount == 0 &&
        cell->myBuildings == 0.0f &&
        cell->resourceValue == 0 &&
        cell->enemyBuildings == 0.0f &&
        cell->scriptedValue == 0 &&
        baseDist != 1.0 &&
        owner->coverage[row][col] == 1) {
        cell->rawScore = -1000000000.0f;
        cell->priorityLevel = 0;
        return g_squadMatchInvalidScore;
    }

    double score;
    if (!map->allRevealed && owner->coverage[row][col] == 0) {
        score = owner->profile->distancePriority * baseDist +
                owner->profile->explorationPriority;
    } else {
        AiProfile *profile = owner->profile;
        score = (owner->coverage[row][col] == 2) * profile->explorationPriority;
        score += (owner->baseDistance[row][col] == 1) * profile->perimeterPriority;
        score += (cell->assignedSquad != 0) * profile->persistencePriority;
        score += cell->scriptedValue * profile->scriptedPriority;
        score += profile->threatPriority * cell->threat;
        score += profile->dangerPriority * cell->danger;
        score += profile->defendBuildingsPriority * cell->myBuildings;
        score += profile->attackEnemyBasePriority * cell->enemyBuildings;
        score += profile->resourcePriority * cell->resourceValue;
        score += profile->distancePriority * baseDist;
    }

    cell->rawScore = (float)score;
    return cell->rawScore;
}
