// Target: GOG 2.1.0.46 DKREIGN.EXE [0xbb060, 0xbb0ee) (142 bytes)
// Function: IgiEvnt_OnSpecialExitButton (@IgiEvnt_OnSpecialExitButton@4)
// Module: Igievnt.c (standard button callback registered for zone 0x61 / 97,
//         the selected-building special exit button 'IGI_SPEXIT').

#include "igievnt_button_callbacks.h"
#include "igizone.h"
#include "retail_strings.h"

struct SpecialExitBuildingType {
#ifdef DR_PORT_LP64
    unsigned char unknown00[700];
#else
    unsigned char unknown00[0x27c];
#endif
    unsigned int specialFlags;
};

struct SpecialExitBuilding {
    SpecialExitBuildingType *type;
#ifdef DR_PORT_LP64
    unsigned char unknown04[152 - 8];
#else
    unsigned char unknown04[0x50 - 0x04];
#endif
    int team;
};

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);

extern const char g_igiEvntAssertFile[];            // RVA 0x1f8df0
extern const char g_igiStdBtnTypeCond[];            // RVA 0x1f8dc8
extern SpecialExitBuilding *g_igiSelectedBuilding;  // RVA 0x343d84
}

static inline SpecialExitBuilding *GetSelectedOwnedBuilding(void)
{
    return (g_igiSelectedBuilding != 0 &&
            g_igiSelectedBuilding->team == g_viewTeam)
               ? g_igiSelectedBuilding
               : 0;
}

static inline void SetStdBtnActive(int zd, int active)
{
    if (zones[zd].type != 0) {
        DR_ASSERT_AT(1447, g_igiEvntAssertFile, g_igiStdBtnTypeCond,
                     "igi_nfo.zone.data[zd].type == ZT_STDBTN");
    }
    if (zones[zd].button.active != active) {
        zones[zd].button.active = active;
        IgiZone_Invalidate(zd);
    }
}

extern "C" void __fastcall IgiEvnt_OnSpecialExitButton(int event)
{
    int canSetExit =
        (GetSelectedOwnedBuilding() != 0 &&
         (g_igiSelectedBuilding->type->specialFlags & 0xd8))
            ? 1
            : 0;

    SetStdBtnActive(0x61, canSetExit);

    if (IgiEvnt_HandleButtonEvent(0x61, event, 0) == 1) {
        IgiEvnt_SetMode(0xe);
    }
}
