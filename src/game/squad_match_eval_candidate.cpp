// LP64 override for src/squad_match_eval_candidate.cpp (SquadMatch_EvaluateCellWeights).
// Aligns SquadOwner (AiTeam) LP64 offsets with port/overrides/ai_team_update.cpp
// and port/overrides/ai_team_init_grassfire_grids.cpp:
// profile=136, baseDistance=160, coverage=176.

struct StrategyMap;

struct MatchProfile {
    unsigned char unknown00[0x40];
    double minThreatScale;          // +0x40
    double maxThreatScale;          // +0x48
    double groundWeightRatio;       // +0x50
    int baseMaxWeight;              // +0x58
    int baseDesiredWeight;          // +0x5c
    int resourceDesiredWeight;      // +0x60
    int resourceMaxWeight;          // +0x64
    int coverageMaxWeight;          // +0x68
    int coverageDesiredWeight;      // +0x6c
    int structureMaxWeight;         // +0x70
    int structureDesiredWeight;     // +0x74
};

struct SquadOwner {
#ifdef DR_PORT_LP64
    unsigned char unknown00[136];
    MatchProfile *profile;          // LP64: 136
    unsigned char unknown4c[160 - 144];
    int **baseDistance;             // LP64: 160
    unsigned char unknown98[8];
    int **coverage;                 // LP64: 176
#else
    unsigned char unknown00[0x48];
    MatchProfile *profile;          // +0x48
    unsigned char unknown4c[0x48];
    int **baseDistance;             // +0x94
    unsigned char unknown98[0x04];
    int **coverage;                 // +0x9c
#endif
};

struct SquadPartner {
    unsigned char unknown00[0x18];
    int enemyPresence;              // +0x18
    int groundThreat;               // +0x1c
    int airThreat;                  // +0x20
    unsigned char unknown24[0x08];
    int structureCount;             // +0x2c
    float primaryResource;          // +0x30
    float secondaryResource;        // +0x34
    int strategicFlag;              // +0x38
    int maxBaseBonus;               // +0x3c
    int desiredBaseBonus;           // +0x40
    short targetX;                  // +0x44
    short targetY;                  // +0x46
    int assignedAirWeight;          // +0x48
    int assignedGroundWeight;       // +0x4c
    int desiredAirWeight;           // +0x50
    int desiredGroundWeight;        // +0x54
    int maxAirWeight;               // +0x58
    int maxGroundWeight;            // +0x5c
    unsigned char unknown60[0x08];
    int priorityLevel;              // +0x68
};

extern "C" {
extern const double g_squadMatchAirRatioBase;
}

extern "C" void __fastcall SquadMatch_EvaluateCellWeights(
    StrategyMap *map, SquadOwner *owner, SquadPartner *cell, int row, int col) {
    (void)map;

    cell->desiredAirWeight = 0;
    cell->desiredGroundWeight = 0;
    cell->assignedAirWeight = 0;
    cell->assignedGroundWeight = 0;

    double airWeightRatio = g_squadMatchAirRatioBase - owner->profile->groundWeightRatio;
    int atBase = (owner->baseDistance[row][col] == 1);

    if (!cell->enemyPresence && !cell->structureCount &&
        cell->secondaryResource == 0.0f && cell->primaryResource == 0.0f &&
        !cell->structureCount && !atBase && !cell->strategicFlag &&
        owner->coverage[row][col] == 1) {
        return;
    }

    int hasResources = (cell->secondaryResource > 0.0f) + (cell->primaryResource > 0.0f);
    int hasStructures = (cell->structureCount > 0);

    cell->desiredGroundWeight = static_cast<int>(
        owner->profile->minThreatScale * cell->groundThreat +
        ((owner->coverage[row][col] == 2) * owner->profile->coverageDesiredWeight +
         atBase * owner->profile->baseDesiredWeight +
         hasResources * owner->profile->resourceDesiredWeight +
         hasStructures * owner->profile->structureDesiredWeight +
         cell->desiredBaseBonus) *
            owner->profile->groundWeightRatio);

    cell->maxGroundWeight = static_cast<int>(
        owner->profile->maxThreatScale * cell->groundThreat +
        ((owner->coverage[row][col] == 2) * owner->profile->coverageMaxWeight +
         atBase * owner->profile->baseMaxWeight +
         hasStructures * owner->profile->structureMaxWeight +
         hasResources * owner->profile->resourceMaxWeight +
         cell->maxBaseBonus) *
            owner->profile->groundWeightRatio);

    cell->desiredAirWeight = static_cast<int>(
        owner->profile->minThreatScale * cell->airThreat +
        (atBase * owner->profile->baseDesiredWeight +
         hasResources * owner->profile->resourceDesiredWeight +
         hasStructures * owner->profile->structureDesiredWeight +
         cell->desiredBaseBonus) *
            airWeightRatio);

    cell->maxAirWeight = static_cast<int>(
        owner->profile->maxThreatScale * cell->airThreat +
        (atBase * owner->profile->baseMaxWeight +
         hasStructures * owner->profile->structureMaxWeight +
         hasResources * owner->profile->resourceMaxWeight +
         cell->maxBaseBonus) *
            airWeightRatio);

    if (cell->priorityLevel == 4) {
        cell->maxGroundWeight = owner->profile->coverageMaxWeight;
        cell->desiredGroundWeight = owner->profile->coverageDesiredWeight;
    }
}
