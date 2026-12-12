/*
 * Recovery for GOG 2.1.0.46 DKREIGN.EXE RVA 0x4aeb0 (29 bytes).
 * Queue symbol: provisional_sub_4aeb0.
 * Clears two 20-byte List structures embedded at offset 0x2c4.
 */

struct ListHeader {
    unsigned char raw[0x14];
};

struct AibuildContext {
    unsigned char pad[0x2c4];
    ListHeader priorityLists[2]; /* 0x2c4 */
};

extern "C" void __fastcall List_Clear(ListHeader* list);

extern "C" void __fastcall Aibuild_ClearPriorityLists(AibuildContext* context) {
    ListHeader* list = context->priorityLists;
    int remaining = 2;
    do {
        List_Clear(list);
        list++;
        remaining--;
    } while (remaining != 0);
}
