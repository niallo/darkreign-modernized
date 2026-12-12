// GOG 2.1.0.46 decoded DKREIGN.EXE. Names describe observed operations;
// original function names are unknown. Queue provenance: provisional_sub_<RVA>.
#include "genllist_types.h"
#include "path_search_heap.h"
#include "game_error.h"
#include "retail_strings.h"

// Local layouts not currently modeled by a shared header.
struct TacticsUpdateClock {
    unsigned mode;
    unsigned interval;
    unsigned reserved[2];
    unsigned lastUpdate;
};
struct AddressEntry {
    char name[64];
    char address[64];
    AddressEntry *next;
    AddressEntry *previous;
};
struct OverlayEffect {
    char *name;
    short width, height;
    unsigned char *pairs;
};
extern "C" {
int __fastcall Input_IsScanCodeDown(int scanCode);
void __fastcall Engine_PumpMessages();
void __fastcall IgiEvnt_ProcessEvents();
void __fastcall IgiDisp_UpdateDisplay();
void __fastcall Game_FreeSlot(void **slot);
void __cdecl Game_Report(int category, const char *format, ...);
extern unsigned char *g_searchDebugGenerations;
extern int pathFMax, pathFMin, pathGMax, pathGMin;
extern const char *g_reportFile;
extern int g_reportLine;
extern const char retail_1c3798[], pathStatsFormat[];
extern unsigned char g_playBackOrders;
extern unsigned g_orderSkip, g_gameTick;
extern int g_tacticsMaxUpdatesPerFrame;
__declspec(dllimport) unsigned long __stdcall timeGetTime();
extern const char retail_source_path_001c69f8[], addressBookLabel[];
extern int g_tacticsConfiguredSpeed, g_gameSpeed;
extern unsigned g_gameTickStep, g_gameLastTick;
unsigned __fastcall Timer_GetRate();
extern GenList *g_overlayEffectList;
void __fastcall provisional_sub_6ac30(GenList *list);
OverlayEffect *__fastcall provisional_sub_6a7a0(GenList *list);

// RVA 0x5f20, queue provisional_sub_5f20: space-key press/release barrier.
void __fastcall Input_WaitForSpaceCycle()
{
    while (!Input_IsScanCodeDown(0x39)) {
        Engine_PumpMessages();
        IgiEvnt_ProcessEvents();
        IgiDisp_UpdateDisplay();
    }
    while (Input_IsScanCodeDown(0x39))
        Engine_PumpMessages();
}
// RVA 0x6be0, queue provisional_sub_6be0. FreeSlot takes the address of
// the allocation slot; first release the contiguous cell allocation.
void __fastcall PathSearch_ReleaseRowsAndReport()
{
    if (g_pathSearchRows) {
        Game_FreeSlot((void **)g_pathSearchRows);
        Game_FreeSlot((void **)&g_pathSearchRows);
        g_pathSearchRows = 0;
    }
    if (g_searchDebugGenerations) {
        Game_FreeSlot((void **)&g_searchDebugGenerations);
        g_searchDebugGenerations = 0;
    }
    g_reportFile = DR_STR(retail_1c3798, "D:\\Dev\\Projects\\DarkReign\\Pathsrch.c");
    g_reportLine = 120;
    Game_Report(64, DR_STR(pathStatsFormat, "(gmin,gmax) = (%d,%d), (fmin,fmax) = (%d,%d)"),
                pathGMin, pathGMax, pathFMin, pathFMax);
}
// RVA 0x11040, queue provisional_sub_11040. Unsigned elapsed arithmetic,
// signed update limit; the retail return is an AL boolean.
unsigned char __fastcall Tactics_ShouldRunTimedUpdate(TacticsUpdateClock *clock, int updates)
{
    if (g_playBackOrders && g_gameTick < g_orderSkip) return 1;
    unsigned now = timeGetTime();
    if (now - clock->lastUpdate < clock->interval) return 0;
    if (updates < g_tacticsMaxUpdatesPerFrame) {
        clock->lastUpdate += clock->interval;
        return 1;
    }
    clock->lastUpdate += clock->interval;
    if (now - clock->lastUpdate > clock->interval)
        clock->lastUpdate = now - clock->interval;
    return 0;
}
// RVA 0x112f0, queue provisional_sub_112f0. previous is deliberately untouched;
// Game_Error is allowed to return, as in retail (then null access faults).
AddressEntry *__fastcall Tactics_CreateAddressEntry()
{
    AddressEntry *entry = (AddressEntry *)Game_Allocate(sizeof(AddressEntry));
    if (!entry) {
        g_errorFile = DR_STR(retail_source_path_001c69f8, "D:\\Dev\\Projects\\DarkReign\\Tactics.c");
        g_errorLine = 3249;
        Game_Error(3, DR_STR(addressBookLabel, "addressbook"));
    }
    entry->name[0] = 0;
    entry->address[0] = 0;
    entry->next = 0;
    return entry;
}
// RVA 0x11710, queue provisional_sub_11710. Preserve two distinct timer calls.
void __fastcall Tactics_ConfigureTickTiming()
{
    int speed = g_tacticsConfiguredSpeed;
    if (speed <= 1) speed = 1;
    if (speed >= 60) speed = 60;
    g_gameSpeed = speed;
    if ((Timer_GetRate() * (unsigned)g_gameSpeed) / 1000 < 1)
        g_gameTickStep = 1;
    else
        g_gameTickStep = (Timer_GetRate() * (unsigned)g_gameSpeed) / 1000;
    g_gameLastTick = timeGetTime();
}
// RVA 0x16350, queue provisional_sub_16350. Free the name, pair buffer,
// and finally the effect record; preserve the global list itself.
void __fastcall Effects_ClearOverlayEntries()
{
    if (g_overlayEffectList) {
        provisional_sub_6ac30(g_overlayEffectList);
        while (g_overlayEffectList->count) {
            OverlayEffect *effect = provisional_sub_6a7a0(g_overlayEffectList);
            Game_FreeSlot((void **)&effect->name);
            Game_FreeSlot((void **)&effect->pairs);
            Game_FreeSlot((void **)&effect);
        }
    }
}
}
