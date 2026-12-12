// GOG 2.1.0.46 DKREIGN.EXE RVA [0x85c10, 0x85c7a) (106 bytes).
// Queue provenance: provisional_sub_85c10.
// Semantic name: Mouse_DequeuePacket (original name unknown).
#include "win32_shims/windows.h"

#include "mouse_poll.h"

extern "C" int __fastcall Mouse_DequeuePacket(MouseEventQueue *queue, MousePollPacket *packet)
{
    if (!queue->count) {
        return 0;
    }

    *packet = queue->packets[queue->nextRead];
    if (queue->capacity - queue->nextRead == 1) {
        queue->nextRead = 0;
    } else {
        ++queue->nextRead;
    }
    --queue->count;
    return 1;
}
