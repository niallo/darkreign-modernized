// Provisional ABI-only view for GOG DKREIGN.EXE RVA 0x4f6b0.
// Caller supplies ECX and EDX; retail stores a pointer at byte offset 0xf0.
// The slot view does not establish an original aggregate layout or class name.
extern "C" {
extern const char condition_1d8be0[];
extern const char path_1d8bec[];
extern const char condition_1d8c10[];
extern const char path_1d8c28[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall provisional_Aibuild_c_routine_at_0x4f6b0(void **owner, void *value)
{
    if (!owner) Game_Assert(5115, path_1d8bec, condition_1d8be0);
    if (!value) Game_Assert(5116, path_1d8c28, condition_1d8c10);
    owner[0xf0 / sizeof(void *)] = value;
}
}

// Recovery candidate for GOG 2.1.0.46 DKREIGN.EXE RVA 0x4f6f0 (39 bytes),
// decoded from the retail body and the admitted sibling at RVA 0x4f6b0.
//
// Retail passes one pointer in ECX, asserts it non-null using the condition
// string "the_team" and the Aibuild.c path at line 5129, then clears the
// pointer-sized slot at byte offset 0xf0. The two direct callers at RVAs
// 0x477a65 and 0x477cdd set ECX and pop no stack arguments, so the callee's
// register parameter and RET agree with a one-argument __fastcall function.
// Whether the original source spells this as a free function or a member
// function (ECX = this) is not established; this candidate keeps the
// ABI-only view and does not invent an aggregate or class name.
extern "C" {
extern const char condition_1d8c4c[];
extern const char path_1d8c58[];
void __fastcall Game_Assert(int line, const char *file, const char *condition);

void __fastcall provisional_Aibuild_c_routine_at_0x4f6f0(void **owner)
{
    if (!owner)
        Game_Assert(5129, path_1d8c58, condition_1d8c4c);
    // The adjacent admitted setter at 0x4f6b0 writes a pointer in this slot.
    owner[0xf0 / sizeof(void *)] = 0;
}
}
