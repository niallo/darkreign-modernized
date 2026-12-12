#include "game_error.h"

extern "C" const char g_gameAssertFormat[] = "ASSERT (%s)";

extern "C" void __fastcall Game_Assert(int line, const char *file, const char *condition) {
    g_errorFile = file;
    g_errorLine = line;
    Game_Error(4, g_gameAssertFormat, condition);
}
