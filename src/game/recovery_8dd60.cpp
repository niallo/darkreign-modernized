// Provenance: retail GOG 2.1.0.46 RVA 0x8dd60 (116 bytes), queue symbol provisional_sub_8dd60.
// Formats a byte buffer as a 16-byte-per-line hex dump to a FILE stream.

#include <stdio.h>

#include "retail_strings.h"

extern "C" {
extern char dumpOffset[]; // retail RVA 0x1eec84: "-> %06X : "
extern char dumpByte[];   // retail RVA 0x1eec90: "%02X "
extern char dumpNext[];   // retail RVA 0x1eec98: "\n-> %06X : "
extern char dumpEnd[];    // retail RVA 0x1eeca4: "\n"

void __fastcall Debug_DumpHexBytes(FILE *stream, const unsigned char *data, int length) {
    fprintf(stream, DR_STR(dumpOffset, "-> %06X : "), 0);
    for (int i = 0; i < length; ++i) {
        fprintf(stream, DR_STR(dumpByte, "%02X "), *data++);
        if ((i & 0x0f) == 0x0f) {
            fprintf(stream, DR_STR(dumpNext, "\n-> %06X : "), i + 1);
        }
    }
    fprintf(stream, DR_STR(dumpEnd, "\n"));
}
}
