// GOG 2.1.0.46 DKREIGN.EXE, RVA [0x7d7f0, 0x7d8a7) (183 bytes).
// Source unit: Endcond.c (queue symbol: @Endcond_DestroyState@4).
// Destroys a single EndcondState entry (callback passed to GLL_Destroy from
// Endcond_Shutdown at 0x7d480 and state-table teardown helpers): destroys its
// nine sub-lists via GLL_Destroy, frees its optional +0x48 buffer if non-null,
// and frees the state struct itself via Game_FreeSlot.

#include "genllist_types.h"

struct EndcondState {
    GenList *conditions;           // +0x00
    GenList *ownedItems;           // +0x04
    GenList *transitions;          // +0x08
    GenList *actions;              // +0x0c
    GenList *messages;             // +0x10
    GenList *unownedRefs;          // +0x14
    GenList *goals;                // +0x18
    GenList *events;               // +0x1c
    GenList *extraOwnedItems;      // +0x20
    unsigned char stateData[0x24]; // +0x24..+0x47
    void *description;             // +0x48
};

extern "C" {
void __fastcall Game_FreeSlot(void *slot);                                     // RVA 0x262e0
void __fastcall GLL_Destroy(GenList *gll, void (__fastcall *destroy)(void *)); // RVA 0x6a2a0

void __fastcall Endcond_DestroyCondition(void *item);   // RVA 0x7d660
void __fastcall Endcond_FreeActionItem(void *item);     // RVA 0x7d740
void __fastcall Endcond_FreeMessageItem(void *item);    // RVA 0x7d760
void __fastcall Endcond_NoopDestroyItem(void *item);    // RVA 0x7d780
void __fastcall Endcond_FreeGoalItem(void *item);       // RVA 0x7d790
void __fastcall Endcond_FreeEventItem(void *item);      // RVA 0x7d7b0
void __fastcall Endcond_FreeTransitionItem(void *item); // RVA 0x7d7d0

void __fastcall Endcond_DestroyState(EndcondState *state)
{
    if (state->conditions) {
        GLL_Destroy(state->conditions, Endcond_DestroyCondition);
    }
    GLL_Destroy(state->actions, Endcond_FreeActionItem);
    GLL_Destroy(state->messages, Endcond_FreeMessageItem);
    GLL_Destroy(state->unownedRefs, Endcond_NoopDestroyItem);
    GLL_Destroy(state->goals, Endcond_FreeGoalItem);
    GLL_Destroy(state->ownedItems, (void (__fastcall *)(void *))-1);
    GLL_Destroy(state->extraOwnedItems, (void (__fastcall *)(void *))-1);
    GLL_Destroy(state->events, Endcond_FreeEventItem);
    GLL_Destroy(state->transitions, Endcond_FreeTransitionItem);

    if (state->description) {
        Game_FreeSlot(&state->description);
    }
    Game_FreeSlot(&state);
}
}
