// LP64 override for src/recovery_bae80.cpp (IgiEvnt_OnSpecialWaterButton, zone 0x5f).
// Accesses zones[0x5f].type and zones[0x5f].button.active via canonical igizone.h
// instead of detached 32-bit .data sub-symbols.

#include "igievnt_button_callbacks.h"
#include "igizone.h"
#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void __fastcall IgiEvnt_HandleBuildingShiftL(void); // RVA 0xaed10

extern int g_igiPowerGaugePeakLevel;               // RVA 0x346f9c
extern const char g_igiStdBtnTypeCond[];           // RVA 0x1f8dc8
extern const char g_igiEvntAssertFile[];           // RVA 0x1f8df0
}

extern "C" void __fastcall IgiEvnt_OnSpecialWaterButton(int event) {
    int enabled = (g_igiPowerGaugePeakLevel > 0) ? 1 : 0;

    if (zones[0x5f].type != 0) {
        DR_ASSERT_AT(1447, g_igiEvntAssertFile, g_igiStdBtnTypeCond,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }

    if (zones[0x5f].button.active != enabled) {
        zones[0x5f].button.active = enabled;
        IgiZone_Invalidate(0x5f);
    }

    if (IgiEvnt_HandleButtonEvent(0x5f, event, 0) == 1) {
        IgiEvnt_HandleBuildingShiftL();
    }
}
