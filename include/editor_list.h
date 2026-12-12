#ifndef DR_EDITOR_LIST_H
#define DR_EDITOR_LIST_H

#include "dr_types.h"
// Canonical shared doubly-linked list and record-node types for the
// GOG 2.1.0.46 DKREIGN.EXE map editor (Me.cpp / editor list utilities).
//
// Verified retail storage and methods:
//   0x30ee10  _g_editorFirstClassList   12-byte EditorList (head, tail, count)
//   0x30ee20  _g_editorSecondClassList  12-byte EditorList (head, tail, count)
//   0x30ee30  _g_meSelectionList        12-byte EditorList (head, tail, count)
//   0xea2f0   ?Append@EditorList@@QAEXPAUEditorListNode@@@Z
//   0xebd30   ??0EditorRecordNode@@QAE@PAUEditorRecord@@@Z
//   0xe8a70   ??1EditorRecordNode@@UAE@XZ
//   0x56400   @sub_56400@4              record iterator (1 = first, 0 = next)

struct EditorListNode {
    EditorListNode *next;
    EditorListNode *prev;

    virtual ~EditorListNode();
};

struct EditorList {
    EditorListNode *head;
    EditorListNode *tail;
    int count;

    void Append(EditorListNode *node);
};

// Opaque retail record returned by the global record iterator (RVA 0x56400).
// Verified fields copied into EditorRecordNode by 0xebd30:
//   +0x08  int recordId;       (copied into EditorRecordNode::recordId at +0x0c)
//   +0x0c  unsigned int opaque0c; (copied into EditorRecordNode::opaque10 at +0x10)
//   +0x10  unsigned int opaque10; (copied into EditorRecordNode::opaque18 at +0x18)
//   +0x14  unsigned int opaque14; (copied into EditorRecordNode::opaque1c at +0x1c)
struct EditorRecord {
    unsigned char opaquePrefix[0x08];
    int recordId;
    unsigned int opaque0c;
    unsigned int opaque10;
    unsigned int opaque14;
};

// Polymorphic list node wrapping an EditorRecord* (allocated as 0x28 bytes at 0xe7b40,
// constructed by 0xebd30, destroyed by 0xe8a70).
// Verified layout from 0xe7b40 (push 0x28) and 0xebd30:
//   +0x00  vtable (EditorListNode)
//   +0x04  EditorListNode *next
//   +0x08  EditorListNode *prev
//   +0x0c  int recordId
//   +0x10  unsigned int opaque10
//   +0x14  unsigned int flags (bit 0 cleared in ctor)
//   +0x18  unsigned int opaque18
//   +0x1c  unsigned int opaque1c
//   +0x20  EditorRecord *record
//   +0x24  unsigned int opaque24 (zeroed in ctor when record != 0)
struct EditorRecordNode : public EditorListNode {
    int recordId;
    unsigned int opaque10;
    unsigned int flags;
    unsigned int opaque18;
    unsigned int opaque1c;
    EditorRecord *record;
    unsigned int opaque24;

    EditorRecordNode(EditorRecord *record);
    virtual ~EditorRecordNode();
};

DR_I386_SIZE_CHECK(DrEditorRecordNodeSizeCheck, sizeof(EditorRecordNode) == 0x28);

extern "C" {
    extern EditorList g_editorFirstClassList;   // RVA 0x30ee10
    extern EditorList g_editorSecondClassList;  // RVA 0x30ee20
    extern EditorList g_meSelectionList;        // RVA 0x30ee30
}

#endif
