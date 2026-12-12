// Independent recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// RVA [0x794c0, 0x79969) (1193 bytes), source unit Ai_team.c.
// Names and aggregate layouts are provisional except where shared headers or
// retail assertions establish them.
#include "retail_strings.h"
#include "team_data.h"

struct AiGridCell {
    char unknown00[0xc];
    int product;
    char unknown10[8];
    int amount;
    char unknown1c[0x14];
    float score;
    char unknown34[0x38];
    int state;
    unsigned char flags;
};

struct AiProfile {
    int multiplier;
    char unknown04[0x80];
    int interval;
    unsigned lastTick;
};

struct AiTeamView {
    int number;
    int active;
#ifdef DR_PORT_LP64
    char unknown08[16];
    int pending;
    char unknown14[136 - 28];
    AiProfile *profile;
    char unknown4c[200 - 144];
    int maximum;
    char unknown74[208 - 204];
    int rows;
    int cols;
    AiGridCell ***grid;
    char unknown90[3940 - 224];
    int flagA4;           // LP64: 3940 (matches ai_squad_plan_reset_state.cpp)
    int flagA8;           // LP64: 3944
    int flagAC;           // LP64: 3948
    int flagB0;           // LP64: 3952
    char unknownb4[3992 - 3956];
    int flagCC;           // LP64: 3992
#else
    char unknown08[8];
    int pending;
    char unknown14[0x34];
    AiProfile *profile;
    char unknown4c[0x24];
    int maximum;
    char unknown74[0x10];
    int rows;
    int cols;
    AiGridCell ***grid;
    char unknown90[0x14];
    int flagA4;
    int flagA8;
    int flagAC;
    int flagB0;
    char unknownb4[0x18];
    int flagCC;
#endif
};

struct AiContextView {
    AiTeamView *teams[9];
    int rows;
    int cols;
};

struct BuildIterator {
    unsigned storage[16];
};

extern "C" {
void __fastcall Game_Assert(int, const char *, const char *);
void __cdecl Game_Report(int, const char *, ...);
void __fastcall BuildTeamIterator_Start(BuildIterator *, int, int);
void * __fastcall BuildTeamIterator_Next(BuildIterator *);

extern unsigned g_gameTick;
extern AiContextView *creditTeams;
extern const char *g_reportFile;
extern int g_reportLine;

void __fastcall AiTeam_ClearStrategicGrid(void *);
void __fastcall provisional_sub_78090(void *, void *);
void __fastcall provisional_sub_78210(void *, void *, void *, int *, int *);
void __fastcall AiTeam_DiffuseStrategicGrid(void *);
void __fastcall AiTeam_UpdateDangerAndBaseDistance(void *);
void __fastcall AiTeam_UpdateCoverageDistance(void *);
void * __fastcall provisional_Aibuild_c_routine_at_0x4b3a0(int, int);
void __fastcall AiTeam_UpdateResourceRating(void *, void *, void *);
void __fastcall AiSquadPlan_Cleanup(void *);
void __fastcall AiSquadPlan_ResetState(void *);
void __fastcall AiTeam_GroupUnassignedUnitsIntoSquads(void *, void *);
void __fastcall AiSquadPlan_Update(void *, void *);
void __fastcall Squad_MoveAllToPartner(void *, void *);
void __fastcall Ai_RecallNeighborSquads(void *, void *);

extern const char data_1e9210[];
extern const char data_1e91e4[];
extern const char data_1e9240[];
extern const char data_1e9234[];
extern const char data_1e9274[];
extern const char data_1e9264[];
extern const char data_1e9150[];
extern const char data_1e9174[];
extern const char data_1e919c[];
extern const char data_1e91c0[];
extern const char data_1ea070[];
extern const char data_1ea044[];
}

static inline int AiTeam_GetRows(AiTeamView *the_team) { return the_team->rows; }
static inline int AiTeam_GetCols(AiTeamView *the_team) { return the_team->cols; }

static inline void AiTeam_InitializeGrid(AiContextView *context, AiTeamView *the_team) {
    if (the_team->active) {
        AiTeam_ClearStrategicGrid(the_team);
        provisional_sub_78090(the_team, context);
        {
            int count;
            int maximum;
            maximum = 0;
            count = 0;
            BuildIterator iterator;
            BuildTeamIterator_Start(&iterator, 0, 7);
            void *building;
            while ((building = BuildTeamIterator_Next(&iterator)) != 0)
                provisional_sub_78210(context, building, the_team, &count, &maximum);
        }
        for (int i = 0; i < AiTeam_GetRows(the_team); ++i) {
            for (int j = 0; j < AiTeam_GetCols(the_team); ++j) {
                AiGridCell *entry = the_team->grid[i][j];
                entry->product = entry->amount * the_team->profile->multiplier;
                if (the_team->maximum < entry->product)
                    the_team->maximum = entry->product;
            }
        }
        AiTeam_DiffuseStrategicGrid(the_team);
        AiTeam_UpdateDangerAndBaseDistance(the_team);
        AiTeam_UpdateCoverageDistance(the_team);
    }
    the_team->flagAC = 1;
}

extern "C" void __fastcall AiTeam_Update(AiContextView *context, int team) {
    if (team < 0 || team >= 8)
        DR_ASSERT_AT(1666, data_1e9210, data_1e91e4, "(team >= 0) && (team < TEAM_MAXPLAYERTEAMS)");
    AiTeamView *the_team = context->teams[team];
    if (!the_team)
        DR_ASSERT_AT(1671, data_1e9240, data_1e9234, "the_team");
    if (!the_team->profile)
        DR_ASSERT_AT(1672, data_1e9274, data_1e9264, "the_team->AIP");
    if (g_gameTick % 9 != (unsigned)team) return;
    if ((int)(g_gameTick - the_team->profile->lastTick) < the_team->profile->interval) return;
    if (!the_team->flagAC) {
        AiTeam_InitializeGrid(context, the_team);
        return;
    }
    if (!the_team->flagB0) {
        g_reportFile = DR_STR(data_1e9150, "D:\\Dev\\Projects\\DarkReign\\Ai_team.c");
        g_reportLine = 1608;
        Game_Report(0x100, DR_STR(data_1e9174, "AI_Team::Update_Resources    Begins\n"));
        int j;
        int i;
        for (i = 0; i < 2; ++i) {
            j = 0;
            void *item = provisional_Aibuild_c_routine_at_0x4b3a0(i, j);
            while (item) {
                AiTeam_UpdateResourceRating(context, the_team, item);
                ++j;
                item = provisional_Aibuild_c_routine_at_0x4b3a0(i, j);
            }
        }
        the_team->flagB0 = 1;
        g_reportFile = DR_STR(data_1e919c, "D:\\Dev\\Projects\\DarkReign\\Ai_team.c");
        g_reportLine = 1639;
        Game_Report(0x100, DR_STR(data_1e91c0, "AI_Team::Update_Resources    Ends\n"));
    }
    if (!the_team->pending) {
        the_team->profile->lastTick = g_gameTick;
        AiSquadPlan_Cleanup(the_team);
        AiSquadPlan_ResetState(the_team);
        return;
    }
    if (!the_team->flagA4) {
        AiTeam_GroupUnassignedUnitsIntoSquads(context, the_team);
        the_team->flagA4 = 1;
        return;
    }
    if (!the_team->flagAC) {
        AiTeam_InitializeGrid(context, the_team);
        return;
    }
    if (!the_team->flagA8) {
        AiSquadPlan_Update(context, the_team);
        return;
    }
    if (!the_team->flagCC) {
        Squad_MoveAllToPartner(context, the_team);
        the_team->flagCC = 1;
        return;
    }
    the_team->profile->lastTick = g_gameTick;
    AiSquadPlan_ResetState(the_team);
    for (int row = 0; row < creditTeams->rows; ++row) {
        for (int col = 0; col < creditTeams->cols; ++col) {
            int team_id = the_team->number;
            if (g_teamData[team_id].type == 2) {
                if (team_id < 0 || team_id >= 9)
                    DR_ASSERT_AT(2976, data_1ea070, data_1ea044, "(team_id >= 0) && (team_id < TEAM_MAXTEAMS)");
                AiTeamView *other = creditTeams->teams[team_id];
                AiGridCell *entry = other->grid[row][col];
                if (entry->state == 1 && entry->flags &&
                    entry->amount <= 0 && entry->score <= 1e-05) {
                    Ai_RecallNeighborSquads(other, entry);
                    entry->state = 0;
                }
            }
        }
    }
}
