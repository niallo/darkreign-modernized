#ifndef DR_ME_SELECTION_H
#define DR_ME_SELECTION_H

// Shared Map Editor Selection / Waypoint-Editor ABI declarations
// Target: GOG 2.1.0.46 DKREIGN.EXE
//
// Vtable & dispatch provenance:
//   - _g_meBrushToolVtable (RVA 0x1b27f0, VA 0x5b27f0) is the primary vtable for
//     MeSelectionTool / MeEditorTool.
//   - Slot +0x40 (RVA 0x1b2830): 0x4e89c0 (RVA 0xe89c0, 8 B)
//       mov eax, [ecx]
//       jmp [eax+0xc4]
//     Called directly from 0xea0fd (inside 0xea0f0) with 0 stack arguments
//     (`mov ecx, esi; call 0x4e89c0`).
//   - Slot +0xc4 (RVA 0x1b28b4): 0x4e7050 (RVA 0xe7050, 265 B)
//     Admitted as ?ClearAllLists@MeEditorTool@@QAEXXZ
//     (src/me_editor_tool_clear_all_lists.cpp, void __thiscall ClearAllLists()).
//   - Therefore 0xe89c0 is a 0-arg __thiscall virtual-dispatch thunk on
//     MeSelectionTool that tail-dispatches to virtual slot +0xc4 (ClearAllLists).
//
// Waypoint label helper boundary provenance:
//   - [0xe8f70, 0xe8ff3) (131 B) is a standalone __thiscall method on
//     MeWaypointEditor (2 stack args, `ret 0x8`): converts node->x (+0x04) and
//     node->y (+0x08) via @Me_TileToScreen@8 (0x102bf0) using an EditorPoint
//     with vtable _editMemberTable (0x1b26a8), then draws the "%02d" index
//     label in shadow (_g_editorShadowFont 0x30e97c, format 0x1fe54c) and
//     foreground (_g_editorForegroundFont 0x30e980, format 0x1fe554) via
//     _EditorFont_DrawFormatted (0x1a6810).
//   - [0xe8f80, 0xe8ff3) was a mid-function fragment 16 B after the true
//     prologue at 0xe8f70 and must not be dispatched standalone.

#ifdef __cplusplus
extern "C" {
#endif

extern const void *g_meBrushToolVtable[];       // RVA 0x1b27f0 (_g_meBrushToolVtable)
extern const void *pointDispatch[];           // RVA 0x1b26a8 (_editMemberTable)
extern void *g_editorShadowFont;                // RVA 0x30e97c (_g_editorShadowFont)
extern void *g_editorForegroundFont;            // RVA 0x30e980 (_g_editorForegroundFont)
extern const char g_meWaypointLabelFormatFg[];  // RVA 0x1fe554 ("%02d")

#ifdef __cplusplus
}

struct MeSelectionToolVtableSlots {
    enum {
        kSlotClearSelectionListsThunk = 0x40,   // RVA 0xe89c0 (8 B)
        kSlotClearAllLists            = 0xc4    // RVA 0xe7050 (?ClearAllLists@MeEditorTool@@QAEXXZ)
    };
};

struct MeSelectionToolBase {
    void **vtable;                              // +0x00 (_g_meBrushToolVtable at 0x1b27f0)
};

#endif

#endif // DR_ME_SELECTION_H
