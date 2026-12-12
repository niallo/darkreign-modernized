// LP64 override for src/tactics_shutdown_game.cpp (Tactics_ShutdownGame).
// Uses TeamData::globalTrailPtrs and TeamData::unknownE0 + 48 (LP64 UnitList).

#include "team_data.h"
#include "unitlist.h"
#include "game_report.h"
#include "game_error.h"

struct ShutdownCell { void *head; void *tail; };
extern "C" {
extern unsigned char slot_34f164;
extern const char tacticsShutdownFile[], tacticsShutdownMessage[];
extern const char tacticsShutdownErrorFile[], tacticsShutdownErrorMessage[];
void __fastcall provisional_sub_56590(ShutdownCell *cell);
void __fastcall Mp_Shutdown();
void __fastcall Msg_ClearGlobalHandles();
void __fastcall GameMsg_Shutdown();
void __fastcall Blip_ClearLists();
void __fastcall Tile_Shutdown();
void __fastcall Build_Shutdown();
void __fastcall Units_Shutdown();
void __fastcall Ovl_Shutdown();
void __fastcall Build_FreeDefinitions();
void __fastcall provisional_sub_53b40();
void __fastcall Endcond_Shutdown();
void __fastcall AI_SpecialForcesClose();
void __fastcall AI_AIPClose();
void __fastcall Effects_Shutdown();
void __fastcall Region_Shutdown();
void __fastcall Damage_Shutdown();
void __fastcall Swave_Shutdown();
void __fastcall Weapon_Shutdown();
void __fastcall provisional_sub_6f50();
void __fastcall AnimTypes_Clear();
void __fastcall Explosions_Clear();
void __fastcall SortDisplay_FreeRows();
void __fastcall provisional_sub_68420();
void __fastcall Fog_Shutdown();
void __fastcall MapGrid_FreeRows();
void __fastcall provisional_sub_564b0();
void __fastcall Line_Shutdown();
void __fastcall Path_Shutdown();
void __fastcall PhaseEffect_Shutdown();
void __fastcall Vortex_Shutdown();
void __fastcall provisional_sub_22be0();
void __fastcall RegionGrid_ClearOnUnload();
}

extern "C" void __fastcall Tactics_ShutdownGame() {
    g_reportFile = tacticsShutdownFile;
    g_reportLine = 1251;
    Game_Report(16, tacticsShutdownMessage);
    if (!slot_34f164) {
        g_errorFile = tacticsShutdownErrorFile;
        g_errorLine = 1255;
        Game_Error(4, tacticsShutdownErrorMessage);
    }
    Mp_Shutdown();
    Msg_ClearGlobalHandles();
    GameMsg_Shutdown();
    Blip_ClearLists();
    Tile_Shutdown();
    Build_Shutdown();
    Units_Shutdown();
    Ovl_Shutdown();
    Build_FreeDefinitions();
    TeamData *team = g_teamData;
    do {
        int remaining;
        ShutdownCell *cell = reinterpret_cast<ShutdownCell *>(team->globalTrailPtrs);
        remaining = 30;
        do {
            provisional_sub_56590(cell++);
        } while (--remaining);
        UnitList_Clear(reinterpret_cast<UnitList *>(team->unknownE0 + 48));
        ++team;
    } while (team < g_teamData + 9);
    provisional_sub_53b40();
    Endcond_Shutdown();
    AI_SpecialForcesClose();
    AI_AIPClose();
    Effects_Shutdown();
    Region_Shutdown();
    Damage_Shutdown();
    Swave_Shutdown();
    Weapon_Shutdown();
    provisional_sub_6f50();
    AnimTypes_Clear();
    Explosions_Clear();
    SortDisplay_FreeRows();
    provisional_sub_68420();
    Fog_Shutdown();
    MapGrid_FreeRows();
    provisional_sub_564b0();
    Line_Shutdown();
    Path_Shutdown();
    PhaseEffect_Shutdown();
    Vortex_Shutdown();
    provisional_sub_22be0();
    RegionGrid_ClearOnUnload();
    slot_34f164 = 0;
}
