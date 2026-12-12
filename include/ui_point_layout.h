#ifndef DR_UI_POINT_LAYOUT_H
#define DR_UI_POINT_LAYOUT_H

#include "dr_types.h"
/*
 * Canonical UiPoint layout and config-serialization binding declarations
 * (GOG 2.1.0.46 DKREIGN.EXE).
 *
 * Reconciles verified field offsets, vtable address, and method ABIs across
 * admitted UiPoint anchor TUs:
 *   - src/ui_point_assign.cpp          (0x16f470, ??4UiPoint@@QAE?AU0@ABU0@@Z, 46 B matching)
 *   - src/ui_bounds_ctor_points.cpp    (0xe5c10,  ??0UiBounds@@QAE@ABUUiPoint@@0@Z, 47 B matching)
 * and the two UiPoint config-serialization methods:
 *   - 0x19f8a0 (?LoadConfig@UiPoint@@QAEHPAVUiConfigTree@@PBD@Z, 74 B [0x19f8a0, 0x19f8ea))
 *   - 0x19f8f0 (?SaveConfig@UiPoint@@QAEHPAVUiConfigTree@@PBD@Z, 74 B [0x19f8f0, 0x19f93a))
 */

#include <stddef.h>

extern "C" {
extern const void * const pointDispatch[]; /* RVA 0x1b26a8 (_pointDispatch) */
extern char g_uiPointLoadSection[];        /* RVA 0x212680 (_g_uiPointLoadSection: "Point") */
extern char g_uiPointLoadKeyX[];           /* RVA 0x212688 (_g_uiPointLoadKeyX: "x") */
extern char g_uiPointLoadKeyY[];           /* RVA 0x21268c (_g_uiPointLoadKeyY: "y") */
extern char g_uiPointSaveSection[];        /* RVA 0x212690 (_g_uiPointSaveSection: "Point") */
extern char g_uiPointSaveKeyX[];           /* RVA 0x212698 (_g_uiPointSaveKeyX: "x") */
extern char g_uiPointSaveKeyY[];           /* RVA 0x21269c (_g_uiPointSaveKeyY: "y") */
}

/*
 * 2D integer point with vtable header (size 0x0c).
 *   vtable: _pointDispatch (RVA 0x1b26a8)
 *   methods:
 *     0x16f470  ??4UiPoint@@QAE?AU0@ABU0@@Z
 *     0x19f8a0  ?LoadConfig@UiPoint@@QAEHPAVUiConfigTree@@PBD@Z
 *     0x19f8f0  ?SaveConfig@UiPoint@@QAEHPAVUiConfigTree@@PBD@Z
 */
struct UiPointLayout {
    const void *vtable; /* +0x00 */
    int x;              /* +0x04 */
    int y;              /* +0x08 */
};

/* Compile-time size and offset assertions matching GOG 2.1.0.46 DKREIGN.EXE. */
DR_I386_SIZE_CHECK(DrUiPointSizeCheck, sizeof(UiPointLayout) == 0x0c);
DR_I386_SIZE_CHECK(DrUiPointVtableOffCheck, offsetof(UiPointLayout, vtable) == 0x00);
DR_I386_SIZE_CHECK(DrUiPointXOffCheck, offsetof(UiPointLayout, x) == 0x04);
DR_I386_SIZE_CHECK(DrUiPointYOffCheck, offsetof(UiPointLayout, y) == 0x08);

#endif /* DR_UI_POINT_LAYOUT_H */
