// GOG decoded RVA [0x4f1f0,0x4f459). All private view names are provisional.
// Partial layouts describe observed operands, not recovered original declarations.
#include "aibuild_team_lp64.h"
#include "game_report.h"
#include "linklist.h"
#include "team_data.h"
#include "unitinit.h"
#include <stddef.h>
#include <string.h>
struct AibuildSetupRequest {
    int amount, prereq, field08, field0c;
    void *field10;
    int field14;
};
struct AibuildSetupTimer { int first, second, third; };
struct AibuildSetupState {
    int team;
    char gap04[136-4];
    int *options;
    char gap4c[236-144];
    int prespent;
    void *enabled;
    int credit[32], weight[32], unknown1f8, limit[32], budgeted;
    char gap280[8];
    LinkList first, second, third, pair[2];
    int request, cursor, claimed, pending;
    AibuildSetupRequest records[40];
#ifdef DR_PORT_LP64
    unsigned char pad_squadplan[AITEAM_LP64_SEARCH_STATE - (AITEAM_LP64_REQUESTS + 40 * sizeof(AibuildSetupRequest))];
#endif
    AibuildSetupTimer timers[200];
    int last;
};
#ifdef DR_PORT_LP64
static_assert(offsetof(AibuildSetupState, first) == AITEAM_LP64_UNASSIGNED_CCS, "LP64 first");
static_assert(offsetof(AibuildSetupState, second) == AITEAM_LP64_UNASSIGNED_TRANSPORTS, "LP64 second");
static_assert(offsetof(AibuildSetupState, third) == AITEAM_LP64_ASSIGNED_TRANSPORTS, "LP64 third");
static_assert(offsetof(AibuildSetupState, pair) == AITEAM_LP64_RESOURCE_BUILDINGS_0, "LP64 pair");
static_assert(offsetof(AibuildSetupState, request) == AITEAM_LP64_PROVISIONAL_AMOUNT, "LP64 request");
static_assert(offsetof(AibuildSetupState, claimed) == AITEAM_LP64_REQUEST_COUNT, "LP64 claimed");
static_assert(offsetof(AibuildSetupState, records) == AITEAM_LP64_REQUESTS, "LP64 records");
static_assert(offsetof(AibuildSetupState, timers) == AITEAM_LP64_SEARCH_STATE, "LP64 timers");
static_assert(offsetof(AibuildSetupState, last) == AITEAM_LP64_POWER_TOGGLE_TIMER, "LP64 last");
#endif
struct AiCenterTeam;
struct BuildState;

extern "C" {
void Game_Assert(int, const char *, const char *);
void *__fastcall Game_AllocateZeroed(unsigned, unsigned);
void __fastcall provisional_sub_4ef90(AiCenterTeam *);
void __fastcall Aibuild_QueueAccountRequests(AibuildSetupState *, int);
void __fastcall sub_4bb10(BuildState *);
extern int ownerClearStates[], proposed_counts[];
extern int *g_aibuildConstructionCounts[];
extern int g_gridBuildingTypeCount;
extern const char text_1d89fc[], text_1d8a08[], text_1d74e0[], text_1d7504[];
extern const char text_1d7e90[], text_1d7e9c[];
extern int g_buildReservationUsed[][8];
}
static inline void append(AibuildSetupState *state, int prereq, int z, int amount,
                             int a, void *b, int c) {
    int index = state->claimed;
    if (index == 40) return;
    state->records[index].prereq = prereq;
    state->records[index].field08 = z;
    state->records[index].amount = amount;
    state->records[index].field0c = a;
    state->records[index].field10 = b;
    state->records[index].field14 = c;
    ++state->claimed;
}
extern "C" void __fastcall provisional_sub_4f1f0(AibuildSetupState *state) {
    if (!state) Game_Assert(4971, text_1d8a08, text_1d89fc);
    int team = state->team;
    state->last = 0;
    if (ownerClearStates[team]) {
        g_reportFile = text_1d74e0;
        g_reportLine = 609;
        Game_Report(1, text_1d7504);
    } else {
        int count = Units_UnitTypeCount();
        int *storage = (int *)Game_AllocateZeroed(g_gridBuildingTypeCount + count + 1, 4);
        proposed_counts[team] = 0;
        ownerClearStates[team] = 1;
        g_aibuildConstructionCounts[team] = storage;
    }
    state->enabled = 0;
    provisional_sub_4ef90(reinterpret_cast<AiCenterTeam *>(state));
    state->prespent = 0;
    for (int i = 0; i < 32; ++i) {
        state->limit[i] = 0;
        state->weight[i] = 0;
        state->credit[i] = 0;
    }
    state->credit[0] = g_teamData[state->team].funds;
    state->budgeted = 0;
    List_Init(&state->first);
    List_Init(&state->second);
    List_Init(&state->third);
    for (int l = 0; l < 2; ++l) List_Init(&state->pair[l]);
    state->cursor = 1;
    state->claimed = 0;
    state->pending = 0;
    if (state->enabled) {
        state->claimed = 0;
        Aibuild_QueueAccountRequests(state, 0);
        if (!state->claimed) {
            sub_4bb10(reinterpret_cast<BuildState *>(state));
            if (!state) Game_Assert(2113, text_1d7e9c, text_1d7e90);
            if (state->options && state->options[0xac/4] && state->request)
                append(state, state->options[0xac/4], 0, state->request, 0, 0, 0);
            int n = 31;
            int id = state->cursor;
            while (n) {
                Aibuild_QueueAccountRequests(state, id);
                --n;
                if (++id == 32) id = 1;
            }
            if (++state->cursor == 32) state->cursor = 1;
        }
        state->pending = 0;
    }
    memset(g_buildReservationUsed[state->team], 0, sizeof(g_buildReservationUsed[0]));
    for (int t = 0; t < 200; ++t) {
        state->timers[t].first = 0;
        state->timers[t].third = 0;
        state->timers[t].second = 0;
    }
}
