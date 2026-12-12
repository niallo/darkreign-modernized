#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE decoded RVA 0x4c380 ([0x4c380, 0x4c562), 482 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Aibuild.c (Game_Report line 2484 / 0x9b4).
// Legacy binding at RVA 0x4c380: @sub_4c380@8 -> clean semantic symbol: @Aibuild_QueueAccountRequests@8.
#include <stddef.h>
#include "aibuild_plan.h"
#include "retail_strings.h"

struct AibuildAccount {
    int levelCount;
    AibuildPlan *levels;
};

struct AibuildTeamFull {
    int id;
    unsigned char unknown04[0xf0 - 4];
    AibuildAccount **accounts;
#ifdef DR_PORT_LP64
    unsigned char unknownf8[AITEAM_LP64_REQUEST_COUNT - 0xf8];
#else
    unsigned char unknownf4[0x2f4 - 0xf4];
#endif
    int requestCount;
    int unknown2f8;
    AibuildRequest requests[AIBUILD_MAX_REQUESTS];
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AibuildTeamFull, accounts) == AITEAM_LP64_ACCOUNTS, "LP64 accounts");
static_assert(offsetof(AibuildTeamFull, requestCount) == AITEAM_LP64_REQUEST_COUNT, "LP64 requestCount");
static_assert(offsetof(AibuildTeamFull, requests) == AITEAM_LP64_REQUESTS, "LP64 requests");
#endif

DR_I386_SIZE_CHECK(DrAibuildTeamAccountsOffsetCheck, offsetof(AibuildTeamFull, accounts) == 0xf0);
DR_I386_SIZE_CHECK(DrAibuildTeamFullRequestsOffsetCheck, offsetof(AibuildTeamFull, requests) == 0x2fc);

extern "C" {
extern char *g_reportFile;
extern int g_reportLine;
extern char retail_source_path_001d7ff8[];
extern char g_aibuildErrIllegalBuildType[];

void __cdecl Game_Report(int level, const char *fmt, ...);
int __fastcall provisional_sub_4bf60(AibuildTeam *team, AibuildPlan *plan, int parameter);
int __fastcall provisional_sub_4c180(AibuildTeam *team, AibuildPlan *plan, int parameter);
}

static inline int acceptsLinkedBuilding(unsigned short id, int teamId)
{
    if (Prereq_IsBuilding(id)) {
        PrereqBuildingType *building = Prereq_GetBuildingType(id);
        PrereqBuildingType *linked = building->linkedType;
        if (linked) {
            int linkedCount = Prereq_GetSlotValue(linked->prereqId, (unsigned char)teamId);
            if (Prereq_GetSlotValue(building->prereqId, (unsigned char)teamId) < linkedCount)
                return 1;
        }
    }
    return 0;
}

extern "C" void __fastcall Aibuild_QueueAccountRequests(
    AibuildTeamFull *team, int accountIndex)
{
    AibuildAccount *account = team->accounts[accountIndex];
    if (!account)
        return;

    int levelIndex = 0;
    int handled;
    do {
        AibuildPlan *plan = &account->levels[levelIndex];
        switch (plan->unknown00[1]) {
        case 0:
            handled = Aibuild_QueuePlanShortages(
                (AibuildTeam *)team, plan, accountIndex);
            break;

        case 1: {
            int entryIndex = 0;
            int hadPositive = 0;
            do {
                AibuildPlanEntry *entry = &plan->entries[entryIndex];
                unsigned short id = entry->id;
                int quantity = entry->unknown08;
                if (quantity > 0) {
                    hadPositive = 1;
                    if (Prereq_CanBuild(id, (unsigned char)team->id) ||
                        acceptsLinkedBuilding(id, team->id)) {
                        int requestIndex = team->requestCount;
                        if (requestIndex != AIBUILD_MAX_REQUESTS) {
                            team->requests[requestIndex].id = id;
                            team->requests[requestIndex].parameter = accountIndex;
                            team->requests[requestIndex].quantity = quantity;
                            team->requests[requestIndex].sourceKind = 1;
                            team->requests[requestIndex].sourceNodes = plan->entries;
                            team->requests[requestIndex].sourceIndex = entryIndex;
                            ++team->requestCount;
                        }
                    }
                }
                ++entryIndex;
            } while (entryIndex < plan->count);
            handled = hadPositive;
            break;
        }

        case 2:
            handled = provisional_sub_4c180(
                (AibuildTeam *)team, plan, accountIndex);
            break;

        case 3:
            handled = provisional_sub_4bf60(
                (AibuildTeam *)team, plan, accountIndex);
            break;

        default:
            g_reportFile = DR_STR(
                retail_source_path_001d7ff8,
                "D:\\Dev\\Projects\\DarkReign\\Aibuild.c");
            g_reportLine = 0x9b4;
            Game_Report(
                1,
                DR_STR(
                    g_aibuildErrIllegalBuildType,
                    "Error in ai construction account #%d, priority level #%d illegal build type is %d\n"),
                accountIndex,
                levelIndex,
                account->levels[levelIndex].unknown00[1]);
            handled = 0;
            break;
        }
        ++levelIndex;
    } while (!handled && levelIndex < account->levelCount);
}
