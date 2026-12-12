// LP64 override for src/igievnt_set_net_pause_state.cpp (IgiEvnt_SetNetPauseState, RVA 0xc04c0).
// Fixes g_gameMsgPaused / g_gameMsgUnpaused to void * (64-bit message handles).

extern "C" {
void __cdecl GameMsg_PostFormatted(void *messageId, ...);
void __fastcall IgiZone_SetStatus(int zoneId, int status);
int __fastcall NetSession_IsActive(void);

extern int g_igizoneNetPausePending;
extern unsigned char g_igizoneNetPausePendingState;
extern const char *g_igizoneNetPausePendingActor;
extern void *g_gameMsgPaused;
extern void *g_gameMsgUnpaused;
extern int g_igiMapDragMode;
extern int g_igiListDragMode;
extern signed char slot_34f16f;

void __fastcall IgiEvnt_SetNetPauseState(const char *actorName, int paused) {
    if (NetSession_IsActive()) {
        if (slot_34f16f != paused) {
            if (!g_igizoneNetPausePending) {
                GameMsg_PostFormatted(paused ? g_gameMsgPaused : g_gameMsgUnpaused, actorName);
            }
            if (g_igiMapDragMode || g_igiListDragMode) {
                g_igizoneNetPausePending = 1;
                g_igizoneNetPausePendingState = (unsigned char)paused;
                g_igizoneNetPausePendingActor = actorName;
            } else {
                g_igizoneNetPausePending = 0;
            }
            slot_34f16f = (signed char)paused;
        }
    } else {
        g_igizoneNetPausePending = 0;
        slot_34f16f = (signed char)paused;
    }

    if (!g_igizoneNetPausePending) {
        IgiZone_SetStatus(2, paused ? 1 : 0);
    }
}
}
