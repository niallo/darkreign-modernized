// Clean-room reconstruction of DKREIGN.EXE RVA [0xaf620, 0xaf691) (113 bytes).
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Source unit: D:\Dev\Projects\DarkReign\Igievnt.c (lines 2346-2347).
// Queue symbol: provisional_sub_af620 -> semantic symbol: @IgiEvnt_SetWaypointLocation@12.

#include "retail_strings.h"

struct IgiTrailWaypoint {
    int reserved00;
    int x;
    int y;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition); // RVA 0x28740
int __fastcall Map_IsInteriorTile(int x, int y);                                // RVA 0x3e790
int __fastcall provisional_Trail_c_routine_at_0x56f40(void *trail, int x, int y); // RVA 0x56f40

extern unsigned char g_igiPendingTrail[]; // RVA 0x347284
extern char s_1f9034[];                   // RVA 0x1f9034: "wp"
extern char s_1f9038[];                   // RVA 0x1f9038: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
extern char s_1f905c[];                   // RVA 0x1f905c: "Map_ValidLocation(x,y)"
extern char s_1f9074[];                   // RVA 0x1f9074: "D:\\Dev\\Projects\\DarkReign\\Igievnt.c"
}

extern "C" void __fastcall IgiEvnt_SetWaypointLocation(
    IgiTrailWaypoint *wp,
    unsigned short x,
    unsigned short y)
{
    if (!wp) {
        DR_ASSERT_AT(2346, s_1f9038, s_1f9034, "wp");
    }
    if (!Map_IsInteriorTile(x, y)) {
        DR_ASSERT_AT(2347, s_1f9074, s_1f905c, "Map_ValidLocation(x,y)");
    }
    if (!provisional_Trail_c_routine_at_0x56f40(g_igiPendingTrail, x, y)) {
        wp->x = x;
        wp->y = y;
    }
}
