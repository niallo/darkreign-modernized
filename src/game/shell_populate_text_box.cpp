#include "dr_types.h"
#include "retail_strings.h"

extern "C" {
extern int g_singleByteText;          // RVA 0x32bfe0 (_g_singleByteText)
extern const char g_shellEmptyLine[]; // RVA 0x20e4cc (.data empty string "")

// RVA 0x059030 (@Font_WrapAlternateLine@24)
void __fastcall Font_WrapAlternateLine(int unused, const unsigned char **string,
    unsigned char *buffer, int outputSize, int maxPixels, int *width);

// RVA 0x179170 (@provisional_sub_179170@20): extract next wrapped single-byte line
const char *__fastcall Shell_WrapBriefingLine(char *outLine, const char *text,
    int flags, int maxWidth, int maxLen);

// RVA 0x188f80 (@provisional_sub_188f80@24): send message to UI control (0x60 = add line)
int __fastcall Redwin_SendMessage(void *window, dr_uptr msg,
    dr_uptr p1, dr_uptr p2, dr_uptr p3, dr_uptr p4);
}

static inline int isNotEndOfSection(const unsigned char *p) {
    if (p[0] <= 1) {
        return 0;
    }
    if (p[0] == '\\' && p[1] >= '0' && p[1] <= '9') {
        return 0;
    }
    return 1;
}

static inline int isParagraphTextChar(const unsigned char *p) {
    if (p[0] < 0x20) {
        return 0;
    }
    if (p[0] == '\\') {
        if (p[1] != 's' && p[1] != 't' && p[1] != '\\') {
            return 0;
        }
    }
    return 1;
}

// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x183240, 0x1834c7) (647 bytes).
// Provisional symbol: provisional_sub_183240 (@provisional_sub_183240@16).
extern "C" void __fastcall Shell_PopulateTextBox(
    const char *text, void *scrollBox, int unusedFlags, int maxWidth) {
    (void)unusedFlags;

    if (g_singleByteText) {
        char lineBuf[256];
        if (text) {
            for (;;) {
                lineBuf[0] = '\0';
                text = Shell_WrapBriefingLine(lineBuf, text, 0, maxWidth, 255);
                if (!text) {
                    break;
                }
                if (lineBuf[0] == '\x01') {
                    break;
                }
                Redwin_SendMessage(scrollBox, 0x60, (dr_iptr)lineBuf, 0, 0, 0);
            }
        }
    } else {
        unsigned char *cursor;
        unsigned char wrappedLine[1000];
        unsigned char paragraphBuf[20000];
        const unsigned char *src = (const unsigned char *)text;

        while (isNotEndOfSection(src)) {
            int skipFirstNewline = 1;
            while (isNotEndOfSection(src) && !isParagraphTextChar(src)) {
                if (*src == '\\') {
                    src++;
                    switch (*src++) {
                    case 'n':
                        if (skipFirstNewline) {
                            skipFirstNewline = 0;
                        } else {
                            Redwin_SendMessage(scrollBox, 0x60,
                                (dr_iptr)DR_STR(g_shellEmptyLine, ""), 0, 0, 0);
                        }
                        break;
                    case 'c':
                        continue;
                    }
                } else {
                    src++;
                }
            }

            if (isNotEndOfSection(src)) {
                cursor = paragraphBuf;
                do {
                    unsigned char ch = *src++;
                    unsigned char trail = (ch > 0x7f && (ch < 0xa0 || ch > 0xdf)) ? *src++ : 0;
                    if (ch >= 0x20) {
                        if (ch == '\\') {
                            ch = *src++;
                            if (ch == '\\') {
                                *cursor++ = '\\';
                            } else if (ch == 's' || ch == 't') {
                                *cursor++ = ' ';
                            }
                        } else {
                            *cursor++ = ch;
                            if (trail) {
                                *cursor++ = trail;
                            }
                        }
                    }
                } while (isParagraphTextChar(src) && isNotEndOfSection(src));

                *cursor = '\0';
                cursor = paragraphBuf;
                while (*cursor >= 0x20) {
                    Font_WrapAlternateLine(0, (const unsigned char **)&cursor,
                        wrappedLine, 1000, maxWidth, 0);
                    Redwin_SendMessage(scrollBox, 0x60, (dr_iptr)wrappedLine, 0, 0, 0);
                }
            }
        }
    }
}
