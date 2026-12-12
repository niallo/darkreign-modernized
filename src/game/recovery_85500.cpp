/*
 * Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x85500, 0x85583) (131 bytes).
 * Queue symbol provenance: provisional_sub_85500.
 * Save-system list registration for GAMEMSG_DATAGLLHEADER (0x53, 0x14 B),
 * GAMEMSG_DATAGLLNODE (0x54, 0x0c B), and GAMEMSG_DATA (0x55, 0x40 B).
 */

struct GameMsgDataListNode {
    GameMsgDataListNode *next;
    GameMsgDataListNode *prev;
    void *data;
};

struct GameMsgDataListHeader {
    GameMsgDataListNode *head;
    GameMsgDataListNode *tail;
    GameMsgDataListNode *current;
};

extern "C" {
void __fastcall Save_RegisterPointer(void **slot, void *value, int tag);
void __fastcall Save_RegisterBlock(int flags, void *block, int tag, unsigned int size);
void __fastcall Save_RegisterGameMsgDataList(GameMsgDataListHeader *header);
}

void __fastcall Save_RegisterGameMsgDataList(GameMsgDataListHeader *header) {
    Save_RegisterPointer(reinterpret_cast<void **>(&header->head), header->head, 0x54);
    Save_RegisterPointer(reinterpret_cast<void **>(&header->tail), header->tail, 0x54);
    Save_RegisterPointer(reinterpret_cast<void **>(&header->current), header->current, 0x54);
    Save_RegisterBlock(0, header, 0x53, 0x14);

    for (GameMsgDataListNode *node = header->head; node != 0; node = node->next) {
        Save_RegisterPointer(reinterpret_cast<void **>(&node->next), node->next, 0x54);
        Save_RegisterPointer(reinterpret_cast<void **>(&node->prev), node->prev, 0x54);
        Save_RegisterPointer(&node->data, node->data, 0x55);
        Save_RegisterBlock(0, node, 0x54, 0x0c);
        Save_RegisterBlock(0, node->data, 0x55, 0x40);
    }
}
