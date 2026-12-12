// Retail RVA 0x70c20..0x710bf (1183 bytes), decoded GOG 2.1.0.46 DKREIGN.EXE.
// Queue / provisional symbol: sub_70c20.
// Resides in the EditBox TU (0x70ac0..0x71329); operates on the embedded 0x18-byte
// text buffer at EditBox + 0x1c (see src/editbox_draw.cpp).

struct EditBuffer {
    char *text;             // +0x00 (EditBox +0x1c)
    unsigned short flags;   // +0x04 (EditBox +0x20): low byte = allowed charset mask,
                            //       0x1000 = force uppercase, 0x2000 = force lowercase
    unsigned short pad06;   // +0x06 (EditBox +0x22)
    int maxLen;             // +0x08 (EditBox +0x24)
    int cursorPos;          // +0x0c (EditBox +0x28)
    int minPos;             // +0x10 (EditBox +0x2c)
    int length;             // +0x14 (EditBox +0x30)
};

// Charset string pointers initialized in 0x70ac0 from EditColon/EditSpace/etc.
extern "C" {
extern char *g_editColonChars;  // .data BSS RVA 0x3275c0 ("EditColon": ":")
extern char *g_editSpaceChars;  // .data BSS RVA 0x3275c4 ("EditSpace": " ")
extern char *g_editDotChars;    // .data BSS RVA 0x3275c8 ("EditDot": ".")
extern char *g_editHexChars;    // .data BSS RVA 0x3275cc ("EditHex": "012345789ABCDEF")
extern char *g_editSlashChars;  // .data BSS RVA 0x3275d0 ("EditSlash": "\\")
extern char *g_editUpperChars;  // .data BSS RVA 0x3275d4 ("EditUpper": "A..Z")
extern char *g_editDigitChars;  // .data BSS RVA 0x3275d8 ("EditDigit": "0..9")
extern char *g_editPunctChars;  // .data BSS RVA 0x3275dc ("EditPunct": ".,;:<>?!@#$%^&*()-='\"[]{}|\\/")
extern char *g_editDelimChars;  // .data BSS RVA 0x3275e0 ("EditDelim": " .,;:/\\")
extern char *g_editLowerChars;  // .data BSS RVA 0x3275e4 ("EditLower": "a..z")
}

static inline int __fastcall EditBuffer_CharInSet(const char *set, char ch) {
    while (*set != '\0') {
        if (*set++ == ch) {
            return 1;
        }
    }
    return 0;
}

extern "C" int __fastcall EditBuffer_HandleKey(
    EditBuffer *edit,
    int scanCode,
    char ch,
    unsigned char modifiers
) {
    switch (scanCode) {
    case 0x01: // Escape
        return 2;

    case 0x0e: // Backspace
        if (modifiers & 0x04) {
            while (edit->cursorPos > edit->minPos) {
                EditBuffer_HandleKey(edit, scanCode, ch, 0);
            }
        } else if (edit->cursorPos > edit->minPos) {
            char *p = &edit->text[edit->cursorPos];
            while (*(p - 1) != '\0') {
                *(p - 1) = *p;
                p++;
            }
            edit->length--;
            edit->cursorPos--;
        }
        break;

    case 0x1c: // Enter
    case 0x9c: // Numpad Enter
        return 1;

    case 0x47: // Home
    case 0xc7: // Extended Home
        edit->cursorPos = edit->minPos;
        break;

    case 0x4b: // Left
    case 0xcb: // Extended Left
        if (modifiers & 0x04) {
            while (edit->cursorPos > edit->minPos) {
                edit->cursorPos--;
                if (EditBuffer_CharInSet(g_editDelimChars, edit->text[edit->cursorPos - 1])) {
                    return 0;
                }
            }
        } else if (edit->cursorPos > edit->minPos) {
            edit->cursorPos--;
        }
        break;

    case 0x4d: // Right
    case 0xcd: // Extended Right
        if (modifiers & 0x04) {
            while (edit->cursorPos < edit->length) {
                edit->cursorPos++;
                if (EditBuffer_CharInSet(g_editDelimChars, edit->text[edit->cursorPos])) {
                    return 0;
                }
            }
        } else if (edit->cursorPos < edit->length) {
            edit->cursorPos++;
        }
        break;

    case 0x4f: // End
    case 0xcf: // Extended End
        edit->cursorPos = edit->length;
        break;

    case 0x53: // Delete
    case 0xd3: // Extended Delete
        if (modifiers & 0x04) {
            edit->text[edit->cursorPos] = '\0';
            edit->length = edit->cursorPos;
            return 0;
        }
        if (edit->cursorPos < edit->length) {
            edit->length--;
            char *p = &edit->text[edit->cursorPos];
            while (*p != '\0') {
                *p = p[1];
                p++;
            }
        }
        break;

    default: {
        if (ch == '\0') {
            return 0;
        }
        if (edit->maxLen == edit->length) {
            return 4;
        }

        int allowed = 0;
        if (edit->flags & 0x0001) {
            allowed |= EditBuffer_CharInSet(g_editLowerChars, ch);
            allowed |= EditBuffer_CharInSet(g_editUpperChars, ch);
        }
        if (edit->flags & 0x0002) {
            allowed |= EditBuffer_CharInSet(g_editDigitChars, ch);
        }
        if (edit->flags & 0x0004) {
            allowed |= EditBuffer_CharInSet(g_editSpaceChars, ch);
        }
        if (edit->flags & 0x0008) {
            allowed |= EditBuffer_CharInSet(g_editDotChars, ch);
        }
        if (edit->flags & 0x0010) {
            allowed |= EditBuffer_CharInSet(g_editPunctChars, ch);
        }
        if (edit->flags & 0x0020) {
            allowed |= EditBuffer_CharInSet(g_editHexChars, ch);
        }
        if (edit->flags & 0x0040) {
            allowed |= EditBuffer_CharInSet(g_editSlashChars, ch);
        }
        if (edit->flags & 0x0080) {
            allowed |= EditBuffer_CharInSet(g_editColonChars, ch);
        }
        if (!allowed) {
            return 8;
        }

        if ((edit->flags & 0x1000) && EditBuffer_CharInSet(g_editLowerChars, ch)) {
            ch -= 0x20;
        }
        if ((edit->flags & 0x2000) && EditBuffer_CharInSet(g_editUpperChars, ch)) {
            ch += 0x20;
        }

        char *p = edit->text + edit->length;
        for (int i = edit->length; i >= edit->cursorPos; i--, p--) {
            p[1] = *p;
        }
        p[1] = ch;
        edit->cursorPos++;
        edit->length++;
        return 0;
    }
    }

    return 0;
}
