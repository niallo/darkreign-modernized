// Retail target: GOG 2.1.0.46 DKREIGN.EXE [0xb47b0, 0xb48df) (303 B)
// Symbol: @IgiEvnt_OnNetStatusZone@4 (profile: vc42-squad)
//
// Zone 2 (network pause / status overlay) event callback registered by
// IgiEvnt_InitMainZones (0xbde40, push 0x4b47b0 at 0x4bdf58).
// Handles:
//   - eventType == 0: invalidate and redraw zone 2.
//   - eventType == 2: on input event 0x80 with key code 0x1d (Ctrl/Pause prefix),
//     peeks the pending event queue for key code 0x45 (Pause), dequeues it, and
//     unpauses the game (broadcasting unpause if a net session is active,
//     posting g_gameMsgUnpaused, clearing/deferring g_igizoneNetPausePending,
//     and hiding zone 2 via IgiZone_SetStatus(2, 0)).

#include "retail_strings.h"

struct IgiPendingEvent {
    int field00;

    int field04;

    int field08;

    int field0c;

    int field10;
    int keyCode;
    int field18;

    int field1c;

    void *next;
};

extern "C" {

void __fastcall IgiZone_Invalidate(int zoneId);                                           // RVA 0x28e80
void __fastcall Igidisp_DrawZone(int zoneId);                                             // RVA 0x2cb50
void __cdecl GameMsg_PostFormatted(void *messageId, const char *actorName);                 // RVA 0x63960
int __fastcall Event_PeekPending(void *queueHead, IgiPendingEvent *outEvent);             // RVA 0x64500
void __fastcall Event_Dequeue(void **queueHead, void **queueTail, IgiPendingEvent *outEvent); // RVA 0x64520
void __fastcall IgiZone_SetStatus(int zoneId, int status);                                // RVA 0x66ad0
int __fastcall NetSession_IsActive(void);                                                 // RVA 0x18d400
void __fastcall NetSession_BroadcastPause(int paused);                                    // RVA 0x18d5a0

extern void *g_eventQueueHead;                      // RVA 0x1e2f40
extern void *g_eventQueueTail;                      // RVA 0x1e2f44
extern const char g_igiEvntNetStatusEmptyActor[];   // RVA 0x1f9c3c ("")
extern int g_igizoneNetPausePending;                // RVA 0x317a7c
extern unsigned char g_igizoneNetPausePendingState; // RVA 0x317a80
extern const char *g_igizoneNetPausePendingActor;   // RVA 0x317a84
extern void *g_gameMsgUnpaused;                     // RVA 0x318390
extern int g_igiMapDragMode;                        // RVA 0x343ce8
extern int g_igiListDragMode;                       // RVA 0x343cec
extern int g_igiInputEventType;                     // RVA 0x346fc0
extern int g_igiEventKeyCode;                       // RVA 0x346fc8
extern signed char slot_34f16f;            // RVA 0x34f16f (game paused flag)

}

static inline void UnpauseGameFromNetStatusZone(const char *actorEmptyStr)
{
    if (g_igiMapDragMode || g_igiListDragMode) {
        return;
    }

    if (NetSession_IsActive()) {
        NetSession_BroadcastPause(0);
    }

    if (NetSession_IsActive()) {
        if (slot_34f16f != 0) {
            if (!g_igizoneNetPausePending) {
                GameMsg_PostFormatted(g_gameMsgUnpaused, actorEmptyStr);
            }
            if (g_igiMapDragMode || g_igiListDragMode) {
                g_igizoneNetPausePending = 1;
                g_igizoneNetPausePendingState = 0;
                g_igizoneNetPausePendingActor = actorEmptyStr;
            } else {
                g_igizoneNetPausePending = 0;
            }
            slot_34f16f = 0;
        }
    } else {
        g_igizoneNetPausePending = 0;
        slot_34f16f = 0;
    }

    if (!g_igizoneNetPausePending) {
        IgiZone_SetStatus(2, 0);
    }
}

extern "C" void __fastcall IgiEvnt_OnNetStatusZone(int eventType)
{
    IgiPendingEvent pendingEvent;

    switch (eventType) {
    case 0:
        IgiZone_Invalidate(2);
        Igidisp_DrawZone(2);
        break;

    case 2:
        if (g_igiInputEventType == 0x80 && g_igiEventKeyCode == 0x1d) {
            if (Event_PeekPending(g_eventQueueHead, &pendingEvent) && pendingEvent.keyCode == 0x45) {
                Event_Dequeue(&g_eventQueueHead, &g_eventQueueTail, &pendingEvent);
                UnpauseGameFromNetStatusZone(DR_STR(g_igiEvntNetStatusEmptyActor, ""));
            }
        }
        break;
    }
}
