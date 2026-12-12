#ifndef DR_UI_BITMAP_NODE_H
#define DR_UI_BITMAP_NODE_H

#include "editor_string.h"
#include "editor_bitmap.h"

// GOG 2.1.0.46 DKREIGN.EXE layout, not a recovered C++ virtual interface.
// RVA 0x1a6cf6 allocates 0x2c bytes; 0x1a6d11..0x1a6d4f initializes
// the list links, EditorString and primary vtable. The deleting body at
// 0x1a7540 releases bitmap (+0x18), name (+0x0c), then the list base.
// The original class name and complete virtual interface remain unproven.
struct UiBitmapNode {
    const void **vtable; // +0x00; table RVA 0x1b3570
    UiBitmapNode *next;  // +0x04; list teardown at 0x1a75d0
    UiBitmapNode *prev;  // +0x08
    EditorString name;  // +0x0c
    EditorBitmap bitmap; // +0x18
};

extern "C" const void *g_uiBitmapNodeVtable[]; // RVA 0x1b3570

#endif
