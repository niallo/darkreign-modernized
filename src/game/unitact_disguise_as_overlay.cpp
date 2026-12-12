/*
 * GOG 2.1.0.46 DKREIGN.EXE [0xced90, 0xceda4) (20 bytes)
 * Queue symbol: provisional_sub_ced90
 * Semantic symbol: Unitact_DisguiseAsOverlay (@Unitact_DisguiseAsOverlay@8)
 *
 * Looks up the OVERLAYTYPE entry in g_overlayTypes (0x319260, stride 0x180 / LP64 416)
 * from the overlay instance's byte type index at +0x8 and tail-calls
 * Unitact_DisguiseAsOverlayType (0xa12e0, Unitact.c:365-366).
 */

#include "overlay_type.h"

typedef OverlayType OverlayTypeEntry;

struct OverlayInstanceRef {
    unsigned char pad00[0x08];
    unsigned char typeIndex;
};

extern "C" {
extern OverlayTypeEntry g_overlayTypes[];
void __fastcall Unitact_DisguiseAsOverlayType(void* unit, OverlayTypeEntry* overlayType);

void __fastcall Unitact_DisguiseAsOverlay(void* unit, const OverlayInstanceRef* overlay) {
    Unitact_DisguiseAsOverlayType(unit, &g_overlayTypes[overlay->typeIndex]);
}
}
