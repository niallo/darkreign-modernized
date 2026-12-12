// Clean-room reconstruction of DKREIGN.EXE RVA 0xc03f0 (size 205 bytes, [0xc03f0, 0xc04bd))
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
//
// Semantics:
// Polls a deferred network pause/unpause state transition when a network session
// is active and g_igizoneNetPausePending == 1. Applies the pending pause state
// (updating the pause flag, triggering MSG_PAUSED / MSG_UNPAUSED when not already
// pending, re-deferring if either IGI overlay/modal flag is active, and updating
// Igizone zone 2 status when the pending transition completes).

extern "C" {
// Existing bound / claimed symbols (config/bindings.json, config/claims.json):
int __fastcall NetSession_IsActive(void);                          // RVA 0x18d400 (@NetSession_IsActive@0)
void __cdecl GameMsg_PostFormatted(void *msg, ...);                              // RVA 0x63960  (_f_63960; Gamemsg trigger)
void __fastcall IgiZone_SetStatus(int zoneId, int status); // RVA 0x66ad0  (@provisional_Igizone_66ad0@8)
extern int g_igiMapDragMode;                                             // RVA 0x343ce8 (_igi_343ce8)
extern int g_igiListDragMode;                                             // RVA 0x343cec (_igi_343cec)
extern signed char slot_34f16f;                           // RVA 0x34f16f (_research_slot_34f16f; pause state flag)

// Proposed new semantic data bindings (.data):
extern int g_igizoneNetPausePending;                               // RVA 0x317a7c
extern unsigned char g_igizoneNetPausePendingState;                // RVA 0x317a80
extern const char *g_igizoneNetPausePendingActor;                  // RVA 0x317a84
extern void *g_gameMsgPaused;                                      // RVA 0x31838c ("MSG_PAUSED" handle, init at 0x90480)
extern void *g_gameMsgUnpaused;                                    // RVA 0x318390 ("MSG_UNPAUSED" handle, init at 0x9048f)
}

static __inline int Igizone_UpdateNetPausePending(const char *actorName, int pauseState) {
    if (NetSession_IsActive()) {
        if ((int)slot_34f16f == pauseState) {
            return g_igizoneNetPausePending;
        }
        if (!g_igizoneNetPausePending) {
            if (pauseState) {
                GameMsg_PostFormatted(g_gameMsgPaused, actorName);
            } else {
                GameMsg_PostFormatted(g_gameMsgUnpaused, actorName);
            }
        }
        if (g_igiMapDragMode || g_igiListDragMode) {
            g_igizoneNetPausePendingState = (unsigned char)pauseState;
            g_igizoneNetPausePendingActor = actorName;
            slot_34f16f = (signed char)pauseState;
            return 1;
        }
        slot_34f16f = (signed char)pauseState;
        return 0;
    }
    slot_34f16f = (signed char)pauseState;
    return 0;
}

static __inline void Igizone_ApplyNetPauseState(const char *actorName, int pauseState) {
    g_igizoneNetPausePending = Igizone_UpdateNetPausePending(actorName, pauseState);
    if (!g_igizoneNetPausePending) {
        if (pauseState) {
            IgiZone_SetStatus(2, 1);
        } else {
            IgiZone_SetStatus(2, 0);
        }
    }
}

extern "C" void __fastcall Igizone_PollDeferredNetPause(void) {
    if (NetSession_IsActive() && g_igizoneNetPausePending == 1) {
        Igizone_ApplyNetPauseState(g_igizoneNetPausePendingActor, (int)g_igizoneNetPausePendingState);
    }
}
