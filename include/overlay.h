#pragma once

// Shared Overlay instance layout (size 0x94) and Ovl.c globals/prototypes
// for GOG 2.1.0.46 DKREIGN.EXE.
// Reconciled across src/ovl_remove.cpp, src/ovl_create_at_pixels.cpp,
// src/ovl_update_overlay_visibility.cpp, src/ovl_update_visibility.cpp,
// and @Ovl_Shutdown@0 (RVA 0x75110).

#include "anim.h"
#include "overlay_type.h"
#include "sortdisp.h"

struct Overlay {
    unsigned partId;                        // +0x00
    SortDisplayElement *display;            // +0x04
    SortDisplayElement *secondaryDisplay;   // +0x08
    AnimIterator primaryAnim;               // +0x0c (0x20 B)
    AnimIterator secondaryAnim;             // +0x2c (0x20 B)
    int typeIndex;                          // +0x4c
    int palette;                            // +0x50
    int tileX;                              // +0x54
    int tileY;                              // +0x58
    unsigned first;                         // +0x5c
    unsigned second;                        // +0x60
    int frame;                              // +0x64
    int pixelX;                             // +0x68
    int pixelY;                             // +0x6c
    unsigned typeData;                      // +0x70
    unsigned runtimeStateA;                 // +0x74
    unsigned runtimeStateB;                 // +0x78
    unsigned runtimeStateC;                 // +0x7c
    unsigned char hiddenByFog;              // +0x80
    unsigned char markedForRemoval;         // +0x81
    unsigned short padding82;               // +0x82
    Overlay *next;                          // +0x84
    Overlay *previous;                      // +0x88
    Overlay *cellNext;                      // +0x8c
    Overlay *cellPrevious;                  // +0x90
};

#ifdef __cplusplus
extern "C" {
#endif

// Bound in config/bindings.json as _statsEntryHead (RVA 0x1e8158);
// Ovl.c line 72 asserts 'overlays' on this list head.
extern Overlay *statsEntryHead;
extern int g_overlayTypeCount;               // RVA 0x1e8154
extern OverlayType g_overlayTypes[];         // RVA 0x319260 (stride 0x180)
extern OverlayType *g_overlayCraterBySize[]; // RVA 0x327360 (150 entries)

int __fastcall Ovl_CreateCrater(int tileX, int tileY, int size);
void __fastcall Ovl_Shutdown(void);
void __fastcall Ovl_Remove(Overlay *overlay);
void __fastcall Mapgrid_UnlinkOverlay(Overlay *overlay);
void __fastcall HealthExplosions_Clear(HealthExplosion **listHead);

#ifdef __cplusplus
}
#endif

#if defined(__cplusplus) && (__cplusplus >= 201103L) && !defined(DR_PORT_LP64)
static_assert(sizeof(Overlay) == 0x94, "Overlay size must be 0x94");
static_assert(__builtin_offsetof(Overlay, display) == 0x04, "Overlay::display offset");
static_assert(__builtin_offsetof(Overlay, secondaryDisplay) == 0x08, "Overlay::secondaryDisplay offset");
static_assert(__builtin_offsetof(Overlay, typeIndex) == 0x4c, "Overlay::typeIndex offset");
static_assert(__builtin_offsetof(Overlay, frame) == 0x64, "Overlay::frame offset");
static_assert(__builtin_offsetof(Overlay, hiddenByFog) == 0x80, "Overlay::hiddenByFog offset");
static_assert(__builtin_offsetof(Overlay, markedForRemoval) == 0x81, "Overlay::markedForRemoval offset");
static_assert(__builtin_offsetof(Overlay, next) == 0x84, "Overlay::next offset");
static_assert(__builtin_offsetof(Overlay, previous) == 0x88, "Overlay::previous offset");
static_assert(__builtin_offsetof(Overlay, cellNext) == 0x8c, "Overlay::cellNext offset");
static_assert(__builtin_offsetof(Overlay, cellPrevious) == 0x90, "Overlay::cellPrevious offset");
static_assert(sizeof(OverlayType) == 0x180, "OverlayType size must be 0x180");
static_assert(__builtin_offsetof(OverlayType, bitmap) == 0x144, "OverlayType::bitmap offset");
static_assert(__builtin_offsetof(OverlayType, explosions) == 0x160, "OverlayType::explosions offset");
static_assert(__builtin_offsetof(OverlayType, liveCount) == 0x178, "OverlayType::liveCount offset");
static_assert(__builtin_offsetof(OverlayType, flags) == 0x17c, "OverlayType::flags offset");
#endif
