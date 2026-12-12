// Provisional clean-room reconstruction of retail routine at RVA 0x19780d
// Extent: [0x19780d, 0x197b00) (755 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 longest_match (deflate.c), compiled __cdecl.
// Callers: RVA 0x197532 (deflate_fast) and RVA 0x197c4e (deflate_slow, admitted as
// src/zlib_deflate_slow_197b00.cpp). Existing binding _zlib_longest_match -> 0x0019780d.

struct deflate_state {
    unsigned char pad_00[0x20];
    unsigned int w_size;            // +0x20
    unsigned int pad_24;
    unsigned int w_mask;            // +0x28
    unsigned char *window;          // +0x2c
    unsigned int pad_30;
    unsigned short *prev;           // +0x34
    unsigned char pad_38[0x28];
    unsigned int strstart;          // +0x60
    unsigned int match_start;       // +0x64
    unsigned int lookahead;         // +0x68
    unsigned int prev_length;       // +0x6c
    unsigned int max_chain_length;  // +0x70
    unsigned char pad_74[0x0c];
    unsigned int good_match;        // +0x80
    int nice_match;                 // +0x84
};

enum {
    MIN_MATCH = 3,
    MAX_MATCH = 258,
    MIN_LOOKAHEAD = (MAX_MATCH + MIN_MATCH + 1) // 0x106 (262)
};

extern "C" unsigned int __cdecl zlib_longest_match(deflate_state *s, unsigned int cur_match) {
    unsigned int chain_length = s->max_chain_length;
    unsigned char *scan = s->window + s->strstart;
    unsigned char *match;
    int len;
    int best_len = (int)s->prev_length;
    int nice_match = s->nice_match;
    unsigned int limit = (s->strstart > (s->w_size - MIN_LOOKAHEAD))
        ? (s->strstart - (s->w_size - MIN_LOOKAHEAD))
        : 0;
    unsigned short *prev = s->prev;
    unsigned int wmask = s->w_mask;
    unsigned char *strend = s->window + s->strstart + MAX_MATCH;
    unsigned char scan_end1 = scan[best_len - 1];
    unsigned char scan_end = scan[best_len];

    if (s->prev_length >= s->good_match) {
        chain_length >>= 2;
    }
    if ((unsigned int)nice_match > s->lookahead) {
        nice_match = (int)s->lookahead;
    }

    do {
        match = s->window + cur_match;

        if (match[best_len] != scan_end ||
            match[best_len - 1] != scan_end1 ||
            *match != *scan ||
            *++match != scan[1]) {
            continue;
        }

        scan += 2;
        match++;

        do {
        } while (*++scan == *++match && *++scan == *++match &&
                 *++scan == *++match && *++scan == *++match &&
                 *++scan == *++match && *++scan == *++match &&
                 *++scan == *++match && *++scan == *++match &&
                 scan < strend);

        len = MAX_MATCH - (int)(strend - scan);
        scan = strend - MAX_MATCH;

        if (len > best_len) {
            s->match_start = cur_match;
            best_len = len;
            if (len >= nice_match) {
                break;
            }
            scan_end1 = scan[best_len - 1];
            scan_end = scan[best_len];
        }
    } while ((cur_match = prev[cur_match & wmask]) > limit && --chain_length != 0);

    if ((unsigned int)best_len <= s->lookahead) {
        return (unsigned int)best_len;
    }
    return s->lookahead;
}
