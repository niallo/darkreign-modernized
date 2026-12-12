#ifndef DR_EDITOR_BITMAP_H
#define DR_EDITOR_BITMAP_H

#include "graph.h"

// GOG 2.1.0.46 DKREIGN.EXE: Graph_InitBitmap receives this address at
// RVA 0x1a892d; Release passes the same address to Graph_FreeBitmap at
// 0x1a8990. The bitmap-node allocation at 0x1a6cf6 is 0x2c bytes,
// with this 0x14-byte member beginning at +0x18. Its flags word at +0x10
// is updated at 0x1a6d66..0x1a6d6c. Remaining flag meanings are unknown.
struct EditorBitmap : GraphBitmap {
    unsigned int flags;

    void Release(); // RVA 0x1a8980; ?Release@EditorBitmap@@QAEXXZ
};

#endif
