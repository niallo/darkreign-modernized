// Retail target: GOG 2.1.0.46 DKREIGN.EXE RVA 0x97410 (99 B).
// Queue provisional symbol: provisional_sub_97410.
// Semantic name: AiMatch_InitCandidateList.

extern "C" {
void *__fastcall SortedPointerList_Create(int capacity);
}

struct AiMatchGroupInfo {
    unsigned char reserved00[8];
    int groupCount;
};

struct AiMatchCandidateState {
    unsigned char reserved00[0x24];
    int slotCount;                  // +0x24
    unsigned char reserved28[0x98];
    int isInitialized;              // +0xc0
    unsigned char reservedC4[0x14];
    void *candidateList;            // +0xd8
    AiMatchGroupInfo *groupInfo;    // +0xdc
    int reservedE0;
    int selectedCount;              // +0xe4
};

extern "C" int __fastcall AiMatch_InitCandidateList(void *unusedContext, AiMatchCandidateState *state) {
    (void)unusedContext;
    if (state->isInitialized) {
        return 0;
    }

    int capacity = state->groupInfo->groupCount * state->slotCount;
    if (capacity == 0) {
        state->candidateList = 0;
        state->isInitialized = 1;
        return 1;
    }

    state->candidateList = SortedPointerList_Create(capacity);
    state->selectedCount = 0;
    state->isInitialized = 1;
    return 1;
}
