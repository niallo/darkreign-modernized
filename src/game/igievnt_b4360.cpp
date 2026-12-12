// GOG 2.1.0.46 DKREIGN.EXE, RVA [0xb4360, 0xb445c) (252 bytes).
// Queue provisional symbol: sub_b4360 (Igievnt.c).
// Sends an in-game chat message to all enabled human alliance slots and echoes
// it locally; when the local team's communications are restricted without
// bypass (EMP/minimap restriction), garbles the message in place first.
// Original function and helper names remain provisional.

#include "retail_strings.h"
#include "team_data_full.h"

struct IgiAllianceSlot {
    int active;
    int team;
    int available;
};

extern "C" {
extern int g_viewTeam;                         // RVA 0x34d664 (legacy _d_34d664)
IgiAllianceSlot g_igiAllianceSlots[7] = {};  // RVA 0x3474a8
extern char g_igiChatMessageFormat[];          // RVA 0x1f9c34: "%s : %s"

unsigned int __fastcall Random_NextClockSeeded(unsigned int range); // RVA 0x946d0
int __fastcall NetSlot_ForTeam(int team);                           // RVA 0x1901f0
int __fastcall NetSlot_IsPlayer(int slot);                          // RVA 0x18ff00
int __fastcall Net_SendMessageToSlot(int slot, int flags, const char *message); // RVA 0x18d460
const char *__fastcall provisional_sub_23d0(int team);               // RVA 0x23d0 (legacy @provisional_sub_23d0@4)
void __cdecl IgiMsg_Printf(const char *fmt, ...);                   // RVA 0x5420 (legacy _provisional_sub_5420)
}

extern "C" void __fastcall IgiEvent_SendChatMessage(char *message)
{
    int team = g_viewTeam;
    if (!g_teamData[team].minimapRestrictionBypass && g_teamData[team].minimapRestricted) {
        char *cursor = message;
        while (*cursor != '\0') {
            if (Random_NextClockSeeded(100) < 20) {
                switch (Random_NextClockSeeded(100) / 25) {
                case 0:
                    *cursor = '?';
                    break;
                case 1:
                    *cursor = ';';
                    break;
                case 2:
                    *cursor = '#';
                    break;
                case 3:
                    *cursor = '@';
                    break;
                default:
                    *cursor = '%';
                    break;
                }
            } else {
                *cursor ^= 3;
            }
            ++cursor;
        }
    }

    for (int i = 0; i < 7; ++i) {
        if (g_igiAllianceSlots[i].active &&
            NetSlot_IsPlayer(NetSlot_ForTeam(g_igiAllianceSlots[i].team)) &&
            g_igiAllianceSlots[i].available) {
            Net_SendMessageToSlot(NetSlot_ForTeam(g_igiAllianceSlots[i].team), 0, message);
        }
    }

    IgiMsg_Printf(DR_STR(g_igiChatMessageFormat, "%s : %s"),
                  provisional_sub_23d0(g_viewTeam),
                  message);
}
