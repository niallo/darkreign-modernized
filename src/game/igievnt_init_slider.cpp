#include "igizone.h"

// Retail target: GOG 2.1.0.46 DKREIGN.EXE decoded [0xbdd30, 0xbde70) (320 bytes).
// Entry symbol: @IgiEvnt_InitSlider@48 (prior queue provenance: provisional_sub_bdd30 / @f_bdd30@48).
// Initializes a slider zone (type 2), populates ZoneSliderPayload fields, computes initial
// thumb position, optionally recalculates value and invokes the slider callback, then invalidates.
extern "C" void __fastcall IgiEvnt_InitSlider(
    int zoneId,
    unsigned long eventArg,
    ZoneSliderCallback callback,
    unsigned char orientation,
    unsigned short lx,
    unsigned short ly,
    unsigned short width,
    unsigned short height,
    unsigned short maxValue,
    unsigned short initialValue,
    unsigned char notify,
    unsigned short zoneValue)
{
    IgiZone_Init(
        zoneId,
        2,
        lx,
        ly,
        (unsigned short)(lx + width - 1),
        (unsigned short)(ly + height - 1),
        zoneValue,
        eventArg);

    zones[zoneId].slider.f00 = 0;
    zones[zoneId].slider.f01 = orientation;
    zones[zoneId].slider.callback = callback;
    zones[zoneId].slider.maxValue = maxValue;
    zones[zoneId].slider.value = 0;
    zones[zoneId].slider.thumbPos = 0;
    zones[zoneId].slider.trackWidth = width;

    zones[zoneId].slider.value =
        (zones[zoneId].slider.maxValue < initialValue)
            ? zones[zoneId].slider.maxValue
            : initialValue;

    // Retail multiplies the low 32-bit product and performs signed IDIV (IMUL/CDQ/IDIV).
    // Casting the unsigned 32-bit product to int avoids signed-overflow UB while
    // preserving the exact VC4.2 bit pattern and signed division semantics.
    if (zones[zoneId].slider.maxValue != 0) {
        zones[zoneId].slider.thumbPos = (unsigned short)(
            (int)((unsigned int)zones[zoneId].slider.trackWidth *
                  (unsigned int)zones[zoneId].slider.value) /
            (int)zones[zoneId].slider.maxValue);
    } else {
        zones[zoneId].slider.thumbPos = 0;
    }

    if (notify) {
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

    IgiZone_Invalidate(zoneId);
}
