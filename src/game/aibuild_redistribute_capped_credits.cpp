#include "retail_strings.h"

// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0x4ecc0 (258 B,
// [0x4ecc0, 0x4edc2)), source file D:\Dev\Projects\DarkReign\Aibuild.c.
// Queue provisional symbol: provisional_sub_4ecc0.

struct AiCreditTeam {
    char unknown00[0xf8];
    int credit[32];
    int weight[32];
    float totalWeight;
    int cap[32];
    int distributed;
};

extern "C" {
extern const char minimumNode[];
extern const char retail_source_path_001d895c[];
void Game_Assert(int, const char *, const char *);
}

static inline void distributeRemaining(AiCreditTeam *team, int remaining) {
    float pool = (float)remaining;
    int i;
    for (i = 1; i < 32; ++i) {
        float share = (float)team->weight[i] * pool;
        int amount = int(share / team->totalWeight);
        team->credit[i] += amount;
        remaining -= amount;
    }
    if (!remaining)
        return;

    // VC4.2 reuses the completed distribution loop counter (zero) for minNode.
    // The no-eligible-node assertion path depends on that pinned build.
    int minNode;
    int minimum;
    int found = 0;
    for (i = 1; i < 32; ++i) {
        int value = team->credit[i];
        if (team->weight[i] && (!found || minimum > value)) {
            minimum = value;
            found = 1;
            minNode = i;
        }
    }
    if (!minNode)
        DR_ASSERT_AT(4754, retail_source_path_001d895c, minimumNode, "min_node");
    team->credit[minNode] += remaining;
}

extern "C" void Aibuild_RedistributeCappedCredits(AiCreditTeam *team) {
    int remaining = 0;
    if (!team->distributed)
        return;

    int i;
    for (i = 1; i < 32; ++i) {
        int cap = team->cap[i];
        if (cap) {
            int excess = team->credit[i] - cap;
            if (excess > 0) {
                remaining += excess;
                team->credit[i] = cap;
            }
        }
    }
    if (!remaining)
        return;

    distributeRemaining(team, remaining);
}
