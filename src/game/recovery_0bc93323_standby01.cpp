// GOG 2.1.0.46 DKREIGN.EXE, decoded preferred base 0x00400000.
// These leaf callbacks occur in g_tiWindowVtable (RVA 0x1b3a78).
// Semantic names describe observed effects, not recovered original names.
// No receiver or argument is read; parameter types and original calling
// convention beyond stack cleanup remain unknown. Explicit C ABI projections
// preserve the machine effects without asserting a TiWindow class layout.

// RVA [0x1b0f60, 0x1b0f63), queue provisional_sub_1b0f60.
// Vtable +0x10 (entry RVA 0x1b3a88); clears EAX, no stack arguments popped.
extern "C" int __cdecl TiWindow_QueryDefaultStatus()
{
    return 0;
}

// RVA [0x1b0fe0, 0x1b0fe3), queue provisional_sub_1b0fe0.
// Vtable +0x84 (entry RVA 0x1b3afc); no effects except popping one stack word.
// The unused incoming ECX (possible receiver) is preserved.
extern "C" void __stdcall TiWindow_IgnorePrimaryNotification(unsigned long notification)
{
}

// RVA [0x1b0ff0, 0x1b0ff3), queue provisional_sub_1b0ff0.
// Vtable +0x88 (entry RVA 0x1b3b00); same effects as the preceding callback.
extern "C" void __stdcall TiWindow_IgnoreSecondaryNotification(unsigned long notification)
{
}
