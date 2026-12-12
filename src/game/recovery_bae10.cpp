// LP64 override for src/recovery_bae10.cpp (IgiEvnt_OnSpecialFormButton, zone 0x5e).
// Accesses zones[0x5e].type and zones[0x5e].button.active via canonical igizone.h
// instead of detached 32-bit .data sub-symbols.

#include "igievnt_button_callbacks.h"
#include "igizone.h"
#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern unsigned char g_igiSelectionHasNonState2; // RVA 0x343da5
extern const char g_igiStdBtnTypeCond[];         // RVA 0x1f8dc8
extern const char g_igiEvntAssertFile[];         // RVA 0x1f8df0
}

extern "C" void __fastcall IgiEvnt_OnSpecialFormButton(int event) {
    int enabled = g_igiSelectionHasNonState2 ? 1 : 0;

    if (zones[0x5e].type != 0) {
        DR_ASSERT_AT(1447, g_igiEvntAssertFile, g_igiStdBtnTypeCond,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }

    if (zones[0x5e].button.active != enabled) {
        zones[0x5e].button.active = enabled;
        IgiZone_Invalidate(0x5e);
    }

    if (IgiEvnt_HandleButtonEvent(0x5e, event, 0) == 1) {
        IgiEvnt_SetMode(2);
    }
}
