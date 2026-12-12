// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x191e00, 0x191e20) (32 bytes).
// Queue symbol: provisional_sub_191e00.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c), line 1236 (0x4d4).
// Asserts player != NULL and returns pointer to player->data (offset +0x18).

#include "retail_strings.h"

struct NetSessionPlayer {
    unsigned short id;     // +0x00
    unsigned char pad[6];  // +0x02..+0x07
    char name[16];         // +0x08..+0x17
    unsigned char data[1]; // +0x18
};

extern "C" {

extern const char g_netSessionSourcePath[];   // RVA 0x210b6c
extern const char g_netSessionAssertPlayer[]; // RVA 0x21106c ("player")

void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740

const void * __fastcall NetSession_GetPlayerData(const NetSessionPlayer *player) {
    if (!player) {
        DR_ASSERT_AT(1236, g_netSessionSourcePath, g_netSessionAssertPlayer, "player");
    }
    return player->data;
}

}
