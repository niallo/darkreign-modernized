// Reconstructed from the decoded GOG 2.1.0.46 DKREIGN.EXE image at RVA 0x40930
// (extent [0x40930, 0x40c67), 823 bytes).
//
// Parses #define lines from an in-memory multiline string buffer, hashes each
// key with Crc_Update, decodes backslash escapes (including 3-digit decimal
// byte escapes \NNN and Shift-JIS lead-byte passthrough when !g_singleByteText),
// compacts each decoded string in-place into the front of the input buffer, and
// populates a 12-byte-per-entry table (line, hash, text).
//
// Compiler dependency: memcpy(out, start, length) may copy overlapping regions
// where out <= start; VC4.2 /O2 (/Oi) emits forward `rep movsd` + `rep movsb`,
// matching retail behavior.

#include <string.h>
#include "game_report.h"

typedef unsigned char Byte;

// Entry construction stores a source line in word zero. The sibling
// comparison uses only the hash at offset four.
struct ParsedEntry {
    int line;
    unsigned long hash;
    Byte *text;
};

struct ParsedTable {
    unsigned unknown;
    int count;
    Byte *storage;
    ParsedEntry *entries;
};

extern "C" {
unsigned long __fastcall Crc_Update(unsigned long, const Byte *, unsigned);
// RVA 0x1d48b0 (.data pointer initialized to RVA 0x1d48c0 "Error").
// Distinct from _g_mlDefaultText at RVA 0x1d48ac (pointer to RVA 0x1d48b4 "Undefined").
extern Byte *g_mlErrorText;
extern int g_singleByteText;
extern const char mlFile189[], mlFile200[], mlFile214[], mlFile272[], mlFile276[];
extern const char mlNoKey189[], mlNoKey200[], mlNoDefinition[], mlBadDefinition[], mlNoClosing[];
}

#define REPORT(n, msg) (g_reportFile = mlFile##n, g_reportLine = n, Game_Report(1, msg, line))
#define ON_LINE(p) (*(p) && *(p) != '\r' && *(p) != '\n')
#define BLANK(c) ((c) == ' ' || (c) == '\t')
#define DIGIT(c) ((c) >= '0' && (c) <= '9')

extern "C" int __fastcall provisional_sub_40930(ParsedTable *table, Byte *p, int) {
    Byte *buffer = p;
    Byte *out = buffer;
    ParsedEntry *entry = table->entries;
    int line = 1;
    int count = 0;
    while (*p && count < table->count) {
        if (*p == '#') {
            ++p;
            while (ON_LINE(p) && !BLANK(*p))
                ++p;
            while (ON_LINE(p) && BLANK(*p))
                ++p;
            if (ON_LINE(p)) {
                Byte *key = p;
                while (ON_LINE(p) && !BLANK(*p))
                    ++p;
                if (ON_LINE(p) && p > key) {
                    entry->hash = Crc_Update(0, key, p - key);
                    entry->text = g_mlErrorText;
                    entry->line = line;
                    while (ON_LINE(p) && *p != '"')
                        ++p;
                    if (ON_LINE(p)) {
                        int valid = 1;
                        ++p;
                        Byte *start = p;
                        Byte *dest = p;
                        while (ON_LINE(p) && *p != '"' && valid) {
                            if (!g_singleByteText && *p > 0x7f && (*p < 0xa0 || *p > 0xdf)) {
                                *dest++ = *p++;
                            } else if (*p == '\\') {
                                if (DIGIT(p[1])) {
                                    if (DIGIT(p[2]) && DIGIT(p[3])) {
                                        p[3] = ((p[1] - '0') * 10 + p[2] - '0') * 10 + p[3] - '0';
                                        p += 3;
                                    } else {
                                        valid = 0;
                                    }
                                } else {
                                    ++p;
                                }
                            }
                            *dest++ = *p++;
                        }
                        if (!valid) {
                            REPORT(272, mlBadDefinition);
                        } else if (ON_LINE(p)) {
                            unsigned length = dest - start;
                            // Input and compacted output may overlap. VC4.2 /Oi
                            // emits a forward copy, as required by this parser.
                            memcpy(out, start, length);
                            entry->text = out;
                            out += length;
                            *out++ = 0;
                        } else {
                            REPORT(276, mlNoClosing);
                        }
                    } else {
                        REPORT(214, mlNoDefinition);
                    }
                    ++entry;
                    ++count;
                } else {
                    REPORT(200, mlNoKey200);
                }
            } else {
                REPORT(189, mlNoKey189);
            }
        }
        while (ON_LINE(p))
            ++p;
        if (*p && *p == '\r')
            ++p;
        if (*p && *p == '\n')
            ++p;
        ++line;
    }
    table->count = count;
    return out - buffer;
}
