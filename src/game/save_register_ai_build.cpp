#include "aibuild_plan.h"
#include "aibuild_team_lp64.h"
#include "linklist.h"
#include "retail_strings.h"
#include <stddef.h>

// LP64 override for Save_RegisterAiBuild (RVA 0x80f20).
// Passed &team + AITEAM_LP64_ACCOUNTS (240). Uses canonical LinkList and AibuildRequest
// layouts matching AITEAM_LP64_* offsets.

struct AiBuildState {
    void *constructionProgram;                  // team + 240
    unsigned char raw08[AITEAM_LP64_UNASSIGNED_CCS - (AITEAM_LP64_ACCOUNTS + 8)];
    LinkList unitListA;                         // team + 648
    LinkList unitListB;                         // team + 688
    LinkList unitListC;                         // team + 728
    LinkList dataLists[2];                      // team + 768, 808
    int provisionalAmount;                      // team + 848
    int nextAccountIndex;                       // team + 852
    int buildEntryCount;                        // team + 856
    int nextRequestIndex;                       // team + 860
    AibuildRequest buildEntries[AIBUILD_MAX_REQUESTS]; // team + 864
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AiBuildState, unitListA) == AITEAM_LP64_UNASSIGNED_CCS - AITEAM_LP64_ACCOUNTS, "LP64 unitListA");
static_assert(offsetof(AiBuildState, unitListB) == AITEAM_LP64_UNASSIGNED_TRANSPORTS - AITEAM_LP64_ACCOUNTS, "LP64 unitListB");
static_assert(offsetof(AiBuildState, unitListC) == AITEAM_LP64_ASSIGNED_TRANSPORTS - AITEAM_LP64_ACCOUNTS, "LP64 unitListC");
static_assert(offsetof(AiBuildState, dataLists) == AITEAM_LP64_RESOURCE_BUILDINGS_0 - AITEAM_LP64_ACCOUNTS, "LP64 dataLists");
static_assert(offsetof(AiBuildState, buildEntryCount) == AITEAM_LP64_REQUEST_COUNT - AITEAM_LP64_ACCOUNTS, "LP64 buildEntryCount");
static_assert(offsetof(AiBuildState, buildEntries) == AITEAM_LP64_REQUESTS - AITEAM_LP64_ACCOUNTS, "LP64 buildEntries");
#endif

extern const char *g_errorFile;
extern int g_errorLine;
extern "C" void Game_Error(int category, const char *message, ...);

extern "C" {
extern const char retail_source_path_001eaff4[];
extern const char g_saveUnknownBuildType[];

void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
}

extern "C" void __fastcall Save_RegisterAiBuild(AiBuildState *build) {
    Save_RegisterPointer(&build->constructionProgram, build->constructionProgram, 0x7f);

    Save_RegisterPointer(&build->unitListA.cachedCell, build->unitListA.cachedCell, 0x6e);
    Save_RegisterPointer(&build->unitListA.head, build->unitListA.head, 0x6e);
    Save_RegisterPointer(&build->unitListA.tail, build->unitListA.tail, 0x6e);

    Save_RegisterPointer(&build->unitListB.cachedCell, build->unitListB.cachedCell, 0x6e);
    Save_RegisterPointer(&build->unitListB.head, build->unitListB.head, 0x6e);
    Save_RegisterPointer(&build->unitListB.tail, build->unitListB.tail, 0x6e);

    Save_RegisterPointer(&build->unitListC.cachedCell, build->unitListC.cachedCell, 0x6e);
    Save_RegisterPointer(&build->unitListC.head, build->unitListC.head, 0x6e);
    Save_RegisterPointer(&build->unitListC.tail, build->unitListC.tail, 0x6e);

    int i;
    for (i = 0; i < 2; ++i) {
        Save_RegisterPointer(&build->dataLists[i].cachedCell, build->dataLists[i].cachedCell, 0x70);
        Save_RegisterPointer(&build->dataLists[i].head, build->dataLists[i].head, 0x70);
        Save_RegisterPointer(&build->dataLists[i].tail, build->dataLists[i].tail, 0x70);
    }

    for (i = 0; i < build->buildEntryCount; ++i) {
        switch (build->buildEntries[i].sourceKind) {
        case 0:
        case 3:
            break;
        case 1:
        case 2:
            Save_RegisterPointer(&build->buildEntries[i].sourceNodes, build->buildEntries[i].sourceNodes, 0x87);
            break;
        default:
            g_errorFile = DR_STR(retail_source_path_001eaff4, "D:\\Dev\\Projects\\DarkReign\\saveget.c");
            g_errorLine = 163;
            Game_Error(4, DR_STR(g_saveUnknownBuildType, "Unknown build type"));
            break;
        }
    }
}
