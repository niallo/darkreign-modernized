// GOG 2.1.0.46 DKREIGN.EXE. Assigned queue provenance: provisional_sub_<RVA>.
// Local views follow existing multimenu_run.cpp; complete class identities remain open.
typedef void (__fastcall *MultiMenuIdleCallback)();
struct MultiMenuScreenManager {
    virtual void reserved00(); virtual void reserved04();
    virtual void reserved08(); virtual void reserved0c();
    virtual void reserved10(); virtual void reserved14();
    virtual void reserved18(); virtual void reserved1c();
    virtual void reserved20(); virtual void shutdownLoop();
    virtual void prepareLoop(); virtual void cleanupLoop();
    virtual void reserved30(); virtual void reserved34();
    virtual void runLoop(); virtual void reserved3c();
    virtual void reserved40(); virtual int dispatchPair(int eventCode, int value);
    unsigned char reservedFields[0x134];
    int requestedScreen; // +0x138
    int reservedScreen;
    unsigned int flags; // +0x140
    MultiMenuIdleCallback idleCallback; // +0x144
    void ClearFlags(unsigned int mask) { flags &= ~mask; }
};
struct MultiMenuBase {
    const char *interfaceDirectory;
    MultiMenuScreenManager *screenManager;
    void *fonts[12]; int reserved38[5]; void *resourceBuffers[5];
    void Init(); void Shutdown(); void Run(); int DispatchPair(int eventCode,int value);
};
struct MultiMenuSelectionControl {
    unsigned char reservedFields[0x9c]; int selection;
    void SetSelection(int value);
};
struct MultiMenuPlayerSlot {
    unsigned char reservedFields[0x16]; unsigned char state;
};
extern "C" {
MultiMenuScreenManager *g_mmScreenManager = {};
MultiMenuPlayerSlot *g_multiMenuPlayerSlots[8] = {};
extern int g_singleByteText, g_tacticsUsePrimarySession;
void __fastcall Font_InitBitmapCache(int);
void __fastcall MultiMenu_DefaultIdle();
void __fastcall ActiveNet_PollCallback();
void __fastcall Net_Done();
void __fastcall NetServer_Done();
int __fastcall Net_IsEventSignaled();
}
// RVA 0x1201e0: queue provisional_sub_1201e0; member receiver in ECX.
void MultiMenuBase::Run() {
    if(g_singleByteText) Font_InitBitmapCache(0x6400);
    for(int index=0;index<5;++index) resourceBuffers[index]=0;
    Init(); screenManager->prepareLoop();
    if(!g_tacticsUsePrimarySession) g_mmScreenManager->idleCallback=MultiMenu_DefaultIdle;
    screenManager->runLoop(); screenManager->cleanupLoop(); screenManager->shutdownLoop();
    Shutdown();
}
// RVA 0x120440: forwards both stack arguments; callee and wrapper pop eight bytes.
int MultiMenuBase::DispatchPair(int eventCode,int value) {
    return screenManager->dispatchPair(eventCode,value);
}
// RVA 0x128310: queue provisional_sub_128310; descriptive field name only.
void MultiMenuSelectionControl::SetSelection(int value) { selection=value; }
extern "C" {
// RVA 0x1465d0; state categories 2,3,4, without assigning unproven enum labels.
int __fastcall MultiMenu_IsSlotInSession(int slot) {
    unsigned char state=g_multiMenuPlayerSlots[slot]->state & 7;
    if(state==2 || state==3 || state==4) return 1;
    return 0;
}
// RVA 0x152c00
int __fastcall MultiMenuInternet_StopNetwork() {
    Net_Done(); g_mmScreenManager->idleCallback=0; return 1;
}
// RVA 0x16adf0
int __fastcall MultiMenuModem_ClearIdle() {
    g_mmScreenManager->idleCallback=0; return 1;
}
// RVA 0x16c5a0: preserve the event-dependent mutation order.
void __fastcall MultiMenuModem_CheckNetworkEvent() {
    if(Net_IsEventSignaled()) {
        MultiMenuScreenManager *manager=g_mmScreenManager;
        manager->ClearFlags(2);
        manager->requestedScreen=0x17;
    }
}
// RVA 0x172100
int __fastcall MultiMenuSerial_StopNetwork() {
    g_mmScreenManager->idleCallback=0; Net_Done(); return 1;
}
// RVA 0x1751a0
int __fastcall MultiMenuActiveNet_StopNetwork() {
    Net_Done(); g_mmScreenManager->idleCallback=0; return 1;
}
// RVA 0x177ca0
int __fastcall MultiMenuActiveNetLobby_StopServer() {
    NetServer_Done(); g_mmScreenManager->idleCallback=ActiveNet_PollCallback; return 1;
}
// RVA 0x1831e0: byte unsignedness is required for extended characters.
int __fastcall Text_IsPrintableEscape(const unsigned char *text) {
    unsigned char current=*text;
    if(current<0x20) return 0;
    if(current!='\\') return 1;
    current=text[1];
    if(current=='s' || current=='t' || current=='\\') return 1;
    return 0;
}
// RVA 0x183210: excludes terminator/sentinel and backslash-digit sequences.
int __fastcall Text_IsNonNumericEscape(const unsigned char *text) {
    unsigned char current=*text;
    if(current<=1) return 0;
    if(current!='\\') return 1;
    current=text[1];
    if(current>='0' && current<='9') return 0;
    return 1;
}
}
