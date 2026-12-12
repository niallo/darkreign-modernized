#include "cursor_info.h"
extern "C" {
extern int g_currentCursor;
extern int g_currentCursorFrame;
extern int g_cursorLastTick;
extern const char cursorCondition209[];
extern const char cursorFile209[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall provisional_sub_71b40();
int __fastcall provisional_sub_672d0();

int __fastcall provisional_sub_67270(int index)
{
    if (index < 0 || index >= g_cursorInfo.cursorCount)
        Game_Assert(209, cursorFile209, cursorCondition209);
    if (index == g_currentCursor)
        return 0;
    g_currentCursorFrame = -1;
    g_currentCursor = index;
    g_cursorLastTick = provisional_sub_71b40() - 67;
    return provisional_sub_672d0();
}
}
