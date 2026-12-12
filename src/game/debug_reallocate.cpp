#include "game_error.h"
#include "game_report.h"

#include <stdlib.h>

extern "C" void *__fastcall Game_Reallocate(void *block, size_t size)
{
    void *allocation = realloc(block, size);
    if (!allocation) {
        g_reportFile = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
        g_reportLine = 78;
        Game_Report(1, "Failed on allocation of %lu bytes!", static_cast<unsigned long>(size));

        g_errorFile = "D:\\Dev\\Projects\\DarkReign\\Debug.c";
        g_errorLine = 79;
        return reinterpret_cast<void *>(Game_Error(3, ""));
    }
    return allocation;
}
