// GOG 2.1.0.46 DKREIGN.EXE RVA 0x8e390; original name unknown.
// Separate dimension loads preserve their independently reviewed retail order.
// Private declarations for the decoded GOG 2.1.0.46 target only.
// SaveBlock field evidence agrees with include/save_block.h and RVA 0x8e300.
// No identities or layouts are asserted for the address-named external storage.
#include "save_block.h"
extern "C" {
extern const char * g_reportFile;
extern int g_reportLine;
extern char d_1eeef8[];
extern char d_1eef1c[];
extern char g_saveBlockPointerCondition[];
extern char g_saveBlockPointerFile[];
extern int g_mapViewX;
extern int g_mapViewY;
extern int g_mapViewTileX;
extern int g_mapViewTileY;
extern int g_mapViewRemainderX;
extern int g_mapViewRemainderY;
extern int g_gameTick;
extern int g_tacticsPhaseOnline;
extern int g_tacticsPhaseSearchPending;
extern void * g_tacticsPhaseUnitType;
extern int g_tacticsHasPhaseUnitType;
extern int g_viewTeam;
extern int g_tacticsUsePrimarySession;
extern int g_mapWidth;
extern int g_mapHeight;
extern void * g_overviewBitmap;
extern int g_gridBuildingTypeCount;
extern void * g_savePrereqHasPrereqs;
extern void * g_savePrereqCanBuild;
extern void * g_savePrereqAvailable;
extern void * g_savePrereqExtraFlags;
void __cdecl Game_Report(int level, const char *format, ...);
SaveBlock * __fastcall SaveBlock_Allocate();
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall SaveBlock_AddStatic(SaveBlock *block);
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
void __fastcall Save_RegisterBlock(int mode, void *data, int tag, unsigned size);
int __fastcall Units_UnitTypeCount();
void __fastcall Random_RegisterSeeds();
void __fastcall Part_RegisterNextIdSave();
void __fastcall Build_RegisterForSave();
void __fastcall Path_RegisterForSave();
void __fastcall Parts_RegisterSaveBlocks();
void __fastcall MoveCurves_RegisterSaveBlocks();
void __fastcall PathSearch_RegisterSaveState();
void __fastcall Explosions_RegisterForSave();
void __fastcall Sprite_RegisterForSave();
void __fastcall provisional_sub_574d0();
void __fastcall Units_RegisterSaveBlocks();
void __fastcall Effects_RegisterForSave();
void __fastcall Save_RegisterTeams();
void __fastcall SortDisplay_RegisterForSave();
void __fastcall Line_RegisterMapElements();
void __fastcall AnimTypes_RegisterForSave();
void __fastcall Ovl_RegisterSaveBlocks();
void __fastcall Weapons_RegisterForSave();
void __fastcall Save_RegisterApState();
void __fastcall Save_RegisterVortexList();
void __fastcall Regions_RegisterSaveState();
void __fastcall Swave_RegisterSave();
void __fastcall Save_RegisterEndConditions();
void __fastcall Ai_RegisterSaveState();
}


// The integer address test preserves the assertion present after inlining in
// retail. Its emitted behavior is verified only under pinned 32-bit VC4.2.
static inline void registerStatic(void *data) {
    SaveBlock *block = SaveBlock_Allocate();
    block->data = data;
    if (!reinterpret_cast<unsigned long>(data))
        Game_Assert(1092, g_saveBlockPointerFile, g_saveBlockPointerCondition);
    block->tag = 3;
    block->mode = 1;
    block->size = 4;
    SaveBlock_AddStatic(block);
}

// Original name unknown. Callers 0x8eecd and 0x8f2cd supply no arguments;
// retail returns 1 in EAX with a plain RET. No receiver is observed.
extern "C" int __fastcall provisional_Save_c_routine_at_0x8e390() {
    g_reportFile = d_1eeef8;
    g_reportLine = 1154;
    Game_Report(128, d_1eef1c);
    registerStatic(&g_mapViewX);
    registerStatic(&g_mapViewY);
    registerStatic(&g_mapViewTileX);
    registerStatic(&g_mapViewTileY);
    registerStatic(&g_mapViewRemainderX);
    registerStatic(&g_mapViewRemainderY);
    registerStatic(&g_gameTick);
    registerStatic(&g_tacticsPhaseOnline);
    registerStatic(&g_tacticsPhaseSearchPending);
    Save_RegisterPointer(&g_tacticsPhaseUnitType, g_tacticsPhaseUnitType, 0x24);
    Save_RegisterBlock(1, &g_tacticsPhaseUnitType, 0x24, 0xfc8);
    Save_RegisterBlock(1, &g_tacticsHasPhaseUnitType, 3, 4);
    Save_RegisterBlock(1, &g_viewTeam, 3, 4);
    Save_RegisterBlock(1, &g_tacticsUsePrimarySession, 3, 4);
    int tileCount = g_mapHeight;
    tileCount *= g_mapWidth;
    Save_RegisterBlock(1, g_overviewBitmap, 0, tileCount);
    Save_RegisterBlock(1, g_savePrereqHasPrereqs, 0x91, (Units_UnitTypeCount() + g_gridBuildingTypeCount + 1) * 9);
    Save_RegisterBlock(1, g_savePrereqCanBuild, 0x91, (Units_UnitTypeCount() + g_gridBuildingTypeCount + 1) * 9);
    Save_RegisterBlock(1, g_savePrereqAvailable, 0x91, (Units_UnitTypeCount() + g_gridBuildingTypeCount + 1) * 9);
    Save_RegisterBlock(1, g_savePrereqExtraFlags, 0x91, (Units_UnitTypeCount() + g_gridBuildingTypeCount + 1) * 9);
    Random_RegisterSeeds();
    Part_RegisterNextIdSave();
    Build_RegisterForSave();
    Path_RegisterForSave();
    Parts_RegisterSaveBlocks();
    MoveCurves_RegisterSaveBlocks();
    PathSearch_RegisterSaveState();
    Explosions_RegisterForSave();
    Sprite_RegisterForSave();
    provisional_sub_574d0();
    Units_RegisterSaveBlocks();
    Effects_RegisterForSave();
    Save_RegisterTeams();
    SortDisplay_RegisterForSave();
    Line_RegisterMapElements();
    AnimTypes_RegisterForSave();
    Ovl_RegisterSaveBlocks();
    Weapons_RegisterForSave();
    Save_RegisterApState();
    Save_RegisterVortexList();
    Regions_RegisterSaveState();
    Swave_RegisterSave();
    Save_RegisterEndConditions();
    Ai_RegisterSaveState();
    return 1;
}
