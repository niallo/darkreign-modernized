#include "retail_strings.h"
// GOG 2.1.0.46 decoded DKREIGN.EXE; queue names provisional_sub_<RVA>.
// Partial menu layout follows multimenubase_shutdown.cpp. Original class names
// remain uncertain; member ABI is ECX, with caller-supplied storage.
struct MultiMenuBase {
    int interfaceDirectory; void *backdrop; void *fonts[12];
    int reservedMenuState[5]; void *resourceBuffers[5];
    MultiMenuBase(); void InitResourceBuffers();
};
extern "C" {
extern int g_singleByteText, g_tacticsUsePrimarySession;
void __fastcall Font_InitBitmapCache(int);
void __fastcall Net_Done();
void __fastcall NetSession_Leave();
void __fastcall NetSession_Done();
void __fastcall Net_SetChatMessageCallback(void *);
}
// RVA 0x11f6c0: initializes only the backdrop, preserving all other storage.
MultiMenuBase::MultiMenuBase() { backdrop=0; }
// RVA 0x11f6d0: conditional shared cache init precedes five buffer resets (distinct from 0x11f920 MultiMenuBase::Init).
void MultiMenuBase::InitResourceBuffers() {
    if(g_singleByteText) Font_InitBitmapCache(0x6400);
    for(int index=0;index<5;++index) resourceBuffers[index]=0;
}
struct MenuScreenManager {
    virtual void reservedSlot0();
    virtual void reservedSlot1();
    virtual void reservedSlot2();
    virtual void reservedSlot3();
    virtual void reservedSlot4();
    virtual void reservedSlot5();
    virtual void reservedSlot6();
    virtual void reservedSlot7();
    virtual void reservedSlot8();
    virtual void reservedSlot9();
    virtual void reservedSlot10();
    virtual void reservedSlot11();
    virtual void reservedSlot12();
    virtual void reservedSlot13();
    virtual void reservedSlot14();
    virtual void reservedSlot15();
    virtual void reservedSlot16();
    virtual void reservedSlot17();
    virtual void reservedSlot18();
    virtual void reservedSlot19();
    virtual void reservedSlot20();
    virtual void reservedSlot21();
    virtual void reservedSlot22();
    virtual void reservedSlot23();
    virtual void reservedSlot24();
    virtual void reservedSlot25();
    virtual void reservedSlot26();
    virtual void reservedSlot27();
    virtual void reservedSlot28();
    virtual void reservedSlot29();
    virtual void reservedSlot30();
    virtual void reservedSlot31();
    virtual void reservedSlot32();
    virtual void reservedSlot33();
    virtual void reservedSlot34();
    virtual void reservedSlot35();
    virtual void setFocus(void *control);
    unsigned char reservedMenuFields[0x140];
    void *idleCallback; // +0x144, also called activeControl in older views
};
extern "C" {
extern MenuScreenManager *g_mmScreenManager;
// RVA 0x134210: clears idle state/focus before the session-mode branch.
void __fastcall MultiMenu_ShutdownSession() {
    g_mmScreenManager->idleCallback=0;
    g_mmScreenManager->setFocus(0);
    if(!g_tacticsUsePrimarySession) {
        Net_SetChatMessageCallback(0); NetSession_Leave(); Net_Done();
    } else NetSession_Done();
}
}
// Existing canonical RVA 0x30f200 symbol retained; field names describe reads.
struct MenuRandomMapInfo {
    short available; short reservedHeader; int width; int height;
    unsigned char reservedMapSettings[20]; short players;
};
extern "C" {
MenuRandomMapInfo g_provisional_30f200 = {};
extern const char g_chatRandomMapFormat[], g_chatRandomMapKey[];
extern const char g_chatRandomMapUnknown[], g_chatRandomMapNoMapKey[];
void __cdecl Localize_FormatString(const char *,char *,const char *,...);
// RVA 0x1464c0: signed player count; output buffer supplied in ECX.
void __fastcall MultiMenu_FormatRandomMap(char *output) {
    if(g_provisional_30f200.available)
        Localize_FormatString(DR_STR(g_chatRandomMapKey,"ChatRandomMapText"),output,
            DR_STR(g_chatRandomMapFormat,"RANDOM %dx%d %dplr"),
            g_provisional_30f200.width,g_provisional_30f200.height,
            g_provisional_30f200.players);
    else Localize_FormatString(DR_STR(g_chatRandomMapNoMapKey,"ChatRandomMapTextNoMap"),output,
            DR_STR(g_chatRandomMapUnknown,"RANDOM [Unknown]"));
}
extern int g_mmMessageContext;
extern const char g_activeNetUpdatePrompt[],g_activeNetUpdateKey[];
int __fastcall NetUpdate_CheckVersion();
void __fastcall NetUpdate_Download();
int __cdecl MultiMenu_ShowConfirmDialog(void *,const char *,const char *);
void __fastcall ActiveNet_ShowUpdateProgress(); // RVA 0x15ff40: constructs modal UI
// RVA 0x160260: only a current version returns true; confirmation code 27 downloads.
int __fastcall ActiveNet_EnsureCurrentVersion() {
    if(NetUpdate_CheckVersion()) return 1;
    if(MultiMenu_ShowConfirmDialog(&g_mmMessageContext,
        DR_STR(g_activeNetUpdateKey,"ActiveNetAskForUpdate"),
        DR_STR(g_activeNetUpdatePrompt,"You need to download the update to play on ActivLink"))==27) {
        NetUpdate_Download(); ActiveNet_ShowUpdateProgress();
    }
    return 0;
}
// Empty callback boundaries: stack cleanup establishes two stack slots, but
// receiver and argument meanings are unresolved. No return value is specified.
// RVAs 0x14e340, 0x14eaa0, 0x164470, 0x175be0, 0x1b0f50 respectively.
void __stdcall ChatList_IgnorePair(void *,void *) {}
void __stdcall InetAddressList_IgnorePair(void *,void *) {}
void __stdcall ModemPhoneList_IgnorePair(void *,void *) {}
void __stdcall ActiveNetList_IgnorePair(void *,void *) {}
void __stdcall UiTree_IgnorePair(void *,void *) {}
// RVA 0x18afe0: no reads or side effects; returns integer zero.
int __fastcall Redwin_DefaultModalResult() { return 0; }
// RVA 0x1a5070: one stack slot discarded, all registers preserved.
void __stdcall UiConfig_IgnoreValue(void *) {}
}
