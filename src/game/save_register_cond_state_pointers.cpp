#include "genllist_types.h"
#include "save.h"

// Retail RVA 0x815e0 (150 bytes), formerly @provisional_815e0@4.
// Registers all pointer fields of a CONDSTATE record (save-type 0x43, 80 bytes).

struct CondState {
    GenList *conditions;             // +0x00 (0x44 CONDITIONGLLHEADER)
    GenList *adjustRegionPri;        // +0x04 (0x47 REGIONADJUSTGLLHEADER)
    GenList *flags;                  // +0x08 (0x97 SETFLAGGLLHEADER)
    GenList *haveSpecial;            // +0x0c (0x94 HAVESFGLLHEADER)
    GenList *triggerSpecialForces;   // +0x10 (0x4a TRIGSFGLLHEADER)
    GenList *releaseSpecialForces;   // +0x14 (0x4a TRIGSFGLLHEADER)
    GenList *giveSpecialForces;      // +0x18 (0x4d GIVESFGLLHEADER)
    GenList *bonusCredits;           // +0x1c (0x50 GIVEBONUSCREDITSGLLHEADER)
    GenList *triggerMessages;        // +0x20 (0x53 GAMEMSG_DATAGLLHEADER)
    char aipFile[13];                // +0x24
    void *aip;                       // +0x34 (0x56 AIP_struct)
    char messageFile[13];            // +0x38
    void *alliances;                 // +0x48 (0x57 ALLIANCESET)
    int stopMessages;                // +0x4c
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterCondStatePointers(CondState *state) {
    Save_RegisterPointer(&state->conditions, state->conditions, 0x44);
    Save_RegisterPointer(&state->adjustRegionPri, state->adjustRegionPri, 0x47);
    Save_RegisterPointer(&state->flags, state->flags, 0x97);
    Save_RegisterPointer(&state->haveSpecial, state->haveSpecial, 0x94);
    Save_RegisterPointer(&state->triggerSpecialForces, state->triggerSpecialForces, 0x4a);
    Save_RegisterPointer(&state->releaseSpecialForces, state->releaseSpecialForces, 0x4a);
    Save_RegisterPointer(&state->giveSpecialForces, state->giveSpecialForces, 0x4d);
    Save_RegisterPointer(&state->bonusCredits, state->bonusCredits, 0x50);
    Save_RegisterPointer(&state->triggerMessages, state->triggerMessages, 0x53);
    Save_RegisterPointer(&state->aip, state->aip, 0x56);
    Save_RegisterPointer(&state->alliances, state->alliances, 0x57);
}
