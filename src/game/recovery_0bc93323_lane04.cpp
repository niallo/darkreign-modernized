#include "game_tables.h"
// GOG 2.1.0.46 DKREIGN.EXE; vc42-squad recovery.
#include "linklist.h"
#include "aibuild_plan.h"
#include "retail_strings.h"

// Aibuild.c transport-list view. Names inferred from neighboring diagnostic
// strings: unassigned transports, assigned transports, then building transport
// bookkeeping. This local view leaves the unrelated team prefix unknown.
struct AibuildTransportLists {
    unsigned char unknownPrefix[0x288];
    LinkList unassignedTransports;
    LinkList assignedTransports;
    LinkList buildingTransports;
};

extern "C" {
// Queue provenance: provisional_sub_4a860 / 4a870, 4aa30 / 4aa40,
// 4add0 / 4ade0. Each wrapper adjusts ECX and tail-calls the named list owner.
void __fastcall Aibuild_InitUnassignedTransports(AibuildTransportLists *team)
{ List_Init(&team->unassignedTransports); }
void __fastcall Aibuild_ClearUnassignedTransports(AibuildTransportLists *team)
{ List_Clear(&team->unassignedTransports); }
void __fastcall Aibuild_InitAssignedTransports(AibuildTransportLists *team)
{ List_Init(&team->assignedTransports); }
void __fastcall Aibuild_ClearAssignedTransports(AibuildTransportLists *team)
{ List_Clear(&team->assignedTransports); }
void __fastcall Aibuild_InitBuildingTransports(AibuildTransportLists *team)
{ List_Init(&team->buildingTransports); }
void __fastcall Aibuild_ClearBuildingTransports(AibuildTransportLists *team)
{ List_Clear(&team->buildingTransports); }

// RVA 0x4b5a0 / 0x4b5b0 (provisional_sub_4b5a0 / 4b5b0).
// Flag purpose remains unknown; use the canonical shared field without
// inventing a more specific interpretation of the request-state flag.
void __fastcall Aibuild_SetRequestStateFlag(AibuildTeam *team)
{ team->unknown2f8 = 1; }
int __fastcall Aibuild_GetRequestStateFlag(AibuildTeam *team)
{ return team->unknown2f8; }

// RVA 0x4c580 (provisional_sub_4c580): isolated RET, no known incoming
// direct calls. Signature is minimal; retail consumes no arguments.
void __fastcall Aibuild_NoOperation() {}

// RVA 0x558c0 / 0x558f0 (provisional_sub_558c0 / 558f0).
// Matches the existing Direction_GetCosSin fixed-point conversion. Signed
// right shift relies on the pinned VC4.2 x86 arithmetic-shift behavior.
float __fastcall Direction_GetSin(int direction)
{ unsigned int index = ((direction >> 6) / 256) & 1023;
  return g_directionCosTable[(256 - index) & 1023]; }
float __fastcall Direction_GetCos(int direction)
{ int index = ((direction >> 6) / 256) & 1023;
  return g_directionCosTable[index]; }

extern const char retail_source_path_001dead4[];
extern const char g_aiPartsUnreachableCondition[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
// RVA 0x584e0 (provisional_sub_584e0), Ai_parts.c line 244.
// No incoming direct call was supplied; semantic name describes the body.
void __fastcall AiParts_AssertUnreachable()
{ DR_ASSERT_FILE_AT(244, retail_source_path_001dead4,
    "D:\\Dev\\Projects\\DarkReign\\Ai_parts.c",
    g_aiPartsUnreachableCondition, "1 == 0"); }
}
