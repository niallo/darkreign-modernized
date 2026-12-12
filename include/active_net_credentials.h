#ifndef DR_ACTIVE_NET_CREDENTIALS_H
#define DR_ACTIVE_NET_CREDENTIALS_H

#include "editor_string.h"

// GOG 2.1.0.46 DKREIGN.EXE. Shared by the join-game and join-room
// password edit controls (ActiveNetJGEdPW and ActiveNetJREdPW).
// Initialized at RVA 0x1536d0 and destroyed by the exit callback at 0x153730.
extern "C" EditorString g_activeNetJoinPassword; // RVA 0x30f948

#endif
