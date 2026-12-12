// Unit order reset wrapper at retail RVA 0xa0e40 (17 bytes).
//
// Retail forwards the same unit through Unit_StopMotion (RVA 0x42430) and then
// the order reset routine (RVA 0xa0d50).  Under the pinned VC4.2 /Gr profile the
// single pointer argument arrives in ECX; the callee keeps it in ESI across the
// first call and reloads ECX for the second.  Callers pass the unit in ECX and
// ignore the return value, so this is an ordinary __fastcall void function.
//
// The two callees are declared with the names already used by the surrounding
// recovered Unitmove.c translation unit: Unit_StopMotion is owned at RVA
// 0x42430 and provisional_sub_a0d50 is the provisional order-reset routine.

struct SquadMember;

extern "C" void __fastcall Unit_StopMotion(SquadMember *unit);
extern "C" void __fastcall provisional_sub_a0d50(SquadMember *unit);

extern "C" void __fastcall provisional_sub_a0e40(SquadMember *unit) {
    Unit_StopMotion(unit);
    provisional_sub_a0d50(unit);
}
