#include "igizone.h"

// Retail target: GOG 2.1.0.46 DKREIGN.EXE decoded [0xb2800, 0xb28d3) (211 bytes).
// Entry symbol: @IgiZone_SetSliderValue@12.
// Clamps a slider zone's value to [0, maxValue], updates thumbPos proportionally,
// optionally snaps value back from thumbPos and invokes the slider callback, then
// invalidates the zone.
extern "C" void __fastcall IgiZone_SetSliderValue(
    int zoneId,
    unsigned short value,
    unsigned char notify)
{
    zones[zoneId].slider.value =
        (zones[zoneId].slider.maxValue < value)
            ? zones[zoneId].slider.maxValue
            : value;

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
