// Retail RVA 0x8ca10 (26 B, [0x8ca10, 0x8ca2a)), profile vc42-squad.
// Legacy binding: @provisional_sub_8ca10@0.

extern "C" {
extern void *g_vortexBitmap;
extern void *g_vortexList;

void __fastcall Graph_FreeBitmap(void *bitmap);
void __fastcall Vortex_DestroyNode(void *node);
void __fastcall GLL_Destroy(void *list, void (__fastcall *destroyFn)(void *));
}

extern "C" void __fastcall Vortex_Shutdown(void) {
    Graph_FreeBitmap(&g_vortexBitmap);
    GLL_Destroy(g_vortexList, Vortex_DestroyNode);
}
