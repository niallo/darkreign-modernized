#include "state_views.h"
#include "dr_types.h"
// Clean-room recovery of Shell_UpdateMissionRingSlot (GOG 2.1.0.46 DKREIGN.EXE
// RVA 0x17ec10, size 648 bytes, queue symbol: sub_17ec10).
//
// Updates one of the 12 mission-ring button controls on the campaign mission
// selection screen: assigns its mission control ID (0xcc + missionIndex),
// formats and sets its 1-based mission number label with highlight/unlock
// palette indices, selects the sprite frame corresponding to the mission's
// two status bitmasks (g_shellMissionStatusMaskLow / High), and repositions
// non-center ring slots (slotIndex 1..11) from g_shellMissionRingSlotPos.

#include "retail_strings.h"

struct MissionSpriteSurface {
    unsigned char unknownPrefix[0x0c];
    unsigned short width;   // +0x0c
    unsigned short height;  // +0x0e
};

struct MissionSlotControl {
#ifdef DR_PORT_LP64
    unsigned char unknownPrefix[0x30];
#else
    unsigned char unknownPrefix[0x20];
#endif
    MissionSpriteSurface *sprite;  // +0x30 (LP64) / +0x20 (i386)
};

struct ShellMissionRingSlotPos {
    int x;
    int y;
};

extern "C" {
__declspec(dllimport) int __cdecl sprintf(char *buffer, const char *format, ...);

// RVA 0x188f80 (legacy binding @provisional_sub_188f80@24)
int __fastcall Redwin_SendMessage(void *control,
                                  unsigned long message,
                                  dr_iptr param1,
                                  dr_iptr param2,
                                  dr_iptr param3,
                                  dr_iptr param4);

extern const char g_shellFmtMissionNumber[];                     // RVA 0x20dd54: "%d"
extern ShellMissionRingSlotPos g_shellMissionRingSlotPos[12];    // RVA 0x20c708

void __fastcall Shell_UpdateMissionRingSlot(MissionSlotControl *slotControl,
                                            int slotIndex,
                                            int missionIndex,
                                            MissionSlotControl *secondaryControl,
                                            MissionSlotControl *primaryControl)
{
    char label[32];
    int missionId = missionIndex + 0xcc;

    sprintf(label, DR_STR(g_shellFmtMissionNumber, "%d"), missionIndex + 1);
    Redwin_SendMessage(slotControl, 0x32, missionId, 0, 0, 0);

    if (missionId == g_shellSelectedMissionId) {
        Redwin_SendMessage(slotControl, 0x70, (dr_iptr)label, 7, 7, 7);
    } else if (missionId > g_shellMaxUnlockedMissionId) {
        Redwin_SendMessage(slotControl, 0x70, (dr_iptr)label, 2, 2, 2);
    } else {
        Redwin_SendMessage(slotControl, 0x70, (dr_iptr)label, 2, 3, 4);
    }

    unsigned int bit = 1U << missionIndex;
    unsigned int state = ((g_shellMissionStatusMaskLow & bit) != 0)
                       | (((g_shellMissionStatusMaskHigh & bit) != 0) ? 2U : 0U);

    if (slotIndex >= 12) {
        return;
    }

    if (slotIndex == 0) {
        MissionSpriteSurface *sprite;
        unsigned int frameOffset;
        switch (state) {
        case 0:
            Redwin_SendMessage(primaryControl, 0x11, (dr_iptr)primaryControl->sprite, 0, 0, 0);
            Redwin_SendMessage(secondaryControl, 0x11, (dr_iptr)secondaryControl->sprite, 0, 0, 0);
            return;
        case 1:
            sprite = primaryControl->sprite;
            frameOffset = ((unsigned int)(unsigned short)(sprite->height >> 1)) << 16;
            Redwin_SendMessage(primaryControl, 0x11, (dr_iptr)sprite, frameOffset, frameOffset, frameOffset);
            Redwin_SendMessage(secondaryControl, 0x11, (dr_iptr)secondaryControl->sprite, 0, 0, 0);
            return;
        case 2:
            Redwin_SendMessage(primaryControl, 0x11, (dr_iptr)primaryControl->sprite, 0, 0, 0);
            sprite = secondaryControl->sprite;
            frameOffset = ((unsigned int)(unsigned short)(sprite->height >> 1)) << 16;
            Redwin_SendMessage(secondaryControl, 0x11, (dr_iptr)sprite, frameOffset, frameOffset, frameOffset);
            return;
        case 3:
            sprite = primaryControl->sprite;
            frameOffset = ((unsigned int)(unsigned short)(sprite->height >> 1)) << 16;
            Redwin_SendMessage(primaryControl, 0x11, (dr_iptr)sprite, frameOffset, frameOffset, frameOffset);
            sprite = secondaryControl->sprite;
            frameOffset = ((unsigned int)(unsigned short)(sprite->height >> 1)) << 16;
            Redwin_SendMessage(secondaryControl, 0x11, (dr_iptr)sprite, frameOffset, frameOffset, frameOffset);
            return;
        }
        return;
    }

    MissionSpriteSurface *sprite = slotControl->sprite;
    switch (state) {
    case 0:
        Redwin_SendMessage(slotControl, 0x11, (dr_iptr)sprite, 0, 0, 0);
        break;
    case 1: {
        int frameOffset = (((int)sprite->height * 2) / 4) << 16;
        Redwin_SendMessage(slotControl, 0x11, (dr_iptr)sprite, frameOffset, frameOffset, frameOffset);
        break;
    }
    case 2: {
        unsigned int frameOffset = ((unsigned int)(unsigned short)(sprite->height >> 2)) << 16;
        Redwin_SendMessage(slotControl, 0x11, (dr_iptr)sprite, frameOffset, frameOffset, frameOffset);
        break;
    }
    case 3: {
        int frameOffset = (((int)sprite->height * 3) / 4) << 16;
        Redwin_SendMessage(slotControl, 0x11, (dr_iptr)sprite, frameOffset, frameOffset, frameOffset);
        break;
    }
    }

    Redwin_SendMessage(slotControl,
                       0x12,
                       g_shellMissionRingSlotPos[slotIndex].x,
                       g_shellMissionRingSlotPos[slotIndex].y,
                       sprite->width,
                       (unsigned short)(sprite->height >> 2));
}
}
