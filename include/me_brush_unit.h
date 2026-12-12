#ifndef DARKREIGN_ME_BRUSH_UNIT_H
#define DARKREIGN_ME_BRUSH_UNIT_H

#include "dr_types.h"
// Shared canonical layout and ABI declarations for the MeBrushItem -> MeBrushUnit
// map-editor selection hierarchy in decoded GOG 2.1.0.46 DKREIGN.EXE
// (SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90).
//
// Retail hierarchy & vtable evidence (verified from build/game.pe .rdata):
//   UiListNode        (0x0c B, vtable _g_uiListNodeVtable        0x1b2794, dtor ??1UiListNode@@QAE@XZ   0xe5f90)
//   MeBrushItem       (0x18 B, vtable _g_meBrushItemVtable       0x1b2938, dtor ??1MeBrushItem@@QAE@XZ  0xe8b60)
//     -> MeBrushBuild     (0x1bc B, vtable _g_meBrushBuildVtable     0x1b2e68, ctor 0x11e070, dtor 0xe89d0)
//     -> MeBrushUnit      (0x1c  B, vtable _g_meBrushUnitVtable      0x1b2ed8, ctor 0x11ee60, dtor 0xe8a20)
//     -> EditorRecordNode (0x28  B, vtable _g_editorRecordNodeVtable 0x1b2b38, ctor 0xebd30,  dtor 0xe8a70)
//     -> MeBrushOvl       (0x1bc B, vtable _g_meBrushOvlVtable       0x1b2df8, ctor 0x11d590, dtor 0x11d6c0)
//
// Layout reconciliation:
//   - UiListNode (include/me_brush_build.h) and EditorListNode (include/editor_list.h)
//     share the identical 12-byte VC4.2 prefix: +0x00 vtable, +0x04 next, +0x08 prev.
//   - MeBrushBuild (0xe89d0), MeBrushUnit (0xe8a20), and EditorRecordNode (0xe8a70)
//     destructors are all 73-byte VC4.2 /GX compiler-generated virtual destructors
//     with no vtable store that chain directly to ??1MeBrushItem@@QAE@XZ (0xe8b60),
//     which in turn chains to ??1UiListNode@@QAE@XZ (0xe5f90).
//   - MapEditorUnit* (used by MeBrushUnit::MeBrushUnit at 0x11ee60) points to the same
//     runtime unit object whose layout is modeled by struct Unit in include/unit_state.h
//     (sourceBuilding BuildId at +0x168, destinationBuilding BuildId at +0x170).
//   - Concrete classifier receiver: _g_meBrushToolVtable (0x1b27f0) and
//     _g_meUnitBrushToolVtable (0x1b2508) both implement virtual slot 31 (+0x7c) at
//     0xe7350 (Classify(MeBrushItem*)), dispatched by all five collectors called from
//     slot 30 (+0x78) 0xe7e30 (0xe79c0, 0xe7840, 0xe7570, 0xe7b40, 0xe7cc0).

#include "me_brush_build.h"
#include "unit_state.h"

struct MapEditorUnit;

struct UnitTeamIterator {
    unsigned int storage[16];
};

DR_I386_SIZE_CHECK(DrUnitTeamIteratorSizeCheck, sizeof(UnitTeamIterator) == 0x40);

struct MeBrushUnit : public MeBrushItem {
    MapEditorUnit *selectedUnit; // +0x18

    MeBrushUnit(MapEditorUnit *unit); // 0x11ee60 (??0MeBrushUnit@@QAE@PAUMapEditorUnit@@@Z)
    virtual ~MeBrushUnit();           // 0xe8a20  (??1MeBrushUnit@@UAE@XZ)

    // Inherits UiListNode virtual table layout (slots 0..15, +0x00..+0x3c) from
    // include/me_brush_build.h without adding extra vtable slots:
    //   slot  0 (+0x00): scalar deleting dtor  -> 0x11f540 (_g_meBrushUnitVtable 0x1b2ed8)
    //   slot  5 (+0x14): vslot05()             -> 0x11f0a0
    //   slot 13 (+0x34): vslot13()             -> 0x11f220 (DrawUnitOverlay)
    //   slot 15 (+0x3c): IntersectsBounds(const UiBounds &) -> 0xea490 (inherited from MeBrushItem)
};

DR_I386_SIZE_CHECK(DrMeBrushUnitSizeCheck, sizeof(MeBrushUnit) == 0x1c);

extern "C" {
void __fastcall UnitTeamIterator_StartAll(UnitTeamIterator *iterator); // RVA 0x66fb0
MapEditorUnit *__fastcall UnitTeamIterator_Next(UnitTeamIterator *iterator); // RVA 0x670c0
int __fastcall provisional_sub_64100(BuildId *buildId); // RVA 0x1e4c0
}

#endif
