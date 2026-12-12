struct AiCreditTeam {
    char unknown00[0xf8];
    int credit[32];
    int weight[32];
};

extern "C" {
extern const char minimumNode[];
extern const char retail_source_path_001d895c[];
void Game_Assert(int, const char *, const char *);
}

extern "C" void sub_4ec40(AiCreditTeam *team, int credits) {
    // Retail VC4.2 leaves minNode and minimum uninitialized across the loop;
    // under the pinned vc42-squad profile, both share the credits spill slot
    // before the first eligible weighted node is seen.
    int minNode;
    int minimum;
    int found = 0;
    int i;
    for (i = 1; i < 32; ++i) {
        int value = team->credit[i];
        if (team->weight[i] && (!found || value < minimum)) {
            minNode = i;
            minimum = value;
            found = 1;
        }
    }
    if (!minNode)
        Game_Assert(4754, retail_source_path_001d895c, minimumNode);
    team->credit[minNode] += credits;
}
