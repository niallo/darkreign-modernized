#ifndef DR_IGIZONE_H
#define DR_IGIZONE_H

#include "dr_types.h"
#include <stddef.h>

// Shared Igizone.c Zone descriptor layout (GOG 2.1.0.46 DKREIGN.EXE).
// Global array _zones at RVA 0x343dac: 98 entries, stride 116 bytes (0x74).
//
// Payload variants at +0x24 are reconciled across:
// - slider:   IgiEvnt_InitSlider (0xbdd30), src/igievnt_be710.cpp (0xbe710),
//             src/igievnt_bf8f0.cpp (0xbf8f0)
// - button:   src/igievnt_be710.cpp (0xbe710), src/igievnt_bf8f0.cpp (0xbf8f0)
// - chat:     src/igidisp_2cb50.cpp (0x2cb50, @Igidisp_DrawZone@4)
// - progress: src/igidisp_2cb50.cpp (0x2cb50, @Igidisp_DrawZone@4)

typedef void (__fastcall *ZoneSliderCallback)(unsigned short);

struct ZoneSliderPayload {
    unsigned char f00;           // +0x24 (0x343dd0)
    unsigned char f01;           // +0x25 (0x343dd1)
    unsigned char pad02[2];      // +0x26..+0x27
    unsigned short maxValue;     // +0x28 (0x343dd4)
    unsigned short value;        // +0x2a (0x343dd6)
    unsigned char pad08[4];      // +0x2c..+0x2f
    unsigned short thumbPos;     // +0x30 (0x343ddc)
    unsigned short trackWidth;   // +0x32 (0x343dde)
    ZoneSliderCallback callback; // +0x34 (0x343de0)
};

struct ZoneButtonPayload {
    int state;                   // +0x24
    int selector;                // +0x28
    char name[32];               // +0x2c..+0x4b
    int active;                  // +0x4c
};

struct ZoneChatPayload {
    unsigned short textX;        // +0x24
    unsigned short textY;        // +0x26
    unsigned short reserved28;   // +0x28
    unsigned char editing;       // +0x2a
    unsigned char pad2b;         // +0x2b
    unsigned char editBox[0x38]; // +0x2c..+0x63
    const unsigned char *text;   // +0x64
    unsigned char reserved68[8]; // +0x68..+0x6f
    int fontIndex;               // +0x70
};

struct ZoneProgressPayload {
    unsigned char reserved24[12]; // +0x24..+0x2f
    unsigned short barWidth;      // +0x30
};

struct Zone {
    int id, state, type;                  // +0x00, +0x04, +0x08
    unsigned short lx, ly, rx, ry, value; // +0x0c, +0x0e, +0x10, +0x12, +0x14
    unsigned char flag16, flag17;         // +0x16 (dirty), +0x17 (visible)
    unsigned long argument;               // +0x18 (callback/notify arg)
    Zone *nextactive, *prevactive;        // +0x1c, +0x20
    union {
        ZoneSliderPayload slider;
        ZoneButtonPayload button;
        ZoneChatPayload chat;
        ZoneProgressPayload progress;
        void *listBox;
        int popupValue;
        int fundsValue;
        char unknown24[80];
    };
};

DR_I386_SIZE_CHECK(DR_ZoneSizeCheck, sizeof(Zone) == 116);
DR_I386_SIZE_CHECK(DR_ZonePayloadOffsetCheck, offsetof(Zone, unknown24) == 0x24);
DR_I386_SIZE_CHECK(DR_ZoneSliderMaxOffsetCheck, offsetof(Zone, slider.maxValue) == 0x28);
DR_I386_SIZE_CHECK(DR_ZoneSliderThumbOffsetCheck, offsetof(Zone, slider.thumbPos) == 0x30);
DR_I386_SIZE_CHECK(DR_ZoneSliderCbOffsetCheck, offsetof(Zone, slider.callback) == 0x34);
DR_I386_SIZE_CHECK(DR_ZoneButtonActiveOffsetCheck, offsetof(Zone, button.active) == 0x4c);
DR_I386_SIZE_CHECK(DR_ZoneChatTextOffsetCheck, offsetof(Zone, chat.text) == 0x64);
DR_I386_SIZE_CHECK(DR_ZoneChatFontOffsetCheck, offsetof(Zone, chat.fontIndex) == 0x70);
DR_I386_SIZE_CHECK(DR_ZoneProgressBarOffsetCheck, offsetof(Zone, progress.barWidth) == 0x30);

#ifdef __cplusplus
extern "C" {
#endif
extern Zone zones[98]; // RVA 0x343dac (_zones)

// Canonical Zone lifecycle and draw providers (GOG 2.1.0.46 DKREIGN.EXE).
// 0x2cb50 (@Igidisp_DrawZone@4) is claimed behavioral in src/igidisp_2cb50.cpp.
// 0x66610 (@IgiZone_Init@32) is claimed behavioral in src/igizone_init.cpp.
// 0x28e80 (@IgiZone_Invalidate@4) is bound in config/bindings.json.
void __fastcall IgiZone_Init(int zd, int type,
    unsigned short lx, unsigned short ly, unsigned short rx, unsigned short ry,
    unsigned short value, unsigned long argument);
void __fastcall IgiZone_Invalidate(int zoneId);
void __fastcall Igidisp_DrawZone(int zoneId);
#ifdef __cplusplus
}
#endif

#endif
