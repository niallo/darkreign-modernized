#include "cursor_info.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x672d0, 0x6739e) (206 bytes).
// Cursor.c routine at 0x672d0 (provisional_sub_672d0).
// Advances the active animated cursor frame if 66 ms have elapsed, updates the
// mouse cursor bitmap when the frame index changes, and returns non-zero (1)
// when the active frame is the final frame of the current cursor definition.



extern "C" {
extern int g_currentCursor;
extern int g_currentCursorFrame;
extern unsigned int g_cursorLastTick;
extern const char cursorAdvanceFile[];
extern const char cursorAdvanceCondition[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
unsigned char __fastcall provisional_Clock_deadline_test_with_sampled_output_071b50(
    unsigned int previousSample,
    unsigned int deadline,
    unsigned int *sampledTime);
void __fastcall Mouse_SetCursorBitmap(
    unsigned char *pixels,
    int width,
    int hotSpotX,
    int hotSpotY);

int __fastcall provisional_sub_672d0(void)
{
    unsigned int now;

    if (g_cursorInfo.cursorCount <= 0)
        Game_Assert(229, cursorAdvanceFile, cursorAdvanceCondition);

    if (provisional_Clock_deadline_test_with_sampled_output_071b50(g_cursorLastTick, 66, &now)) {
        int prevFrame = g_currentCursorFrame;
        g_cursorLastTick = now;
        g_currentCursorFrame++;
        CursorDefinition *def = &g_cursorInfo.cursors[g_currentCursor];
        if (g_currentCursorFrame >= def->frameCount)
            g_currentCursorFrame = 0;
        if (g_currentCursorFrame != prevFrame) {
            int frameIndex = def->frameList[g_currentCursorFrame];
            Mouse_SetCursorBitmap(
                g_cursorInfo.frames + (frameIndex << 10),
                32,
                def->hotX,
                def->hotY);
        }
    }

    return g_currentCursorFrame + 1 >= g_cursorInfo.cursors[g_currentCursor].frameCount;
}
}
