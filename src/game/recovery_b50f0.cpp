// LP64 override for src/recovery_b50f0.cpp (IgiEvnt_OnFundsZone).
// Uses g_teamData[g_igiViewTeamByte].funds instead of i386-strided g_teamFundsTable.

#include "dr_types.h"
#include "igievnt_button_callbacks.h"
#include "igizone.h"
#include "team_data.h"

enum {
    IGI_ZONE_FUNDS = 0x1a
};

extern "C" {
void __fastcall IgiDisp_StepDisplayedValue(int targetValue, int *displayedValue); // RVA 0x28770
void __fastcall IgiEvnt_HandleBuildingShiftL(void);                               // RVA 0xaed10

extern unsigned char g_igiViewTeamByte;       // RVA 0x343d90
extern int g_igiDisplayedFunds;               // RVA 0x347080
}

extern "C" void __fastcall IgiEvnt_OnFundsZone(int event)
{
    switch (event) {
    case 0:
        Igidisp_DrawZone(IGI_ZONE_FUNDS);
        break;
    case 1:
        IgiDisp_StepDisplayedValue(
            g_teamData[g_igiViewTeamByte].funds,
            &g_igiDisplayedFunds);
        if (g_igiDisplayedFunds != zones[IGI_ZONE_FUNDS].fundsValue) {
            IgiZone_Invalidate(IGI_ZONE_FUNDS);
        }
        break;
    case 2:
        if (g_igiInputEventType == 0x200) {
            IgiEvnt_HandleBuildingShiftL();
        }
        break;
    }
}
