#ifndef DR_ME_BRUSH_ITEM_H
#define DR_ME_BRUSH_ITEM_H

// Shared MapEditor brush-item base subobject whose destructor lives at
// GOG 2.1.0.46 DKREIGN.EXE RVA 0xe8b60 (??1MeBrushItem@@QAE@XZ).
// Used by MeBrushBuild, MeBrushUnitItem, MeBrushWaypointNode, MeBrushObjectNode, and related items.
struct MeBrushItem {
    ~MeBrushItem(); // RVA 0xe8b60 (??1MeBrushItem@@QAE@XZ)
};

#endif // DR_ME_BRUSH_ITEM_H
