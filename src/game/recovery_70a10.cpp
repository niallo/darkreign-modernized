// Port LP64 override for src/recovery_70a10.cpp (Team_UpdateTimers).
// Uses canonical LP64 g_teamData[i].unknown254 + 0x0c/0x10/0x14 (i386 +0x260..+0x268)
// instead of detached 32-bit 0x274-stride team_storage_3613b0.
#include "team_data.h"

extern "C" {
extern int g_viewTeam;
extern void *g_msgEmpCommsDisabled;
extern void *g_msgEmpCommsRestored;

void __fastcall Gamemsg_Play(void *msgId);
void __fastcall Team_UpdateTimers(void);
}

void __fastcall Team_UpdateTimers(void) {
    for (int i = 0; i < 9; i++) {
        int &empRestoreTimer = *reinterpret_cast<int *>(g_teamData[i].unknown254 + 0x0c);
        int &empDisableTimer = *reinterpret_cast<int *>(g_teamData[i].unknown254 + 0x10);
        int &cooldownTimer   = *reinterpret_cast<int *>(g_teamData[i].unknown254 + 0x14);
        if (cooldownTimer != 0) {
            cooldownTimer--;
        }
        if (empDisableTimer != 0) {
            if (--empDisableTimer == 0 && g_viewTeam == i) {
                Gamemsg_Play(g_msgEmpCommsDisabled);
            }
        } else if (empRestoreTimer != 0) {
            if (--empRestoreTimer == 0 && g_viewTeam == i) {
                Gamemsg_Play(g_msgEmpCommsRestored);
            }
        }
    }
}
