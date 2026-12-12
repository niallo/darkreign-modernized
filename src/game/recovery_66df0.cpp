#include "cursor_info.h"
// Retail RVA 0x66df0 (43 B), provisional symbol @sub_66df0@0.
// Resets the active cursor selection, cursor info table, and current animation frame.

extern "C" {

extern int g_currentCursor;
extern int g_currentCursorFrame;

void __fastcall Cursor_ResetState(void)
{
    g_currentCursor = -1;
    g_cursorInfo = {};
    g_currentCursorFrame = 0;
}

}
