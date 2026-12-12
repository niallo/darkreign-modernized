// GOG 2.1.0.46 decoded DKREIGN.EXE; VC4.2 /Gr /G5 /O2 /Oy-.
// Names below describe observed effects; original source names are unknown.
#include "unit_state.h"
extern "C" {
int __fastcall provisional_sub_64100(BuildId *reference);
extern int g_gameSpeed, g_tacticsConfiguredSpeed, g_effectsCount;
extern int g_unitprocDefaultValue;
// Reuse the admitted callee identity; legacy name retained only for linkage.
int __fastcall provisional_Unitproc_c_routine_at_0x16fa0(SquadMember *, int, int);

// RVA 0x4410, queued provisional_sub_4410: source-building reference thunk.
int __fastcall Unit_HasSourceBuilding(SquadMember *unit) {
    return provisional_sub_64100(&unit->sourceBuilding);
}
// Empty hooks have no retail callers in the direct-call xref inventory.
// Their names deliberately express only the observed no-op, not lifecycle roles.
// RVA 0x5530, queued provisional_sub_5530.
void __cdecl Engine_EmptyHookAlpha() {}
// RVA 0x9e70, queued provisional_sub_9e70.
void __cdecl Engine_EmptyHookBeta() {}
// RVA 0xf570, queued provisional_sub_f570.
void __cdecl Engine_EmptyHookGamma() {}
// RVA 0x11700, queued provisional_sub_11700.
void __cdecl Tactics_CaptureConfiguredSpeed() { g_tacticsConfiguredSpeed = g_gameSpeed; }
// RVA 0x16340, queued provisional_sub_16340.
void __cdecl Effects_ResetCount() { g_effectsCount = 0; }
// RVA 0x19050, queued provisional_sub_19050: stack argument identity callback.
int __stdcall Unitproc_ReturnArgument(int argument) { return argument; }
// RVA 0x19060, queued provisional_sub_19060: ignores one stack argument.
void __stdcall Unitproc_IgnoreArgument(int argument) {}
// RVA 0x19460, queued provisional_sub_19460: another independent callback.
int __stdcall Unitproc_ReturnAlternateArgument(int argument) { return argument; }
// RVA 0x19470, queued provisional_sub_19470: single global load.
int __cdecl Unitproc_GetDefaultValue() { return g_unitprocDefaultValue; }
// RVA 0x23c30, queued provisional_sub_23c30.
void __cdecl Engine_EmptyHookDelta() {}
}
// Local evidence view: the shared UnitType still leaves this range unknown.
// Three dword trigger masks at +0xd04/+0xd08/+0xd0c; historical names unknown.
// Integration must promote these fields into the shared UnitType owner.
struct RetrainingTriggerType {
    unsigned char precedingTypeFields[0xd04];
    int relationshipFourTriggerMask, relationshipTwoTriggerMask, relationshipOneTriggerMask;
};
struct RetrainingTriggerUnit { RetrainingTriggerType *type; };
// RVA 0x17130, queued provisional_sub_17130; ECX receiver, EAX result.
extern "C" int __fastcall Unitproc_CheckRetrainingTriggers(RetrainingTriggerUnit *unit) {
    int result = provisional_Unitproc_c_routine_at_0x16fa0((SquadMember *)unit, unit->type->relationshipFourTriggerMask, 4);
    if (result) return result;
    result = provisional_Unitproc_c_routine_at_0x16fa0((SquadMember *)unit, unit->type->relationshipTwoTriggerMask, 2);
    if (result) return result;
    return provisional_Unitproc_c_routine_at_0x16fa0((SquadMember *)unit, unit->type->relationshipOneTriggerMask, 1);
}
