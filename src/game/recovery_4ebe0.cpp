/*
 * Retail RVA 0x4ebe0 (size 86 bytes), queue symbol: provisional_sub_4ebe0.
 * Distributes an integer budget amount across 31 weighted slots in proportion
 * to weights[i] / totalWeight, returning the unallocated remainder.
 */

struct AIBuildBudgetPlan {
    unsigned char pad0[0xfc];
    int allocated[32];
    int weights[31];
    float totalWeight;
};

extern "C" {
int __fastcall AIBuild_DistributeBudget(AIBuildBudgetPlan *plan, int amount) {
    int remaining = amount;
    float amountF = (float)amount;
    for (int i = 0; i < 31; i++) {
        int share = (int)((float)plan->weights[i] * amountF / plan->totalWeight);
        remaining -= share;
        plan->allocated[i] += share;
    }
    return remaining;
}
}
