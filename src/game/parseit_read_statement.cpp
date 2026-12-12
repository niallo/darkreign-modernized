#include <string.h>

extern "C" {
void *__fastcall Game_Reallocate(void *block, unsigned size);
}

/*
 * Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0x20340..0x20446 (262 bytes),
 * @ParseIt_ReadStatement@20, belonging to D:\Dev\Projects\DarkReign\Parse_it.c.
 *
 * Reads characters from `text` starting at `*pos` (bounded by `endPos`) into the
 * dynamically resized buffer `*outBuf` until `terminator` is matched or `*pos`
 * exceeds `endPos`. Returns 0 on success (with the terminator stripped and NUL
 * appended) or -1 on end-of-input.
 */
extern "C" int __fastcall ParseIt_ReadStatement(const char *text, int *pos,
                                                int endPos,
                                                const unsigned char *terminator,
                                                char **outBuf) {
    char ch;
    int done;
    int matchIndex = 1;
    int matching = 0;
    int bufSize = 1;
    done = 0;

    while (!done) {
        ch = text[*pos];
        if (++(*pos) > endPos) {
            ch = -1;
            done = 1;
        } else {
            (*outBuf)[bufSize - 1] = ch;
            bufSize++;
            *outBuf = (char *)Game_Reallocate(*outBuf, bufSize);

            if (matching == 1) {
                if (terminator[matchIndex] != ch) {
                    matching = 0;
                } else {
                    matchIndex++;
                    if (terminator[matchIndex] == '\0') {
                        done = 1;
                        bufSize -= strlen((const char *)terminator) + 1;
                    }
                }
            }

            if (terminator[0] == ch) {
                matching = 1;
                if (terminator[1] == '\0') {
                    bufSize -= 2;
                    done = 1;
                }
            }
        }
    }

    if (ch == -1) {
        return -1;
    }

    (*outBuf)[bufSize] = '\0';
    return 0;
}
