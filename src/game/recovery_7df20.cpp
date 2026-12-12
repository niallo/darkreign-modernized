/*
 * Recovery unit for GOG 2.1.0.46 DKREIGN.EXE RVA 0x7df20 (71 bytes).
 * Queue symbol: provisional_sub_7df20
 * Semantic name: Endcond_UpdateCounter
 */

extern "C" {

struct EndcondCounterTable {
    int header[6];
    int counts[1];
};

struct EndcondCounterState {
    int reserved00;
    int reserved04;
    int reserved08;
    EndcondCounterTable *table;
    int threshold;
    int flags;
    int accumulated;
};

int __fastcall Endcond_UpdateCounter(int slotIndex, EndcondCounterState *state)
{
    int *slot = &state->table->counts[slotIndex];
    int value = *slot;

    if (value != 0) {
        if ((state->flags & 2) != 0) {
            state->accumulated += value;
        } else {
            state->accumulated++;
        }
        *slot = 0;
    } else {
        if ((state->flags & 1) == 0) {
            state->accumulated = 0;
        }
    }

    return state->accumulated >= state->threshold;
}

}
