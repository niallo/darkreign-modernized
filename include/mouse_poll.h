#pragma once

#include "win32_shims/windows.h"

struct MousePollPacket {
    DWORD kind;
    DWORD time;
    LONG x;
    LONG y;
    DWORD unknown;
    int buttons;
    unsigned char modifiers;
};

struct MouseEventQueue {
    MousePollPacket packets[64];
    int capacity;
    int nextWrite;
    int nextRead;
    int count;
};

extern "C" {
extern MouseEventQueue g_mouseEventQueue;

int __fastcall Mouse_QueuePacket(MouseEventQueue *queue, const MousePollPacket *packet);
int __fastcall Mouse_PopPacket(MousePollPacket *packet);
int __fastcall Mouse_PeekPacket(MousePollPacket *packet);
void __fastcall Mouse_ClearPacketQueue();
void __fastcall Mouse_TranslatePollPoint(LONG *x, LONG *y);
void __fastcall Mouse_SamplePollPoint(LONG *x, LONG *y, int *buttons);
}
