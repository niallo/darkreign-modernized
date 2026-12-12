// GOG 2.1.0.46 decoded DKREIGN.EXE, RVA [0xb7810, 0xb7869).
// Callback registered for zone 0x3f (trail mode selector).
#include "igizone.h"

extern "C" {
extern Zone zones[98];
extern int g_igiMouseX;
extern int g_igiInputEventType;
extern int g_igiTrailMode;
extern unsigned char g_igiTrailModeChoices[];
void __fastcall Igidisp_DrawZone(int zoneId);

void __fastcall IgiEvnt_OnTrailModeZone(int eventCode)
{
    switch (eventCode) {
    case 0:
        Igidisp_DrawZone(0x3f);
        break;
    case 2:
        if (g_igiInputEventType == 0x200) {
            int choice = (g_igiMouseX - zones[0x3f].lx) / 23;
            if (choice >= 2)
                choice = 2;
            g_igiTrailMode = g_igiTrailModeChoices[(unsigned char)choice];
        }
        break;
    }
}
}
