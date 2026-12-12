struct AiCreditTeam {
    char unknown00[0xf8];
    int credit[32];
    int weight[32];
    float totalWeight;
    char unknown1fc[0x27c - 0x1fc];
    int distributed;
};

extern "C" {
extern AiCreditTeam **creditTeams;
extern const char positiveCredits[], availableCredits[], nonzeroDenominator[];
extern const char retail_source_path_001d8874[], retail_source_path_001d88c0[],
                  retail_source_path_001d88f8[];
void Game_Assert(int, const char *, const char *);
}

static inline int clamp(int limit, int value) {
    if (limit >= value)
        return value;
    return limit;
}

extern "C" void sub_4e9a0(int teamIndex, int credits) {
    AiCreditTeam *team = creditTeams[teamIndex];
    if (!credits)
        return;
    if (credits <= 0)
        Game_Assert(4507, retail_source_path_001d8874, positiveCredits);
    if (credits > team->credit[0])
        Game_Assert(4508, retail_source_path_001d88c0, availableCredits);
    if (!team->distributed) {
        team->credit[0] -= credits;
        return;
    }
    int i;
    while (credits > 0) {
        int denominator = 0;
        for (i = 1; i < 32; ++i) {
            if (team->credit[i])
                denominator += team->weight[i];
        }
        float totalWeight = (float)denominator;
        if (!denominator)
            Game_Assert(4530, retail_source_path_001d88f8, nonzeroDenominator);
        float initialCredits = (float)credits;
        for (i = 1; i < 32 && credits > 0; ++i) {
            int amount = int((float)team->weight[i] / totalWeight * initialCredits);
            if (amount < 1)
                amount = 1;
            amount = clamp(team->credit[i], amount);
            amount = clamp(credits, amount);
            credits -= amount;
            team->credit[i] -= amount;
            team->credit[0] -= amount;
        }
    }
}

#include <string.h>

extern "C" {
extern const char nonnegativeCredits[], minimumNode[];
extern const char retail_source_path_001d892c[], retail_source_path_001d895c[];
}

extern "C" void provisional_sub_4e880(int teamIndex) {
    AiCreditTeam *team = creditTeams[teamIndex];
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

extern "C" void Aibuild_AddTeamCredits(int teamIndex, int credits) {
    AiCreditTeam *team = creditTeams[teamIndex];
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
        if (team->weight[i] && (!found || value < minimum)) {
            minimum = value;
            found = 1;
            minNode = i;
        }
    }
    if (!minNode)
        Game_Assert(4754, retail_source_path_001d895c, minimumNode);
    team->credit[minNode] += remaining;
}
