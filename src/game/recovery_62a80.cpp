/*
 * Gamemsg_SetQueue
 * Retail RVA: 0x62a80 (36 bytes), queue symbol: provisional_sub_62a80
 * Source clue: D:\Dev\Projects\DarkReign\Gamemsg.c line 196 ('msg')
 * Sets the queue byte at offset +0x48 of a game message.
 */

#include "retail_strings.h"

struct GamemsgEntry {
    unsigned char pad_00[0x48];
    unsigned char queue;
};

extern "C" {
extern char gamemsgAssertQueueFile[];
extern char gamemsgAssertQueueCondition[];
void __fastcall Game_Assert(int line, const char* file, const char* expr);
}

extern "C" void __fastcall Gamemsg_SetQueue(GamemsgEntry* msg, int queue)
{
    if (msg == 0) {
        DR_ASSERT_FILE_AT(
            196,
            gamemsgAssertQueueFile,
            "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c",
            gamemsgAssertQueueCondition,
            "msg");
    }

    msg->queue = (unsigned char)queue;
}
