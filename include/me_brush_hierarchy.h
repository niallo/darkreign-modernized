#ifndef DR_ME_BRUSH_HIERARCHY_H
#define DR_ME_BRUSH_HIERARCHY_H

#include "dr_types.h"
/*
 * Canonical Map Editor brush item hierarchy (GOG 2.1.0.46 DKREIGN.EXE).
 *
 * Reconciles the competing shared/local declarations across:
 *   - include/me_brush_item.h (destructor-only shell required by VC4.2 scalar
 *     deleting destructors so no extra vtable writes or EH frames are emitted)
 *   - include/me_brush_build.h (virtual-table UiListNode -> MeBrushItem layout)
 *   - include/me_brush_unit.h / include/me_brush_ovl.h (full derived layouts)
 *   - src/me_brush_item_ctor.cpp (explicit vtable-pointer layout matching
 *     VC4.2 /GX constructor vtable sequencing and non-virtual base dtor unwinds)
 *
 * Declarations here establish verified shared ownership, struct layouts,
 * vtable identities, and constructor/destructor RVAs; they do not admit held
 * vc42-cxx-eh bodies (0xe8ac0, 0xe8b60, 0xe9330, 0xea230, 0x11d6c0).
 */

#include <stddef.h>

struct Trail;
struct TrailWaypoint;
struct MeBrushBounds;
struct OverlayInstance;
struct OverlayEffect;
struct BrushBuilding;
struct MapEditorUnit;

/*
 * Verified TrailWaypoint coordinate view (GOG 2.1.0.46 DKREIGN.EXE):
 *
 * Observed across 0xe9330 (??0MeBrushWaypoint@@QAE@PAUTrail@@PAUTrailWaypoint@@@Z),
 * 0x56f40 (src/trail_find_coordinates.cpp), 0x56630 (src/trail_read_head.cpp),
 * and 0xe9fc0 (src/recovery_e9fc0.cpp):
 *   +0x00: int kind   (waypoint action/type)
 *   +0x04: int tileX  (tile X coordinate; multiplied by 24 in 0xe9330 -> worldX)
 *   +0x08: int tileY  (tile Y coordinate; multiplied by 24 in 0xe9330 -> worldY)
 *   +0x0c: int group  (waypoint group / secondary parameter)
 *
 * Note: include/trail.h currently names the four 32-bit fields
 * (kind, param, x, y) for legacy compatibility with src/orders_queue_trail.cpp
 * and src/trail_insert_waypoint.cpp, even though its own Trail_GetHead
 * prototype maps (+0x00, +0x04, +0x08, +0x0c) to (outKind, outX, outY, outGroup).
 * In MeBrushWaypoint (0xe9330), +0x04 and +0x08 are unequivocally tile X/Y.
 */
struct MeBrushTrailWaypointView {
    int kind;   /* +0x00 */
    int tileX;  /* +0x04 */
    int tileY;  /* +0x08 */
    int group;  /* +0x0c */
};

/*
 * Base intrusive list node (size 0x0c).
 *   vtable: _g_uiListNodeVtable (RVA 0x1b2794)
 *   dtor:   ??1UiListNode@@QAE@XZ (RVA 0xe5f90, 7 B, matching, non-virtual __thiscall)
 *   sddtor: ?ScalarDeletingDestructor@UiListNode@@QAEPAXI@Z (RVA 0xe5fa0, 36 B, matching)
 */
struct MeBrushUiListNodeLayout {
    const void **vtable;               /* +0x00 */
    MeBrushUiListNodeLayout *next;     /* +0x04 */
    MeBrushUiListNodeLayout *prev;     /* +0x08 */
};

/*
 * Base Map Editor brush item (size 0x18).
 *   vtable: _g_meBrushItemVtable (RVA 0x1b2938)
 *   ctor:   ??0MeBrushItem@@QAE@XZ (RVA 0xea330)
 *   dtor:   ??1MeBrushItem@@QAE@XZ (RVA 0xe8b60, 73 B vc42-cxx-eh, FuncInfo 0x1b4b68,
 *           unwind 0xe8ba1 -> jmp 0xe5f90 ??1UiListNode@@QAE@XZ)
 *
 * Calling convention: __thiscall, non-virtual destructor (no vtable write in
 * 0xe8b60 body; VC4.2 EH unwinds directly to ??1UiListNode@@QAE@XZ at 0xe5f90).
 */
struct MeBrushItemLayout : MeBrushUiListNodeLayout {
    int worldX;          /* +0x0c */
    int worldY;          /* +0x10 */
    unsigned int flags;  /* +0x14 (bit 0 cleared by MeBrushItem constructor) */
};

/*
 * MeBrushStartPoint / MeBrushSubItem (size 0x1c).
 *
 * Identity reconciliation:
 *   _g_meBrushStartPointVtable and _g_meBrushSubItemVtable BOTH bind to the
 *   same .rdata vtable at RVA 0x1b29a8 (slot 0 = 0xeac60 scalar deleting dtor,
 *   slot 1 = 0xead00 GetItemType -> 5, slot 2 = 0xeacf0 GetBounds -> +0x18).
 *   - Constructor: ??0MeBrushSubItem@@QAE@PAUMeBrushBounds@@@Z (RVA 0xeaad0,
 *     151 B, matching in src/me_brush_item_ctor.cpp) installs vtable 0x1b29a8.
 *   - Destructor:  ??1MeBrushStartPoint@@QAE@XZ (RVA 0xe8ac0, 73 B vc42-cxx-eh,
 *     FuncInfo 0x1b4b40, unwind 0xe8b01 -> jmp 0xe8b60 ??1MeBrushItem@@QAE@XZ).
 *     Jumped to by EH unwinds of 0xea650 (inlined 0x1b29a8 ctor), 0xe7cc0
 *     (calls 0xeaad0), and 0xe8380 (calls 0xeaad0).
 *
 * MeBrushStartPoint and MeBrushSubItem are therefore the exact same 0x1c-byte
 * retail class; no zero-size bridge or alias destructor exists.
 */
struct MeBrushStartPointLayout : MeBrushItemLayout {
    MeBrushBounds *bounds;  /* +0x18 */
};

/*
 * MeBrushWaypoint (size 0x20).
 *   vtable: _g_meBrushWaypointVtable (RVA 0x1b28c8; slot 0 = 0xea280,
 *           slot 1 = 0xea640 GetItemType -> 6, slot 2 = 0xea630 GetTarget -> +0x18)
 *   ctor:   ??0MeBrushWaypoint@@QAE@PAUTrail@@PAUTrailWaypoint@@@Z (RVA 0xe9330,
 *           170 B vc42-cxx-eh, FuncInfo 0x1b4bc0; 2 unwind states -> 0xe5f90, 0xe8b60)
 *   dtor:   ??1MeBrushWaypoint@@QAE@XZ (RVA 0xea230, 73 B vc42-cxx-eh, FuncInfo 0x1b4c60,
 *           unwind 0xea271 -> jmp 0xe8b60 ??1MeBrushItem@@QAE@XZ)
 */
struct MeBrushWaypointLayout : MeBrushItemLayout {
    TrailWaypoint *waypoint;  /* +0x18 */
    Trail *trail;             /* +0x1c */
};

/*
 * MeBrushOvl (full size 0x1bc; matches MeBrushOvl in include/me_brush_ovl.h).
 *   vtable: _g_meBrushOvlVtable (RVA 0x1b2df8; slot 0 = 0x11de10,
 *           slot 1 = 0x11dec0 GetItemKind -> 3,
 *           slot 2 = 0x11deb0 GetOverlay -> +0x1a8)
 *   ctor:   ??0MeBrushOvl@@QAE@PAUOverlayInstance@@@Z (RVA 0x11d590, behavioral)
 *   dtor:   ??1MeBrushOvl@@UAE@XZ (RVA 0x11d6c0, 79 B vc42-cxx-eh, FuncInfo 0x1b8728;
 *           installs _g_meBrushOvlVtable at [this+0x00] and unwinds via 0x11d707
 *           -> jmp 0xe8b60 ??1MeBrushItem@@QAE@XZ)
 */
struct MeBrushOvlLayout : MeBrushItemLayout {
    unsigned char placementMask[0x190];  /* +0x18..+0x1a7 */
    OverlayInstance *overlay;            /* +0x1a8 */
    OverlayEffect *overlayEffect;        /* +0x1ac */
    const void **offsetVtable;           /* +0x1b0 (EditorPoint offset) */
    int offsetX;                         /* +0x1b4 */
    int offsetY;                         /* +0x1b8 */
};

/* Compile-time layout assertions matching GOG 2.1.0.46 DKREIGN.EXE offsets. */
DR_I386_SIZE_CHECK(DrMeBrushUiListNodeSizeCheck, sizeof(MeBrushUiListNodeLayout) == 0x0c);
DR_I386_SIZE_CHECK(DrMeBrushItemSizeCheck, sizeof(MeBrushItemLayout) == 0x18);
DR_I386_SIZE_CHECK(DrMeBrushStartPointSizeCheck, sizeof(MeBrushStartPointLayout) == 0x1c);
DR_I386_SIZE_CHECK(DrMeBrushWaypointSizeCheck, sizeof(MeBrushWaypointLayout) == 0x20);
DR_I386_SIZE_CHECK(DrMeBrushOvlSizeCheck, sizeof(MeBrushOvlLayout) == 0x1bc);
DR_I386_SIZE_CHECK(DrMeBrushTrailWaypointViewSizeCheck, sizeof(MeBrushTrailWaypointView) == 0x10);

#endif /* DR_ME_BRUSH_HIERARCHY_H */
