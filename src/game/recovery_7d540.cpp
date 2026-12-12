/*
 * Recovery unit for retail RVA 0x7d540 (21 bytes, [0x7d540, 0x7d555)).
 * Legacy queue symbol: @sub_7d540@4 -> semantic name @StreamState_Reset@4
 * LP64 override: EndcondTable::states is a pointer (8 bytes on LP64).
 */

struct StreamState {
    void *states;
    int active;
    int offset;
};

extern "C" {
void __fastcall StreamState_Reset(StreamState *state);
}

void __fastcall StreamState_Reset(StreamState *state) {
    state->active = 1;
    state->offset = 0;
    state->states = 0;
}
