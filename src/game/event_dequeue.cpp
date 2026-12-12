// GOG 2.1.0.46 DKREIGN.EXE RVA [0x64520, 0x64597) (119 B).
// Existing queue symbol @Event_Dequeue@12; ECX tail, EDX head, RET 4.
#include <string.h>

extern "C" {
void __fastcall Game_FreeSlot(void *slot);
}

#include <stdint.h>
struct PendingEvent {
    uint32_t flags;
    int32_t x;
    int32_t y;
    uint32_t mouseWord;
    uint8_t ascii;
    int32_t scanCode;
    uint32_t modifiers;
    uint32_t mouseButtonEvent;
    PendingEvent *next;
};

extern "C" int __fastcall Event_Dequeue(
    PendingEvent **tail, PendingEvent **head, PendingEvent *event)
{
    PendingEvent *oldHead;
    if (!*head) {
        return 0;
    }
    memcpy(event, *head, sizeof(*event));
    if (!(*head)->next) {
        Game_FreeSlot(head);
        *head = 0;
        *tail = 0;
        return 1;
    }
    oldHead = *head;
    *head = oldHead->next;
    Game_FreeSlot(&oldHead);
    return 1;
}
