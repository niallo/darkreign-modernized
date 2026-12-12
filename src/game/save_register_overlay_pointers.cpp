#include "dr_types.h"
// GOG 2.1.0.46 DKREIGN.EXE decoded RVA [0x82100, 0x82204) (260 bytes).
// Former queue symbol: @provisional_82100@4.
// Source unit: D:\Dev\Projects\DarkReign\saveget.c
// Save type 0x12 (OVERLAY, 148 bytes / 0x94) pointer-registration callback
// dispatched from Save_RegisterRecord (RVA 0x8d250, case 0x12 at RVA 0x8d2d8).

#include "anim.h"
#include "explosion.h"
#include "sortdisp.h"

#include <stddef.h>
#include <string.h>

struct SaveOverlayRecord {
    unsigned partId;                                // +0x00
    SortDisplayElement *display;                    // +0x04
    SortDisplayElement *secondaryDisplay;           // +0x08
    union {
        struct {
            AnimIterator primary;                   // +0x0c..+0x2b
            AnimIterator secondary;                 // +0x2c..+0x4b
        } anim;
        struct {
            unsigned char header[0x10];             // +0x0c..+0x1b
            unsigned char unused[0x30];             // +0x1c..+0x4b
        } raw;
    };
    int typeIndex;                                  // +0x4c
    int palette;                                    // +0x50
    int tileX;                                      // +0x54
    int tileY;                                      // +0x58
    unsigned first;                                 // +0x5c
    unsigned second;                                // +0x60
    int frame;                                      // +0x64
    int pixelX;                                     // +0x68
    int pixelY;                                     // +0x6c
    unsigned typeData;                              // +0x70
    ExplosionId explosionId;                        // +0x74..+0x7b
    unsigned runtimeStateC;                         // +0x7c
    unsigned char hiddenByFog;                      // +0x80
    unsigned char markedForRemoval;                 // +0x81
    unsigned short padding82;                       // +0x82
    SaveOverlayRecord *next;                        // +0x84
    SaveOverlayRecord *previous;                    // +0x88
    SaveOverlayRecord *cellNext;                    // +0x8c
    SaveOverlayRecord *cellPrevious;                // +0x90
};

DR_I386_SIZE_CHECK(DrSaveOverlayRecordSizeCheck, sizeof(SaveOverlayRecord) == 0x94);
DR_I386_SIZE_CHECK(DrSaveOverlayTypeIndexOffsetCheck, offsetof(SaveOverlayRecord, typeIndex) == 0x4c);
DR_I386_SIZE_CHECK(DrSaveOverlayExplosionOffsetCheck, offsetof(SaveOverlayRecord, explosionId) == 0x74);
DR_I386_SIZE_CHECK(DrSaveOverlayNextOffsetCheck, offsetof(SaveOverlayRecord, next) == 0x84);

extern "C" {
extern unsigned g_saveFlags;
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
}

static inline void registerAnimIterator(AnimIterator *anim) {
    Save_RegisterPointer(&anim->type, anim->type, 0x05);
    Save_RegisterPointer(&anim->span, anim->span, 0x30);
    Save_RegisterPointer(&anim->sprite, anim->sprite, 0x2d);
}

static inline void registerExplosionId(ExplosionId *ref) {
    if (g_saveFlags & 2) {
        if (!ref->explosion || ref->id != ref->explosion->id) {
            ref->id = -1;
            ref->explosion = 0;
        }
    }
    Save_RegisterPointer(&ref->explosion, ref->explosion, 0x0c);
}

extern "C" void __fastcall Save_RegisterOverlayPointers(SaveOverlayRecord *overlay) {
    Save_RegisterPointer(&overlay->display, overlay->display, 0x0b);
    Save_RegisterPointer(&overlay->secondaryDisplay, overlay->secondaryDisplay, 0x0b);

    if (overlay->typeIndex >= 0) {
        registerAnimIterator(&overlay->anim.primary);
        registerAnimIterator(&overlay->anim.secondary);
    } else {
        memset(overlay->raw.unused, 0, sizeof(overlay->raw.unused));
    }

    registerExplosionId(&overlay->explosionId);

    Save_RegisterPointer(&overlay->next, overlay->next, 0x12);
    Save_RegisterPointer(&overlay->previous, overlay->previous, 0x12);
    Save_RegisterPointer(&overlay->cellNext, overlay->cellNext, 0x12);
    Save_RegisterPointer(&overlay->cellPrevious, overlay->cellPrevious, 0x12);
}
