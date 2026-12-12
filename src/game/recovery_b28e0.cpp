#include "igizone.h"

extern "C" {
extern int g_igiMapDragMode;        // RVA 0x343ce8
extern int g_igiListDragMode;       // RVA 0x343cec
extern int g_igiPollMouseX;         // RVA 0x346fac
extern int g_igiPollMouseButtons;   // RVA 0x346fb4
extern int g_igiInputEventType;     // RVA 0x346fc0

void __fastcall Mouse_SetClipBounds(int minX, int minY, int maxX, int maxY);
}

// Retail target: GOG 2.1.0.46 DKREIGN.EXE decoded [0xb28e0, 0xb2a8a) (426 bytes).
// Entry symbol: @IgiEvnt_HandleSliderEvent@8.
// Handles slider zone drag start (event 2, left-button press) and drag update/release (event 1).
extern "C" void __fastcall IgiEvnt_HandleSliderEvent(int zoneId, int eventType)
{
    switch (eventType) {
    case 1:
        if (zones[zoneId].slider.f00) {
            if (g_igiPollMouseButtons & 1) {
                unsigned short thumbPos = (unsigned short)(g_igiPollMouseX - zones[zoneId].lx);
                if (zones[zoneId].slider.thumbPos != thumbPos) {
                    zones[zoneId].slider.thumbPos = thumbPos;
                    IgiZone_Invalidate(zoneId);
                    if (zones[zoneId].slider.f01) {
                        if (zones[zoneId].slider.trackWidth != 0) {
                            zones[zoneId].slider.value = (unsigned short)(
                                (int)((unsigned int)zones[zoneId].slider.maxValue *
                                      (unsigned int)zones[zoneId].slider.thumbPos) /
                                (int)zones[zoneId].slider.trackWidth);
                        } else {
                            zones[zoneId].slider.value = 0;
                        }
                        if (zones[zoneId].slider.callback != 0) {
                            zones[zoneId].slider.callback(zones[zoneId].slider.value);
                        }
                    }
                }
            } else {
                if (zones[zoneId].slider.trackWidth != 0) {
                    zones[zoneId].slider.value = (unsigned short)(
                        (int)((unsigned int)zones[zoneId].slider.maxValue *
                              (unsigned int)zones[zoneId].slider.thumbPos) /
                        (int)zones[zoneId].slider.trackWidth);
                } else {
                    zones[zoneId].slider.value = 0;
                }
                if (zones[zoneId].slider.callback != 0) {
                    zones[zoneId].slider.callback(zones[zoneId].slider.value);
                }
                Mouse_SetClipBounds(0, 0, 639, 479);
                zones[zoneId].slider.f00 = 0;
                g_igiListDragMode = 0;
            }
        }
        break;

    case 2:
        if (g_igiInputEventType == 0x40 && !g_igiMapDragMode && !g_igiListDragMode) {
            Mouse_SetClipBounds(
                zones[zoneId].lx,
                zones[zoneId].ly,
                zones[zoneId].rx,
                zones[zoneId].ry);
            zones[zoneId].slider.f00 = 1;
            g_igiListDragMode = 4;
        }
        break;
    }
}
