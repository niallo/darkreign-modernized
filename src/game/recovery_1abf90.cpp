// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0x1abf90 (97 bytes).
// Queue symbol: provisional_sub_1abf90.
// Polls keyboard queue when idle, pops pending key event into control state,
// sets eventType = 0xd, and invokes optional callback.

struct KeyEvent {
    int code;
    signed char type;
    signed char modifiers;
    char pad06[2];
};

extern "C" int __fastcall Key_PeekEvent(KeyEvent* outEvent);
extern "C" void __fastcall Key_PopEvent(KeyEvent* outEvent);

typedef void (*UiKeyCallbackFn)();

struct UiKeyInput {
    unsigned char pad00[0xa8];
    int keyType;                  // +0xa8
    int keyCode;                  // +0xac
    int keyModifiers;             // +0xb0
    unsigned char padb4[0x7c];
    int eventType;                // +0x130
    unsigned char pad134[0x68];
    UiKeyCallbackFn onKeyCallback; // +0x19c

    void PollKeyEvent();
};

void UiKeyInput::PollKeyEvent() {
    if (eventType == 0) {
        KeyEvent ev;
        if (Key_PeekEvent(&ev) != 0) {
            Key_PopEvent(&ev);
            eventType = 0xd;
            keyType = ev.type;
            keyCode = ev.code;
            keyModifiers = ev.modifiers;
            if (onKeyCallback != 0) {
                onKeyCallback();
            }
        }
    }
}
