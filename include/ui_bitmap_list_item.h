#ifndef DR_UI_BITMAP_LIST_ITEM_H
#define DR_UI_BITMAP_LIST_ITEM_H

// Shared MapEditor list-item base subobject whose destructor lives at
// GOG 2.1.0.46 DKREIGN.EXE RVA 0x107410 (??1UiBitmapListItem@@QAE@XZ).
// Used by MeTerrainTool, MeUnitTool, MeBuildingTool, and related list items.
struct UiBitmapListItem {
    ~UiBitmapListItem(); // RVA 0x107410 (??1UiBitmapListItem@@QAE@XZ)
};

#endif // DR_UI_BITMAP_LIST_ITEM_H
