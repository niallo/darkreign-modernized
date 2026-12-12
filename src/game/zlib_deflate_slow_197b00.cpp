// Provisional reconstruction of retail routine at RVA 0x197b00
// Extent: [0x197b00, 0x19801b) (1307 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 deflate_slow (deflate.c), compiled __cdecl.
// Copyright string at RVA 0x211d08: "deflate 1.0.4 Copyright 1995-1996 Jean-loup Gailly "
// Referenced by packed HIGHLOW at RVA 0x211d78 (deflate configuration_table).

struct z_stream_s {
    unsigned char pad_00[0x10];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_0[16];
#endif
    unsigned int avail_out; // +0x10
};

struct deflate_state {
    z_stream_s *strm;           // +0x00
    unsigned char pad_04[0x1c];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_32_0[12];
#endif
    unsigned int w_size;        // +0x20
    unsigned int pad_24;
    unsigned int w_mask;        // +0x28

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_44_1[4];
#endif
    unsigned char *window;      // +0x2c
    unsigned int pad_30;
    unsigned short *prev;       // +0x34
    unsigned short *head;       // +0x38
    unsigned int ins_h;         // +0x3c
    unsigned char pad_40[0x08];
    unsigned int hash_mask;     // +0x48
    unsigned int hash_shift;    // +0x4c
    long block_start;           // +0x50
    unsigned int match_length;  // +0x54
    unsigned int prev_match;    // +0x58
    int match_available;        // +0x5c
    unsigned int strstart;      // +0x60
    unsigned int match_start;   // +0x64
    unsigned int lookahead;     // +0x68
    unsigned int prev_length;   // +0x6c
    unsigned int pad_70;
    unsigned int max_lazy_match;// +0x74
    int pad_78;
    int strategy;               // +0x7c
};

enum {
    Z_NO_FLUSH = 0,
    Z_FINISH = 4,

    Z_FILTERED = 1,
    Z_HUFFMAN_ONLY = 2,

    MIN_MATCH = 3,
    MAX_MATCH = 258,
    MIN_LOOKAHEAD = (MAX_MATCH + MIN_MATCH + 1), // 0x106 (262)
    TOO_FAR = 4096, // 0x1000

    need_more = 0,
    block_done = 1,
    finish_started = 2,
    finish_done = 3
};

extern "C" {
    // RVA 0x19713d (fill_window)
    void __cdecl zlib_fill_window(deflate_state *s);
    // RVA 0x19780d (longest_match)
    unsigned int __cdecl zlib_longest_match(deflate_state *s, unsigned int cur_match);
    // RVA 0x19b538 (_tr_tally)
    int __cdecl zlib_tr_tally(deflate_state *s, unsigned int dist, unsigned int lc);
    // RVA 0x1998ac (_tr_flush_block)
    void __cdecl zlib_tr_flush_block(deflate_state *s, char *buf, unsigned long stored_len, int eof);
    // RVA 0x196c23 (flush_pending)
    void __cdecl zlib_flush_pending(z_stream_s *strm);
}

#define FLUSH_BLOCK_ONLY(s, eof) \
    do { \
        zlib_tr_flush_block((s), \
            ((s)->block_start >= 0L ? (char *)&(s)->window[(unsigned int)(s)->block_start] : (char *)0), \
            (unsigned long)((long)(s)->strstart - (s)->block_start), \
            (eof)); \
        (s)->block_start = (long)(s)->strstart; \
        zlib_flush_pending((s)->strm); \
    } while (0)

extern "C" int __cdecl provisional_sub_197b00(deflate_state *s, int flush) {
    unsigned int hash_head = 0;
    int bflush;

    for (;;) {
        if (s->lookahead < MIN_LOOKAHEAD) {
            zlib_fill_window(s);
            if (s->lookahead < MIN_LOOKAHEAD && flush == Z_NO_FLUSH) {
                return need_more;
            }
            if (s->lookahead == 0) {
                break;
            }
        }

        if (s->lookahead >= MIN_MATCH) {
            s->ins_h = ((s->ins_h << s->hash_shift) ^ s->window[s->strstart + (MIN_MATCH - 1)]) & s->hash_mask;
            hash_head = s->head[s->ins_h];
            s->prev[s->strstart & s->w_mask] = (unsigned short)hash_head;
            s->head[s->ins_h] = (unsigned short)s->strstart;
        }

        s->prev_length = s->match_length;
        s->prev_match = s->match_start;
        s->match_length = MIN_MATCH - 1;

        if (hash_head != 0 &&
            s->prev_length < s->max_lazy_match &&
            (s->strstart - hash_head) <= (s->w_size - MIN_LOOKAHEAD)) {
            if (s->strategy != Z_HUFFMAN_ONLY) {
                s->match_length = zlib_longest_match(s, hash_head);
            }
            if (s->match_length <= 5 &&
                (s->strategy == Z_FILTERED ||
                 (s->match_length == MIN_MATCH &&
                  (s->strstart - s->match_start) > TOO_FAR))) {
                s->match_length = MIN_MATCH - 1;
            }
        }

        if (s->prev_length >= MIN_MATCH && s->match_length <= s->prev_length) {
            unsigned int max_insert = s->strstart + s->lookahead - MIN_MATCH;

            bflush = zlib_tr_tally(s, s->strstart - 1 - s->prev_match, s->prev_length - MIN_MATCH);

            s->lookahead -= s->prev_length - 1;
            s->prev_length -= 2;
            do {
                if (++s->strstart <= max_insert) {
                    s->ins_h = ((s->ins_h << s->hash_shift) ^ s->window[s->strstart + (MIN_MATCH - 1)]) & s->hash_mask;
                    hash_head = s->head[s->ins_h];
                    s->prev[s->strstart & s->w_mask] = (unsigned short)hash_head;
                    s->head[s->ins_h] = (unsigned short)s->strstart;
                }
            } while (--s->prev_length != 0);

            s->match_available = 0;
            s->match_length = MIN_MATCH - 1;
            s->strstart++;

            if (bflush) {
                FLUSH_BLOCK_ONLY(s, 0);
                if (s->strm->avail_out == 0) {
                    return need_more;
                }
            }
        } else if (s->match_available) {
            bflush = zlib_tr_tally(s, 0, s->window[s->strstart - 1]);
            if (bflush) {
                FLUSH_BLOCK_ONLY(s, 0);
            }
            s->strstart++;
            s->lookahead--;
            if (s->strm->avail_out == 0) {
                return need_more;
            }
        } else {
            s->match_available = 1;
            s->strstart++;
            s->lookahead--;
        }
    }

    if (s->match_available) {
        zlib_tr_tally(s, 0, s->window[s->strstart - 1]);
        s->match_available = 0;
    }
    FLUSH_BLOCK_ONLY(s, flush == Z_FINISH);
    if (s->strm->avail_out == 0) {
        return (flush == Z_FINISH) ? finish_started : need_more;
    }
    return (flush == Z_FINISH) ? finish_done : block_done;
}
