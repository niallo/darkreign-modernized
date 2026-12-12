// GOG 2.1.0.46 DKREIGN.EXE; queue RVA provenance recorded per body.
#include <stddef.h>
#include <string.h>
#include "building_full.h"
#include "file_record.h"
#include "unit.h"
struct TextReader;
#ifdef DR_PORT_LP64
static_assert(offsetof(FileRecord, flags) == 10, "FileRecord::flags LP64 offset");
static_assert(offsetof(FileRecord, payload) == 16, "FileRecord::payload LP64 offset");
#endif
extern "C" {
unsigned __fastcall Tfparse_ExpectEmptyParens(TextReader *);
void __fastcall UnitAct_ResetMove(void *);
void __fastcall UnitAct_OrderUnmorph(void *);
void __fastcall Ai_BootTeam(int);
void __fastcall provisional_Unitact_c_routine_at_0xa1ff0(void *, int);
void __fastcall Build_RemoveInstance(Building *, int);
void __fastcall Game_FreeSlot(Building **);
Building *g_buildingFreeList = {};
extern int g_buildingAllocatedCount;
extern unsigned char g_igiBuildHighlightPending;
// RVA 0x9ad10: transparent parser dispatch tail.
unsigned __fastcall Tfparse_DispatchEmptyParens(TextReader *reader) { return Tfparse_ExpectEmptyParens(reader); }
// RVA 0xaab20: buffer capacity includes the terminating NUL; capacity >= 1.
void __fastcall Text_FillSpaces(char *buffer, unsigned capacity) {
    --capacity;
    memset(buffer, ' ', capacity);
    buffer[capacity] = 0;
}
// RVA 0xad5f0: request redraw/highlight processing.
void __fastcall Igi_RequestBuildHighlight() { g_igiBuildHighlightPending = 1; }
// RVA 0xc37c0: free-list successor must be captured before freeing the head.
void __fastcall Build_ReleaseFreeList() {
    if (g_buildingFreeList) {
        do {
            Building *next = g_buildingFreeList->nextGlobal;
            Game_FreeSlot(&g_buildingFreeList);
            g_buildingFreeList = next;
            --g_buildingAllocatedCount;
        } while (g_buildingFreeList);
    }
}
// RVA 0xc9740: ordinary removal, mode zero.
void __fastcall Build_RemoveDefault(Building *building) { Build_RemoveInstance(building, 0); }
// RVA 0xce920 / 0xcedb0: action dispatch tails.
void __fastcall UnitAct_DispatchResetMove(void *unit) { UnitAct_ResetMove(unit); }
void __fastcall UnitAct_DispatchUnmorph(void *unit) { UnitAct_OrderUnmorph(unit); }
// RVA 0xcff10: unsigned byte promotion of event team (FileRecord::flags).
void __fastcall Ai_DispatchBootTeam(FileRecord *event) { Ai_BootTeam(event->flags); }
// RVA 0xcff40: receiver remains ECX; EDX is replaced with unsigned event mode (FileRecord::payload[0]).
void __fastcall UnitAct_DispatchOrderMode(void *unit, FileRecord *event) {
    provisional_Unitact_c_routine_at_0xa1ff0(unit, event->payload[0]);
}
}
extern "C" {
void __fastcall Unit_ToggleAlternateType(SquadMember *);
void __fastcall provisional_sub_6cdf0(SquadMember *);
void __fastcall provisional_sub_a0d50(SquadMember *);
// RVA 0xa50c0: only perform the transformation at a movement endpoint.
void __fastcall UnitAct_ToggleAlternateAtMoveEndpoint(SquadMember *unit) {
    unsigned char progress = unit->unknown1c8[0x1da - 0x1c8];
    if (!progress || progress == 100) {
        Unit_ToggleAlternateType(unit);
        provisional_sub_a0d50(unit);
    }
}
// RVA 0xa50f0: apply the alternate transformation effect, then follow up.
void __fastcall UnitAct_TransformEffectAtMoveEndpoint(SquadMember *unit) {
    unsigned char progress = unit->unknown1c8[0x1da - 0x1c8];
    if (!progress || progress == 100) {
        provisional_sub_6cdf0(unit);
        provisional_sub_a0d50(unit);
    }
}
}
// RVA 0xad6a0 indexes the existing team-data owner (RVA 0x3611a0),
// stride 0x274. Its 30 trail slots start at +0x120 (RVA 0x3612c0).
// This local view is provisional; no additional storage or RVA alias is owned.
struct TeamTrailSlot { void *head; int count; };
struct TeamTrailState {
#ifdef DR_PORT_LP64
    unsigned char precedingTeamState[312];
    TeamTrailSlot trailSlots[30];
    unsigned char remainingTeamState[904 - 792];
#else
    unsigned char precedingTeamState[0x120];
    TeamTrailSlot trailSlots[30];
    unsigned char remainingTeamState[0x64];
#endif
};
#ifdef DR_PORT_LP64
static_assert(sizeof(TeamTrailState) == 904, "TeamTrailState LP64 stride");
#endif
extern "C" {
extern TeamTrailState g_teamData[9];
int __fastcall provisional_sub_56630(TeamTrailSlot *, void *, void *, void *, void *);
int __fastcall Team_FindEmptyTrailSlot(int team) {
    TeamTrailSlot *slot = g_teamData[team].trailSlots;
    int index;
    for (index = 0; index < 30; ++index, ++slot) {
        if (!provisional_sub_56630(slot, 0, 0, 0, 0)) return index;
    }
    return -1;
}
}
