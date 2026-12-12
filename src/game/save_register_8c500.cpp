// LP64 override for src/save_register_8c500.cpp (Save_RegisterAi, RVA 0x8c500).
// Aligns AiSaveTeamRecord's five LinkLists (+648..+847), squadGrid (+4552), and
// sizeof(AiSaveTeamRecord) (4568) with canonical LP64 AiTeam.
#include <stddef.h>
#include <string.h>
#include "aibuild_team_lp64.h"
#include "linklist.h"
#include "save.h"

struct ListCell {
    void *data;
    ListCell *next;
    ListCell *prev;
};

struct AiFsmEntry {
    char *names[3];
    int activeSlot;
};

struct AiCpNode {
    unsigned char raw[0x0c];
};

struct AiCpPriorityLevel {
    int scalar0;
    int scalar4;
    int nodeCount;
    AiCpNode *nodes;
};

struct AiCpAccount {
    int levelCount;
    AiCpPriorityLevel *levels;
};

struct AiConstructionProgram {
    AiCpAccount *accounts[32];
};

struct AiAipRecord {
    unsigned char header[0x8c];
    AiConstructionProgram *constructionProgram;
    unsigned long *accountWeights;
    unsigned long *accountLimits;
    unsigned char trailing[0x1360 - 0x98];
};

struct AiSpecialForcesBody {
    unsigned char header[0x04];
    LinkList dataList;
    unsigned char trailing[0x14];
};

struct AiSaveTeamRecord {
    unsigned char prefix[0x08];
    LinkList unitList;              // LP64: 8..47
    LinkList squadPrimary;          // LP64: 48..87
    LinkList squadSecondary;        // LP64: 88..127
    unsigned char preGoalState[152 - 128];
    unsigned char goalState[AITEAM_LP64_UNASSIGNED_CCS - 152]; // LP64: 152..647
    LinkList buildUnitList0;        // LP64: 648 (unassignedCCs)
    LinkList buildUnitList1;        // LP64: 688 (unassignedTransports)
    LinkList buildUnitList2;        // LP64: 728 (assignedTransports)
    LinkList buildDataLists[2];     // LP64: 768, 808 (resourceBuildings[2])
    unsigned char buildTrailing[AITEAM_LP64_SQUAD_GRID - AITEAM_LP64_PROVISIONAL_AMOUNT];
    void *squadGrid;                // LP64: 4552
    unsigned int suffix;            // LP64: 4560
};
#ifdef DR_PORT_LP64
static_assert(offsetof(AiSaveTeamRecord, buildUnitList0) == AITEAM_LP64_UNASSIGNED_CCS, "LP64 buildUnitList0");
static_assert(offsetof(AiSaveTeamRecord, buildUnitList1) == AITEAM_LP64_UNASSIGNED_TRANSPORTS, "LP64 buildUnitList1");
static_assert(offsetof(AiSaveTeamRecord, buildUnitList2) == AITEAM_LP64_ASSIGNED_TRANSPORTS, "LP64 buildUnitList2");
static_assert(offsetof(AiSaveTeamRecord, buildDataLists) == AITEAM_LP64_RESOURCE_BUILDINGS_0, "LP64 buildDataLists");
static_assert(offsetof(AiSaveTeamRecord, squadGrid) == AITEAM_LP64_SQUAD_GRID, "LP64 squadGrid");
static_assert(sizeof(AiSaveTeamRecord) == AITEAM_LP64_SIZE, "LP64 sizeof(AiSaveTeamRecord)");
#endif

struct AiStrategyMap {
    AiSaveTeamRecord *teams[9];
    int gridWidth;
    int gridHeight;
    int cellSize;
    int scalar30;
    int scalar34;
};

extern "C" {
extern int g_aiInitialized;
extern AiStrategyMap *creditTeams;
extern int g_aiAipInitialized;
extern LinkList g_aiSpecialForces;
extern LinkList g_aiLoadedAips;

extern int g_aiSpecialForcesActive;
extern void *g_aiCurrentSpecialForce;
extern int g_aiSpecialForceIterIndex;
extern int g_aiActiveTeamFlags[9];

extern int g_aiGroupIterationTeam;
extern int g_aiFsmInitialized;
extern AiFsmEntry g_aiTeamFsms[9];
extern int g_aiGroupIterationIndex;

void __fastcall Save_RegisterTeam(AiSaveTeamRecord *team);
void __fastcall Save_RegisterCpPriorityLevel(AiCpPriorityLevel *level);
void __fastcall Save_RegisterCpAccount(AiCpAccount *account);
void __fastcall Save_RegisterConstructionProgram(AiConstructionProgram *cp);
void __fastcall Save_RegisterSpecialForcesBody(AiSpecialForcesBody *body);
void __fastcall Save_RegisterFsmEntry(AiFsmEntry *entry);
void __fastcall Save_RegisterSpecialForcesPtr(void **sfPtr);
void __fastcall Save_RegisterStrategyMapPtr(AiStrategyMap **mapPtr);
void __fastcall Save_RegisterStrategyMap(AiStrategyMap *map);
void __fastcall Save_RegisterSquadCllNode(ListCell *node);
void __fastcall Save_RegisterAipCllNode(ListCell *node);
void __fastcall Save_RegisterAipCllHeader(LinkList *list);
void __fastcall Save_RegisterSpecialForcesCllNode(ListCell *node);
void __fastcall Save_RegisterSpecialForcesCllHeader(LinkList *list);
void __fastcall Save_RegisterAipStruct(AiAipRecord *aip);

void __fastcall Save_RegisterUnitCllNodes(ListCell *head);
void __fastcall Save_RegisterDataCllNodes(ListCell *head);
void __fastcall Save_RegisterTeamGoalState(void *goalState);
void __fastcall Save_RegisterAiSquadGrid(void *squadGrid);
void __fastcall Save_RegisterSquadCllNodes(ListCell *head, int includeBodies);
}

extern "C" void __fastcall Save_RegisterAi() {
    int i;
    int j;
    ListCell *node;

    Save_RegisterBlock(1, &g_aiFsmInitialized, 0x03, sizeof(g_aiFsmInitialized));
    Save_RegisterBlock(1, &g_aiInitialized, 0x03, sizeof(g_aiInitialized));
    Save_RegisterBlock(1, &g_aiAipInitialized, 0x03, sizeof(g_aiAipInitialized));
    Save_RegisterBlock(1, &g_aiSpecialForcesActive, 0x03, sizeof(g_aiSpecialForcesActive));
    Save_RegisterBlock(1, &g_aiGroupIterationTeam, 0x03, sizeof(g_aiGroupIterationTeam));
    Save_RegisterBlock(1, &g_aiGroupIterationIndex, 0x03, sizeof(g_aiGroupIterationIndex));
    Save_RegisterBlock(1, &g_aiSpecialForceIterIndex, 0x03, sizeof(g_aiSpecialForceIterIndex));

    Save_RegisterSpecialForcesPtr(&g_aiCurrentSpecialForce);
    Save_RegisterBlock(1, &g_aiCurrentSpecialForce, 0x88, sizeof(g_aiCurrentSpecialForce));

    Save_RegisterBlock(1, g_aiActiveTeamFlags, 0x03, sizeof(g_aiActiveTeamFlags));

    Save_RegisterBlock(1, g_aiTeamFsms, 0x85, sizeof(g_aiTeamFsms));
    for (i = 0; i < 9; i++) {
        Save_RegisterFsmEntry(&g_aiTeamFsms[i]);
        for (j = 0; j < 3; j++) {
            if (g_aiTeamFsms[i].names[j]) {
                Save_RegisterBlock(0, g_aiTeamFsms[i].names[j], 0x91, strlen(g_aiTeamFsms[i].names[j]) + 1);
            }
        }
    }

    Save_RegisterAipCllHeader(&g_aiLoadedAips);
    Save_RegisterBlock(1, &g_aiLoadedAips, 0x80, sizeof(g_aiLoadedAips));
    for (node = g_aiLoadedAips.head; node != 0; node = node->next) {
        AiAipRecord *aip;
        AiConstructionProgram *cp;

        Save_RegisterAipCllNode(node);
        Save_RegisterBlock(0, node, 0x81, sizeof(ListCell));

        aip = (AiAipRecord *)node->data;
        Save_RegisterAipStruct(aip);
        Save_RegisterBlock(0, aip, 0x56, sizeof(AiAipRecord));

        cp = aip->constructionProgram;
        if (cp) {
            Save_RegisterConstructionProgram(cp);
            Save_RegisterBlock(0, cp, 0x7f, sizeof(AiConstructionProgram));
            for (i = 0; i < 32; i++) {
                AiCpAccount *acct = cp->accounts[i];
                if (acct) {
                    Save_RegisterCpAccount(acct);
                    Save_RegisterBlock(0, acct, 0x7e, sizeof(AiCpAccount));
                    Save_RegisterBlock(0, acct->levels, 0x7d, acct->levelCount * sizeof(AiCpPriorityLevel));
                    for (j = 0; j < acct->levelCount; j++) {
                        Save_RegisterCpPriorityLevel(&acct->levels[j]);
                        Save_RegisterBlock(0, acct->levels[j].nodes, 0x87, acct->levels[j].nodeCount * sizeof(AiCpNode));
                    }
                }
            }
        }

        if (aip->accountWeights) {
            Save_RegisterBlock(0, aip->accountWeights, 0x03, 0x80);
        }
        if (aip->accountLimits) {
            Save_RegisterBlock(0, aip->accountLimits, 0x03, 0x80);
        }
    }

    Save_RegisterSpecialForcesCllHeader(&g_aiSpecialForces);
    Save_RegisterBlock(1, &g_aiSpecialForces, 0x82, sizeof(g_aiSpecialForces));
    for (node = g_aiSpecialForces.head; node != 0; node = node->next) {
        AiSpecialForcesBody *body;

        Save_RegisterSpecialForcesCllNode(node);
        Save_RegisterBlock(0, node, 0x83, sizeof(ListCell));

        body = (AiSpecialForcesBody *)node->data;
        Save_RegisterSpecialForcesBody(body);
        Save_RegisterBlock(0, body, 0x84, sizeof(AiSpecialForcesBody));
        Save_RegisterDataCllNodes(body->dataList.head);
    }

    Save_RegisterStrategyMapPtr(&creditTeams);
    Save_RegisterBlock(1, &creditTeams, 0x8a, sizeof(creditTeams));
    if (creditTeams) {
        Save_RegisterStrategyMap(creditTeams);
        Save_RegisterBlock(0, creditTeams, 0x8b, sizeof(AiStrategyMap));
        for (i = 0; i < 9; i++) {
            AiSaveTeamRecord *team = creditTeams->teams[i];
            if (team) {
                ListCell *sq;

                Save_RegisterTeam(team);
                Save_RegisterBlock(0, team, 0x89, sizeof(AiSaveTeamRecord));
                Save_RegisterUnitCllNodes(team->unitList.head);

                for (sq = team->squadPrimary.head; sq != 0; sq = sq->next) {
                    Save_RegisterSquadCllNode(sq);
                    Save_RegisterBlock(0, sq, 0x7b, sizeof(ListCell));
                }

                Save_RegisterSquadCllNodes(team->squadSecondary.head, 1);
                Save_RegisterTeamGoalState(team->goalState);
                Save_RegisterUnitCllNodes(team->buildUnitList0.head);
                Save_RegisterUnitCllNodes(team->buildUnitList1.head);
                Save_RegisterUnitCllNodes(team->buildUnitList2.head);

                for (j = 0; j < 2; j++) {
                    Save_RegisterDataCllNodes(team->buildDataLists[j].head);
                }

                Save_RegisterAiSquadGrid(team->squadGrid);
            }
        }
    }
}
