// Clean-room reconstruction of retail routine at RVA 0x19be60 (_zlib_set_data_type)
// Extent: [0x19be60, 0x19bf1a) (186 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 set_data_type (trees.c), compiled __cdecl.
// Existing binding: _zlib_set_data_type -> 0x19be60.
// Caller: RVA 0x1998de (_zlib_tr_flush_block).
// Leaf function: no direct callees or global data references.
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave;ret).

enum {
    ZLIB_BINARY    = 0,
    ZLIB_ASCII     = 1,
    ZLIB_L_CODES   = 286,
    ZLIB_HEAP_SIZE = 2 * ZLIB_L_CODES + 1
};

struct ct_data {
    union {
        unsigned short freq;
        unsigned short code;
    } fc;
    union {
        unsigned short dad;
        unsigned short len;
    } dl;
};

struct deflate_state {
    void *strm;                                // +0x0000
    int status;                                // +0x0004
    unsigned char *pending_buf;                // +0x0008
    unsigned char *pending_out;                // +0x000c
    int pending;                               // +0x0010
    int noheader;                              // +0x0014
    unsigned char data_type;                   // +0x0018
    unsigned char method;                      // +0x0019
    unsigned char window_state_reserved[0x5e]; // +0x001a..0x0077
    int level;                                 // +0x0078
    int strategy;                              // +0x007c
    unsigned int good_match;                   // +0x0080
    int nice_match;                            // +0x0084
    ct_data dyn_ltree[ZLIB_HEAP_SIZE];         // +0x0088 (0x8f4 bytes)
};

extern "C" void __cdecl zlib_set_data_type(deflate_state *s) {
    int n = 0;
    unsigned int ascii_freq = 0;
    unsigned int bin_freq = 0;

    while (n < 7) {
        bin_freq += s->dyn_ltree[n++].fc.freq;
    }
    while (n < 128) {
        ascii_freq += s->dyn_ltree[n++].fc.freq;
    }
    while (n < 256) {
        bin_freq += s->dyn_ltree[n++].fc.freq;
    }
    s->data_type = (unsigned char)(bin_freq > (ascii_freq >> 2) ? ZLIB_BINARY : ZLIB_ASCII);
}
