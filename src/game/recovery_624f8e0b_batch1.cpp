#include "retail_strings.h"

extern "C" {

// ---------------------------------------------------------------------------
// 0x898b0 (107 B): @AI_BuildingRemoveUnderConstruction@4
// ---------------------------------------------------------------------------
struct BuildingTypeView {
#ifdef DR_PORT_LP64
    unsigned char pad00[632];
#else
    unsigned char pad00[0x238];
#endif
    unsigned short typeId;
};

struct AIUnitView {
    BuildingTypeView *type;
#ifdef DR_PORT_LP64
    unsigned char pad04[144 - 8];
    int id;
    unsigned char pad_id[4];
    int team;
#else
    unsigned char pad04[0x48];
    int id;
    int team;
#endif
};

struct TeamControlView {
    int controlType;
#ifdef DR_PORT_LP64
    unsigned char pad04[904 - 4];
#else
    unsigned char pad04[0x274 - 4];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(TeamControlView) == 904, "TeamControlView LP64 stride");
#endif

extern int g_aiInitialized;                                // RVA 0x1eb7e4
extern const char retail_source_path_001ec49c[];           // RVA 0x1ec49c
extern const char g_aiBuildingRemoveUnderConstructionFmt[];// RVA 0x1ec4bc
extern const char *g_reportFile;                           // RVA 0x327608
extern int g_reportLine;                                   // RVA 0x32772c
extern TeamControlView g_teamData[];                       // RVA 0x3611a0

unsigned char __cdecl Game_Report(int category, const char *format, ...);      // RVA 0x61c90
void __fastcall Aibuild_CompletePendingUnit(int team, unsigned int typeId);    // RVA 0x4a4f0

void __fastcall AI_BuildingRemoveUnderConstruction(AIUnitView *unit) {
    if (!g_aiInitialized) {
        return;
    }
    if (g_teamData[unit->team].controlType != 2) {
        return;
    }
    g_reportFile = DR_STR(retail_source_path_001ec49c, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 1095;
    Game_Report(
        256,
        DR_STR(g_aiBuildingRemoveUnderConstructionFmt, "AI_BuildingRemoveUnderConstruction Team %d Building %d\n"),
        unit->team,
        unit->id);
    Aibuild_CompletePendingUnit(unit->team, unit->type->typeId);
}

} // extern "C"
