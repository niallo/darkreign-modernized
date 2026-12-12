// GOG 2.1.0.46 DKREIGN.EXE RVA [0xbfea0, 0xbffd5) (309 bytes).
// Provisional symbol: provisional_sub_bfea0 (semantic: Igi_InitCheatHashes).
// Source unit: Igievnt.c (in-game interface cheat hash table initialization).
// Calling convention: void __fastcall Igi_InitCheatHashes(void)
//   Verified at sole direct caller RVA 0xbffe9: call 0x4bfea0 with no arguments
//   and no return value used.
// External dependencies (all bound in config/bindings.json):
//   - __imp__time (RVA 0x36867c)
//   - __imp__localtime (RVA 0x368688)
//   - _g_igiEventProcessed (RVA 0x346fe8)
//   - _g_igiMoneyCheatHashes (RVA 0x346fec)
//   - _g_igiMoneyCheatIndex (RVA 0x34704c)

#include <time.h>

extern "C" {
extern unsigned char g_igiEventProcessed;       // RVA 0x346fe8
extern unsigned long g_igiMoneyCheatHashes[24]; // RVA 0x346fec
extern int g_igiMoneyCheatIndex;                // RVA 0x34704c
}

extern "C" void __fastcall Igi_InitCheatHashes(void)
{
    time_t now;
    struct tm *localTime;

    time(&now);
    localTime = localtime(&now);

    g_igiEventProcessed = 1;

    g_igiMoneyCheatHashes[0] = 0xb77bbb5bUL;
    g_igiMoneyCheatHashes[1] = 0x20b4f4ccUL;
    g_igiMoneyCheatHashes[2] = 0xc448fd8bUL;
    g_igiMoneyCheatHashes[3] = 0x53e56772UL;
    g_igiMoneyCheatHashes[4] = 0xa2f8cf20UL;
    g_igiMoneyCheatHashes[5] = 0x32eedb8eUL;
    g_igiMoneyCheatHashes[6] = 0x01e2d5ebUL;
    g_igiMoneyCheatHashes[7] = 0x60f1c2c6UL;
    g_igiMoneyCheatHashes[8] = 0x82cc90ddUL;
    g_igiMoneyCheatHashes[9] = 0x82cc90ddUL;
    g_igiMoneyCheatHashes[10] = 0x71a6313eUL;
    g_igiMoneyCheatHashes[11] = 0xa4747426UL;
    g_igiMoneyCheatHashes[12] = 0x9e1b5d65UL;
    g_igiMoneyCheatHashes[13] = 0xe784318cUL;
    g_igiMoneyCheatHashes[14] = 0xe21d5ae4UL;
    g_igiMoneyCheatHashes[15] = 0x857e74b7UL;
    g_igiMoneyCheatHashes[16] = 0x81bf6900UL;
    g_igiMoneyCheatHashes[17] = 0x4a40bf86UL;
    g_igiMoneyCheatHashes[18] = 0x8cfc4fd9UL;
    g_igiMoneyCheatHashes[19] = 0xb9f0d4bdUL;
    g_igiMoneyCheatHashes[20] = 0xb072efd3UL;
    g_igiMoneyCheatHashes[21] = 0x5bd8d057UL;
    g_igiMoneyCheatHashes[22] = 0xba9537ecUL;
    g_igiMoneyCheatHashes[23] = 0x12f1ecccUL;

    if (localTime != 0) {
        g_igiMoneyCheatIndex = localTime->tm_mon;
    } else {
        g_igiMoneyCheatIndex = 0;
    }
}
