// Clean-room reconstruction of retail routine at RVA 0x196679 (queued as provisional_sub_196680)
// Extent: [0x196679, 0x1967c9) (336 bytes; queued span [0x196680, 0x1967c9) omitted 7-byte prologue)
// in GOG 2.1.0.46 DKREIGN.EXE.
// Identified as zlib 1.0.4 deflateParams (deflate.c), compiled __cdecl.
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave;ret).
//
// Direct callees:
//   - _zlib_deflate             (RVA 0x1967c9, claimed; src/zlib_deflate.cpp)
// Data references:
//   - _zlib_configuration_table (RVA 0x211d40, bound; 10x12-byte config table)

#include <stddef.h>

enum {
    ZLIB_PARTIAL_FLUSH = 1,
    ZLIB_OK = 0,
    ZLIB_STREAM_ERROR = -2,
    ZLIB_DEFAULT_COMPRESSION = -1,
    ZLIB_HUFFMAN_ONLY = 2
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
    z_stream_s *strm;              // +0x00
    int status;                    // +0x04
    unsigned char *pending_buf;    // +0x08
    unsigned char *pending_out;    // +0x0c
    int pending;                   // +0x10
    int noheader;                  // +0x14
    unsigned char data_type;       // +0x18
    unsigned char method;          // +0x19
    int last_flush;                // +0x1c
    unsigned int w_size;           // +0x20
    unsigned int w_bits;           // +0x24
    unsigned int w_mask;           // +0x28
    unsigned char *window;         // +0x2c
    unsigned long window_size;     // +0x30
    unsigned short *prev;          // +0x34
    unsigned short *head;          // +0x38
    unsigned int ins_h;            // +0x3c
    unsigned int hash_size;        // +0x40
    unsigned int hash_bits;        // +0x44
    unsigned int hash_mask;        // +0x48
    unsigned int hash_shift;       // +0x4c
    long block_start;              // +0x50
    unsigned int match_length;     // +0x54
    unsigned int prev_match;       // +0x58
    int match_available;           // +0x5c
    unsigned int strstart;         // +0x60
    unsigned int match_start;      // +0x64
    unsigned int lookahead;        // +0x68
    unsigned int prev_length;      // +0x6c
    unsigned int max_chain_length; // +0x70
    unsigned int max_lazy_match;   // +0x74
    int level;                     // +0x78
    int strategy;                  // +0x7c
    unsigned int good_match;       // +0x80
    int nice_match;                // +0x84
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
extern const zlib_deflate_config zlib_configuration_table[10];
int __cdecl zlib_deflate(z_stream_s *strm, int flush);

int __cdecl zlib_deflateParams(z_stream_s *strm, int level, int strategy) {
    deflate_state *s;
    zlib_compress_func func;
    int err = ZLIB_OK;

    if (strm == NULL || strm->state == NULL) {
        return ZLIB_STREAM_ERROR;
    }
    s = strm->state;

    if (level == ZLIB_DEFAULT_COMPRESSION) {
        level = 6;
    }
    if (level < 0 || level > 9 || strategy < 0 || strategy > ZLIB_HUFFMAN_ONLY) {
        return ZLIB_STREAM_ERROR;
    }
    func = zlib_configuration_table[s->level].func;

    if (func != zlib_configuration_table[level].func && strm->total_in != 0) {
        err = zlib_deflate(strm, ZLIB_PARTIAL_FLUSH);
    }
    if (s->level != level) {
        s->level = level;
        s->max_lazy_match = zlib_configuration_table[level].max_lazy;
        s->good_match = zlib_configuration_table[level].good_length;
        s->nice_match = zlib_configuration_table[level].nice_length;
        s->max_chain_length = zlib_configuration_table[level].max_chain;
    }
    s->strategy = strategy;
    return err;
}
}
