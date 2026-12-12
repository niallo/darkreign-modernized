// Retail RVA 0x8f690 (30 B, [0x8f690, 0x8f6ae)), profile vc42-squad.
// Legacy binding: @sub_8f690@0.

extern "C" {
extern unsigned int g_saveFlags;
}

extern "C" void __fastcall Save_ResetDefaultFlags(void) {
    g_saveFlags |= 0x2u;
    g_saveFlags &= ~0x4u;
    g_saveFlags &= ~0x8u;
}
