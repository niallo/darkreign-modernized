// Clean-room reconstruction of retail routine at RVA 0x1967c9 (provisional_sub_1967c9)
// Extent: [0x1967c9, 0x196be8) (1055 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 deflate (deflate.c), compiled __cdecl.
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave;ret).
//
// Direct callees:
//   - _zlib_put_short_msb   (RVA 0x196be8, unbound; zlib 1.0.4 putShortMSB)
//   - _zlib_flush_pending   (RVA 0x196c23, claimed; src/zlib_flush_pending_196c23.cpp)
//   - _zlib_tr_stored_block (RVA 0x1992e0, bound;   zlib 1.0.4 _tr_stored_block)
//   - _zlib_tr_align        (RVA 0x19942d, unbound; zlib 1.0.4 _tr_align)
// Data references:
//   - _zlib_configuration_table (RVA 0x211d40, unbound; 10x12-byte config table, .func at +0x8 -> 0x211d48)
//   - _zlib_errmsg              (RVA 0x211e38, unbound; 10-entry z_errmsg table, [4]=0x211e48, [7]=0x211e54)

#include <string.h>

enum {
    ZLIB_NO_FLUSH = 0,
    ZLIB_PARTIAL_FLUSH = 1,
    ZLIB_SYNC_FLUSH = 2,
    ZLIB_FULL_FLUSH = 3,
    ZLIB_FINISH = 4,

    ZLIB_OK = 0,
    ZLIB_STREAM_END = 1,
    ZLIB_STREAM_ERROR = -2,
    ZLIB_BUF_ERROR = -5,

    ZLIB_DEFLATED = 8,
    ZLIB_PRESET_DICT = 0x20,

    ZLIB_INIT_STATE = 42,
    ZLIB_BUSY_STATE = 113,
    ZLIB_FINISH_STATE = 666,

    ZLIB_BLOCK_NEED_MORE = 0,
    ZLIB_BLOCK_DONE = 1,
    ZLIB_BLOCK_FINISH_STARTED = 2,
    ZLIB_BLOCK_FINISH_DONE = 3
};

struct deflate_state;

struct z_stream_s {
    unsigned char *next_in;     // +0x00
    unsigned int avail_in;      // +0x04
    unsigned long total_in;     // +0x08
    unsigned char *next_out;    // +0x0c
    unsigned int avail_out;     // +0x10
    unsigned long total_out;    // +0x14
    const char *msg;            // +0x18
    deflate_state *state;       // +0x1c
    void *(__cdecl *zalloc)(void *opaque, unsigned int items, unsigned int size); // +0x20
    void (__cdecl *zfree)(void *opaque, void *address);                           // +0x24
    void *opaque;               // +0x28
    int data_type;              // +0x2c
    unsigned long adler;        // +0x30
    unsigned long reserved;     // +0x34
};

struct deflate_state {
    z_stream_s *strm;           // +0x00
    int status;                 // +0x04
    unsigned char *pending_buf; // +0x08
    unsigned char *pending_out; // +0x0c
    int pending;                // +0x10
    int noheader;               // +0x14
    unsigned char data_type;    // +0x18
    unsigned char method;       // +0x19
    int last_flush;             // +0x1c
    unsigned int w_size;        // +0x20
    unsigned int w_bits;        // +0x24
    unsigned int w_mask;        // +0x28
    unsigned char *window;      // +0x2c
    unsigned long window_size;  // +0x30
    unsigned short *prev;       // +0x34
    unsigned short *head;       // +0x38
    unsigned int ins_h;         // +0x3c
    unsigned int hash_size;     // +0x40
    unsigned int hash_bits;     // +0x44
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
    unsigned int max_chain_length; // +0x70
    unsigned int max_lazy_match;   // +0x74
    int level;                  // +0x78
};

typedef int (__cdecl *zlib_compress_func)(deflate_state *s, int flush);

struct zlib_deflate_config {
    unsigned short good_length; // +0x00
    unsigned short max_lazy;    // +0x02
    unsigned short nice_length; // +0x04
    unsigned short max_chain;   // +0x06
    zlib_compress_func func;    // +0x08
};

extern "C" {
    void __cdecl zlib_put_short_msb(deflate_state *s, unsigned int b);
    void __cdecl zlib_flush_pending(z_stream_s *strm);
    void __cdecl zlib_tr_stored_block(deflate_state *s, char *buf, unsigned long stored_len, int eof);
    void __cdecl zlib_tr_align(deflate_state *s);

    extern const zlib_deflate_config zlib_configuration_table[10];
    extern const char * const zlib_errmsg[10];
}

extern "C" int __cdecl zlib_deflate(z_stream_s *strm, int flush) {
    deflate_state *s;
    int old_flush;

    if (strm == 0 || strm->state == 0 || flush > ZLIB_FINISH || flush < 0) {
        return ZLIB_STREAM_ERROR;
    }
    s = strm->state;

    if (strm->next_out == 0 ||
        (strm->next_in == 0 && strm->avail_in != 0) ||
        (s->status == ZLIB_FINISH_STATE && flush != ZLIB_FINISH)) {
        strm->msg = zlib_errmsg[2 - ZLIB_STREAM_ERROR];
        return ZLIB_STREAM_ERROR;
    }
    if (strm->avail_out == 0) {
        strm->msg = zlib_errmsg[2 - ZLIB_BUF_ERROR];
        return ZLIB_BUF_ERROR;
    }

    s->strm = strm;
    old_flush = s->last_flush;
    s->last_flush = flush;

    // Write the zlib header
    if (s->status == ZLIB_INIT_STATE) {
        unsigned int header = (ZLIB_DEFLATED + ((s->w_bits - 8) << 4)) << 8;
        unsigned int level_flags = (unsigned int)((s->level - 1) >> 1);

        if (level_flags > 3) {
            level_flags = 3;
        }
        header |= (level_flags << 6);
        if (s->strstart != 0) {
            header |= ZLIB_PRESET_DICT;
        }
        header += 31 - (header % 31);

        s->status = ZLIB_BUSY_STATE;
        zlib_put_short_msb(s, header);

        // Save the adler32 of the preset dictionary
        if (s->strstart != 0) {
            zlib_put_short_msb(s, (unsigned int)(strm->adler >> 16));
            zlib_put_short_msb(s, (unsigned int)(strm->adler & 0xffff));
        }
        strm->adler = 1UL;
    }

    // Flush as much pending output as possible
    if (s->pending != 0) {
        zlib_flush_pending(strm);
        if (strm->avail_out == 0) {
            // Since avail_out is 0, deflate will be called again with
            // more output space, but possibly with both pending and
            // avail_in equal to zero. There won't be anything to do,
            // but this is not an error situation so make sure we
            // return OK instead of BUF_ERROR at next call of deflate.
            s->last_flush = -1;
            return ZLIB_OK;
        }
    } else if (strm->avail_in == 0 && flush <= old_flush && flush != ZLIB_FINISH) {
        // Make sure there is something to do and avoid duplicate consecutive
        // flushes. For repeated and useless calls with Z_FINISH, we keep
        // returning Z_STREAM_END instead of Z_BUF_ERROR.
        strm->msg = zlib_errmsg[2 - ZLIB_BUF_ERROR];
        return ZLIB_BUF_ERROR;
    }

    // User must not provide more input after the first FINISH
    if (s->status == ZLIB_FINISH_STATE && strm->avail_in != 0) {
        strm->msg = zlib_errmsg[2 - ZLIB_BUF_ERROR];
        return ZLIB_BUF_ERROR;
    }

    // Start a new block or continue the current one
    if (strm->avail_in != 0 || s->lookahead != 0 ||
        (flush != ZLIB_NO_FLUSH && s->status != ZLIB_FINISH_STATE)) {
        int bstate;

        bstate = zlib_configuration_table[s->level].func(s, flush);

        if (bstate == ZLIB_BLOCK_FINISH_STARTED || bstate == ZLIB_BLOCK_FINISH_DONE) {
            s->status = ZLIB_FINISH_STATE;
        }
        if (bstate == ZLIB_BLOCK_NEED_MORE || bstate == ZLIB_BLOCK_FINISH_STARTED) {
            if (strm->avail_out == 0) {
                s->last_flush = -1;
            }
            return ZLIB_OK;
        }
        if (bstate == ZLIB_BLOCK_DONE) {
            if (flush == ZLIB_PARTIAL_FLUSH) {
                zlib_tr_align(s);
            } else {
                // FULL_FLUSH or SYNC_FLUSH
                zlib_tr_stored_block(s, (char *)0, 0UL, 0);
                // For a full flush, this empty block will be recognized
                // as a special marker by inflate_sync().
                if (flush == ZLIB_FULL_FLUSH) {
                    s->head[s->hash_size - 1] = 0;
                    memset((unsigned char *)s->head, 0,
                           (unsigned int)(s->hash_size - 1) * sizeof(*s->head));
                }
            }
            zlib_flush_pending(strm);
            if (strm->avail_out == 0) {
                s->last_flush = -1;
                return ZLIB_OK;
            }
        }
    }

    if (flush != ZLIB_FINISH) {
        return ZLIB_OK;
    }
    if (s->noheader) {
        return ZLIB_STREAM_END;
    }

    // Write the zlib trailer (adler32)
    zlib_put_short_msb(s, (unsigned int)(strm->adler >> 16));
    zlib_put_short_msb(s, (unsigned int)(strm->adler & 0xffff));
    zlib_flush_pending(strm);
    // If avail_out is zero, the application will call deflate again
    // to flush the rest.
    s->noheader = -1; // write the trailer only once
    return s->pending != 0 ? ZLIB_OK : ZLIB_STREAM_END;
}
