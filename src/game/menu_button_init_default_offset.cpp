#include "menu_button_default_offset.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x1a8f80. Semantic initializer name;
// original class name is unknown.
extern "C" int pointDispatch;

extern "C" void __cdecl MenuButton_InitDefaultOffset(void)
{
    g_menuButtonDefaultOffsetVtable = &pointDispatch;
    g_menuButtonDefaultOffsetX = 0;
    g_menuButtonDefaultOffsetY = 0;
}
