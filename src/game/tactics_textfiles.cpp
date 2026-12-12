#include "game_report.h"

typedef void (__fastcall *Progress)(const char *);
typedef int (__fastcall *ReadFile)(const char *, int);

extern "C" {
void __fastcall provisional_sub_63ac0();
void __fastcall Gamemsg_InitHandles();
void __fastcall provisional_mp_55550();
void __fastcall provisional_sub_10000(const char *, int, ReadFile);
extern char g_terrainEffectsFile[13];
int __fastcall Tfovl_LoadFile(const char *, int);
extern char g_overlayEffectsFile[13];
int __fastcall provisional_sub_61960(const char *, int);
extern char g_animationFile[13];
int __fastcall provisional_sub_5f910(const char *, int);
extern char g_damageFile[13];
int __fastcall Tfweapon_LoadDamageTable(const char *, int);
extern char g_weaponFile[13];
int __fastcall Tfweapon_LoadWeaponDefinition(const char *, int);
extern char g_unitsFile[13];
int __fastcall Tfunit_LoadUnitTypes(const char *, int);
extern char g_overlayFile[13];
int __fastcall provisional_sub_61a10(const char *, int);
extern char g_buildFile[13];
int __fastcall Tfbuild_LoadBuildingTypes(const char *, int);
extern char g_generalFile[13];
int __fastcall Tfgen_LoadSettings(const char *, int);
}

extern "C" const char loadingEffects[] = "Loading .. Effects";
extern "C" const char loadingOverlayEffects[] = "Loading .. Overlay Effects";
extern "C" const char loadingAnimations[] = "Loading .. Animations";
extern "C" const char loadingDamage[] = "Loading .. Damage";
extern "C" const char loadingWeapons[] = "Loading .. Weapons";
extern "C" const char loadingUnits[] = "Loading .. Units";
extern "C" const char loadingOverlays[] = "Loading .. Overlays";
extern "C" const char loadingBuildings[] = "Loading .. Buildings";
extern "C" const char loadingGeneral[] = "Loading .. General";
extern "C" const char retail_source_path_001c67e0[] = "D:\\Dev\\Projects\\DarkReign\\Tactics.c";
extern "C" const char textProcessingCompleted[] = "Text file processing completed";

static inline void announce(Progress progress, const char *message)
{
    if (progress)
        progress(message);
}

extern "C" void __fastcall Tactics_LoadTextFiles(Progress progress)
{
    provisional_sub_63ac0();
    Gamemsg_InitHandles();

    announce(progress, loadingEffects);
    provisional_sub_10000(g_terrainEffectsFile, 1, Tfovl_LoadFile);
    announce(progress, loadingOverlayEffects);
    provisional_sub_10000(g_overlayEffectsFile, 1, provisional_sub_61960);
    announce(progress, loadingAnimations);
    provisional_sub_10000(g_animationFile, 1, provisional_sub_5f910);
    announce(progress, loadingDamage);
    provisional_sub_10000(g_damageFile, 1, Tfweapon_LoadDamageTable);
    announce(progress, loadingWeapons);
    provisional_sub_10000(g_weaponFile, 1, Tfweapon_LoadWeaponDefinition);
    announce(progress, loadingUnits);
    provisional_sub_10000(g_unitsFile, 1, Tfunit_LoadUnitTypes);
    provisional_mp_55550();
    announce(progress, loadingOverlays);
    provisional_sub_10000(g_overlayFile, 1, provisional_sub_61a10);
    announce(progress, loadingBuildings);
    provisional_sub_10000(g_buildFile, 1, Tfbuild_LoadBuildingTypes);
    announce(progress, loadingGeneral);
    provisional_sub_10000(g_generalFile, 0, Tfgen_LoadSettings);

    g_reportFile = retail_source_path_001c67e0;
    g_reportLine = 2454;
    Game_Report(0x2000, textProcessingCompleted);
}
