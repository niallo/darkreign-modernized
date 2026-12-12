#include "dr_types.h"
// Independently recovered from GOG 2.1.0.46 DKREIGN.EXE, RVA 0x855a0..0x8585f (703 B).
// Provisional name: Retail routine at 0x855a0 (provisional_sub_855a0).
// Registers a CONDSTATE record (tag 0x43, 80 B) and all owned sub-lists/payloads
// for savegame serialization.
#include "genllist_types.h"
#include "save.h"

struct RegionAdjust {
    void *region;
    int values[4];
};

struct CondState {
    GenList *conditions;             // +0x00
    GenList *adjustRegionPri;        // +0x04
    GenList *flags;                  // +0x08
    GenList *haveSpecial;            // +0x0c
    GenList *triggerSpecialForces;   // +0x10
    GenList *releaseSpecialForces;   // +0x14
    GenList *giveSpecialForces;      // +0x18
    GenList *bonusCredits;           // +0x1c
    GenList *triggerMessages;        // +0x20
    char aipFile[13];                // +0x24
    int aipAuxiliary;                // +0x34
    char messageFile[13];            // +0x38
    int *alliances;                  // +0x48
    int stopMessages;                // +0x4c
};

extern "C" {
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

// Existing bound pointer-registration helpers from Save.c dispatch table:
void __fastcall Save_RegisterCondStatePointers(CondState *state);      // 0x815e0: CONDSTATE
void __fastcall Save_RegisterRegionAdjustGllHeader(GenList *list);         // 0x81760: REGIONADJUSTGLLHEADER
void __fastcall Save_RegisterRegionAdjustGllNode(GenListNode *node);     // 0x81790: REGIONADJUSTGLLNODE
void __fastcall Save_RegisterGenListHeader(GenList *list);         // 0x817d0: SETFLAGGLLHEADER
void __fastcall Save_RegisterTrigSfListHeader(GenList *list);         // 0x818e0: TRIGSFGLLHEADER
void __fastcall Save_RegisterReleaseSfListHeader(GenList *list);         // 0x81940: RELEASESFGLLHEADER
void __fastcall Save_RegisterGiveSfListHeader(GenList *list);         // 0x81990: GIVESFGLLHEADER
void __fastcall Save_RegisterGiveBonusCreditsGllHeader(GenList *list);         // 0x819f0: GIVEBONUSCREDITSGLLHEADER
void __fastcall Save_RegisterGiveBonusCreditsGllNode(GenListNode *node);     // 0x81a20: GIVEBONUSCREDITSGLLNODE
void __fastcall Save_RegisterGameMsgDataGllHeader(GenList *list);         // 0x81a50: GAMEMSG_DATAGLLHEADER
void __fastcall Save_RegisterGameMsgDataListNode(GenListNode *node);     // 0x81a80: GAMEMSG_DATAGLLNODE

// Unbound callees (pending binding review):
void __fastcall Save_RegisterConditionList(GenList *conditions);              // 0x85060
void __fastcall Save_RegisterHaveSpecialForcesList(GenList *haveSpecial);     // 0x85230
}

extern "C" void __fastcall Save_RegisterCondState(CondState *state) {
    GenList *list;
    GenListNode *node;

    Save_RegisterCondStatePointers(state);
    Save_RegisterBlock(0, state, 0x43, 0x50);

    if (state->conditions) {
        Save_RegisterConditionList(state->conditions);
    }

    list = state->adjustRegionPri;
    if (list) {
        Save_RegisterRegionAdjustGllHeader(list);
        Save_RegisterBlock(0, list, 0x47, 0x14);
        for (node = list->head; node; node = node->next) {
            RegionAdjust *adjust;
            Save_RegisterRegionAdjustGllNode(node);
            Save_RegisterBlock(0, node, 0x48, 0x0c);
            adjust = (RegionAdjust *)(dr_iptr)node->data;
            Save_RegisterPointer(&adjust->region, adjust->region, 0x5a);
            Save_RegisterBlock(0, adjust, 0x49, 0x14);
        }
    }

    list = state->flags;
    if (list) {
        Save_RegisterGenListHeader(list);
        Save_RegisterBlock(0, list, 0x97, 0x14);
        for (node = list->head; node; node = node->next) {
            Save_RegisterPointer(&node->next, node->next, 0x98);
            Save_RegisterPointer(&node->prev, node->prev, 0x98);
            Save_RegisterPointer(&node->data, (void *)(dr_iptr)node->data, 0x99);
            Save_RegisterBlock(0, node, 0x98, 0x0c);
            Save_RegisterBlock(0, (void *)(dr_iptr)node->data, 0x99, 0x08);
        }
    }

    if (state->haveSpecial) {
        Save_RegisterHaveSpecialForcesList(state->haveSpecial);
    }

    list = state->triggerSpecialForces;
    if (list) {
        Save_RegisterTrigSfListHeader(list);
        Save_RegisterBlock(0, list, 0x4a, 0x14);
        for (node = list->head; node; node = node->next) {
            Save_RegisterPointer(&node->next, node->next, 0x4b);
            Save_RegisterPointer(&node->prev, node->prev, 0x4b);
            Save_RegisterPointer(&node->data, (void *)(dr_iptr)node->data, 0x4c);
            Save_RegisterBlock(0, node, 0x4b, 0x0c);
            Save_RegisterBlock(0, (void *)(dr_iptr)node->data, 0x4c, 0x08);
        }
    }

    list = state->releaseSpecialForces;
    if (list) {
        Save_RegisterReleaseSfListHeader(list);
        Save_RegisterBlock(0, list, 0x69, 0x14);
        for (node = list->head; node; node = node->next) {
            Save_RegisterPointer(&node->next, node->next, 0x6a);
            Save_RegisterPointer(&node->prev, node->prev, 0x6a);
            Save_RegisterBlock(0, node, 0x6a, 0x0c);
        }
    }

    list = state->giveSpecialForces;
    if (list) {
        Save_RegisterGiveSfListHeader(list);
        Save_RegisterBlock(0, list, 0x4d, 0x14);
        for (node = list->head; node; node = node->next) {
            Save_RegisterPointer(&node->next, node->next, 0x4e);
            Save_RegisterPointer(&node->prev, node->prev, 0x4e);
            Save_RegisterPointer(&node->data, (void *)(dr_iptr)node->data, 0x4f);
            Save_RegisterBlock(0, node, 0x4e, 0x0c);
            Save_RegisterBlock(0, (void *)(dr_iptr)node->data, 0x4f, 0x08);
        }
    }

    list = state->bonusCredits;
    if (list) {
        Save_RegisterGiveBonusCreditsGllHeader(list);
        Save_RegisterBlock(0, list, 0x50, 0x14);
        for (node = list->head; node; node = node->next) {
            Save_RegisterGiveBonusCreditsGllNode(node);
            Save_RegisterBlock(0, node, 0x51, 0x0c);
            Save_RegisterBlock(0, (void *)(dr_iptr)node->data, 0x52, 0x08);
        }
    }

    list = state->triggerMessages;
    if (list) {
        Save_RegisterGameMsgDataGllHeader(list);
        Save_RegisterBlock(0, list, 0x53, 0x14);
        for (node = list->head; node; node = node->next) {
            Save_RegisterGameMsgDataListNode(node);
            Save_RegisterBlock(0, node, 0x54, 0x0c);
            Save_RegisterBlock(0, (void *)(dr_iptr)node->data, 0x55, 0x40);
        }
    }

    if (state->alliances) {
        Save_RegisterBlock(0, state->alliances, 0x57, 0x20);
    }
}
