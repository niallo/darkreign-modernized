#ifndef DR_TIEDIT_LAYOUT_H
#define DR_TIEDIT_LAYOUT_H

/*
 * Canonical shared layout header for the `tiedit` owner cluster.
 * Target: GOG 2.1.0.46 DKREIGN.EXE
 * Decoded image SHA-256:
 *   c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
 *
 * Evidence summary (pass 1796573733492231000-9b48a49b):
 * - Consolidates the shared EditBase (0x68 B) / TIEdit (0x88 B) layout,
 *   the 12-slot TIEdit primary vtable (`_editPrimaryTable`, RVA 0x1b3938),
 *   the 0x54-byte MePlasmaPreview global owner (`_g_mePlasmaPreview`,
 *   RVA 0x30ece0), and the Internet address-book list/item layouts
 *   (`_g_mmInetAddressList` 0x30f664, `_g_mmInetSelectedItem` 0x30f678)
 *   referenced by the three held `tiedit` callback units:
 *     * 0xe4fd0 [0xe4fd0, 0xe50f0) (288 B = 262 B body + 26 B VC4.2 /GX EH
 *       tail; FuncInfo 0x1b45c0, maxState=2, unwind[0]=0xe50e8 -> 0x1a0820,
 *       unwind[1]=0xe50d6 -> 0x1a0820):
 *         @MeTerrain_PlasmaSeedEditCallback@12 (currently bound as
 *         _MeTerrain_PlasmaSeedEditCallback in config/bindings.json; ABI
 *         migration to __fastcall requires coordinated anchor/evidence update)
 *     * 0xf5c60 [0xf5c60, 0xf5d74) (276 B = 250 B body + 26 B VC4.2 /GX EH
 *       tail; FuncInfo 0x1b5830, maxState=2, unwind[0]=0xf5d6c -> 0x1a0820,
 *       unwind[1]=0xf5d5a -> 0x1a0820):
 *         @Me_ClampScenarioDimensionEdit@12
 *     * 0x152fb0 [0x152fb0, 0x153125) (373 B = 347 B body + 26 B VC4.2 /GX EH
 *       tail; FuncInfo 0x1bc648, maxState=2, unwind[0]=0x15310b -> 0x1a0820,
 *       unwind[1]=0x15311d -> 0x1a0820):
 *         @MultiMenu_OnInetAddressSelect@12
 * - Canonical TIEdit primary vtable `_editPrimaryTable` (RVA 0x1b3938, 12 slots;
 *   10/12 slots admitted on main):
 *     * [+0x00] 0x1aec00 (?ScalarDeletingDestructor@TiEditControl@@QAEPAXI@Z, held)
 *     * [+0x04] 0x1a0150 (?NotifyParent@UiControl@@QAEXHPAX@Z, matching)
 *     * [+0x08] 0x0e6070 (?SetActiveFlag@MenuPanel@@QAEXXZ, matching)
 *     * [+0x0c] 0x0e6080 (?ClearActiveFlag@MenuPanel@@QAEXXZ, matching)
 *     * [+0x10] 0x0e60b0 (?IgnorePrimaryNotification@InterfaceDefaults@@QAEXXZ, matching)
 *     * [+0x14] 0x1aebd0 (?HandleEvent@EditRefreshControl@@QAEXPAXH0@Z, exact)
 *     * [+0x18] 0x1a46b0 (?OnMouseEvent@TIEdit@@QAEXHHH@Z, matching)
 *     * [+0x1c] 0x0e60a0 (?IgnoreThreeWordNotification@InterfaceDefaults@@QAEXKKK@Z, matching)
 *     * [+0x20] 0x1ae860 (?Draw@TIEdit@@QAEXH@Z, behavioral)
 *     * [+0x24] 0x1ae850 (unadmitted)
 *     * [+0x28] 0x0e60d0 (?GetEmptyLabel@MeLabelProvider@@QAEPBDXZ, exact)
 *     * [+0x2c] 0x0e60e0 (?IgnoreWordNotification@InterfaceDefaults@@QAEXK@Z, matching)
 *   Note: TiControl base primary vtable at RVA 0x1b3610 shares slots +0x04..+0x10
 *   and +0x1c, +0x28, +0x2c, while providing ?Draw@TiControl@@QAEXH@Z (0x19ffb0,
 *   behavioral) at +0x20.
 *
 * This header is additive and intentionally does not alter `include/tiedit.h`,
 * `include/editor_string.h`, or `include/editor_list.h` included by already-admitted
 * VC4.2 anchor TUs.
 */

#include <stddef.h>

#ifdef __cplusplus
extern "C" {
#endif

/* Canonical TIEdit / MePlasmaPreview / MmInet globals already bound in config/bindings.json */
extern const void *editPrimaryTable[];          /* RVA 0x1b3938 (12 slots) */
extern const void *editSecondaryTable[];        /* RVA 0x1b3930 */
extern const void *pointDispatch[];           /* RVA 0x1b26a8 */

#ifdef __cplusplus
}
#endif

/* C/C++-compatible 0x0c-byte EditorString subobject layout (dtor 0x1a0820, assign 0x1a0380) */
typedef struct TIEditEditorStringLayout {
    char *text;                         /* +0x00 */
    unsigned int capacity;              /* +0x04 */
    unsigned int length;                /* +0x08 */
} TIEditEditorStringLayout;             /* size 0x0c */

/* C/C++-compatible 0x0c-byte EditorListNode prefix */
typedef struct TIEditListNodeLayout {
    void *vtable;                       /* +0x00 */
    struct TIEditListNodeLayout *next;  /* +0x04 */
    struct TIEditListNodeLayout *prev;  /* +0x08 */
} TIEditListNodeLayout;                 /* size 0x0c */

/*
 * Canonical 0x68-byte EditBase layout matching `include/tiedit.h` and observed
 * across constructors (0x1a34c0, 0x1a3590, 0x1a3690), destructor (0x1a37c0),
 * and callbacks (0xe4fd0, 0xf5c60, 0x152fb0).
 */
typedef struct TIEditBaseLayout {
    const void **primary;                   /* +0x00: vtable 0x1b3938 (TIEdit) */
    int unknown04[3];                       /* +0x04..+0x0f */
    const void **secondary;                 /* +0x10: vtable 0x1b3930 */
    int unknown14[2];                       /* +0x14..+0x1b */
    int width;                              /* +0x1c */
    int unknown20[11];                      /* +0x20..+0x4b */
    TIEditEditorStringLayout *boundString;  /* +0x4c: optional EditorString receiver */
    unsigned char *text;                    /* +0x50: writable NUL-terminated buffer */
    int unknown54[2];                       /* +0x54..+0x5b */
    int cursorPosition;                     /* +0x5c: reset to 0 on callback update */
    int unknown60;                          /* +0x60 */
    unsigned int flags;                     /* +0x64: bit 0 set on dialog edit controls */
} TIEditBaseLayout;                         /* size 0x68 */

/*
 * Canonical 0x88-byte TIEdit layout matching `include/tiedit.h` and recovered
 * constructors (0x1ae440, 0x1ae570, 0x1ae6a0) and Draw (0x1ae860).
 */
typedef struct TIEditControlLayout {
    TIEditBaseLayout base;              /* +0x00..+0x67 */
    void *style;                        /* +0x68: EditStyle * */
    const void **memberTable;           /* +0x6c: 0x1b26a8 */
    int inset;                          /* +0x70 */
    int vertical;                       /* +0x74 */
    int position;                       /* +0x78 */
    int option;                         /* +0x7c */
    int unknown80;                      /* +0x80 */
    int justification;                  /* +0x84 */
} TIEditControlLayout;                  /* size 0x88 */

/*
 * Canonical 0x54-byte MePlasmaPreview layout owned by `_g_mePlasmaPreview`
 * (RVA 0x30ece0). Proven interior field addresses referenced by 0xe4fd0:
 *   - seed     (+0x40) -> RVA 0x30ed20 (written via atoi, read for format)
 *   - seedEdit (+0x4c) -> RVA 0x30ed2c (TIEdit * dereferenced for text/Draw)
 */
typedef struct TIEditMePlasmaPreviewLayout {
    unsigned char previewBitmap[0x10];  /* +0x00..+0x0f: GraphBitmap */
    unsigned char *plasmaBuffer;        /* +0x10 */
    unsigned char heightPalette[12];    /* +0x14..+0x1f */
    unsigned char srcOrigin[0x0c];      /* +0x20..+0x2b: UiPoint */
    unsigned char dstRect[0x14];        /* +0x2c..+0x3f: UiRect */
    unsigned int seed;                  /* +0x40: RVA 0x30ed20 */
    int roughness;                      /* +0x44: RVA 0x30ed24 */
    int waterLevel;                     /* +0x48: RVA 0x30ed28 */
    TIEditControlLayout *seedEdit;      /* +0x4c: RVA 0x30ed2c */
    const void *clipControl;            /* +0x50: RVA 0x30ed30 */
} TIEditMePlasmaPreviewLayout;          /* size 0x54 */

/*
 * Canonical 0x4c-byte Internet address-book list item layout shared across
 * MultiMenu Internet callbacks (0x152aa0, 0x152cf0, 0x152fb0, 0x153130, 0x1535d0).
 */
typedef struct TIEditInetAddressListItemLayout {
    TIEditListNodeLayout node;          /* +0x00..+0x0b */
    unsigned int widgetAndBounds[10];   /* +0x0c..+0x33 */
    TIEditEditorStringLayout name;      /* +0x34..+0x3f */
    TIEditEditorStringLayout address;   /* +0x40..+0x4b */
} TIEditInetAddressListItemLayout;      /* size 0x4c */

/*
 * Canonical Internet address-book list control layout owned by
 * `_g_mmInetAddressList` (RVA 0x30f664) and walked in 0x152fb0 / 0x153130.
 */
typedef struct TIEditInetAddressListLayout {
    unsigned int controlState[20];          /* +0x00..+0x4f */
    int selectedIndex;                      /* +0x50 */
    unsigned int listState[16];             /* +0x54..+0x93 */
    TIEditInetAddressListItemLayout *head;  /* +0x94 */
} TIEditInetAddressListLayout;              /* size 0x98 */

#ifdef __cplusplus
/*
 * C++ virtual receiver projection for EditBase/TIEdit matching primary vtable
 * 0x1b3938 (`_editPrimaryTable`). Preserves exact 0x68-byte size and field
 * offsets while exposing virtual slot +0x0c (ClearActiveFlag / refresh) and
 * slot +0x20 (Draw(int)) for callbacks 0xe4fd0, 0xf5c60, and 0x152fb0.
 */
struct TIEditBaseVirtual {
    virtual void *ScalarDeletingDestructor(unsigned int flags); /* +0x00: 0x1aec00 */
    virtual void NotifyParent(int code, void *param);           /* +0x04: 0x1a0150 */
    virtual void SetActiveFlag();                               /* +0x08: 0x0e6070 */
    virtual void ClearActiveFlag();                             /* +0x0c: 0x0e6080 */
    virtual void IgnorePrimaryNotification();                   /* +0x10: 0x0e60b0 */
    virtual void HandleEvent(void *a, int b, void *c);          /* +0x14: 0x1aebd0 */
    virtual void OnMouseEvent(int x, int y, int buttons);       /* +0x18: 0x1a46b0 */
    virtual void IgnoreThreeWordNotification(unsigned a, unsigned b, unsigned c); /* +0x1c: 0x0e60a0 */
    virtual void Draw(int flags);                               /* +0x20: 0x1ae860 */
    virtual void Slot24();                                      /* +0x24: 0x1ae850 */
    virtual const char *GetEmptyLabel();                        /* +0x28: 0x0e60d0 */
    virtual void IgnoreWordNotification(unsigned a);            /* +0x2c: 0x0e60e0 */

    int unknown04[3];                       /* +0x04..+0x0f */
    const void **secondary;                 /* +0x10 */
    int unknown14[2];                       /* +0x14..+0x1b */
    int width;                              /* +0x1c */
    int unknown20[11];                      /* +0x20..+0x4b */
    TIEditEditorStringLayout *boundString;  /* +0x4c */
    unsigned char *text;                    /* +0x50 */
    int unknown54[2];                       /* +0x54..+0x5b */
    int cursorPosition;                     /* +0x5c */
    int unknown60;                          /* +0x60 */
    unsigned int flags;                     /* +0x64 */
};
#endif /* __cplusplus */

#define DR_TE_STATIC_ASSERT(name, cond) \
    typedef char dr_te_static_assert_##name[(cond) ? 1 : -1]

DR_TE_STATIC_ASSERT(editor_string_size, sizeof(TIEditEditorStringLayout) == 0x0c);
DR_TE_STATIC_ASSERT(list_node_size, sizeof(TIEditListNodeLayout) == 0x0c);
DR_TE_STATIC_ASSERT(editbase_size, sizeof(TIEditBaseLayout) == 0x68);
DR_TE_STATIC_ASSERT(editbase_bound_off, offsetof(TIEditBaseLayout, boundString) == 0x4c);
DR_TE_STATIC_ASSERT(editbase_text_off, offsetof(TIEditBaseLayout, text) == 0x50);
DR_TE_STATIC_ASSERT(editbase_cursor_off, offsetof(TIEditBaseLayout, cursorPosition) == 0x5c);
DR_TE_STATIC_ASSERT(editbase_flags_off, offsetof(TIEditBaseLayout, flags) == 0x64);
DR_TE_STATIC_ASSERT(tiedit_size, sizeof(TIEditControlLayout) == 0x88);
DR_TE_STATIC_ASSERT(tiedit_style_off, offsetof(TIEditControlLayout, style) == 0x68);
DR_TE_STATIC_ASSERT(tiedit_just_off, offsetof(TIEditControlLayout, justification) == 0x84);
DR_TE_STATIC_ASSERT(plasma_preview_size, sizeof(TIEditMePlasmaPreviewLayout) == 0x54);
DR_TE_STATIC_ASSERT(plasma_preview_seed_off, offsetof(TIEditMePlasmaPreviewLayout, seed) == 0x40);
DR_TE_STATIC_ASSERT(plasma_preview_edit_off, offsetof(TIEditMePlasmaPreviewLayout, seedEdit) == 0x4c);
DR_TE_STATIC_ASSERT(inet_item_size, sizeof(TIEditInetAddressListItemLayout) == 0x4c);
DR_TE_STATIC_ASSERT(inet_item_name_off, offsetof(TIEditInetAddressListItemLayout, name) == 0x34);
DR_TE_STATIC_ASSERT(inet_item_addr_off, offsetof(TIEditInetAddressListItemLayout, address) == 0x40);
DR_TE_STATIC_ASSERT(inet_list_size, sizeof(TIEditInetAddressListLayout) == 0x98);
DR_TE_STATIC_ASSERT(inet_list_sel_off, offsetof(TIEditInetAddressListLayout, selectedIndex) == 0x50);
DR_TE_STATIC_ASSERT(inet_list_head_off, offsetof(TIEditInetAddressListLayout, head) == 0x94);
#ifdef __cplusplus
DR_TE_STATIC_ASSERT(editbase_virtual_size, sizeof(TIEditBaseVirtual) == 0x68);
#endif

#undef DR_TE_STATIC_ASSERT

#endif /* DR_TIEDIT_LAYOUT_H */
