#include "save_orders.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0xe450, 0xe5ab) (347 bytes) in Tactics.c.
// Former provisional_sub_e450; InitCommonGameSystems() name is independently
// evidenced by the entry report string at RVA 0x1c5f30 and already-initialized
// error string at RVA 0x1c5f78.
// Observed callers at RVAs 0xfcf3, 0xfdd4, and 0xfe14 pass no arguments and
// ignore the return value.
#include "game_error.h"
#include "game_report.h"
#include "packman.h"
#include "retail_strings.h"

extern "C" {
// Externally bound retail .data strings (verified via DR_STR)
extern const char retail_source_path_001c5f0c[];
extern const char commonSystemsInitMessage[];
extern const char retail_source_path_001c5f54[];
extern const char commonSystemsAlreadyInitialized[];

// Externally bound globals (legacy bound names preserved for COFF symbol identity)
extern unsigned char slot_34f164; // CommonSystem initialized flag (RVA 0x34f164)
extern int g_monochromeActive;    // RVA 0x1d183c
extern int g_tacticsDisplayCycle; // RVA 0x3275b8
extern int g_gameTick;            // RVA 0x3275bc
extern int tactics_slot_1c54a0;   // RVA 0x1c54a0
extern int tactics_slot_1c54a4;   // RVA 0x1c54a4
extern int tactics_slot_1c54a8;   // RVA 0x1c54a8
extern int tactics_slot_1c54ac;   // RVA 0x1c54ac
extern PackClass sprites;         // RVA 0x34d6a8
extern PackClass spritesEx;       // RVA 0x34d6ac
extern int slot_34f284;           // RVA 0x34f284

// Claimed semantic callees
void __fastcall Tactics_InitializeExpansionPermissions();
void __fastcall Sound_LogStats();
void __fastcall SortDisplay_AllocateRows();
void __fastcall PhaseEffect_Initialize();
void __fastcall Random_SetLevelSeed(unsigned seed);
void __fastcall Sprite_SetPackClasses(const PackClass *primary, const PackClass *expansion);
void __fastcall Palette_SetPackClass(const PackClass *packClass);
void __fastcall AnimTypes_Clear();
void __fastcall Explosions_Clear();

// Externally bound callees currently using legacy provisional COFF symbols
void __fastcall Monochrome_ResetProfile();
void __fastcall UnitPart_ResetIdSequence();
void __fastcall Seemap_Reset();
void __fastcall provisional_sub_54730();
void __fastcall Vortex_Init();
void __fastcall provisional_sub_5610();
void __fastcall Trail_FlushFreeList();
void __fastcall Effects_Init();
void __fastcall Regions_InitList();
void __fastcall AI_SpecialForcesInit();
void __fastcall AI_AIPInit();
void __fastcall Endcond_ResetState();
void __fastcall Damage_ResetClassTables();
void __fastcall Weapon_Initialize();
void __fastcall provisional_sub_229f0();
void __fastcall provisional_Tile_c_018450(const PackClass *packClass);
void __fastcall provisional_sub_6e90(int capacity, int unused, int limit);
void __fastcall CustomMap_ClearState();
void __fastcall provisional_sub_21c0();
void __fastcall Build_Init();
void __fastcall Parts_FreeAll();
void __fastcall Units_Reset();
void __fastcall provisional_sub_55f30();
void __fastcall Gamemsg_InitSoundQueue();
void __fastcall Msg_InitializeGlobalHandles();
void __fastcall Multiplayer_ResetConfiguration();
}

extern "C" void __fastcall Tactics_InitCommonGameSystems()
{
    g_reportFile = DR_STR(retail_source_path_001c5f0c, "D:\\Dev\\Projects\\DarkReign\\Tactics.c");
    g_reportLine = 1164;
    Game_Report(16, DR_STR(commonSystemsInitMessage, "Executing InitCommonGameSystems()"));

    if (slot_34f164 == 1) {
        g_errorFile = DR_STR(retail_source_path_001c5f54, "D:\\Dev\\Projects\\DarkReign\\Tactics.c");
        g_errorLine = 1168;
        Game_Error(4, DR_STR(commonSystemsAlreadyInitialized, "CommonSystem already initialised"));
    }

    slot_34f164 = 1;

    if (g_monochromeActive) {
        Monochrome_ResetProfile();
    }

    Tactics_InitializeExpansionPermissions();
    UnitPart_ResetIdSequence();

    g_tacticsDisplayCycle = 0;
    g_gameTick = 0;
    NativeSave::resetOrders();
    tactics_slot_1c54a0 = 0;
    tactics_slot_1c54a4 = 0;
    tactics_slot_1c54a8 = 0;
    tactics_slot_1c54ac = 0;

    Sound_LogStats();
    Seemap_Reset();
    SortDisplay_AllocateRows();
    provisional_sub_54730();
    PhaseEffect_Initialize();
    Vortex_Init();
    provisional_sub_5610();
    Trail_FlushFreeList();
    Random_SetLevelSeed(0);
    Effects_Init();
    Regions_InitList();
    AI_SpecialForcesInit();
    AI_AIPInit();
    Endcond_ResetState();
    Damage_ResetClassTables();
    Weapon_Initialize();
    provisional_sub_229f0();
    Sprite_SetPackClasses(&sprites, &spritesEx);
    provisional_Tile_c_018450(&sprites);
    Palette_SetPackClass(&sprites);
    AnimTypes_Clear();
    Explosions_Clear();
    provisional_sub_6e90(50, 50, 200);
    CustomMap_ClearState();
    provisional_sub_21c0();
    Build_Init();
    Parts_FreeAll();
    Units_Reset();
    provisional_sub_55f30();
    Gamemsg_InitSoundQueue();
    Msg_InitializeGlobalHandles();
    Multiplayer_ResetConfiguration();

    slot_34f284 = 100;
}
