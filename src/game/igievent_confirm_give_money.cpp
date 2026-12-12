// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb85f0,0xb8662).
// Descriptive bound alias IgiEvent_ConfirmGiveMoney; original spelling unknown.
#include <stdlib.h>
#include "team_data.h"

// Same 12-byte record view as the read-only IgiEvent_GiveMoney owner.
// No shared alliance-slot header exists; parent may promote this declaration.
struct IgiAllianceSlot {
    int active;
    int team;
    int reserved;
};
extern "C" {
extern int g_igiAllianceSelectedRow;
extern char g_igiGiveMoneyText[];
extern IgiAllianceSlot g_igiAllianceSlots[];
extern int g_viewTeam;
extern void *g_igiInsufficientFundsEffect;
void __fastcall Orders_GiveMoney(int fromTeam, int toTeam, int amount);
int __fastcall Gamemsg_Play(void *message);
}

extern "C" void __fastcall IgiEvent_ConfirmGiveMoney(int confirmed)
{
    if (confirmed) {
        int amount = atoi(g_igiGiveMoneyText);
        if (amount > 0 && g_igiAllianceSelectedRow != -1 &&
            g_igiAllianceSlots[g_igiAllianceSelectedRow].active) {
            if (g_teamData[g_viewTeam].funds >= amount) {
                Orders_GiveMoney(g_viewTeam,
                    g_igiAllianceSlots[g_igiAllianceSelectedRow].team, amount);
            } else {
                Gamemsg_Play(g_igiInsufficientFundsEffect);
            }
        }
    }
}
