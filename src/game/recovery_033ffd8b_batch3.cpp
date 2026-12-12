// Reconstruction of RVA 0x179100..0x17916c (@Redwin_NextWordToken@8)
// Target: GOG 2.1.0.46 DKREIGN.EXE (decoded SHA-256 c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90)
// Caller: Shell_WrapBriefingLine (RVA 0x179170, call site 0x17919a).

#include "redwin.h"

extern "C" const char *__fastcall Redwin_NextWordToken(char *outWord, const char *text) {
    char *outStart = outWord;
    unsigned char lead = (unsigned char)*text;

    while (lead != '\0' && lead <= ' ') {
        lead = (unsigned char)*++text;
    }

    if (lead == '\0') {
        *outWord++ = 1;
        *outWord++ = 'x';
        *outWord = '\0';
        return text;
    }

    for (;;) {
        unsigned char ch = (unsigned char)*text++;
        if (ch <= ' ') {
            *outWord = '\0';
            return text;
        }
        if (ch == '\\') {
            unsigned char esc = (unsigned char)*text++;
            if (esc != '\\') {
                if (outWord == outStart) {
                    if (esc == '\0') {
                        esc = 'x';
                    }
                    *outWord++ = 1;
                    *outWord++ = (char)esc;
                    *outWord = '\0';
                    return text;
                }
                text -= 2;
                *outWord = '\0';
                return text;
            }
        }
        *outWord++ = (char)ch;
    }
}
