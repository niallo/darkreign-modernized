#pragma once

#pragma pack(push, 1)
struct KeyEvent {
    int scanCode;
    unsigned char ascii;
    unsigned char modifiers;
};
#pragma pack(pop)

struct KeyEventQueue {
    KeyEvent events[64];
    int capacity;
    int tail;
    int head;
    int count;
};

extern "C" {
extern KeyEventQueue g_keyEventQueue;

int __fastcall Key_PopEvent(KeyEvent *out);
int __fastcall Key_PeekEvent(KeyEvent *out);
void __fastcall Key_ClearEvents();
}
