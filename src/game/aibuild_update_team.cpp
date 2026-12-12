// Provisional view of the fields accessed by the Aibuild.c routine.
#include "aibuild_team_lp64.h"
#include "team_data.h"
#include <stddef.h>

struct Timer { int value, unknown[2]; };
struct BuildState {
    int team;
    char gap04[136 - 4];
    int *options;          // LP64: 136 (AiTeam::ai_player)
    char gap4c[236 - 144];
    int prespent;          // LP64: 236 (avoids 8B accounts ptr at 240..247)
    void *enabled;         // LP64: 240..247 (0xf0 = accounts / buildPlan ptr)
    int credit[32];        // LP64: 248 (0xf8, matches all aibuild_*.cpp)
    char gap178[4];
    int weight[31];
    float divisor;
    int limit[32], budgeted;
#ifdef DR_PORT_LP64
    char gap280[AITEAM_LP64_PROVISIONAL_AMOUNT - 640];
#else
    char gap280[0x2ec-0x280];
#endif
    int request, cursor, claimed, pending;
#ifdef DR_PORT_LP64
    char gap2fc[AITEAM_LP64_TIMERS_COOLDOWN - AITEAM_LP64_REQUESTS];
#else
    char gap2fc[0x6c0-0x2fc];
#endif
    Timer timers[1]; // Variable bound read from timerCount.
};
#ifdef DR_PORT_LP64
static_assert(offsetof(BuildState, request) == AITEAM_LP64_PROVISIONAL_AMOUNT, "LP64 request");
static_assert(offsetof(BuildState, cursor) == AITEAM_LP64_NEXT_ACCOUNT_INDEX, "LP64 cursor");
static_assert(offsetof(BuildState, claimed) == AITEAM_LP64_REQUEST_COUNT, "LP64 claimed");
static_assert(offsetof(BuildState, pending) == AITEAM_LP64_NEXT_REQUEST_INDEX, "LP64 pending");
static_assert(offsetof(BuildState, timers) == AITEAM_LP64_TIMERS_COOLDOWN, "LP64 timers");
#endif
struct Definition;
struct Building {
    Definition *type;
    char gap04[0x54-4];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_84_0[68];
#endif
    int busy;
    char gap58[0x68-0x58];
    int current;
    char gap6c[0x10c-0x6c];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_1[88];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_3[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_268_4[8];
#endif
    int dirty;
    char gap110[0x26c-0x110];


#ifdef DR_PORT_LP64
    // Aligns choice/value (i386 +0x26c/+0x270) to LP64 1128/1132, right after
    // 512-byte MapgridBuildingLinks (616..1127) and right before upgradePaid (1136).
    unsigned char _dr_lp64_align_620_2[1128 - (464 + (0x26c - 0x110))];
#endif
    int choice, value;
};
struct Definition {
#ifdef DR_PORT_LP64
    char gap00[440];             // arm64: maxHealth at 440
    int expected;
    char gap17c[488 - 444];
    unsigned short value;        // arm64: 488
    char gap1aa[632 - 490];
    unsigned short kind;         // arm64: prereqId at 632
    char gap23a[700 - 634];
    unsigned char flags;         // arm64: flags at 700
    char gap27d[752 - 701];
    int *details;                // arm64: upgradeType at 752
#else
    char gap00[0x178];
    int expected;
    char gap17c[0x1a8-0x17c];
    unsigned short value;
    char gap1aa[0x238-0x1aa];
    unsigned short kind;
    char gap23a[0x27c-0x23a];
    unsigned char flags;
    char gap27d[0x2a0-0x27d];
    int *details;
#endif
};
struct BuildTeamIterator { unsigned storage[16]; };
extern "C" {
extern int g_gridBuildingTypeCount, g_gameTick;
void Game_Assert(int, const char *, const char *);
void BuildTeamIterator_Start(BuildTeamIterator *, int, int);
Building *BuildTeamIterator_Next(BuildTeamIterator *);
void AiBuild_UpdatePowerToggle(BuildState *);
void Aibuild_UpdateResourceCount(BuildState *);
void provisional_sub_4e0a0(BuildState *);
void Aibuild_QueueAccountRequests(BuildState *, int);
void sub_4bb10(BuildState *);
void AIBuild_AddBuildQueueEntry(BuildState *, int, int, int, int, int, int);
void *Aibuild_EvaluatePlan(BuildState *, int, int, int *, int *, int *);
int Building_CheckUpgradeStatus(Building *);
void Build_StartUpgrade(Building *);
void sub_4db40(BuildState *);
Definition *Prereq_GetUnitType(void *);
int Build_StartUnitProduction(Building *, Definition *);
void sub_4ec40(BuildState *, int);
extern const char text_1d7e90[];
extern const char text_1d7e9c[];
extern const char text_1d8070[];
extern const char text_1d8080[];
extern const char text_1d8480[];
extern const char text_1d848c[];
extern const char text_1d8590[];
extern const char text_1d859c[];
extern const char text_1d85c0[];
extern const char text_1d8628[];
extern const char text_1d864c[];
extern const char text_1d8674[];
extern const char text_1d8698[];
extern const char text_1d86c0[];
extern const char text_1d86e4[];
extern const char text_1d874c[];
}
#define CHECK(test, line, file, condition) \
    do { if (!(test)) Game_Assert(line, text_##file, text_##condition); } while (0)

static inline int sumCredits(BuildState *state) {
    int sum = 0;
    int *credit = state->credit + 1;
    for (int n = 31; n; --n) sum += *credit++;
    return sum;
}

extern "C" void provisional_sub_4e360(BuildState *state) {
    CHECK(state, 4303, 1d859c, 1d8590);
    AiBuild_UpdatePowerToggle(state);
    CHECK(g_teamData[state->team].funds - state->prespent == state->credit[0],
          4314, 1d8628, 1d85c0);
    if (state->budgeted) {
        CHECK(state->credit[0] == sumCredits(state), 4321, 1d8674, 1d864c);
    }
    for (int i = 0; i < g_gridBuildingTypeCount; ++i)
        if (state->timers[i].value) --state->timers[i].value;
    if (!state->enabled) return;
    if (g_gameTick % 9 == state->team) {
        CHECK(state, 3993, 1d848c, 1d8480);
        if (state->options && state->options[0x98/4]) {
            BuildTeamIterator scan;
            BuildTeamIterator_Start(&scan, state->team, 0);
            Building *b;
            while ((b = BuildTeamIterator_Next(&scan)) != 0)
                if (b->type->expected != b->current) b->dirty = 1;
        }
        Aibuild_UpdateResourceCount(state);
        provisional_sub_4e0a0(state);
        if (state->enabled) {
            state->claimed = 0;
            Aibuild_QueueAccountRequests(state, 0);
            if (!state->claimed) {
                sub_4bb10(state);
                CHECK(state, 2113, 1d7e9c, 1d7e90);
                if (state->options && state->options[0xac/4] && state->request)
                    AIBuild_AddBuildQueueEntry(state, state->options[0xac/4], 0, state->request, 0, 0, 0);
                int n = 31;
                int id = state->cursor;
                while (n) {
                    --n;
                    Aibuild_QueueAccountRequests(state, id);
                    if (++id == 32) id = 1;
                }
                if (++state->cursor == 32) state->cursor = 1;
            }
            state->pending = 0;
        }
        {
            BuildTeamIterator scan;
            int scratch, choice;
            Building *b;
            BuildTeamIterator_Start(&scan, state->team, 0);
            while ((b = BuildTeamIterator_Next(&scan)) != 0) {
                if (!Building_CheckUpgradeStatus(b) && Aibuild_EvaluatePlan(state, b->type->kind, 1, &choice, &scratch, &scratch)) {
                    b->choice = choice;
#ifdef DR_PORT_LP64
                    b->value = b->type->details[388/4];
#else
                    b->value = b->type->details[0x148/4];
#endif
                    Build_StartUpgrade(b);
                }
            }
            sub_4db40(state);
            BuildTeamIterator_Start(&scan, state->team, 0);
            while ((b = BuildTeamIterator_Next(&scan)) != 0) {
                if ((b->type->flags & 0x40) && !b->busy) {
                    void *item = Aibuild_EvaluatePlan(state, b->type->kind, 0, &choice, &scratch, &scratch);
                    if (item) {
                        Definition *type = Prereq_GetUnitType(item);
                        CHECK(type, 2617, 1d8080, 1d8070);
                        b->choice = choice;
#ifdef DR_PORT_LP64
                        b->value = *reinterpret_cast<unsigned short *>(reinterpret_cast<char *>(type) + 440);
#else
                        b->value = type->value;
#endif
                        Build_StartUnitProduction(b, type);
                    }
                }
            }
        }
        int extra = 0;
        if (state->budgeted) {
            for (int j = 1; j < 32; ++j) {
                int cap = state->limit[j];
                if (cap) {
                    int surplus = state->credit[j] - cap;
                    if (surplus > 0) {
                        extra += surplus;
                        state->credit[j] = cap;
                    }
                }
            }
            if (extra) {
                float total = (float)extra;
                for (int k = 0; k < 31; ++k) {
                    float weighted = state->weight[k] * total;
                    int share = (int)(weighted / state->divisor);
                    extra -= share;
                    state->credit[k+1] += share;
                }
                if (extra) sub_4ec40(state, extra);
            }
        }
    }
    if (state->budgeted) {
        CHECK(state->credit[0] == sumCredits(state), 4379, 1d86c0, 1d8698);
    }
    CHECK(g_teamData[state->team].funds - state->prespent == state->credit[0],
          4383, 1d874c, 1d86e4);
}
