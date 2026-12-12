#pragma once
#include "dr_types.h"

struct EditBuffer {
    char *text;             // +0x00 (EditBox +0x1c)
    unsigned short flags;   // +0x04 (EditBox +0x20)
    unsigned short pad06;   // +0x06 (EditBox +0x22)
    int maxLen;             // +0x08 (EditBox +0x24)
    int cursorPos;          // +0x0c (EditBox +0x28)
    int minPos;             // +0x10 (EditBox +0x2c)
    int length;             // +0x14 (EditBox +0x30)
};

struct EditBox {
    int left;               // +0x00
    int y;                  // +0x04
    int width;              // +0x08
    int textX;              // +0x0c
    unsigned char align;    // +0x10 (1=left, 2=right, 4=center)
    // Use spare alignment bytes for the font on wide-pointer hosts.
    // Zone payloads and shell edit controls both reserve exactly 56 bytes.
#ifdef DR_PORT_LP64
    unsigned char pad11[3];
    int fontIndex;
    EditBuffer buffer;
#else
    unsigned char pad11[11];
    EditBuffer buffer;
    int fontIndex;
#endif
};
static_assert(sizeof(EditBox) == 56);
