// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x8a8e0, 0x8a95e) (126 bytes).
// Original source unit clue: D:\Dev\Projects\DarkReign\Ai.c (lines 1996, 2007).
// Queue / provisional symbol provenance: @provisional_player_valid_8a8e0@4.
// Local AiSpecialForce view is provisional beyond the accessed id field at +0x00.

#include "linklist.h"
#include "retail_strings.h"

struct AiSpecialForce {
    int id;
    LinkList unitIds;
    int teamIndex;
};

extern "C" {
extern int g_aiSpecialForcesActive;  // RVA 0x1eb7ec
extern LinkList g_aiSpecialForces;   // RVA 0x318a90 (count at +0x08 -> 0x318a98)

// Externally bound retail .data string symbols (verified via DR_ASSERT_FILE_AT).
extern const char g_aiFindSpecialForcesInitExpr[];   // RVA 0x1ecc48 ("special_forces_initialised")
extern const char g_aiFindSpecialForcesInitFile[];   // RVA 0x1ecc64 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiFindSpecialForcesEntryExpr[];  // RVA 0x1ecc84 ("sf")
extern const char g_aiFindSpecialForcesEntryFile[];  // RVA 0x1ecc88 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")

void __fastcall Game_Assert(int line, const char *file, const char *expr);
}

extern "C" AiSpecialForce * __fastcall Ai_FindSpecialForces(int id) {
    AiSpecialForce *sf;
    AiSpecialForce *found;
    int i;

    if (!g_aiSpecialForcesActive) {
        DR_ASSERT_FILE_AT(
            1996,
            g_aiFindSpecialForcesInitFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiFindSpecialForcesInitExpr, "special_forces_initialised");
    }

    found = 0;
    for (i = 0; i < g_aiSpecialForces.count && !found; ++i) {
        sf = static_cast<AiSpecialForce *>(List_At(&g_aiSpecialForces, i));
        if (!sf) {
            DR_ASSERT_FILE_AT(
                2007,
                g_aiFindSpecialForcesEntryFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
                g_aiFindSpecialForcesEntryExpr, "sf");
        }
        if (sf->id == id) {
            found = sf;
        }
    }
    return found;
}
