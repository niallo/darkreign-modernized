#ifndef DR_TIDIAL_LAYOUT_H
#define DR_TIDIAL_LAYOUT_H

#include "dr_types.h"
/*
 * Canonical shared TiDial layout and extern declarations for the 'tidial'
 * owner cluster in GOG 2.1.0.46 DKREIGN.EXE (decoded image SHA-256
 * c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90):
 *
 *   - 0x1ac970  ??0TiDial@@QAE@PBDPAX@Z
 *               full EH extent 667 B [0x1ac970, 0x1acc0b)
 *               (546 B straight-line body [0x1ac970, 0x1acb92) +
 *                121 B VC4.2 EH unwind funclets [0x1acb92, 0x1acc0b)),
 *               handler 0x1acbf9, FuncInfo 0x1c0ec8 (maxState=9,
 *               pUnwindMap=0x5c0ee8):
 *                 state 8 -> 6: 0x1acba0 (this+0xd8 ??1UiBitmap@@QAE@XZ     0xdce00)
 *                 state 7 -> 6: 0x1acb92 (this+0xec ??1EditorString@@QAE@XZ 0x1a0820)
 *                 state 6 -> 4: 0x1acbbc (this+0xa8 ??1UiBitmap@@QAE@XZ     0xdce00)
 *                 state 5 -> 4: 0x1acbae (this+0xbc ??1EditorString@@QAE@XZ 0x1a0820)
 *                 state 4 -> 2: 0x1acbd8 (this+0x78 ??1UiBitmap@@QAE@XZ     0xdce00)
 *                 state 3 -> 2: 0x1acbca (this+0x8c ??1EditorString@@QAE@XZ 0x1a0820)
 *                 state 2 -> 0: 0x1acbee (this+0x48 ??1UiBitmap@@QAE@XZ     0xdce00)
 *                 state 1 -> 0: 0x1acbe3 (this+0x5c ??1EditorString@@QAE@XZ 0x1a0820)
 *                 state 0 ->-1: 0x1acc03 (this+0x00 ??1Panel@@QAE@XZ        0xe6100)
 *               Followed by 5 B VC4.2 .text alignment padding [0x1acc0b, 0x1acc10)
 *               (05 00 00 00 00, add eax, 0; one of 316 identical 5-byte
 *               16-byte-alignment paddings in .text).
 *               Interior slice [0x1ac9a0, 0x1acb92) (498 B) starts 48 B into
 *               0x1ac970 at push ecx before call 0x59fa20 and has zero xrefs;
 *               it is non-standalone and excluded from independent recovery.
 *
 *   - 0x1acc10  ??0TiDial@@QAE@PBDPAXABUUiBounds@@ABUUiBitmap@@333HHPAHABUEditorPoint@@5@Z
 *               full EH extent 975 B [0x1acc10, 0x1acfdf)
 *               (816 B body [0x1acc10, 0x1acf40) +
 *                159 B VC4.2 EH unwind funclets [0x1acf40, 0x1acfdf)),
 *               handler 0x1acfcd, FuncInfo 0x1c0f30 (maxState=13,
 *               pUnwindMap=0x5c0f50):
 *                 states 12..9 -> 8: 0x1acf40/0x1acf48/0x1acf50/0x1acf5b
 *                                    (temporary UiBitmap dtors at [ebp-0x40/-0x70/-0xa0/-0xd0])
 *                 states 8..0:       member UiBitmap/EditorString and Panel dtors.
 *               Followed by 1 B alignment padding [0x1acfdf, 0x1acfe0) (0x90).
 *
 * Reconciles verified field offsets across admitted TiDial and Panel anchor TUs
 * (src/tidial_draw.cpp, src/recovery_1ad150.cpp, src/recovery_1ad200.cpp,
 * src/recovery_1ad190.cpp, src/recovery_1ad3d0.cpp, src/panel_ctor.cpp,
 * src/ui_bitmap_assign.cpp, src/recovery_1a0820.cpp) while preserving existing
 * headers and admitted anchor sources untouched so pinned VC4.2 codegen is
 * retained.
 */

#include <stddef.h>
#include "panel_layout.h"

/*
 * Canonical TiDial control (size 0x130).
 *   primary vtable:   _g_tiDialVtable       (RVA 0x1b3860) at +0x00
 *     slot 0  (+0x00): 0x1ad400  TiDial::ScalarDeletingDtor
 *     slot 5  (+0x14): 0x1ad200  ?HandleEvent@TiDial@@UAEXPAPAVTiControl@@HPAUTiEvent@@@Z
 *     slot 6  (+0x18): 0x1ad190  ?HandleMouseEvent@UiToggleButton@@QAEXHHH@Z
 *     slot 8  (+0x20): 0x1acfe0  ?Draw@TiDial@@QAEXH@Z
 *     slot 9  (+0x24): 0x1ad150  ?ReleaseBitmaps@TiDial@@QAEXXZ
 *     slot 10 (+0x28): 0x1ad3d0  ?FormatLevel@UiLevelSlider@@QAEPADXZ ("Level=%d")
 *   secondary vtable: _g_tiDialBoundsVtable (RVA 0x1b3858) at +0x10
 *     slots [0x19fc10, 0x19fdd0] (matching Panel secondary UiBounds vtable)
 */
struct TiDialLayout : PanelLayout {
    UiBitmap inactiveImage;       /* +0x48..+0x77 (0x30 B; EditorString at +0x5c) */
    UiBitmap highlightImage;      /* +0x78..+0xa7 (0x30 B; EditorString at +0x8c) */
    UiBitmap activeImage;         /* +0xa8..+0xd7 (0x30 B; EditorString at +0xbc) */
    UiBitmap fillImage;           /* +0xd8..+0x107 (0x30 B; EditorString at +0xec) */
    int *levelPtr;                /* +0x108 */
    int savedLevel;               /* +0x10c */
    int minLevel;                 /* +0x110 */
    int maxLevel;                 /* +0x114 */
    PanelPointLayout fillOrigin;  /* +0x118..+0x123 (vtable _editMemberTable 0x1b26a8) */
    PanelPointLayout step;        /* +0x124..+0x12f (vtable _editMemberTable 0x1b26a8) */
};

extern "C" {
/* Bound TiDial vtables in .rdata */
extern const void *g_tiDialBoundsVtable[]; /* RVA 0x1b3858 */
extern const void *g_tiDialVtable[];       /* RVA 0x1b3860 */
}

/* Compile-time size and offset assertions matching GOG 2.1.0.46 DKREIGN.EXE. */
DR_I386_SIZE_CHECK(DrTiDialSizeCheck, sizeof(TiDialLayout) == 0x130);
DR_I386_SIZE_CHECK(DrTiDialInactiveImgOffCheck, offsetof(TiDialLayout, inactiveImage) == 0x48);
DR_I386_SIZE_CHECK(DrTiDialHighlightImgOffCheck, offsetof(TiDialLayout, highlightImage) == 0x78);
DR_I386_SIZE_CHECK(DrTiDialActiveImgOffCheck, offsetof(TiDialLayout, activeImage) == 0xa8);
DR_I386_SIZE_CHECK(DrTiDialFillImgOffCheck, offsetof(TiDialLayout, fillImage) == 0xd8);
DR_I386_SIZE_CHECK(DrTiDialLevelPtrOffCheck, offsetof(TiDialLayout, levelPtr) == 0x108);
DR_I386_SIZE_CHECK(DrTiDialSavedLevelOffCheck, offsetof(TiDialLayout, savedLevel) == 0x10c);
DR_I386_SIZE_CHECK(DrTiDialMinLevelOffCheck, offsetof(TiDialLayout, minLevel) == 0x110);
DR_I386_SIZE_CHECK(DrTiDialMaxLevelOffCheck, offsetof(TiDialLayout, maxLevel) == 0x114);
DR_I386_SIZE_CHECK(DrTiDialFillOriginOffCheck, offsetof(TiDialLayout, fillOrigin) == 0x118);
DR_I386_SIZE_CHECK(DrTiDialStepOffCheck, offsetof(TiDialLayout, step) == 0x124);

#endif /* DR_TIDIAL_LAYOUT_H */
