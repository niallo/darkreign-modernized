// GOG 2.1.0.46 DKREIGN.EXE RVA [0x62ab0, 0x62b05) (85 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Gamemsg.c (lines 206-208).
// Queue provenance: provisional_sub_62ab0.
// Semantic name: Gamemsg_SetTimingType (original symbol name unresolved).

#include "retail_strings.h"

struct GameMsg {
    unsigned char pad00[0x40];
    int timingType;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char gamemsgAssertTimingCondition[];     // RVA 0x1e1d80 ("msg")
extern const char gamemsgAssertTimingFile[];          // RVA 0x1e1d84 ("D:\\Dev\\Projects\\DarkReign\\Gamemsg.c")
extern const char gamemsgAssertTimingMinCond[];       // RVA 0x1e1da8 ("type >= 0")
extern const char retail_source_path_001e1db4[];      // RVA 0x1e1db4 ("D:\\Dev\\Projects\\DarkReign\\Gamemsg.c")
extern const char gamemsgAssertTimingMaxCond[];       // RVA 0x1e1dd8 ("type < GMTT_MAXIMUM")
extern const char retail_source_path_001e1dec[];      // RVA 0x1e1dec ("D:\\Dev\\Projects\\DarkReign\\Gamemsg.c")

void __fastcall Gamemsg_SetTimingType(GameMsg *msg, int type)
{
    if (!msg) {
        Game_Assert(206,
                    DR_STR(gamemsgAssertTimingFile, "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c"),
                    DR_STR(gamemsgAssertTimingCondition, "msg"));
    }
    if (type < 0) {
        Game_Assert(207,
                    DR_STR(retail_source_path_001e1db4, "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c"),
                    DR_STR(gamemsgAssertTimingMinCond, "type >= 0"));
    }
    if (type >= 3) {
        Game_Assert(208,
                    DR_STR(retail_source_path_001e1dec, "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c"),
                    DR_STR(gamemsgAssertTimingMaxCond, "type < GMTT_MAXIMUM"));
    }
    msg->timingType = type;
}
}
