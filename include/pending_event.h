#pragma once

#include <cstddef>
#include <cstdint>

// Shared by SDL, the shell and in-game dispatch. The link is part of the
// object copied out by Event_Dequeue, including on 64-bit hosts.
struct PendingEvent {
    uint32_t flags;
    int32_t x, y;
    uint32_t mouseWord;
    uint8_t ascii;
    int32_t scanCode;
    uint32_t modifiers;
    uint32_t mouseButtonEvent;
    PendingEvent *next;
};
static_assert(offsetof(PendingEvent, scanCode) == 0x14);
static_assert(offsetof(PendingEvent, next) == 0x20);
static_assert(sizeof(PendingEvent) == 0x20 + sizeof(void *));

extern "C" {
extern PendingEvent *g_eventQueueHead, *g_eventQueueTail;
void Event_CollectPending(PendingEvent **tail, PendingEvent **head);
int Event_Dequeue(PendingEvent **tail, PendingEvent **head, PendingEvent *event);
}
