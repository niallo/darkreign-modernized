// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0x191d50, 0x191d70) (32 bytes).
// Existing binding: @NetSession_GetPlayerId@4.
// Source path evidence: D:\Dev\Projects\DarkReign\ActivLink\Net_session.c (0x210b6c), line 1194 (0x4aa).
// Asserts player != NULL and returns player->id (offset +0x00).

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

unsigned short __fastcall NetSession_GetPlayerId(const NetSessionPlayer *player) {
    if (!player) {
        DR_ASSERT_AT(1194, g_netSessionSourcePath, g_netSessionAssertPlayer, "player");
    }
    return player->id;
}

}
