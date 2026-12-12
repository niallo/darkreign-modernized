// Clean-room recovery from GOG 2.1.0.46 decoded DKREIGN.EXE.
// Target span: RVA [0x8be30, 0x8be7c) (76 bytes).
// Queue symbol: @Save_RegisterSquadCllNodes@8.
// Caller: Save_RegisterAi (0x8c898) passes team->squadSecondary.head and 1.
// Walks a SQUADCLLNODE (tag 0x7b, 12-byte ListCell) linked list, registering
// each node's pointer slots and memory block, and when includeBodies is
// non-zero, also registering each node's Squad body (tag 0x29, 0x4c bytes)
// and its member UNITCLLNODE list (squad->members.head).

#include "linklist.h"
#include "save.h"
#include "squad.h"

struct ListCell {
    void *data;
    ListCell *next;
    ListCell *prev;
};

extern "C" {
void __fastcall Save_RegisterSquadCllNode(ListCell *node); // RVA 0x81380 (tag 0x7b)
void __fastcall Save_RegisterSquad(Squad *squad);          // RVA 0x82d20 (tag 0x29; provisional_82d20)
void __fastcall Save_RegisterUnitCllNodes(ListCell *head); // RVA 0x85a40 (tag 0x6e)
}

extern "C" void __fastcall Save_RegisterSquadCllNodes(ListCell *head, int includeBodies) {
    ListCell *node = head;
    while (node != 0) {
        Save_RegisterSquadCllNode(node);
        Save_RegisterBlock(0, node, 0x7b, sizeof(ListCell));
        if (includeBodies) {
            Squad *squad = (Squad *)node->data;
            Save_RegisterSquad(squad);
            Save_RegisterBlock(0, squad, 0x29, sizeof(Squad));
            Save_RegisterUnitCllNodes(squad->members.head);
        }
        node = node->next;
    }
}
