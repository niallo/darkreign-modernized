// LP64 override for src/shell_shutdown_resources.cpp (RVA 0x186c00, Shell_ShutdownResources).
// Matches ArchiveNode layout from src/archive_load_182da0.cpp on LP64.
struct ShellSoundState {
    int sampleId;
    int playbackId;
    int volume;
    int active;
};
struct ShellResourceNode {
#ifdef DR_PORT_LP64
    unsigned char type;
    unsigned char pad_01[3];
    char *menuItems[32];
    long textStartPos;
    long textLength;
    void *payload;
    int childCount;
    ShellResourceNode *children[32];
    ShellResourceNode *parent;
#else
    unsigned char unreviewedHeader[140];
    void *payload;
    int childCount;
    ShellResourceNode *children[1];
#endif
};
extern "C" {
void __fastcall Game_FreeSlot(void *slot);
void __fastcall Font_FreeBitmapCache();
void __fastcall Sound_StopState(ShellSoundState *sound);
void __fastcall Sound_ResetState(ShellSoundState *sound);
void __fastcall Shell_FreeFontSlot(int slot);
void __fastcall Shell_FreeResourceTree(ShellResourceNode *node);
void __fastcall Shell_ShutdownAnimationHook();
void __fastcall Redwin_Shutdown();
void __fastcall Shell_FreeGraphicsObjects();
extern ShellSoundState g_shellBridgeSound, g_shellBridgeTransitionSound;
extern ShellSoundState g_shellCreditsSound, g_shellMenuSounds[14];
extern void *g_shellCubeUp, *g_shellCubeDown, *g_shellCubeLeft, *g_shellCubeRight;
extern void *g_shellMouseDown, *g_shellMouseState, *g_shellArrowRight, *g_shellArrowLeft;
extern void *g_shellBaseResource;
extern unsigned char *g_redwinCurrentPalette;
extern void *g_shellCreditsPrimary, *g_shellCreditsSecondary;
extern void *g_shellCreditsExpansion, *g_shellCreditsAlternate;
extern ShellResourceNode *g_shellResourceRoot;
extern int g_singleByteText;
}
static inline void Shell_FreeAndClear(void *&resource) {
    if (resource) Game_FreeSlot(&resource);
    resource = 0;
}
extern "C" void __fastcall Shell_ShutdownResources() {
    Sound_StopState(&g_shellBridgeSound);
    Sound_StopState(&g_shellBridgeTransitionSound);
    Shell_FreeAndClear(g_shellMouseState);
    Shell_FreeAndClear(g_shellMouseDown);
    Shell_FreeAndClear(g_shellCubeRight);
    Shell_FreeAndClear(g_shellCubeLeft);
    Shell_FreeAndClear(g_shellCubeDown);
    Shell_FreeAndClear(g_shellCubeUp);
    Shell_FreeAndClear(g_shellArrowRight);
    Shell_FreeAndClear(g_shellArrowLeft);
    Shell_FreeAndClear(g_shellBaseResource);
    g_redwinCurrentPalette = 0;
    int slot;
    for (slot = 0; slot < 14; ++slot) Shell_FreeFontSlot(slot);
    if (g_shellCreditsPrimary) Game_FreeSlot(&g_shellCreditsPrimary);
    if (g_shellCreditsExpansion) Game_FreeSlot(&g_shellCreditsExpansion);
    if (g_shellCreditsSecondary) Game_FreeSlot(&g_shellCreditsSecondary);
    if (g_shellCreditsAlternate) Game_FreeSlot(&g_shellCreditsAlternate);
    Shell_ShutdownAnimationHook();
    Redwin_Shutdown();
    Shell_FreeGraphicsObjects();
    ShellResourceNode *root = g_shellResourceRoot;
    if (root) {
        if (root->payload) Game_FreeSlot(&root->payload);
        for (int child = 0; child < root->childCount; ++child)
            Shell_FreeResourceTree(root->children[child]);
        Game_FreeSlot(&root);
        g_shellResourceRoot = 0;
    }
    Sound_ResetState(&g_shellBridgeSound);
    Sound_ResetState(&g_shellBridgeTransitionSound);
    Sound_ResetState(&g_shellCreditsSound);
    for (slot = 0; slot < 14; ++slot) Sound_ResetState(&g_shellMenuSounds[slot]);
    if (g_singleByteText) Font_FreeBitmapCache();
}
