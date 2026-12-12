#include "dr_types.h"
// Clean-room recovery of GOG 2.1.0.46 decoded DKREIGN.EXE RVA [0x8a960, 0x8aa59) (249 bytes).
// Original source unit clue: D:\Dev\Projects\DarkReign\Ai.c (lines 2042, 2043).
// Queue / provisional symbol provenance: @provisional_sub_8a960@20.
// Called from Endcond action execution (src/endcond_7f840.cpp, sftrig_list / TriggerSpecialForces).
// Local AiSpecialForce view extends src/ai_find_special_forces.cpp with target rectangle fields
// at +0x1c..+0x28.

#include "linklist.h"
#include "retail_strings.h"

struct Unit;

struct AiSpecialForce {
    int id;
    LinkList unitIds;
    int teamIndex;
    int targetWidth;
    int targetHeight;
    int targetX;
    int targetY;
};

extern "C" {
extern int g_aiSpecialForcesActive;  // RVA 0x1eb7ec
extern int g_mapWidth;               // RVA 0x1e5a7c
extern int g_mapHeight;              // RVA 0x1e5a80

// Externally bound retail .data string symbols (verified via DR_ASSERT_FILE_AT).
extern const char g_aiTriggerSpecialForcesInitExpr[];   // RVA 0x1ecca8 ("special_forces_initialised")
extern const char g_aiTriggerSpecialForcesInitFile[];   // RVA 0x1eccc4 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")
extern const char g_aiTriggerSpecialForcesEntryExpr[];  // RVA 0x1ecce4 ("sf")
extern const char g_aiTriggerSpecialForcesEntryFile[];  // RVA 0x1ecce8 ("D:\\Dev\\Projects\\DarkReign\\Ai.c")

void __fastcall Game_Assert(int line, const char *file, const char *expr);
Unit *__fastcall Unit_FindByIdAndTeam(int unitId, int team);
unsigned __fastcall Random_NextLevelSeeded(unsigned limit);
void __fastcall Unit_MoveTo(Unit *unit, int x, int y);
}

extern "C" void __fastcall Ai_TriggerSpecialForces(
    AiSpecialForce *sf,
    int x1,
    int y1,
    int x2,
    int y2) {
    int width;
    int height;
    int i;
    Unit *unit;
    int destX;
    int destY;

    if (!g_aiSpecialForcesActive) {
        DR_ASSERT_FILE_AT(
            2042,
            g_aiTriggerSpecialForcesInitFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiTriggerSpecialForcesInitExpr, "special_forces_initialised");
    }

    if (!sf) {
        DR_ASSERT_FILE_AT(
            2043,
            g_aiTriggerSpecialForcesEntryFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c",
            g_aiTriggerSpecialForcesEntryExpr, "sf");
    }

    width = x2 - x1 + 1;
    height = y2 - y1 + 1;

    sf->targetWidth = width;
    sf->targetHeight = height;
    sf->targetX = x1;
    sf->targetY = y1;

    for (i = 0; i < sf->unitIds.count; ++i) {
        unit = Unit_FindByIdAndTeam(reinterpret_cast<dr_iptr>(List_At(&sf->unitIds, i)), -1);
        if (unit) {
            destX = x1 + static_cast<int>(Random_NextLevelSeeded(width));
            destY = y1 + static_cast<int>(Random_NextLevelSeeded(height));

            if (destX < 1) {
                destX = 1;
            }
            if (destY < 1) {
                destY = 1;
            }
            if (destX >= g_mapWidth) {
                destX = g_mapWidth - 1;
            }
            if (destY >= g_mapHeight) {
                destY = g_mapHeight - 1;
            }

            Unit_MoveTo(unit, destX, destY);
        }
    }
}
