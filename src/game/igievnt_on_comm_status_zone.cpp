// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xb83a0, 0xb846e) (206 bytes).
// Queue symbol: @IgiEvnt_OnCommStatusZone@4 (Igievnt.c).
// Handles draw, invalidate, and click events for the alliance/comm status zone (0x46):
// maps mouse clicks to an alliance row and relation column (1/2/4) and queues a
// relationship order for the local view team.

#include "igizone.h"

struct IgiAllianceSlot {
    int active;
    int team;
    int available;
};

extern "C" {
extern int g_igiInputEventType;                // RVA 0x346fc0
extern int g_igiMouseX;                        // RVA 0x346f58
extern int g_igiMouseY;                        // RVA 0x346f5c
extern IgiAllianceSlot g_igiAllianceSlots[7];  // RVA 0x3474a8
extern int g_viewTeam;                         // RVA 0x34d664

void __fastcall IgiDisp_DrawAllianceZones(int zoneId);                  // RVA 0x2e2d0
void __fastcall Orders_QueueRelationship(int team, int target, int rel); // RVA 0xd4280
}

extern "C" void __fastcall IgiEvnt_OnCommStatusZone(int eventCode)
{
    switch (eventCode) {
    case 0:
        IgiDisp_DrawAllianceZones(0x46);
        break;
    case 1:
        IgiZone_Invalidate(0x46);
        break;
    case 2:
        if (g_igiInputEventType == 0x200) {
            int col = (g_igiMouseX - zones[0x46].lx) / 22;
            int row = (g_igiMouseY - zones[0x46].ly) / 18;
            if (g_igiAllianceSlots[row].active) {
                int relation;
                switch (col) {
                case 0:
                    relation = 1;
                    break;
                case 1:
                    relation = 2;
                    break;
                case 2:
                    relation = 4;
                    break;
                }
                Orders_QueueRelationship(g_viewTeam, g_igiAllianceSlots[row].team, relation);
            }
        }
        break;
    }
}
