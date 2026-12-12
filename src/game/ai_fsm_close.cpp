#include "dr_types.h"
// Reconstructed from decoded GOG 2.1.0.46 DKREIGN.EXE
// Retail span: [0x8b720, 0x8b774) (84 bytes)
// Source unit: D:\Dev\Projects\DarkReign\Ai.c (Game_Assert line 2716)
// Queue/binding symbol: @AiFsm_Close@0 (legacy alias: @provisional_sub_8b720@0)
// Compiler profile: vc42-squad (Visual C++ 4.2 10.20.6166)
//
// Caller evidence:
// - 0xee79 and 0xf484 call 0x8b720 with 0 args, void return.

#include "retail_strings.h"

struct AiFsmEntry {
    char *names[3];
    int activeSlot;
};

DR_I386_SIZE_CHECK(DrAiFsmEntrySizeCheck, sizeof(AiFsmEntry) == 0x10);

extern "C" {
extern int g_aiFsmInitialized;                          // RVA 0x1eb7fc
extern AiFsmEntry g_aiTeamFsms[9];                      // RVA 0x30cae0 (9 * 0x10 = 0x90 bytes, end 0x30cb70)
extern const char g_aiFsmInitAssertExpr[];              // RVA 0x1ed5d0: "fsm_initialised"
extern const char retail_source_path_001ed5e0[];        // RVA 0x1ed5e0: "D:\\Dev\\Projects\\DarkReign\\Ai.c"

void __fastcall Game_Assert(int line, const char *file, const char *expr); // RVA 0x28740
void __fastcall Game_FreeSlot(void *slotPtr);           // RVA 0x262e0
}

extern "C" void __fastcall AiFsm_Close(void) {
    if (!g_aiFsmInitialized) {
        DR_ASSERT_FILE_AT(
            2716,
            retail_source_path_001ed5e0,
            "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiFsmInitAssertExpr,
            "fsm_initialised");
    }

    int team;
    for (team = 0; team < 9; ++team) {
        int slot;
        for (slot = 0; slot < 3; ++slot) {
            if (g_aiTeamFsms[team].names[slot]) {
                Game_FreeSlot(&g_aiTeamFsms[team].names[slot]);
                g_aiTeamFsms[team].names[slot] = 0;
            }
        }
    }
}
