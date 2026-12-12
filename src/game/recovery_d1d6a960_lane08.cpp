// GOG 2.1.0.46 DKREIGN.EXE; vc42-squad recovery of twelve small entries.
#include "unitlist_layout.h"
#include "projectile.h"
#include "unit_id.h"
#include "save_block.h"
#include "genllist_types.h"
#include <math.h>

struct Unit;
struct MlstringTable;
struct SoundQueue;
// Legacy dependency spellings are retained exclusively for existing COFF identities.
#define Aibuild_ReleaseResourceLists provisional_Aibuild_c_routine_at_0x4b2b0
#define g_regionList regions_330334
#define g_fixedAllocationHead provisional_head_235708
extern "C" {
extern MlstringTable *g_mlstringTables;
extern GenList *g_regionList;
extern volatile unsigned g_reportCategoryMask;
extern SoundQueue g_messageSoundQueue;
extern SaveBlock *g_fixedAllocationHead, *g_dynamicAllocationHead, *g_currentBlock;
int __fastcall Unit_CheckShotCandidate(Unit *, ProjectileTarget *, int);
void __fastcall Aibuild_ReleaseResourceLists();
GenList *__fastcall GLL_Create();
int __fastcall Sound_PlayNextQueued(SoundQueue *);
int __fastcall Sound_AllocChannel(SoundQueue *);

// RVA 0x405a0, queue @sub_405a0@0: clear the Mlstring.c table head.
void __fastcall Mlstring_InitTables() { g_mlstringTables = 0; }
// RVA 0x41550: forward both register arguments and a zero stack flag.
int __fastcall Unit_CheckShotCandidateDefault(Unit *unit, ProjectileTarget *target)
{ return Unit_CheckShotCandidate(unit, target, 0); }
// RVA 0x4f1e0: existing resource-list cleanup tail wrapper.
void __fastcall Aibuild_FreeResourceLists() { Aibuild_ReleaseResourceLists(); }
// RVA 0x53d70: unsigned count below one.
int __fastcall UnitList_IsEmpty(const UnitList *list) { return list->count == 0; }
// RVA 0x54250: node begins with the UnitId consumed by the shared resolver.
SquadMember *__fastcall UnitList_GetFirst(const UnitList *list)
{ return list->head ? UnitId_GetUnit((UnitId *)list->head) : 0; }
// RVA 0x55890: x87 square root intrinsic under pinned VC4.2.
#pragma intrinsic(sqrt)
double __fastcall AimVector_Length(const AimVector *vector)
{ return sqrt(vector->x * vector->x + vector->y * vector->y); }
// RVA 0x56000, queue @provisional_sub_56000@0: initialize region list.
void __fastcall Regions_InitList() { g_regionList = GLL_Create(); }
// RVA 0x62350: returns the masked bits, not a normalized boolean.
unsigned __fastcall Debug_IsFlagEnabled(unsigned flags) { return g_reportCategoryMask & flags; }
// RVA 0x63a40: queue address is the channel handle prefix for sound routines.
int __fastcall Gamemsg_UpdateSoundQueue() { return Sound_PlayNextQueued(&g_messageSoundQueue); }
// RVA 0x63ab0, queue @provisional_sub_63ab0@0: startup allocates queue channel.
int __fastcall Gamemsg_InitSoundQueue() { return Sound_AllocChannel(&g_messageSoundQueue); }
// RVAs 0x66220/0x66230: traversal resets return the new cursor in EAX.
SaveBlock *__fastcall FirstGlobal() { return g_currentBlock = g_fixedAllocationHead; }
SaveBlock *__fastcall FirstLocal() { return g_currentBlock = g_dynamicAllocationHead; }
}
