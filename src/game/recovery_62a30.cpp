// GOG 2.1.0.46 DKREIGN.EXE RVA [0x62a30, 0x62a71) (65 bytes).
// Source unit: D:\Dev\Projects\DarkReign\Gamemsg.c (lines 185-186).
// Queue provenance: provisional_sub_62a30.
// Semantic name: Gamemsg_SetShowType (original symbol name unresolved).

#include "retail_strings.h"

struct GameMsg {
    unsigned char pad00[0x4c];
    int showType;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern const char gamemsgAssertTypeCondition[];       // RVA 0x1e1cec ("msg")
extern const char gamemsgAssertTypeFile[];            // RVA 0x1e1cf0 ("D:\\Dev\\Projects\\DarkReign\\Gamemsg.c")
extern const char gamemsgAssertShowTypeRangeCond[];   // RVA 0x1e1d14 ("type >=0 && type < GMST_MAXIMUM")
extern const char retail_source_path_001e1d34[];      // RVA 0x1e1d34 ("D:\\Dev\\Projects\\DarkReign\\Gamemsg.c")

void __fastcall Gamemsg_SetShowType(GameMsg *msg, int type)
{
    if (!msg) {
        Game_Assert(185,
                    DR_STR(gamemsgAssertTypeFile, "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c"),
                    DR_STR(gamemsgAssertTypeCondition, "msg"));
    }
    if (type < 0 || type >= 3) {
        Game_Assert(186,
                    DR_STR(retail_source_path_001e1d34, "D:\\Dev\\Projects\\DarkReign\\Gamemsg.c"),
                    DR_STR(gamemsgAssertShowTypeRangeCond, "type >=0 && type < GMST_MAXIMUM"));
    }
    msg->showType = type;
}
}
