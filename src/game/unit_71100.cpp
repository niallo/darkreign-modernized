// Retail RVA 0x71100..0x711c5 (197 bytes), decoded GOG 2.1.0.46 DKREIGN.EXE.
// Queue / provisional symbol: provisional_sub_71100.
// Resides in the EditBox TU (0x70ac0..0x71329) immediately before
// EditBox_HandleKey (0x711d0, src/editbox_711d0.cpp) and EditBox_Draw
// (0x712a0, src/editbox_draw.cpp).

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
    unsigned char pad11[11];// +0x11..0x1b
    EditBuffer buffer;      // +0x1c..0x33
    int fontIndex;          // +0x34
};

extern "C" {
int __fastcall Font_MeasureText(const char *text, int fontIndex); // 0x5a6b0 (@Font_MeasureText@8)
}

static inline int EditBuffer_StrLen(const char *text) {
    int len;
    const char *p = text;
    for (len = 0; *p++ != '\0'; len++) {
    }
    return len;
}

static inline void EditBuffer_Init(EditBuffer *buffer, char *text,
    unsigned short flags, int cursorPos, int minPos, int maxLen) {
    buffer->text = text;
    if ((flags & 0x1000) && (flags & 0x2000)) {
        flags &= (unsigned short)~0x3000;
    }
    buffer->flags = flags;
    buffer->maxLen = maxLen + 1;
    buffer->cursorPos = cursorPos;
    buffer->minPos = minPos;
    buffer->length = EditBuffer_StrLen(text);
}

extern "C" void __fastcall EditBox_Init(EditBox *editBox, int left, int y,
    int width, unsigned char align, char *text, unsigned short flags,
    int cursorPos, int minPos, int maxLen, int fontIndex) {
    EditBuffer_Init(&editBox->buffer, text, flags, cursorPos, minPos, maxLen);

    editBox->left = left;
    editBox->y = y;
    editBox->width = width;
    editBox->align = align;
    editBox->fontIndex = fontIndex;

    int textWidth = Font_MeasureText(editBox->buffer.text, editBox->fontIndex);
    switch (editBox->align) {
    case 1:
        editBox->textX = editBox->left;
        break;
    case 2:
        editBox->textX = editBox->width + (editBox->left - textWidth);
        break;
    case 4:
        editBox->textX = (editBox->width >> 1) - (textWidth >> 1) + editBox->left;
        break;
    }
}
