// Clean-room reconstruction of retail routine at RVA 0x19713d (provisional_sub_19713d)
// Extent: [0x19713d, 0x197370) (563 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 fill_window (deflate.c), compiled __cdecl.
// Existing binding: _zlib_fill_window -> 0x0019713d.
// Caller: deflate_slow at RVA 0x197b00 (src/zlib_deflate_slow_197b00.cpp).
// Direct callee: zlib_read_buf at RVA 0x197370 (unbound; zlib 1.0.4 read_buf).

#include <string.h>

struct z_stream_s {
    unsigned char *next_in;     // +0x00
    unsigned int avail_in;      // +0x04
};

struct deflate_state {
    z_stream_s *strm;           // +0x00
    unsigned char pad_04[0x1c];
    unsigned int w_size;        // +0x20
    unsigned int pad_24;
    unsigned int w_mask;        // +0x28
    unsigned char *window;      // +0x2c
    unsigned long window_size;  // +0x30
    unsigned short *prev;       // +0x34
    unsigned short *head;       // +0x38
    unsigned int ins_h;         // +0x3c
    unsigned int hash_size;     // +0x40
    unsigned int pad_44;
    unsigned int hash_mask;     // +0x48
    unsigned int hash_shift;    // +0x4c
    long block_start;           // +0x50
    unsigned char pad_54[0x0c];
    unsigned int strstart;      // +0x60
    unsigned int match_start;   // +0x64
    unsigned int lookahead;     // +0x68
};

enum {
    MIN_MATCH = 3,
    MAX_MATCH = 258,
    MIN_LOOKAHEAD = (MAX_MATCH + MIN_MATCH + 1) // 0x106 (262)
};

extern "C" {
    // RVA 0x197370 (zlib 1.0.4 read_buf, unbound)
    int __cdecl zlib_read_buf(z_stream_s *strm, unsigned char *buf, unsigned int size);
}

extern "C" void __cdecl zlib_fill_window(deflate_state *s) {
    unsigned int n;
    unsigned int m;
    unsigned short *p;
    unsigned int more;
    unsigned int wsize = s->w_size;

    do {
        more = (unsigned int)(s->window_size - (unsigned long)s->lookahead - (unsigned long)s->strstart);

        if (more == 0 && s->strstart == 0 && s->lookahead == 0) {
            more = wsize;
        } else if (more == (unsigned int)(-1)) {
            more--;
        } else if (s->strstart >= wsize + (s->w_size - MIN_LOOKAHEAD)) {
            memcpy(s->window, s->window + wsize, wsize);
            s->match_start -= wsize;
            s->strstart -= wsize;
            s->block_start -= (long)wsize;

            n = s->hash_size;
            p = &s->head[n];
            do {
                m = *--p;
                *p = (unsigned short)(m >= wsize ? m - wsize : 0);
            } while (--n);

            n = wsize;
            p = &s->prev[n];
            do {
                m = *--p;
                *p = (unsigned short)(m >= wsize ? m - wsize : 0);
            } while (--n);

            more += wsize;
        }

        if (s->strm->avail_in == 0) {
            return;
        }

        n = (unsigned int)zlib_read_buf(s->strm, s->window + s->strstart + s->lookahead, more);
        s->lookahead += n;

        if (s->lookahead >= MIN_MATCH) {
            s->ins_h = s->window[s->strstart];
            s->ins_h = ((s->ins_h << s->hash_shift) ^ s->window[s->strstart + 1]) & s->hash_mask;
        }
    } while (s->lookahead < MIN_LOOKAHEAD && s->strm->avail_in != 0);
}
