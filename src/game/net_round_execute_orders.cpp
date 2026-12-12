// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x194540, 0x1945c0) (128 B).
// Queue @NetRound_ExecuteOrders@0.
// Eight 236-byte records. The signed bound is a byte offset from the size
// word; helper returns the next cursor. Team AL is sign-extended to ECX.
struct NetRoundPlayerBuffer {
    int size;
    unsigned char orders[232];
};

extern "C" {
int __fastcall NetSlot_IsPlayer(int slot);
signed char __fastcall NetSlot_GetTeam(int slot);
unsigned char *__fastcall NetRound_ProcessHelper(unsigned int senderTeam, unsigned char *buffer);
extern NetRoundPlayerBuffer g_netRoundCurrentData[8];
}

extern "C" int __fastcall NetRound_ExecuteOrders(void)
{
    for (int slot = 0; slot < 8; ++slot) {
        if (NetSlot_IsPlayer(slot)) {
            NetRoundPlayerBuffer *record = &g_netRoundCurrentData[slot];
            int size = record->size;
            unsigned char *cursor = record->orders;
            while ((int)((unsigned long)cursor - (unsigned long)record - 4) < size) {
                cursor = NetRound_ProcessHelper(NetSlot_GetTeam(slot), cursor);
            }
        }
    }
    return 1;
}
