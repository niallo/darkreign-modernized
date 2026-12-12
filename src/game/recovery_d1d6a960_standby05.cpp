#include "state_views.h"
// GOG 2.1.0.46 DKREIGN.EXE; vc42-squad, VC++ 4.2.
// Partial record views preserve unknown storage; no ownership of data is claimed.
extern "C" {
extern int enabled;                       // existing _enabled, RVA 0x2113c4
extern int rounds;                        // existing _rounds, RVA 0x314128
extern int g_netRoundIntervalMs;          // RVA 0x315920
void __fastcall Net_StopThread();         // claimed RVA 0x18d1f0
void __fastcall Mouse_UnfreezeCursor();   // claimed RVA 0x86cd0
void __fastcall Mouse_SetDoubleClickEnabled(int enabled);

// RVA 0x1938b0; queue @provisional_sub_1938b0@0. Parent must rename
// the legacy binding and its callers atomically, rather than add an alias.
void __fastcall NetRound_StopThread() { Net_StopThread(); }
// RVA 0x193bd0: all four bytes of the existing enabled state.
int __fastcall NetRound_IsActive() { return enabled; }
// RVA 0x193d00: ECX is the rate, no stack arguments.
void __fastcall Timer_SetRate(int milliseconds) { g_netRoundIntervalMs = milliseconds; }
// RVA 0x193d10: address of existing size-plus-orders storage, not its value.
int *__fastcall NetRound_GetLocalOrders() { return &g_netRoundLocalOrdersSize; }
// RVA 0x193d20.
int __fastcall NetRound_GetCurrentRound() { return rounds; }
// RVA 0x195850; queue provisional_sub_195850. Callers 0x175a61 and
// 0x175a7b pass the inline storage at receiver+0xbc for text drawing.
// Element type and original class identity remain unknown; this is address identity.
void *__fastcall InlineText_GetAddress(void *storage) { return storage; }
// RVA 0x1abf70; queue provisional_sub_1abf70. Ordered cursor calls.
void __fastcall TiDesktop_RestoreCursorInput() {
    Mouse_UnfreezeCursor();
    Mouse_SetDoubleClickEnabled(1);
}
}

// Layout agrees with PanelLink in src/ui_list_box_draw.cpp.
struct UiConfigNode {
    const void **vtable;
    UiConfigNode *nextSibling;
    UiConfigNode *firstChild;
    UiConfigNode *parent;
};
class UiConfigTree {
public:
    const void **vtable;
    UiConfigNode *rootNode;
    int nodeCount;
    UiConfigNode *currentNode;
    void LeaveSection();
};
// RVA 0x1a5060: null current node is unchanged, otherwise ascend one parent.
void UiConfigTree::LeaveSection() {
    if (currentNode) currentNode = currentNode->parent;
}

struct UiControl;
// Partial TiWindow view from src/ti_window_set_focus_control.cpp.
struct TiWindow {
    unsigned char header[0x40];
    UiControl *focusPath[10];
    int focusPathCount;
    unsigned char reserved6c[0x24];
    UiControl **focusPathPtr;
    UiControl *focusControl;
    UiControl *GetFocusControl();
};
// RVA 0x1ac7d0; queue provisional_sub_1ac7d0. No direct callers;
// focus-field identity follows setter at 0x1b02f0, not nearby list layouts.
UiControl *TiWindow::GetFocusControl() { return focusControl; }

// +0x19c is invoked without arguments at 0x1abfea in PollKeyEvent.
// Its original owner class remains uncertain; use that observed callback role.
typedef void (*UiKeyCallbackFn)();
struct UiKeyInput {
    unsigned char inputState[0xa8];
    int keyType;
    int keyCode;
    int keyModifiers;
    unsigned char reservedb4[0x7c];
    int eventType;
    unsigned char reserved134[0x68];
    UiKeyCallbackFn onKeyCallback;
    UiKeyCallbackFn GetKeyCallback();
};
// RVA 0x1ac960; queue provisional_sub_1ac960; paired setter at 0x1ac940.
UiKeyCallbackFn UiKeyInput::GetKeyCallback() { return onKeyCallback; }
