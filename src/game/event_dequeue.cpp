#include "pending_event.h"
// GOG 2.1.0.46 DKREIGN.EXE RVA [0x64520, 0x64597) (119 B).
// Existing queue symbol @Event_Dequeue@12; ECX tail, EDX head, RET 4.
#include <string.h>

extern "C" {
void __fastcall Game_FreeSlot(void *slot);
}

#include <stdint.h>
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
