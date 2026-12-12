#include "dr_types.h"
// LP64 override of src/aibuild_build_request_list.cpp (Aibuild_BuildRequestList, RVA 0x4b640)
// Keeps options (+0x48), accounts (+0xf0), provisionalAmount (+0x2ec),
// nextAccountIndex (+0x2f0), requestCount (+0x2f4), nextRequestIndex (+0x2f8),
// and requests (+0x300 on LP64) aligned with AiBuildState / AibuildTeamFull.
#include <stddef.h>
#include "aibuild_plan.h"
#include "retail_strings.h"

struct AibuildTeamOptions {
#ifdef DR_PORT_LP64
    unsigned char unknown00[0xac];
#else
    unsigned char unknown00[0x9c];
#endif
    int provisionalPrereq;
};

struct AibuildTeamState {
    int id;
#ifdef DR_PORT_LP64
    unsigned char unknown04[AITEAM_LP64_OPTIONS - 4];
    AibuildTeamOptions *options;
    unsigned char unknown50[AITEAM_LP64_ACCOUNTS - (AITEAM_LP64_OPTIONS + 8)];
    void **accounts;
    unsigned char unknownf8[AITEAM_LP64_PROVISIONAL_AMOUNT - (AITEAM_LP64_ACCOUNTS + 8)];
#else
    unsigned char unknown04[0x48 - 4];
    AibuildTeamOptions *options;
    unsigned char unknown4c[0xf0 - 0x4c];
    void **accounts;
    unsigned char unknownf4[0x2ec - 0xf4];
#endif
    int provisionalAmount;
    int nextAccountIndex;
    int requestCount;
    int nextRequestIndex;
    AibuildRequest requests[AIBUILD_MAX_REQUESTS];
};

#ifdef DR_PORT_LP64
static_assert(offsetof(AibuildTeamState, options) == AITEAM_LP64_OPTIONS, "LP64 options");
static_assert(offsetof(AibuildTeamState, accounts) == AITEAM_LP64_ACCOUNTS, "LP64 accounts");
static_assert(offsetof(AibuildTeamState, provisionalAmount) == AITEAM_LP64_PROVISIONAL_AMOUNT, "LP64 provisionalAmount");
static_assert(offsetof(AibuildTeamState, nextAccountIndex) == AITEAM_LP64_NEXT_ACCOUNT_INDEX, "LP64 nextAccountIndex");
static_assert(offsetof(AibuildTeamState, requestCount) == AITEAM_LP64_REQUEST_COUNT, "LP64 requestCount");
static_assert(offsetof(AibuildTeamState, nextRequestIndex) == AITEAM_LP64_NEXT_REQUEST_INDEX, "LP64 nextRequestIndex");
static_assert(offsetof(AibuildTeamState, requests) == AITEAM_LP64_REQUESTS, "LP64 requests");
#endif

DR_I386_SIZE_CHECK(DrAibuildTeamOptionsOffsetCheck, offsetof(AibuildTeamState, options) == 0x48);
DR_I386_SIZE_CHECK(DrAibuildTeamAccountsOffsetCheck, offsetof(AibuildTeamState, accounts) == 0xf0);
DR_I386_SIZE_CHECK(DrAibuildTeamNextAccountOffsetCheck, offsetof(AibuildTeamState, nextAccountIndex) == 0x2f0);
DR_I386_SIZE_CHECK(DrAibuildTeamRequestsOffsetCheck, offsetof(AibuildTeamState, requests) == 0x2fc);

extern "C" {
extern const char text_1d7e90[];
extern const char text_1d7e9c[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall sub_4bb10(AibuildTeamState *theTeam);
void __fastcall Aibuild_QueueAccountRequests(AibuildTeamState *theTeam, int accountIndex);
}

static inline void queueProvisionalRequest(AibuildTeamState *theTeam)
{
    if (!theTeam)
        DR_ASSERT_FILE_AT(2113, text_1d7e9c, "D:\\Dev\\Projects\\DarkReign\\Aibuild.c", text_1d7e90, "the_team");
    if (!theTeam->options)
        return;
    int amount;
    int prereq;
    prereq = theTeam->options->provisionalPrereq;
    if (!prereq)
        return;
    amount = theTeam->provisionalAmount;
    if (!amount)
        return;
    int index = theTeam->requestCount;
    if (index == AIBUILD_MAX_REQUESTS)
        return;
    theTeam->requests[index].id = prereq;
    theTeam->requests[index].parameter = 0;
    theTeam->requests[index].quantity = amount;
    theTeam->requests[index].sourceKind = 0;
    theTeam->requests[index].sourceNodes = 0;
    theTeam->requests[index].sourceIndex = 0;
    ++theTeam->requestCount;
}

extern "C" void __fastcall Aibuild_BuildRequestList(AibuildTeamState *theTeam)
{
    if (!theTeam->accounts)
        return;

    theTeam->requestCount = 0;
    Aibuild_QueueAccountRequests(theTeam, 0);
    if (theTeam->requestCount == 0) {
        sub_4bb10(theTeam);
        queueProvisionalRequest(theTeam);

        int remaining = 31;
        int accountIndex = theTeam->nextAccountIndex;
        do {
            --remaining;
            Aibuild_QueueAccountRequests(theTeam, accountIndex);
            ++accountIndex;
            if (accountIndex == 32)
                accountIndex = 1;
        } while (remaining != 0);

        if (++theTeam->nextAccountIndex == 32)
            theTeam->nextAccountIndex = 1;
    }

    theTeam->nextRequestIndex = 0;
}
