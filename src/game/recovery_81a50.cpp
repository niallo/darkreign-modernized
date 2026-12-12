// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x81a50, 0x81a78) (40 bytes).
// Queue symbol: @provisional_81a50@4.
// Semantic name: Save_RegisterGameMsgDataGllHeader (@Save_RegisterGameMsgDataGllHeader@4).
// Registers pointers in a GAMEMSG_DATAGLLHEADER (tag 0x53): head (+0x00),
// tail (+0x04), and current (+0x08), all GAMEMSG_DATAGLLNODE (0x54).

struct GameMsgDataGllHeader {
    void *head;      // +0x00: GAMEMSG_DATAGLLNODE (0x54)
    void *tail;      // +0x04: GAMEMSG_DATAGLLNODE (0x54)
    void *current;   // +0x08: GAMEMSG_DATAGLLNODE (0x54)
};

extern "C" void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);

extern "C" void __fastcall Save_RegisterGameMsgDataGllHeader(GameMsgDataGllHeader *header)
{
    Save_RegisterPointer(&header->head, header->head, 0x54);
    Save_RegisterPointer(&header->tail, header->tail, 0x54);
    Save_RegisterPointer(&header->current, header->current, 0x54);
}
