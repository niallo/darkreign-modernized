/*
 * Gamemsg_SetIsSfx
 * Retail RVA: 0x62a00 (42 bytes), queue symbol: provisional_sub_62a00
 * Source clue: D:\Dev\Projects\DarkReign\Gamemsg.c line 176 ('msg')
 * Sets the boolean isSfx flag at offset +0x4c of a game message.
 */

#include "retail_strings.h"

struct GamemsgEntry {
    unsigned char pad_00[0x4c];
    int isSfx;
};

extern "C" {
extern char gamemsgAssertIsSfxFile[];
extern char gamemsgAssertIsSfxCondition[];
void __fastcall Game_Assert(int line, const char* file, const char* expr);
}

extern "C" void __fastcall Gamemsg_SetIsSfx(GamemsgEntry* msg, int isSfx)
{
    if (msg == 0) {
        DR_ASSERT_FILE_AT(
            176,
            gamemsgAssertIsSfxFile,
            "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c",
            gamemsgAssertIsSfxCondition,
            "msg");
    }

    msg->isSfx = (isSfx != 0);
}
