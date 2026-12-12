#include <stdio.h>
#include "retail_strings.h"

typedef int (__fastcall *TextFileCharWidthCallback)(unsigned int ch);
typedef void (__fastcall *TextFileLineCallback)(const char *line);

extern "C" {
extern const char g_textFileOpenMode[];  // RVA 0x1e8108 (.data NUL-terminated "rt")
extern const char g_textFileEmptyLine[]; // RVA 0x1e810c (.data NUL-terminated "")

// RVA 0x59030 (@Font_WrapAlternateLine@24)
void __fastcall Font_WrapAlternateLine(int unused, const unsigned char **string,
    unsigned char *buffer, int outputSize, int maxPixels, int *width);
}

// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x74740, 0x74928) (488 bytes).
// Dispatched from 0x74c80 (adjacent to D:\Dev\Projects\DarkReign\briefing.c)
// when alternate-font multi-byte wrapping is active (g_singleByteText == 0 &&
// g_hasExpansionCd == 0). Opens filename in text mode, locates the requested
// numeric section marker (`\<sectionIndex>`), extracts paragraphs while
// handling Shift-JIS double-byte lead bytes and `\` escape directives (`\n`
// emits an empty line, `\0`..`\9` ends the section, other `\x` skipped), wraps
// each paragraph via Font_WrapAlternateLine, and invokes emitLineCallback.
extern "C" int __fastcall TextFile_WrapAndEmitLines(
    const char *filename,
    int sectionIndex,
    int maxWidth,
    TextFileCharWidthCallback charWidthCallback,
    TextFileLineCallback emitLineCallback)
{
    unsigned char paragraphBuf[20000];
    unsigned char fileBuf[20000];
    unsigned char wrappedLine[1000];
    const unsigned char *wrapCursor;
    int bytesRead;
    int done;

    (void)charWidthCallback;

    FILE *fp = fopen(filename, DR_STR(g_textFileOpenMode, "rt"));
    if (!fp) {
        return 0;
    }

    bytesRead = (int)fread(fileBuf, 1, sizeof(fileBuf) - 1, fp);
    fclose(fp);
    fileBuf[bytesRead] = '\0';

    unsigned char *ptr = fileBuf;
    while (*ptr != '\0' && (ptr - fileBuf) < bytesRead - 1) {
        if (*ptr == '\\' && (int)ptr[1] - sectionIndex == '0') {
            ptr += 2;
            break;
        }
        if (*ptr > 0x7f && (*ptr < 0xa0 || *ptr > 0xdf)) {
            ptr += 2;
        } else {
            ptr++;
        }
    }
    if (*ptr == '\0') {
        ptr = fileBuf;
    }

    done = 0;
    do {
        while ((*ptr == '\\' || *ptr < 0x20) && !done) {
            if ((ptr - fileBuf) >= bytesRead - 1) {
                done = 1;
            } else if (*ptr == '\\') {
                if (ptr[1] >= '0' && ptr[1] <= '9') {
                    done = 1;
                } else if (ptr[1] == 'n') {
                    emitLineCallback(DR_STR(g_textFileEmptyLine, ""));
                    ptr += 2;
                } else {
                    ptr += 2;
                }
            } else {
                ptr++;
            }
        }

        if (!done) {
            int outLen = 0;
            int paraDone = 0;
            do {
                unsigned char ch = *ptr;
                if (ch == '\\' || ch < 0x20 || (ptr - fileBuf) >= bytesRead - 1) {
                    paraDone = 1;
                } else {
                    paragraphBuf[outLen] = ch;
                    ptr++;
                    outLen++;
                    if (ch > 0x7f && (ch < 0xa0 || ch > 0xdf)) {
                        paragraphBuf[outLen] = *ptr;
                        ptr++;
                        outLen++;
                    }
                }
            } while (!paraDone);

            paragraphBuf[outLen] = '\0';
            paragraphBuf[outLen + 1] = '\0';

            wrapCursor = paragraphBuf;
            while (*wrapCursor != '\0') {
                Font_WrapAlternateLine(0, &wrapCursor, wrappedLine,
                    sizeof(wrappedLine), maxWidth, 0);
                emitLineCallback((const char *)wrappedLine);
            }
        }
    } while (!done);

    return done;
}
