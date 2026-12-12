#include "redwin_control.h"

extern "C" {
extern void *g_shellArchiveControls[20];
int __fastcall Redwin_SendMessage(void *, unsigned long, unsigned long, unsigned long, unsigned long, unsigned long);
void *__fastcall Game_Allocate(unsigned int bytes);
int __fastcall Engine_PumpMessages();

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x1831a0; queue provisional_sub_1831a0.
// Message 2 destroys each occupied archive control before clearing its slot.
void __fastcall Shell_DestroyArchiveControls() {
    void **control = g_shellArchiveControls;
    do {
        if (*control) {
            Redwin_SendMessage(*control, 2, 0, 0, 0, 0);
            *control = 0;
        }
        ++control;
    } while (control < g_shellArchiveControls + 20);
}

// RVA 0x189340; queue provisional_sub_189340. Half-open signed draw rectangle.
// Integer sums intentionally retain the pinned VC4.2 32-bit wrap semantics.
int __fastcall Redwin_ContainsDrawPoint(RedwinControl *control, int x, int y) {
    if (x >= control->drawX && y >= control->drawY &&
        control->drawX + control->drawWidth > x &&
        control->drawY + control->drawHeight > y)
        return 1;
    return 0;
}

// RVA 0x18b4d0; queue provisional_sub_18b4d0. Allocation forwarding thunk.
void *__fastcall Redwin_Allocate(unsigned int bytes) { return Game_Allocate(bytes); }
// RVA 0x1abf80; queue provisional_sub_1abf80. Message-pump forwarding thunk.
int __fastcall Frontend_PumpMessages() { return Engine_PumpMessages(); }
}
