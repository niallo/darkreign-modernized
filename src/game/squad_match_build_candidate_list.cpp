// LP64 override for src/squad_match_build_candidate_list.cpp (SquadMatch_BuildCandidateList, RVA 0x97480).
// Aligns SquadOwner with canonical LP64 AiTeam / AiSquadPlan offsets:
// sourceSquads=48, squads=88, nextSquadId=128, profile=136, maxMatchScore=144,
// minMatchScore=192, matchListBuilt=3980, matchList=4008, partnerList=4016, matchSquadIndex=4032.
#include "aibuild_team_lp64.h"
#include "linklist.h"
#include <stddef.h>

struct StrategyMap;
struct SortedPointerList;
struct SquadOwner;
struct SquadPartner;

struct Squad {
    int id;                     // +0x00
    short centerX;              // +0x04
    short centerY;              // +0x06
    LinkList members;           // +0x08 (LP64: 8..47)
    unsigned char unknown1c[0x10];
    SquadPartner *partner;      // LP64: 64
    int field30;                // LP64: 72
    int totalWeight;            // LP64: 76
    int flyerAttackWeight;      // LP64: 80
    int groundAttackWeight;     // LP64: 84
    int isLocked;               // LP64: 88
    int isCandidate;            // LP64: 92
    SquadOwner *owner;          // LP64: 96
};

struct SquadPartner {
    unsigned char unknown00[0x44];
    short targetX;              // +0x44
    short targetY;              // +0x46
    int assignedAirWeight;      // +0x48
    int assignedGroundWeight;   // +0x4c
    int desiredAirWeight;       // +0x50
    int desiredGroundWeight;    // +0x54
    unsigned char unknown58[0x08];
    Squad *squad;               // +0x60
};

struct SquadOwner {
    int index;                  // 0
    int active;                 // 4
    LinkList units;             // 8..47
    LinkList sourceSquads;      // 48..87 (unassigned_squads)
    LinkList squads;            // 88..127 (active_squads)
    int nextSquadId;            // 128
    void *profile;              // 136
    double maxMatchScore;       // 144 (matches ai_squad_plan_build_priority_list.cpp)
    unsigned char pad152[192 - 152];
    double minMatchScore;       // 192 (matches ai_squad_plan_build_priority_list.cpp)
    unsigned char pad200[3980 - 200];
    int matchListBuilt;         // 3980 (matchTableReady in ai_squad_plan_update.cpp)
    unsigned char pad3984[4008 - 3984];
    SortedPointerList *matchList; // 4008 (matchTable)
    LinkList *partnerList;      // 4016 (targetList)
    void *selectedMatches;      // 4024
    int matchSquadIndex;        // 4032 (matchCursor)
};

struct SquadMatchEntry {
    Squad *squad;               // 0
    Squad *sourceSquad;         // 8
    SquadPartner *partner;      // 16
    int assignedWeight;         // 24
    int assignedCount;          // 28
    int availableWeight;        // 32
    int reserved18;             // 36
    float score;                // 40
    int onSelectedList;         // 44
};

#ifdef DR_PORT_LP64
static_assert(offsetof(SquadOwner, sourceSquads) == 48, "LP64 sourceSquads");
static_assert(offsetof(SquadOwner, squads) == 88, "LP64 squads");
static_assert(offsetof(SquadOwner, nextSquadId) == 128, "LP64 nextSquadId");
static_assert(offsetof(SquadOwner, profile) == AITEAM_LP64_OPTIONS, "LP64 profile");
static_assert(offsetof(SquadOwner, maxMatchScore) == 144, "LP64 maxMatchScore");
static_assert(offsetof(SquadOwner, minMatchScore) == 192, "LP64 minMatchScore");
static_assert(offsetof(SquadOwner, matchListBuilt) == 3980, "LP64 matchListBuilt");
static_assert(offsetof(SquadOwner, matchList) == AITEAM_LP64_MATCH_TABLE, "LP64 matchList");
static_assert(offsetof(SquadOwner, partnerList) == AITEAM_LP64_TARGET_LIST, "LP64 partnerList");
static_assert(offsetof(SquadOwner, matchSquadIndex) == 4032, "LP64 matchSquadIndex");
static_assert(offsetof(SquadMatchEntry, partner) == 16, "LP64 SquadMatchEntry::partner");
static_assert(offsetof(SquadMatchEntry, onSelectedList) == 44, "LP64 SquadMatchEntry::onSelectedList");
#endif

extern "C" {
extern const float g_squadMatchMinScore;
void *__fastcall Game_Allocate(unsigned size);
Squad *__fastcall Squad_Create(SquadOwner *owner);
int __fastcall SortedPointerList_Insert(SortedPointerList *list, void *value, double score);
float __fastcall SquadMatch_ScorePartner(
    StrategyMap *map, SquadOwner *owner, Squad *sourceSquad,
    SquadPartner *partner, int targetY, int targetX);
}

extern "C" int __fastcall SquadMatch_BuildCandidateList(StrategyMap *map, SquadOwner *owner) {
    if (owner->matchListBuilt) {
        return 0;
    }

    if (owner->sourceSquads.count <= owner->matchSquadIndex) {
        owner->matchListBuilt = 1;
        return 1;
    }

    int entriesCreated = 0;
    while (entriesCreated < 150 && owner->matchSquadIndex < owner->sourceSquads.count) {
        Squad *sourceSquad = static_cast<Squad *>(
            List_At(&owner->sourceSquads, owner->matchSquadIndex));
        if (!sourceSquad->isLocked && sourceSquad->members.count > 0) {
            for (int partnerIndex = 0; partnerIndex < owner->partnerList->count; ++partnerIndex) {
                SquadPartner *partner = static_cast<SquadPartner *>(
                    List_At(owner->partnerList, partnerIndex));
                float score = SquadMatch_ScorePartner(
                    map, owner, sourceSquad, partner, partner->targetY, partner->targetX);

                if (score > g_squadMatchMinScore) {
                    if (score < owner->minMatchScore) {
                        owner->minMatchScore = score;
                    }
                }
                if (score > owner->maxMatchScore) {
                    owner->maxMatchScore = score;
                }

                SquadMatchEntry *entry = static_cast<SquadMatchEntry *>(
                    Game_Allocate(sizeof(SquadMatchEntry)));
                entry->sourceSquad = sourceSquad;
                entry->squad = Squad_Create(owner);
                entry->squad->isCandidate = 1;
                entry->squad->id = owner->nextSquadId;
                owner->nextSquadId++;
                entry->partner = partner;
                entry->score = score;
                entry->assignedWeight = 0;
                entry->availableWeight = sourceSquad->totalWeight;
                entry->assignedCount = 0;
                entry->availableWeight = sourceSquad->totalWeight;
                entry->onSelectedList = 0;

                SortedPointerList_Insert(owner->matchList, entry, score);
                entriesCreated++;
            }
        }
        owner->matchSquadIndex++;
    }

    return 1;
}
