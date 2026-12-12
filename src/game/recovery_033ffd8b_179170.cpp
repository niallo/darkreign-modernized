// GOG 2.1.0.46 decoded DKREIGN.EXE [0x179170, 0x1792bb) (331 bytes; switch jump/index tables at 0x1792bc..0x179319).
// Canonical binding: @Shell_WrapBriefingLine@20 (config/bindings.json, include/redwin.h).
// Wraps briefing/story text into a single pixel-bounded line, interpreting backslash control tokens
// emitted by Redwin_NextWordToken (0x01 <code_char>): '0'..'9' section markers, 'c' center-align
// counter set to 2, 'n' newline decrementing g_redwinTextAlignCount, 's'/'t' literal space, and
// other control codes (e.g. 'x' end-of-text) terminating the stream.

#include "redwin.h"

extern "C" {
void __fastcall Redwin_MeasureText(int fontIndex, const char *text, int *outWidth, int *outHeight);
extern int g_redwinTextAlignCount;
}

const char *__fastcall Shell_WrapBriefingLine(char *outLine,
                                              const char *text,
                                              int fontIndex,
                                              int maxWidth,
                                              int maxChars) {
    char *lineStart;
    int width;
    char *savedDst;
    const char *prevText;
    char word[4000];
    int spaceCount = 0;

    (void)maxChars;
    lineStart = outLine;
    *outLine = '\0';

    for (;;) {
        prevText = text;
        text = Redwin_NextWordToken(word, text);
        if ((unsigned char)word[0] < ' ') {
            switch ((unsigned char)word[1]) {
                case '0':
                case '1':
                case '2':
                case '3':
                case '4':
                case '5':
                case '6':
                case '7':
                case '8':
                case '9':
                    if (spaceCount == 0) {
                        *outLine++ = 1;
                        *outLine = word[1];
                        outLine[1] = '\0';
                        return text;
                    }
                    return prevText;
                case 'c':
                    g_redwinTextAlignCount = 2;
                    continue;
                case 'n':
                    if (g_redwinTextAlignCount != 0) {
                        --g_redwinTextAlignCount;
                    }
                    return text;
                case 's':
                    word[0] = ' ';
                    word[1] = '\0';
                    spaceCount = 0;
                    break;
                case 't':
                    word[0] = ' ';
                    word[1] = '\0';
                    spaceCount = 0;
                    break;
                default:
                    return (spaceCount != 0) ? prevText : 0;
            }
        }

        savedDst = outLine;
        while (spaceCount--) {
            *outLine++ = ' ';
        }

        {
            char *src = word;
            while ((*outLine++ = *src++) != '\0') {
            }

            if (word[0] != '\0' && src[-2] == '.') {
                spaceCount = 2;
            } else {
                spaceCount = 1;
            }
        }

        Redwin_MeasureText(fontIndex, lineStart, &width, 0);
        if (width > maxWidth) {
            *savedDst = '\0';
            return prevText;
        }
        --outLine;
    }
}
