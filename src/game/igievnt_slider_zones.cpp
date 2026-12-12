// GOG 2.1.0.46 DKREIGN.EXE decoded:
//   - [0xba5c0, 0xba5e6) (38 B) @IgiEvnt_OnDigitalVolZone@4  (zone 0x50)
//   - [0xba5f0, 0xba616) (38 B) @IgiEvnt_OnCdVolZone@4       (zone 0x51)
//   - [0xba620, 0xba646) (38 B) @IgiEvnt_OnGameSpeedZone@4   (zone 0x52)
//   - [0xba650, 0xba676) (38 B) @IgiEvnt_OnScrollSpeedZone@4 (zone 0x53)
//
// Slider zone event callbacks registered in IgiEvnt_InitMenuZones (0xbe710).
// Event 0 redraws the zone via Igidisp_DrawZone (0x2cb50);
// events 1 and 2 delegate to the shared slider input/drag handler
// IgiEvnt_HandleSliderEvent (0xb28e0, unbound external).

#include "igizone.h"

extern "C" {
void __fastcall IgiEvnt_HandleSliderEvent(int zoneId, int eventCode);
}

extern "C" void __fastcall IgiEvnt_OnDigitalVolZone(int eventCode)
{
    switch (eventCode) {
    case 0:
        Igidisp_DrawZone(0x50);
        break;
    case 1:
    case 2:
        IgiEvnt_HandleSliderEvent(0x50, eventCode);
        break;
    }
}

extern "C" void __fastcall IgiEvnt_OnCdVolZone(int eventCode)
{
    switch (eventCode) {
    case 0:
        Igidisp_DrawZone(0x51);
        break;
    case 1:
    case 2:
        IgiEvnt_HandleSliderEvent(0x51, eventCode);
        break;
    }
}

extern "C" void __fastcall IgiEvnt_OnGameSpeedZone(int eventCode)
{
    switch (eventCode) {
    case 0:
        Igidisp_DrawZone(0x52);
        break;
    case 1:
    case 2:
        IgiEvnt_HandleSliderEvent(0x52, eventCode);
        break;
    }
}

extern "C" void __fastcall IgiEvnt_OnScrollSpeedZone(int eventCode)
{
    switch (eventCode) {
    case 0:
        Igidisp_DrawZone(0x53);
        break;
    case 1:
    case 2:
        IgiEvnt_HandleSliderEvent(0x53, eventCode);
        break;
    }
}
