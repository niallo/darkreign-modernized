#include "aibuild_team_lp64.h"
#include "unit_type.h"
#include "unitinit.h"
#include <stddef.h>

struct BuildOptions {
#ifdef DR_PORT_LP64
    char unknown[0xac];
    int provisionalPrereq;
    char unknowna0[4176 - 0xb0];
    float desired[200];
#else
    char unknown[0x9c];
    int provisionalPrereq;
    char unknowna0[0x1040 - 0xa0];
    float desired[200];
#endif
};

struct BuildRequest {
    int amount;
    int prereq;
    int field08;
    int field0c;
    void *field10;
    int field14;
};

struct BuildState {
#ifdef DR_PORT_LP64
    int team;
    char unknown04[136 - 4];
    BuildOptions *options;
    char unknown4c[AITEAM_LP64_PROVISIONAL_AMOUNT - 144];
    int provisionalAmount;
    int unknown2f0;
    int count;
    int unknown2f8;
    BuildRequest requests[40];
#else
    int team;
    char unknown04[0x48 - 4];
    BuildOptions *options;
    char unknown4c[0x2ec - 0x4c];
    int provisionalAmount;
    int unknown2f0;
    int count;
    int unknown2f8;
    BuildRequest requests[40];
#endif
};
#ifdef DR_PORT_LP64
static_assert(offsetof(BuildState, provisionalAmount) == AITEAM_LP64_PROVISIONAL_AMOUNT, "LP64 provisionalAmount");
static_assert(offsetof(BuildState, count) == AITEAM_LP64_REQUEST_COUNT, "LP64 count");
static_assert(offsetof(BuildState, requests) == AITEAM_LP64_REQUESTS, "LP64 requests");
#endif

struct BuildingDefinition {
#ifdef DR_PORT_LP64
    char unknown[632];
    unsigned short prereq;
    char unknown23a[744 - 634];
    BuildingDefinition *related;
#else
    char unknown[0x238];
    unsigned short prereq;
    char unknown23a[0x29c - 0x23a];
    BuildingDefinition *related;
#endif
};

extern "C" {
extern int *g_aibuildConstructionCounts[];
extern const char teamCondition[], teamFile[], prereqCondition[], prereqFile[];
void Game_Assert(int, const char *, const char *);
int Prereq_GetSlotValue(unsigned short, unsigned char);
unsigned char Prereq_CanBuild(unsigned short, unsigned char);
unsigned char Prereq_IsBuilding(unsigned short);
BuildingDefinition *Prereq_GetBuildingType(unsigned short);
}

static inline int countForTeam(unsigned short id, int team) {
    return g_aibuildConstructionCounts[team][id] + Prereq_GetSlotValue(id, team);
}

extern "C" void sub_4bb10(BuildState *state) {
    if (!state)
        Game_Assert(2059, teamFile, teamCondition);
    if (!state->options)
        return;
    for (int i = 0; i < 200; ++i) {
        int desired = int(state->options->desired[i] + 0.5);
        if (desired <= 0)
            continue;
        UnitType *type = Units_GetUnitType(i);
        if (!type)
            continue;
        int id = type->prereqId;
        if (!id)
            Game_Assert(2075, prereqFile, prereqCondition);
        int total = countForTeam(id, state->team);
        if (total >= desired)
            continue;
        if (!Prereq_CanBuild(id, state->team)) {
            int team = state->team;
            if (!Prereq_IsBuilding(id))
                continue;
            BuildingDefinition *building = Prereq_GetBuildingType(id);
            if (!building->related)
                continue;
            int related = Prereq_GetSlotValue(building->related->prereq, team);
            if (Prereq_GetSlotValue(building->prereq, team) >= related)
                continue;
        }
        int index = state->count;
        if (index == 40)
            continue;
        state->requests[index].prereq = id;
        state->requests[index].field08 = 0;
        state->requests[index].amount = desired - total;
        state->requests[index].field0c = 0;
        state->requests[index].field10 = 0;
        state->requests[index].field14 = 0;
        ++state->count;
    }
}

// GOG 2.1.0.46 DKREIGN.EXE decoded RVA 0x4bc90.
// Address identity and field views are provisional; original name is unknown.
// No semantic return is inferred from the incidental optimized EAX value.
extern "C" {
extern const char text_1d7e90[], text_1d7e9c[];
void provisional_Aibuild_c_routine_at_0x4bc90(BuildState *state) {
    if (!state)
        Game_Assert(2113, text_1d7e9c, text_1d7e90);
    if (!state->options)
        return;
    int amount;
    int prereq;
    prereq = state->options->provisionalPrereq;
    if (!prereq)
        return;
    amount = state->provisionalAmount;
    if (!amount)
        return;
    int index = state->count;
    if (index == 40)
        return;
    state->requests[index].prereq = prereq;
    state->requests[index].field08 = 0;
    state->requests[index].amount = amount;
    state->requests[index].field0c = 0;
    state->requests[index].field10 = 0;
    state->requests[index].field14 = 0;
    ++state->count;
}
}
