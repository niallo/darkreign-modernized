// GOG 2.1.0.46 DKREIGN.EXE RVA [0x770d0, 0x77149) (121 B); queue @f_770d0@0.
// Save registration of the 150 overlay types and live overlay chain.
#include "overlay.h"

extern "C" {
void __fastcall Save_RegisterOverlayPointers(Overlay *overlay);
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
void __fastcall Save_RegisterBlock(int mode, void *data, int tag, unsigned size);
}

extern "C" void __fastcall Ovl_RegisterSaveBlocks()
{
    for (OverlayType *type = g_overlayTypes;
         (unsigned long)type < (unsigned long)g_overlayCraterBySize; ++type) {
        Save_RegisterBlock(3, type, 0x13, sizeof(OverlayType));
    }
    Save_RegisterPointer(&statsEntryHead, statsEntryHead, 0x12);
    Save_RegisterBlock(1, &statsEntryHead, 1, 4);
    for (Overlay *overlay = statsEntryHead; overlay; overlay = overlay->next) {
        Save_RegisterOverlayPointers(overlay);
        Save_RegisterBlock(0, overlay, 0x12, sizeof(Overlay));
    }
}
