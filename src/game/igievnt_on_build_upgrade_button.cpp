// Target: GOG 2.1.0.46 DKREIGN.EXE [0xb6c90, 0xb6d95) (261 bytes)
// Function: IgiEvnt_OnBuildUpgradeButton (@IgiEvnt_OnBuildUpgradeButton@4)
// Module: Igievnt.c (standard button callback registered for zone 0x2b / 43,
//         the selected-building upgrade button).

#include "building_full.h"
#include "igievnt_button_callbacks.h"
#include "igizone.h"
#include "retail_strings.h"

extern "C" {
void __fastcall Game_Assert(int line, const char *file, const char *condition);

// Semantic alias for legacy @sub_cb130@4 (RVA 0xcb130).
int __fastcall Building_CheckUpgradeStatus(Building *building);

// Unbound callee (RVA 0xd47d0): queues order record kind 0x19 (size 4).
void __fastcall Orders_QueueBuildingUpgrade(int team, int buildingId);

extern const char g_igiEvntAssertFile[];        // RVA 0x1f8df0
extern const char g_igiStdBtnTypeCond[];        // RVA 0x1f8dc8
extern Building *g_igiSelectedBuilding;         // RVA 0x343d84
extern void *g_igiInsufficientFundsEffect;      // RVA 0x31833c
extern void *g_igiCantSelfDestructEffect;       // RVA 0x318450

// Semantic alias for legacy _igi_343d92 (RVA 0x343d92): one-shot build
// panel highlight/refresh request consumed by Igidisp at 0x303b9.
extern unsigned char g_igiBuildHighlightPending;
}

static inline int HasSelectedOwnedBuilding(void)
{
    return g_igiSelectedBuilding != 0 &&
           g_igiSelectedBuilding->team == g_viewTeam;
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

extern "C" void __fastcall IgiEvnt_OnBuildUpgradeButton(int event)
{
    int canUpgrade =
        (g_igiSelectedBuilding &&
         g_igiSelectedBuilding->team == g_viewTeam &&
         g_igiSelectedBuilding->type->upgradeType &&
         Prereq_IsAvailable(g_igiSelectedBuilding->type->upgradeType->prereqId,
                            g_viewTeam))
            ? 1
            : 0;

    SetStdBtnActive(0x2b, canUpgrade);

    if (IgiEvnt_HandleButtonEvent(0x2b, event, 0) == 1 &&
        HasSelectedOwnedBuilding()) {
        switch (Building_CheckUpgradeStatus(g_igiSelectedBuilding)) {
        case 0:
        case 2:
            if (!(g_igiSelectedBuilding->flags & 4)) {
                Orders_QueueBuildingUpgrade(g_viewTeam,
                                            g_igiSelectedBuilding->id);
            }
            break;
        case 3:
            Gamemsg_Play(g_igiInsufficientFundsEffect);
            break;
        default:
            g_igiBuildHighlightPending = 1;
            Gamemsg_Play(g_igiCantSelfDestructEffect);
            break;
        }
    }
}
