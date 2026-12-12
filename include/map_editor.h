#ifndef DR_MAP_EDITOR_H
#define DR_MAP_EDITOR_H

#include "dr_types.h"
/*
 * Canonical MapEditor layout and shared ownership header (GOG 2.1.0.46 DKREIGN.EXE).
 *
 * Reconciles the competing local struct/class views across admitted MapEditor
 * anchor translation units and the 8 held mapeditor review entries:
 *   - src/recovery_d9f00.cpp           (??0MapEditor@@QAE@XZ, 0xd9f00, 351 B)
 *   - src/map_editor_init.cpp          (@MapEditor_Initialize@4, 0xda060, 1886 B)
 *   - src/recovered_da7c0.cpp          (@provisional_editor_cleanup_da7c0@4, 0xda7c0, 1019 B)
 *   - src/me_dabc0.cpp                 (?ActivateToolPanels@MapEditor@@QAEXXZ, 0xdabc0, 91 B)
 *   - src/me_dac20.cpp                 (?ClosePanels@MapEditor@@QAEXXZ, 0xdac20, 91 B)
 *   - src/mapeditor_run.cpp            (@MapEditor_Run@0, 0xdcd00, 208 B)
 *   - src/recovery_ee440.cpp           (?UpdateModeControls@MapEditor@@QAEXXZ, 0xee440, 232 B)
 *   - src/map_editor_finish_initialization.cpp (@MapEditor_FinishInitialization@4, 0xf7840, 31 B)
 *   - src/map_editor_forward_control_callback.cpp (@MapEditor_ForwardControlCallback@12, 0xfe1e0, 26 B)
 *   - Held units: 0xdc0b0, 0xdc7c0, 0xdd240, 0xf3dd0, 0xf7a30, 0xfa760, 0x102e10
 *
 * Singleton storage:
 *   _g_mapEditor at RVA 0x30e928 (constructed by ??0MapEditor@@QAE@XZ via static
 *   initializer thunk @MapEditor_InitializeSingleton@0 at RVA 0xd9eb0).
 *
 * Declarations here establish verified shared layout offsets, embedded subobject
 * boundaries, vtable/callback identities, and global bindings; they do not admit
 * held vc42-cxx-eh bodies or alter existing admitted TU definitions.
 */

#include <stddef.h>

/*
 * Geometry primitives used inside MapEditor and MeTool subobjects.
 *   MapEditorPoint: vtable _editMemberTable (RVA 0x1b26a8), size 0x0c.
 *   MapEditorRect:  vtable _menuBoundsTable (RVA 0x1b2780), size 0x14.
 */
struct MapEditorPointLayout {
    const void **vtable;  /* +0x00: _editMemberTable (0x1b26a8) */
    int x;                /* +0x04 */
    int y;                /* +0x08 */
};

struct MapEditorRectLayout {
    const void **vtable;  /* +0x00: _menuBoundsTable (0x1b2780) */
    int left;             /* +0x04 */
    int top;              /* +0x08 */
    int right;            /* +0x0c */
    int bottom;           /* +0x10 */
};

/*
 * Base MapEditor tool subobject (size 0x2c).
 *   vtable: _g_meToolBaseVtable (RVA 0x1b26b0)
 */
struct MapEditorToolBaseLayout {
    const void **vtable;           /* +0x00 */
    void *itemList;                /* +0x04 */
    unsigned int flags;            /* +0x08 (bit 0: isActive, bit 1: isLocked) */
    int mode;                      /* +0x0c */
    unsigned int rightDownTime;    /* +0x10 */
    MapEditorPointLayout dragStart; /* +0x14 */
    MapEditorPointLayout dragEnd;   /* +0x20 */
};

/*
 * Embedded tool subobject layouts inside MapEditor (verified in 0xd9f00):
 *   +0x070: MeBrushTool       (size 0x50, ctor ??0MeBrushTool@@QAE@XZ @ 0xe6580)
 *   +0x0c0: MeTerrainBrush    (size 0x88, ctor ??0MeTerrainBrush@@QAE@XZ @ 0xec580)
 *   +0x148: MeSelectTool      (size 0x44, vtable _g_meSelectToolVtable @ 0x1b25d8)
 *   +0x18c: MeRectTool        (size 0x44, ctor @MeRectTool_Construct@4 @ 0xebae0)
 *   +0x1d0: MeUnitBrushTool   (size 0x5c, vtable _g_meUnitBrushToolVtable @ 0x1b2508)
 *   +0x22c: MeBaseRectTool    (size 0x70)
 */
struct MapEditorBrushToolLayout {
    MapEditorToolBaseLayout base;  /* +0x00..+0x2b */
    MapEditorRectLayout selection; /* +0x2c..+0x3f */
    int brushSize;                 /* +0x40 */
    int brushShape;                /* +0x44 */
    int brushStep;                 /* +0x48 */
    unsigned int isBrushing;       /* +0x4c (bit 0) */
};

struct MapEditorTerrainBrushStorage {
    unsigned char raw[0x88];
};

struct MapEditorSelectToolLayout {
    MapEditorToolBaseLayout base;  /* +0x00..+0x2b */
    MapEditorRectLayout selection; /* +0x2c..+0x3f */
    int reserved40;                /* +0x40 */
};

struct MapEditorRectToolStorage {
    unsigned char raw[0x44];
};

struct MapEditorUnitBrushToolLayout {
    MapEditorBrushToolLayout base; /* +0x00..+0x4f */
    int reserved50[3];             /* +0x50..+0x5b */
};

struct MapEditorBaseRectToolLayout {
    MapEditorToolBaseLayout base;  /* +0x00..+0x2b */
    MapEditorRectLayout selection; /* +0x2c..+0x3f */
    unsigned char reserved40[0x30]; /* +0x40..+0x6f */
};

/*
 * Canonical MapEditor singleton layout (global _g_mapEditor at RVA 0x30e928).
 * Field names reconcile src/recovery_d9f00.cpp, src/map_editor_init.cpp,
 * src/recovered_da7c0.cpp, src/me_dabc0.cpp, src/me_dac20.cpp, and
 * src/recovery_ee440.cpp.
 */
struct MapEditorLayout {
    int reserved00;                           /* +0x00 */
    void *desktopSurface;                     /* +0x04 (Desktop / surface handle) */
    void *primaryWindow;                      /* +0x08 (main viewport / primary window) */
    int reserved0c;                           /* +0x0c */
    void *secondaryWindow;                    /* +0x10 */
    int reserved14[2];                        /* +0x14..+0x1b */
    void *toolPalette;                        /* +0x1c */
    int reserved20[2];                        /* +0x20..+0x27 */
    void *statusPanel;                        /* +0x28 */
    void *minimapPanel;                       /* +0x2c */
    int reserved30;                           /* +0x30 */
    void *terrainPanel;                       /* +0x34 */
    void *unitPanel;                          /* +0x38 */
    void *objectPanel;                        /* +0x3c */
    void *relationPanel;                      /* +0x40 */
    int reserved44;                           /* +0x44 */
    void *scenarioPanel;                      /* +0x48 */
    void *triggerPanel;                       /* +0x4c */
    unsigned char reserved50[0x1c];           /* +0x50..+0x6b */
    void *activeTool;                         /* +0x6c */
    MapEditorBrushToolLayout primaryBrushTool; /* +0x70 (size 0x50) */
    MapEditorTerrainBrushStorage terrainBrush; /* +0xc0 (size 0x88) */
    MapEditorSelectToolLayout selectTool;      /* +0x148 (size 0x44) */
    MapEditorRectToolStorage rectTool;         /* +0x18c (size 0x44) */
    MapEditorUnitBrushToolLayout unitBrushTool;/* +0x1d0 (size 0x5c) */
    MapEditorBaseRectToolLayout baseRectTool;  /* +0x22c (size 0x70) */
    int gridEnabled;                          /* +0x29c */
    int reserved2a0[6];                       /* +0x2a0..+0x2b7 */
    int snapEnabled;                          /* +0x2b8 */
    int dragState;                            /* +0x2bc */
    int hoverTileX;                           /* +0x2c0 */
    int hoverTileY;                           /* +0x2c4 */
    MapEditorRectLayout viewportRect0;        /* +0x2c8 (size 0x14) */
    MapEditorRectLayout viewportRect1;        /* +0x2dc (size 0x14) */
    MapEditorRectLayout viewportRect2;        /* +0x2f0 (size 0x14) */
    MapEditorRectLayout viewportRect3;        /* +0x304 (size 0x14) */
    unsigned char reserved318[0x90];          /* +0x318..+0x3a7 */
    int pendingAction;                        /* +0x3a8 */
    unsigned char reserved3ac[0x2c];          /* +0x3ac..+0x3d7 */
    MapEditorPointLayout cursorPos;           /* +0x3d8 (size 0x0c) */
    MapEditorRectLayout panelRect;            /* +0x3e4 (size 0x14) */
};

/*
 * Canonical MapEditor helper & callback declarations (GOG 2.1.0.46 DKREIGN.EXE).
 */
extern "C" {
extern unsigned char g_mapEditorPalette[];                  /* RVA 0x1fd2a0 (_g_mapEditorPalette) */
void __fastcall MapEditor_SetupPanel(void *panel);          /* RVA 0xf7a30 (@MapEditor_SetupPanel@4) */
int __fastcall MapEditor_ForwardControlCallback(void *control, int message, int param); /* RVA 0xfe1e0 (@MapEditor_ForwardControlCallback@12) */
void __fastcall MapEditor_HandleHotKey(void *desktop);      /* RVA 0x1034a0 (@MapEditor_HandleHotKey@4) */
}

/*
 * Compile-time layout assertions matching GOG 2.1.0.46 DKREIGN.EXE offsets.
 */
DR_I386_SIZE_CHECK(DrMapEditorPointSizeCheck, sizeof(MapEditorPointLayout) == 0x0c);
DR_I386_SIZE_CHECK(DrMapEditorRectSizeCheck, sizeof(MapEditorRectLayout) == 0x14);
DR_I386_SIZE_CHECK(DrMapEditorToolBaseSizeCheck, sizeof(MapEditorToolBaseLayout) == 0x2c);
DR_I386_SIZE_CHECK(DrMapEditorBrushToolSizeCheck, sizeof(MapEditorBrushToolLayout) == 0x50);
DR_I386_SIZE_CHECK(DrMapEditorSelectToolSizeCheck, sizeof(MapEditorSelectToolLayout) == 0x44);
DR_I386_SIZE_CHECK(DrMapEditorUnitBrushToolSizeCheck, sizeof(MapEditorUnitBrushToolLayout) == 0x5c);
DR_I386_SIZE_CHECK(DrMapEditorBaseRectToolSizeCheck, sizeof(MapEditorBaseRectToolLayout) == 0x70);
DR_I386_SIZE_CHECK(DrMapEditorActiveToolOffsetCheck, offsetof(MapEditorLayout, activeTool) == 0x6c);
DR_I386_SIZE_CHECK(DrMapEditorPrimaryBrushOffsetCheck, offsetof(MapEditorLayout, primaryBrushTool) == 0x70);
DR_I386_SIZE_CHECK(DrMapEditorTerrainBrushOffsetCheck, offsetof(MapEditorLayout, terrainBrush) == 0xc0);
DR_I386_SIZE_CHECK(DrMapEditorSelectToolOffsetCheck, offsetof(MapEditorLayout, selectTool) == 0x148);
DR_I386_SIZE_CHECK(DrMapEditorRectToolOffsetCheck, offsetof(MapEditorLayout, rectTool) == 0x18c);
DR_I386_SIZE_CHECK(DrMapEditorUnitBrushOffsetCheck, offsetof(MapEditorLayout, unitBrushTool) == 0x1d0);
DR_I386_SIZE_CHECK(DrMapEditorBaseRectOffsetCheck, offsetof(MapEditorLayout, baseRectTool) == 0x22c);
DR_I386_SIZE_CHECK(DrMapEditorGridEnabledOffsetCheck, offsetof(MapEditorLayout, gridEnabled) == 0x29c);
DR_I386_SIZE_CHECK(DrMapEditorSnapEnabledOffsetCheck, offsetof(MapEditorLayout, snapEnabled) == 0x2b8);
DR_I386_SIZE_CHECK(DrMapEditorViewportRect0OffsetCheck, offsetof(MapEditorLayout, viewportRect0) == 0x2c8);
DR_I386_SIZE_CHECK(DrMapEditorPendingActionOffsetCheck, offsetof(MapEditorLayout, pendingAction) == 0x3a8);
DR_I386_SIZE_CHECK(DrMapEditorCursorPosOffsetCheck, offsetof(MapEditorLayout, cursorPos) == 0x3d8);
DR_I386_SIZE_CHECK(DrMapEditorPanelRectOffsetCheck, offsetof(MapEditorLayout, panelRect) == 0x3e4);
DR_I386_SIZE_CHECK(DrMapEditorLayoutSizeCheck, sizeof(MapEditorLayout) == 0x3f8);

#endif /* DR_MAP_EDITOR_H */
