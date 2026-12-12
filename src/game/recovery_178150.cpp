// Clean-room recovery of MultiMenu_OnActiveNetLobbyBack
// Retail RVA: 0x178150, size: 0x96 (150 bytes)
// Queue symbol: provisional_sub_178150

extern "C" {
    int __fastcall NetSession_IsConnected(void);  // RVA 0x191cb0
    void __fastcall NetServer_Done(void);         // RVA 0x195820
    void __fastcall ActiveNet_Shutdown(void);     // RVA 0x15c5c0
    void __fastcall ActiveNet_PollCallback(void); // RVA 0x15c610 (unbound)
}

struct MultiMenuScreenManager {
    virtual void vslot00();
    virtual void vslot01();
    virtual void vslot02();
    virtual void vslot03();
    virtual void vslot04();
    virtual void vslot05();
    virtual void vslot06();
    virtual void vslot07();
    virtual void vslot08();
    virtual void vslot09();
    virtual void vslot10();
    virtual void vslot11();
    virtual void vslot12();
    virtual void vslot13();
    virtual void vslot14();
    virtual void vslot15();
    virtual void vslot16();
    virtual void vslot17();
    virtual void vslot18();
    virtual void vslot19();
    virtual void vslot20();
    virtual void vslot21();
    virtual void vslot22();
    virtual void vslot23();
    virtual void vslot24();
    virtual void vslot25();
    virtual void vslot26();
    virtual void activateScreen(void *screen);   // vtable +0x6c
    virtual void deactivateScreen(void *screen); // vtable +0x70

    unsigned char pad04[0x140];
    void (__fastcall *pollCallback)(void);       // +0x144
};

extern "C" {
    extern MultiMenuScreenManager *g_mmScreenManager; // RVA 0x30f44c
    extern void *g_mmActiveNetScreen;                 // RVA 0x30f688
    extern void *g_mmMainScreen;                      // RVA 0x30fa98
    extern void *g_mmActiveNetLobbyScreen;            // RVA 0x30fba8
}

extern "C" int __fastcall MultiMenu_OnActiveNetLobbyBack(
    void *control,
    int eventId,
    void *eventParam)
{
    (void)control;
    (void)eventParam;

    if (eventId == 0x12) {
        if (NetSession_IsConnected()) {
            NetServer_Done();
            g_mmScreenManager->pollCallback = ActiveNet_PollCallback;
            g_mmScreenManager->deactivateScreen(g_mmActiveNetLobbyScreen);
            g_mmScreenManager->activateScreen(g_mmActiveNetScreen);
            return 0;
        }
        NetServer_Done();
        g_mmScreenManager->pollCallback = ActiveNet_PollCallback;
        ActiveNet_Shutdown();
        g_mmScreenManager->deactivateScreen(g_mmActiveNetLobbyScreen);
        g_mmScreenManager->activateScreen(g_mmMainScreen);
    }

    return 0;
}
