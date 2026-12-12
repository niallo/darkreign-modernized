// GOG 2.1.0.46 DKREIGN.EXE; semantic names describe observed effects.
// Queue provisional_sub names and credits_helper aliases are replaced on
// parent admission, not duplicated in shared bindings by this worker.
#include "header_settings.h"
#include "projectile.h"
#include <stdlib.h>
struct Building;
extern "C" {
extern SaveHeader g_saveHeader; // RVA 0x318668; shared directory/name fields.
extern unsigned g_saveFlags;
extern char g_saveLastPath[];
extern char g_consoleToken[]; // mutable parser buffer, not a literal string.
extern int g_igizoneNetPausePending;
void __fastcall Msg_ClearGlobalHandles(); // claimed RVA 0x90780
void __fastcall Build_RemoveInstance(Building *, int); // claimed RVA 0xc9750

// RVA 0x90170; queue @provisional_sub_90170@0.
unsigned __fastcall Save_GetHeaderDirectory() { return g_saveHeader.directory; }
// RVA 0x90180; queue @provisional_sub_90180@0.
char *__fastcall Save_GetHeaderName() { return g_saveHeader.name; }
// RVA 0x90190; queue @provisional_sub_90190@0.
// VC4.2 x86 arithmetic signed right shift is required; unsigned left shift
// followed by signed conversion preserves bit 3 without signed overflow.
int __fastcall Save_GetDeferredLoadMask() { return (int)(g_saveFlags << 28) >> 31; }
// RVA 0x901a0; queue @provisional_sub_901a0@0.
char *__fastcall Save_GetLastPath() { return g_saveLastPath; }
// RVA 0x90980; queue @provisional_sub_90980@0; startup reset thunk.
void __fastcall Msg_InitializeGlobalHandles() { Msg_ClearGlobalHandles(); }
// RVA 0x95ad0; queue @credits_helper_11@0.
char *__fastcall Console_GetToken() { return g_consoleToken; }
// RVA 0x95ae0; queue @credits_helper_12@0.
int __fastcall Console_GetTokenInteger() { return atoi(g_consoleToken); }
// RVA 0xad390; queue provisional_sub_ad390; progress-adjacent no-op hook.
// Original name and subsystem ownership remain uncertain.
void __fastcall Interface_EmptyProgressHook() {}
// RVA 0xc03d0; queue @provisional_sub_c03d0@0.
void __fastcall Igizone_ResetNetworkPause() { g_igizoneNetPausePending = 0; }
// RVA 0xc03e0; queue @provisional_sub_c03e0@0; shutdown hook.
void __fastcall Igizone_ShutdownNetworkPause() {}
// RVA 0xc0a90; shared target storage uses its established first word.
void __fastcall Target_Clear(ProjectileTarget *target) { target->words[0] = 0; }
// RVA 0xc9730; release argument EDX=1, caller's ECX preserved.
void __fastcall Building_Destroy(Building *building) { Build_RemoveInstance(building, 1); }
}
