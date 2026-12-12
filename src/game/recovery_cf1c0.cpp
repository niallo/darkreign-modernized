#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "retail_strings.h"

/*
 * Retail RVA 0xcf1c0 (277 bytes, [0xcf1c0, 0xcf2d5)), provisional_sub_cf1c0.
 * Dumps a byte buffer to a log stream in 16-byte hex + ASCII rows.
 * Source file context: D:\Dev\Projects\DarkReign\Orders.c (adjacent to Orders_DumpLists).
 */

extern "C" {
extern const char g_ordersDumpHexAsciiFormat[];   /* 0x1fc1ac: " %16.16s\n" */
extern const char g_ordersDumpHexOffsetFormat[];  /* 0x1fc1b8: "%6.6X " */
extern const char g_ordersDumpHexByteFormat[];    /* 0x1fc1c0: "%2.2X%c" */
}

extern "C" void __fastcall Orders_DumpHex(FILE *fp, const unsigned char *data, int length) {
    char ascii[16];
    int i;
    int col = 0;

    for (i = 0; i < length; i++) {
        if (col == 0) {
            if (i != 0) {
                fprintf(fp, DR_STR(g_ordersDumpHexAsciiFormat, " %16.16s\n"), ascii);
            }
            memset(ascii, ' ', sizeof(ascii));
            fprintf(fp, DR_STR(g_ordersDumpHexOffsetFormat, "%6.6X "), i);
        }

        if (MB_CUR_MAX > 1 ? _isctype(data[i], _BLANK | _PUNCT | _ALPHA | _DIGIT)
                           : (_pctype[data[i]] & (_BLANK | _PUNCT | _ALPHA | _DIGIT))) {
            ascii[col] = (char)data[i];
        } else {
            ascii[col] = '.';
        }

        fprintf(
            fp,
            DR_STR(g_ordersDumpHexByteFormat, "%2.2X%c"),
            data[i],
            (length - i == 1) ? (int)' ' : ((col == 7) ? (int)'-' : (int)' ')
        );

        if (col >= 15) {
            col = 0;
        } else {
            col++;
        }
    }
}
