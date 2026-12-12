// GOG 2.1.0.46 DKREIGN.EXE RVA 0x8b670, 70 retail bytes ([0x8b670, 0x8b6b6)).
// Source unit: D:\Dev\Projects\DarkReign\Ai.c (Game_Assert line 2666: "fsm_initialised == 0").
// Legacy placeholder binding to rename: @sub_8b670@0 -> @Ai_InitFsm@0.

#include <string.h>
#include "retail_strings.h"

struct AiFsmList {
    int count;     // +0x00
    void *head;    // +0x04
    void *tail;    // +0x08
};

struct AiTeamFsmEntry {
    AiFsmList list;  // +0x00..+0x0b
    int state;       // +0x0c
};

extern "C" {

void __fastcall Game_Assert(int line, const char *file, const char *condition);  // RVA 0x28740

extern int g_aiFsmInitialized;          // RVA 0x1eb7fc
extern AiTeamFsmEntry g_aiTeamFsms[9];  // RVA 0x30cae0 (0x90 bytes)

// Externally bound retail .data strings (Ai.c):
//   0x1ed580: "D:\\Dev\\Projects\\DarkReign\\Ai.c" (legacy retail_source_path_001ed580)
//   0x1ed568: "fsm_initialised == 0"
extern const char g_aiInitFsmAssertFile[];
extern const char g_aiInitFsmAssertCond[];

void __fastcall Ai_InitFsm(void) {
    if (g_aiFsmInitialized != 0) {
        DR_ASSERT_FILE_AT(
            2666,
            g_aiInitFsmAssertFile,
            "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiInitFsmAssertCond,
            "fsm_initialised == 0");
    }

    g_aiFsmInitialized = 1;

    for (int i = 0; i < 9; ++i) {
        g_aiTeamFsms[i].state = 0;
        memset(&g_aiTeamFsms[i].list, 0, sizeof(g_aiTeamFsms[i].list));
    }
}

}  // extern "C"
