// GOG 2.1.0.46 DKREIGN.EXE RVA [0x557c0, 0x55882) (194 bytes).
// Semantic name Mp_Shutdown (previously provisional_sub_557c0): called by
// Tactics_ShutdownGame (RVA 0xe5b0) to release MP team start lists,
// pending MP unit-type slot strings, and pending MP definition-name strings.

#include "linklist.h"

extern "C" {
extern unsigned char teamsConfigured;
extern LinkList *startLists[6];
extern int mpPending;
extern void *mpSlots[200][6];
extern int mpNamesPending;
extern char *mpDefinitionNames[200][6];

void __fastcall List_Delete(LinkList *list);
void __fastcall Game_FreeSlot(void *slot);

void __fastcall Mp_Shutdown()
{
    int i, j;

    if (!teamsConfigured)
        return;

    for (i = 0; i < 6; ++i) {
        if (startLists[i]) {
            for (j = 0; j < startLists[i]->count; ++j) {
                void *entry = List_At(startLists[i], j);
                Game_FreeSlot(&entry);
            }
            List_Delete(startLists[i]);
            startLists[i] = 0;
        }
    }

    if (mpPending == 1) {
        for (i = 0; i < 200; ++i) {
            for (j = 0; j < 6; ++j) {
                if (mpSlots[i][j])
                    Game_FreeSlot(&mpSlots[i][j]);
            }
        }
    }

    if (mpNamesPending == 1) {
        for (i = 0; i < 200; ++i) {
            for (j = 0; j < 6; ++j) {
                if (mpDefinitionNames[i][j])
                    Game_FreeSlot(&mpDefinitionNames[i][j]);
            }
        }
    }
}
}
