// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE
// Target: RVA 0x71b90 (43 bytes), queue symbol provisional_sub_71b90

extern "C" {
extern unsigned int g_gameTick;
}

extern "C" int __fastcall Timer_HasElapsedAndReset(unsigned int *lastTick, unsigned int interval) {
    unsigned int prevTick = *lastTick;
    if (g_gameTick - prevTick >= interval || g_gameTick < prevTick) {
        *lastTick = g_gameTick;
        return 1;
    }
    return 0;
}
