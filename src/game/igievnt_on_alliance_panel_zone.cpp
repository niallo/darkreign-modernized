// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0xb3c90 (256 bytes, [0xb3c90, 0xb3d90))
// Symbol: @IgiEvnt_OnAlliancePanelZone@4 (profile: vc42-squad)

#include "igizone.h"
#include "team_data_full.h"

extern "C" {
extern unsigned char g_igiViewTeamByte;   // RVA 0x343d90
extern int g_igiInputMouseX;              // RVA 0x346fb8
extern int g_igiInputMouseY;              // RVA 0x346fbc
extern int g_igiInputEventType;           // RVA 0x346fc0
extern int g_viewTeam;                    // RVA 0x34d664
extern unsigned char g_mpOptionDisabled;  // RVA 0x34f175

unsigned char __fastcall Team_HasMutualRelationship(int first, int second, int relation);

void __fastcall IgiEvnt_OnAlliancePanelZone(int eventCode) {
    switch (eventCode) {
    case 0:
        IgiZone_Invalidate(0x26);
        Igidisp_DrawZone(0x26);
        break;

    case 1: {
        int currentTeam = g_igiViewTeamByte;
        if (currentTeam != g_viewTeam &&
            g_teamData[g_viewTeam].values68[currentTeam] == 0 &&
            !Team_HasMutualRelationship(currentTeam, g_viewTeam, 4)) {
            g_igiViewTeamByte = (unsigned char)g_viewTeam;
        }
        break;
    }

    case 2:
        if (g_igiInputEventType == 0x200 && !g_mpOptionDisabled) {
            int row = (g_igiInputMouseY - zones[0x26].ly) / 17;
            int col = (g_igiInputMouseX - zones[0x26].lx) / 13;
            int clickedTeam = row * 4 + col;
            if (clickedTeam == g_viewTeam ||
                g_teamData[g_viewTeam].values68[clickedTeam] != 0 ||
                Team_HasMutualRelationship(clickedTeam, g_viewTeam, 4)) {
                g_igiViewTeamByte = (unsigned char)clickedTeam;
            }
        }
        break;
    }
}
}
