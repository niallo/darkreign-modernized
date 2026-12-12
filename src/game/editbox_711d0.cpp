// Retail RVA 0x711d0..0x7129d (205 bytes), decoded GOG 2.1.0.46 DKREIGN.EXE.
// Queue / provisional symbol: sub_711d0.
// Resides in the EditBox TU (0x70c20..0x71329) immediately before EditBox_Draw
// (0x712a0, src/editbox_draw.cpp).

#include "editbox.h"

extern "C" {
int __fastcall EditBuffer_HandleKey(EditBuffer *buffer, int scanCode,
    unsigned char keyChar, int modifiers);                        // 0x70c20 (@EditBuffer_HandleKey@16)
int __fastcall Font_MeasureText(const char *text, int fontIndex); // 0x5a6b0 (@Font_MeasureText@8)
}

extern "C" int __fastcall EditBox_HandleKey(EditBox *editBox, int scanCode,
    unsigned char keyChar, int modifiers) {
    int result = EditBuffer_HandleKey(&editBox->buffer, scanCode, keyChar, modifiers);

    switch (result) {
    case 0: {
        int textWidth = Font_MeasureText(editBox->buffer.text, editBox->fontIndex);
        if (textWidth > editBox->width) {
            EditBuffer_HandleKey(&editBox->buffer, 0x0e, 0, 0);
            return 4;
        }
        switch (editBox->align) {
        case 1:
            editBox->textX = editBox->left;
            break;
        case 2:
            editBox->textX = editBox->left - textWidth + editBox->width;
            break;
        case 4:
            editBox->textX = (editBox->width >> 1) - (textWidth >> 1) + editBox->left;
            break;
        }
    }
    default:
        return 0;
    case 1:
    case 2:
        break;
    case 4:
        break;
    case 8:
        break;
    }

    return result;
}
