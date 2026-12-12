#ifndef DR_TIEDIT_H
#define DR_TIEDIT_H

#include "dr_types.h"
// Shared TIEdit / EditBase layout and constructor declarations recovered from
// GOG 2.1.0.46 DKREIGN.EXE (IfTactics/TiEdit.cpp: 0x1ae440, 0x1ae570,
// 0x1ae6a0, 0x1ae860).
//
// Additive header: existing anchors (src/tiedit_constructors.cpp,
// src/tiedit_draw.cpp) remain untouched to preserve pinned VC4.2 object
// digests. Unobserved padding fields retain provisional names.

#include <stddef.h>
#include "game_report.h"

#ifdef __cplusplus
extern "C" {
#endif

extern const char retail_source_path_00213100[]; // RVA 0x213100: TiEdit.cpp
extern const char invalidJustification[];        // RVA 0x213130: "TIEdit::just invalid justification"
extern const void *editPrimaryTable[];           // RVA 0x1b3938
extern const void *editSecondaryTable[];         // RVA 0x1b3930
extern const void *pointDispatch[];            // RVA 0x1b26a8
int __fastcall Font_MeasureText(const unsigned char *text, int fontId); // RVA 0x5a6b0

#ifdef __cplusplus
}

struct EditorString;

// 0x68-byte base UI edit control layout observed across EditBase constructors
// (0x1a34c0, 0x1a3590, 0x1a3690) and destructor (0x1a37c0).
struct EditBase {
    EditBase(int, int, int, int, int, int, int);                               // RVA 0x1a34c0
    EditBase(void *, void *, void *, void *, unsigned, int, int);              // RVA 0x1a3590
    EditBase(const char *, void *, const void *, int, int, int);               // RVA 0x1a3690
    ~EditBase();                                                               // RVA 0x1a37c0

    const void **primary;        // +0x00
    int unknown04[3];            // +0x04
    const void **secondary;      // +0x10
    int unknown14[2];            // +0x14
    int width;                   // +0x1c
    int unknown20[11];           // +0x20..+0x48

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_76_0[32];
#endif
    EditorString *boundString;   // +0x4c: optional assignment receiver, RVA 0xf5c60
    unsigned char *text;         // +0x50: writable edit buffer
    int unknown54[2];            // +0x54..+0x58
    int cursorPosition;         // +0x5c: reset after replacement at RVA 0xf5c60
    int unknown60;               // +0x60
    unsigned int flags;          // +0x64: bit 0 set on ScenarioCreate edit controls (RVA 0xf6161, 0xf62d6, 0xf64de)
};

// 0x0c-byte metrics/layout parameter descriptors passed to TIEdit constructors.
struct EditMetrics {
    int unknown;                 // +0x00
    int inset;                   // +0x04
    int vertical;                // +0x08
};

struct EditLayout {
    const void *table;           // +0x00
    int inset;                   // +0x04
    int vertical;                // +0x08
};

// 0x0c-byte style descriptor holding the font index at +0x08.
struct EditStyle {
    int unknown[2];              // +0x00
    int font;                    // +0x08
};

// 0x88-byte TIEdit control recovered from constructors 0x1ae440, 0x1ae570,
// 0x1ae6a0 and Draw 0x1ae860.
struct TIEdit : EditBase {
    EditStyle *style;            // +0x68
    const void **memberTable;    // +0x6c
    int inset;                   // +0x70
    int vertical;                // +0x74
    int position;                // +0x78
    int option;                  // +0x7c
    int unknown80;               // +0x80
    int justification;           // +0x84

    // RVA 0x1ae440 (290 B with 18 B EH unwind/cleanup tail, vc42-cxx-eh)
    TIEdit(int, int, int, const EditMetrics *, int, int, int, int, int, int, EditStyle *);

    // RVA 0x1ae570 (290 B with 18 B EH unwind/cleanup tail, vc42-cxx-eh)
    TIEdit(void *, void *, void *, const EditLayout *, int, void *, unsigned, int, int, int, EditStyle *);

    // RVA 0x1ae6a0 (268 B body [0x1ae6a0, 0x1ae7ac) + 10 B EH handler thunk
    // at 0x1ae7ac + 8 B EditBase::~EditBase cleanup at 0x1ae7b6 = 286 B total
    // vc42-cxx-eh section [0x1ae6a0, 0x1ae7be))
    TIEdit(const char *, void *, const void *, const EditLayout *, int, int, int, int, int, EditStyle *);

    // RVA 0x1ae860 (698 B)
    void Draw(int);
};

DR_I386_SIZE_CHECK(dr_tiedit_check_editbase_size, (sizeof(EditBase) == 0x68));
DR_I386_SIZE_CHECK(dr_tiedit_check_editbase_bound, (offsetof(EditBase, boundString) == 0x4c));
DR_I386_SIZE_CHECK(dr_tiedit_check_editbase_text, (offsetof(EditBase, text) == 0x50));
DR_I386_SIZE_CHECK(dr_tiedit_check_editbase_cursor, (offsetof(EditBase, cursorPosition) == 0x5c));
DR_I386_SIZE_CHECK(dr_tiedit_check_editbase_flags, (offsetof(EditBase, flags) == 0x64));
DR_I386_SIZE_CHECK(dr_tiedit_check_tiedit_size, (sizeof(TIEdit) == 0x88));
#endif // __cplusplus

#endif // DR_TIEDIT_H
