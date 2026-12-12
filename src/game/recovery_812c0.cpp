// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x812c0, 0x812e8) (40 bytes).
// Queue symbol: @Save_RegisterValidGoalsCllNode@4.
// Registers pointers in a VALIDGOALSCLLNODE (tag 0x77): data (TEAM_MAPGRID, 0x76),
// next (0x77), and prev (0x77).

struct ValidGoalsCllNode {
    void *data;                // +0x00: TEAM_MAPGRID (0x76)
    ValidGoalsCllNode *next;   // +0x04: VALIDGOALSCLLNODE (0x77)
    ValidGoalsCllNode *prev;   // +0x08: VALIDGOALSCLLNODE (0x77)
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterValidGoalsCllNode(ValidGoalsCllNode *node)
{
    Save_RegisterPointer(&node->data, node->data, 0x76);
    Save_RegisterPointer(&node->next, node->next, 0x77);
    Save_RegisterPointer(&node->prev, node->prev, 0x77);
}
