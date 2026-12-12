#ifndef DARKREIGN_ME_BRUSH_OVL_H
#define DARKREIGN_ME_BRUSH_OVL_H

#include "dr_types.h"
// Shared canonical layout and ABI declarations for the MeBrushItem -> MeBrushOvl
// map-editor overlay brush hierarchy and selection list globals in decoded
// GOG 2.1.0.46 DKREIGN.EXE
// (SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90).
//
// Retail hierarchy & vtable evidence (verified from build/game.pe .rdata):
//   UiListNode   (0x0c  B, vtable _g_uiListNodeVtable  0x1b2794, dtor ??1UiListNode@@QAE@XZ  0xe5f90)
//   MeBrushItem  (0x18  B, vtable _g_meBrushItemVtable 0x1b2938, dtor ??1MeBrushItem@@QAE@XZ 0xe8b60)
//   MeBrushOvl   (0x1bc B, vtable _g_meBrushOvlVtable  0x1b2df8, ctor 0x11d590, dtor 0x11d6c0)
//
// Layout reconciliation:
//   - OverlayInstance (0x94 B: +0x4c typeIndex, +0x54 tileX, +0x58 tileY, +0x84 next,
//     +0x88 previous, +0x8c cellNext, +0x90 cellPrevious) is layout-identical to
//     struct Overlay in include/overlay.h; both represent the same 0x94-byte overlay
//     instance linked through the global list head _statsEntryHead (0x1e8158) via
//     next (+0x84). Preserves the OverlayInstance tag required by the canonical
//     mangled constructor symbol ??0MeBrushOvl@@QAE@PAUOverlayInstance@@@Z (0x11d590).
//   - MeBrushOvl::MeBrushOvl(OverlayInstance *) (0x11d590, src/me_mask_preview_11d590.cpp)
//     initializes placementMask[0x190] at +0x18, overlay at +0x1a8, overlayEffect at +0x1ac,
//     and EditorPoint offset at +0x1b0.
//   - MeBrushOvl::~MeBrushOvl() (0x11d6c0, 79 B) is a user-defined virtual destructor that
//     stores _g_meBrushOvlVtable (0x1b2df8) and chains to ??1MeBrushItem@@QAE@XZ (0xe8b60).
//   - MeBrushOvl virtual slot 5 (+0x14, overriding UiListNode::vslot05) is 0x11d8d0 (16 B:
//     loads this->overlay at +0x1a8 and tail-jumps to @Ovl_SetHighlightDisplay@4 at 0x771b0).
//   - MeBrushOvl virtual slot 15 (+0x3c, inherited UiListNode::IntersectsBounds(const UiBounds &))
//     is 0xea490 (shared with MeBrushItem/MeBrushBuild/MeBrushUnit).
//   - Selection list global g_meSelectionList (EditorList at 0x30ee30, declared in
//     include/editor_list.h):
//       +0x00 head  (0x30ee30)
//       +0x04 tail  (0x30ee34)
//       +0x08 count (0x30ee38, also bound as _g_meSelectionHighlightEnabled for
//                    admitted anchor src/recovery_e8980.cpp; all 35 retail xrefs to
//                    0x30ee38 access g_meSelectionList.count).
//   - Concrete selection-tool receivers: _g_meBrushToolVtable (0x1b27f0) and
//     _g_meUnitBrushToolVtable (0x1b2508) both place SelectAllOverlays (0xe8620) at
//     virtual slot 44 (+0xb0) and dispatch virtual slot 23 (+0x5c: 0xe6fa0 / 0xe9c00)
//     before iterating _statsEntryHead (0x1e8158) via OverlayInstance::next (+0x84).

#include "editor_list.h"
#include "me_brush_build.h"

struct OverlayInstance {
    unsigned char unknown00[0x4c]; // +0x00..+0x4b
    int typeIndex;                 // +0x4c (matches Overlay::typeIndex in include/overlay.h)
    int palette;                   // +0x50 (matches Overlay::palette in include/overlay.h)
    int tileX;                     // +0x54 (matches Overlay::tileX in include/overlay.h)
    int tileY;                     // +0x58 (matches Overlay::tileY in include/overlay.h)
    unsigned char unknown5c[0x28]; // +0x5c..+0x83
    OverlayInstance *next;         // +0x84 (matches Overlay::next in include/overlay.h)
    OverlayInstance *previous;     // +0x88 (matches Overlay::previous in include/overlay.h)
    OverlayInstance *cellNext;     // +0x8c (matches Overlay::cellNext in include/overlay.h)
    OverlayInstance *cellPrevious; // +0x90 (matches Overlay::cellPrevious in include/overlay.h)
};

DR_I386_SIZE_CHECK(DrOverlayInstanceSizeCheck, sizeof(OverlayInstance) == 0x94);

struct OverlayEffect;

struct MeBrushOvl : public MeBrushItem {
    unsigned char placementMask[0x190]; // +0x18..+0x1a7
    OverlayInstance *overlay;           // +0x1a8
    OverlayEffect *overlayEffect;       // +0x1ac
    EditorPoint offset;                 // +0x1b0..+0x1bb

    MeBrushOvl(OverlayInstance *ovl); // 0x11d590 (??0MeBrushOvl@@QAE@PAUOverlayInstance@@@Z)
    virtual ~MeBrushOvl();            // 0x11d6c0 (??1MeBrushOvl@@UAE@XZ)

    // Inherits UiListNode virtual table layout (slots 0..15, +0x00..+0x3c) from
    // include/me_brush_build.h without adding extra vtable slots:
    //   slot  0 (+0x00): scalar deleting dtor -> 0x11de10 (_g_meBrushOvlVtable 0x1b2df8)
    //   slot  5 (+0x14): vslot05()            -> 0x11d8d0 (@Ovl_SetHighlightDisplay@4)
    //   slot 15 (+0x3c): IntersectsBounds(const UiBounds &) -> 0xea490 (inherited from MeBrushItem)
    virtual void vslot05();
};

DR_I386_SIZE_CHECK(DrMeBrushOvlSizeCheck, sizeof(MeBrushOvl) == 0x1bc);

#endif
