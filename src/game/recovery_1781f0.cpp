// Retail RVA: 0x1781f0 (82 B), profile: vc42-squad
// Queue symbol: provisional_sub_1781f0 -> @MultiMenu_OnActiveNetLobbyExit@12

struct MultiMenuScreenManager {
    virtual void Slot00();
    virtual void Slot04();
    virtual void Slot08();
    virtual void Slot0C();
    virtual void Slot10();
    virtual void Slot14();
    virtual void Slot18();
    virtual void Slot1C();
    virtual void Slot20();
    virtual void Slot24();
    virtual void Slot28();
    virtual void Slot2C();
    virtual void Slot30();
    virtual void Slot34();
    virtual void Slot38();
    virtual void Slot3C();
    virtual void Slot40();
    virtual void Slot44();
    virtual void Slot48();
    virtual void Slot4C();
    virtual void Slot50();
    virtual void Slot54();
    virtual void Slot58();
    virtual void Slot5C();
    virtual void Slot60();
    virtual void Slot64();
    virtual void Slot68();
    virtual void ActivateScreen(void* screen);
    virtual void DeactivateScreen(void* screen);

    unsigned char pad04[0x130];
    int activeState;
    unsigned char pad138[0x08];
    unsigned int flags;
    void (__fastcall *onUpdate)();

    void Stop() {
        activeState = 0;
        flags &= ~1u;
    }
};

extern "C" {
void __fastcall NetServer_Done();
void __fastcall ActiveNet_Shutdown();
void __fastcall ActiveNet_PollCallback();

extern MultiMenuScreenManager* g_mmScreenManager;
extern void* g_mmActiveNetLobbyScreen;
extern int g_runMode;

int __fastcall MultiMenu_OnActiveNetLobbyExit(void* sender, int event, int param) {
    (void)sender;
    (void)param;

    if (event == 0x12) {
        NetServer_Done();
        g_mmScreenManager->onUpdate = ActiveNet_PollCallback;
        ActiveNet_Shutdown();
        g_mmScreenManager->DeactivateScreen(g_mmActiveNetLobbyScreen);
        g_runMode = 0;
        g_mmScreenManager->Stop();
    }
    return 0;
}
}
