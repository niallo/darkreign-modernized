#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "retail_strings.h"

typedef int (__fastcall *TextFileCharWidthCallback)(unsigned int ch);
typedef void (__fastcall *TextFileLineCallback)(const char *line);

extern "C" {
extern const char g_textFileSingleByteOpenMode[]; // RVA 0x1e8110 (.data NUL-terminated "rt", unbound)
}

#define TEXTFILE_MIN(a, b) (((a) < (b)) ? (a) : (b))

// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x74930, 0x74c72) (834 bytes).
// Queue symbol: sub_74930. Proposed semantic name: TextFile_WrapAndEmitSingleByteLines.
// Dispatched from 0x74c80 (adjacent to D:\Dev\Projects\DarkReign\briefing.c)
// when single-byte text wrapping is active (g_singleByteText != 0 ||
// g_hasExpansionCd != 0). Opens filename in text mode ("rt"), locates the
// requested numeric section marker (`\<sectionIndex>`), word-wraps single-byte
// text up to maxWidth using charWidthCallback, handles escape directives
// (`\c`, `\n`, `\s`, `\t`, and `\<digit>` section terminators) plus 0xb7
// bullet continuation indentation, and emits each line via emitLineCallback.
extern "C" int __fastcall TextFile_WrapAndEmitSingleByteLines(
    const char *filename,
    int sectionIndex,
    int maxWidth,
    TextFileCharWidthCallback charWidthCallback,
    TextFileLineCallback emitLineCallback)
{
    unsigned char fileBuf[5000];
    char lineBuf[160];
    int done;
    int bytesRead;
    int inBullet;
    int lastSpaceOutIdx;
    int wrapped;
    unsigned char *lastSpacePtr;
    int explicitNewline;
    int outLen;
    int flushLine;
    int lineWidth;

    FILE *fp = fopen(filename, DR_STR(g_textFileSingleByteOpenMode, "rt"));
    if (!fp) {
        return 0;
    }

    done = 0;
    inBullet = 0;
    explicitNewline = 0;
    wrapped = 0;

    bytesRead = (int)fread(fileBuf, 1, sizeof(fileBuf) - 1, fp);
    fclose(fp);

    lineBuf[0] = '\0';
    fileBuf[bytesRead] = '\0';

    unsigned char *ptr = fileBuf;
    while (*ptr != '\0' && (ptr - fileBuf) < bytesRead - 1) {
        if (*ptr == '\\' && (int)ptr[1] - sectionIndex == '0') {
            ptr += 2;
            break;
        }
        ptr++;
    }
    if (*ptr == '\0') {
        ptr = fileBuf;
    }

    outLen = 0;
    flushLine = 0;
    lastSpaceOutIdx = 0;
    lineWidth = 0;
    lastSpacePtr = 0;

    for (;;) {
        int endOfInput = (lineWidth != 0 && (*ptr == '\0' || (ptr - fileBuf) >= bytesRead));
        if (flushLine || endOfInput) {
            if (lastSpacePtr != 0 && wrapped) {
                lineBuf[lastSpaceOutIdx] = '\0';
                ptr = lastSpacePtr + 1;
                wrapped = 0;
            } else {
                lineBuf[outLen] = '\0';
            }

            if ((unsigned char)lineBuf[0] == 0xb7) {
                inBullet = 1;
            } else if (inBullet) {
                memmove(lineBuf + 2, lineBuf,
                    TEXTFILE_MIN(strlen(lineBuf) + 1, sizeof(lineBuf) - 2));
                lineBuf[0] = ' ';
                lineBuf[1] = ' ';
                if (explicitNewline) {
                    inBullet = 0;
                }
            }

            emitLineCallback(lineBuf);
            outLen = 0;
            flushLine = 0;
            lineWidth = 0;
            lastSpacePtr = 0;
            lastSpaceOutIdx = 0;

            if (explicitNewline) {
                while (*ptr == ' ') {
                    ptr++;
                }
                explicitNewline = 0;
            }

            if (done || endOfInput) {
                return 1;
            }
        }

        switch (*ptr) {
            case '\n':
            case '\r':
                ptr++;
                break;

            case '\\':
                ptr++;
                switch (*ptr) {
                    case 'c':
                        break;
                    case 'n':
                        flushLine = 1;
                        explicitNewline = 1;
                        break;
                    case 's':
                        lineBuf[outLen++] = ' ';
                        lineWidth += charWidthCallback(' ');
                        break;
                    case 't':
                        break;
                    default:
                        if (MB_CUR_MAX > 1 ? _isctype(*ptr, _DIGIT)
                                           : (_pctype[*ptr] & _DIGIT)) {
                            flushLine = 1;
                            done = 1;
                        }
                        break;
                }
                ptr++;
                break;

            default:
            {
                int charWidth = charWidthCallback(*ptr);
                if (MB_CUR_MAX > 1 ? _isctype(*ptr, _SPACE)
                                   : (_pctype[*ptr] & _SPACE)) {
                    lastSpacePtr = ptr;
                    lastSpaceOutIdx = outLen;
                }
                if (maxWidth >= lineWidth + charWidth) {
                    lineWidth += charWidth;
                    lineBuf[outLen++] = (char)*ptr++;
                } else {
                    flushLine = 1;
                    wrapped = 1;
                }
                break;
            }
        }
    }
}
