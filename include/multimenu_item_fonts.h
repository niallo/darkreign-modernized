#ifndef DARKREIGN_MULTIMENU_ITEM_FONTS_H
#define DARKREIGN_MULTIMENU_ITEM_FONTS_H

// Shared pointer-storage identities, GOG 2.1.0.46 DKREIGN.EXE.
// ScenarioItem constructor 0x1a5e10 receives these as void* arguments
// 1/2/3 at call sites 0x147311, 0x14737b and 0x1474ec; setup calls
// 0x12da11 and 0x12de40 corroborate the same ordering. The constructor
// forwards argument 1 to EditorDirectoryItem and stores 2/3 at +0x4c/+0x50.
// This interface does not establish the allocated font object's class,
// initialization owner or lifetime. See the independent binding audit in
// docs/drive/multimenuchat-173990c8/; no control/manager view is declared.
extern "C" {
extern void *g_mmLocationDisabledFont; // pointer slot RVA 0x30f474
extern void *g_mmLocationNormalFont;   // pointer slot RVA 0x30f478
extern void *g_mmLocationSelectedFont; // pointer slot RVA 0x30f47c
}

#endif
