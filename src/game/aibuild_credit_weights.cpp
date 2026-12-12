#include <string.h>

struct AiCreditWeightsView {
    int teamIndex;
    char unknown04[0xf8 - 0x04];
    int credit[32];
    int weight[32];
    float totalWeight;
    int limit[32];
    int distributed;
};

extern "C" {
extern AiCreditWeightsView **creditTeams;
extern const char theTeam[], nonnegativeCredits[], minimumNode[];
extern const char retail_source_path_001d892c[], retail_source_path_001d895c[],
                  retail_source_path_001d898c[];
void Game_Assert(int, const char *, const char *);
}

// Retail inlines the team-credit redistribution also emitted at RVA 0x4e880.
static inline void RedistributeCredits(int teamIndex) {
    AiCreditWeightsView *team = creditTeams[teamIndex];
    int credits = team->credit[0];
    memset(team->credit, 0, sizeof(team->credit));
    team = creditTeams[teamIndex];

    if (credits < 0)
        Game_Assert(4674, retail_source_path_001d892c, nonnegativeCredits);
    if (!credits)
        return;
    team->credit[0] += credits;
    if (!team->distributed)
        return;

    int remaining = credits;
    int minimum;
    int found;
    int i;
    for (i = 1; i < 32; ++i) {
        float share = (float)team->weight[i] * (float)credits;
        int amount = int(share / team->totalWeight);
        team->credit[i] += amount;
        remaining -= amount;
    }
    if (!remaining)
        return;

    // VC4.2 reuses the completed distribution loop counter (zero) for minNode.
    // The no-eligible-node assertion path depends on that pinned build.
    int minNode;
    i = 1;
    found = 0;
    for (; i < 32; ++i) {
        int value = team->credit[i];
        if (team->weight[i] && (!found || minimum > value)) {
            minimum = value;
            found = 1;
            minNode = i;
        }
    }
    if (!minNode)
        Game_Assert(4754, retail_source_path_001d895c, minimumNode);
    team->credit[minNode] += remaining;
}

extern "C" void provisional_Aibuild_c_routine_at_0x4edd0(AiCreditWeightsView *the_team,
                                                          const int *weights,
                                                          const int *limits) {
    if (!the_team)
        Game_Assert(4834, retail_source_path_001d898c, theTeam);

    int i;
    for (i = 1; i < 32; ++i) {
        the_team->weight[i] = weights[i];
        the_team->limit[i] = limits[i];
    }

    int total = 0;
    for (i = 1; i < 32; ++i)
        total += the_team->weight[i];
    the_team->totalWeight = (float)total;
    if (total) {
        the_team->distributed = 1;
    } else {
        the_team->distributed = 0;
        memset(&the_team->credit[1], 0, 31 * sizeof(int));
    }

    RedistributeCredits(the_team->teamIndex);
}
