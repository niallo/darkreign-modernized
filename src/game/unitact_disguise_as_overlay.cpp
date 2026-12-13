/*
 * GOG 2.1.0.46 DKREIGN.EXE [0xced90, 0xceda4) (20 bytes)
 * Queue symbol: provisional_sub_ced90
 * Semantic symbol: Unitact_DisguiseAsOverlay (@Unitact_DisguiseAsOverlay@8)
 *
 * Order 30 stores a one-byte scenery type in the portable payload.
 */
#include "file_record.h"
#include "overlay_type.h"

extern "C" {
extern OverlayType g_overlayTypes[];
extern int g_overlayTypeCount;
void __fastcall Unitact_DisguiseAsOverlayType(void *unit, OverlayType *overlayType);

void __fastcall Unitact_DisguiseAsOverlay(void *unit, const FileRecord *record) {
    if (record->payloadSize != 1 || record->payload[0] >= g_overlayTypeCount) return;
    Unitact_DisguiseAsOverlayType(unit, &g_overlayTypes[record->payload[0]]);
}
}
