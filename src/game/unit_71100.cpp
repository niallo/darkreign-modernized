// Retail RVA 0x71100..0x711c5 (197 bytes), decoded GOG 2.1.0.46 DKREIGN.EXE.
// Queue / provisional symbol: provisional_sub_71100.
// Resides in the EditBox TU (0x70ac0..0x71329) immediately before
// EditBox_HandleKey (0x711d0, src/editbox_711d0.cpp) and EditBox_Draw
// (0x712a0, src/editbox_draw.cpp).

#include "editbox.h"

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
