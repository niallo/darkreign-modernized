/*
 * Retail RVA: 0x95330 (48 bytes)
 * Provisional queue symbol: provisional_sub_95330
 * Pumps engine messages until a key event with a non-zero ascii code is popped.
 */

struct KeyEvent {
    int code;
    unsigned char ascii;
    unsigned char pad[3];
};

extern "C" {
void __fastcall Engine_PumpMessages(void);
int __fastcall Key_PeekEvent(KeyEvent *ev);
void __fastcall Key_PopEvent(KeyEvent *ev);
}

extern "C" unsigned char __fastcall Key_WaitForChar(void) {
    KeyEvent ev;
    unsigned char ch = 0;

    do {
        Engine_PumpMessages();
        if (Key_PeekEvent(&ev)) {
            Key_PopEvent(&ev);
            ch = ev.ascii;
        }
    } while (ch == 0);

    return ch;
}
