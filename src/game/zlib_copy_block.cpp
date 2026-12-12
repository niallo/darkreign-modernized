// Clean-room reconstruction of retail routine at RVA 0x19c0bd
// Extent: [0x19c0bd, 0x19c18a) (205 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 copy_block (trees.c), compiled __cdecl.
// Existing binding: _zlib_copy_block -> 0x19c0bd.
// Callers:
//   - RVA 0x199420 (_zlib_tr_stored_block / trees.c)
// Direct callee:
//   - _zlib_bi_windup at RVA 0x19c015 (zlib 1.0.4 bi_windup)
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave;ret).

enum {
    ZLIB_L_CODES   = 286,
    ZLIB_D_CODES   = 30,
    ZLIB_BL_CODES  = 19,
    ZLIB_HEAP_SIZE = 2 * ZLIB_L_CODES + 1,
    ZLIB_MAX_BITS  = 15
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

struct static_tree_desc {
    const ct_data *static_tree;
    const int *extra_bits;
    int extra_base;
    int elems;
    int max_length;
    int max_code;
};

struct tree_desc {
    ct_data *dyn_tree;
    int max_code;
    static_tree_desc *stat_desc;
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
    unsigned char pad_1a[0x5e];                // +0x001a..0x0077


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_120_0[12];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_120_1[16];
#endif
    int level;                                 // +0x0078
    int strategy;                              // +0x007c
    unsigned int good_match;                   // +0x0080
    int nice_match;                            // +0x0084
    ct_data dyn_ltree[ZLIB_HEAP_SIZE];         // +0x0088 (0x8f4 bytes)
    ct_data dyn_dtree[2 * ZLIB_D_CODES + 1];   // +0x097c (0x0f4 bytes)
    ct_data bl_tree[2 * ZLIB_BL_CODES + 1];    // +0x0a70 (0x09c bytes)
    tree_desc l_desc;                          // +0x0b0c (0x00c bytes)
    tree_desc d_desc;                          // +0x0b18 (0x00c bytes)
    tree_desc bl_desc;                         // +0x0b24 (0x00c bytes)
    unsigned short bl_count[ZLIB_MAX_BITS + 1];// +0x0b30 (0x020 bytes)
    int heap[ZLIB_HEAP_SIZE];                  // +0x0b50 (0x8f4 bytes)
    int heap_len;                              // +0x1444
    int heap_max;                              // +0x1448
    unsigned char depth[ZLIB_HEAP_SIZE];       // +0x144c (0x23d bytes + 3 pad -> 0x168c)
    unsigned char *l_buf;                      // +0x168c
    unsigned int lit_bufsize;                  // +0x1690
    unsigned int last_lit;                     // +0x1694
    unsigned short *d_buf;                     // +0x1698
    unsigned long opt_len;                     // +0x169c
    unsigned long static_len;                  // +0x16a0
    unsigned long compressed_len;              // +0x16a4
    unsigned int matches;                      // +0x16a8
    int last_eob_len;                          // +0x16ac
    unsigned short bi_buf;                     // +0x16b0
    int bi_valid;                              // +0x16b4
};

extern "C" {
    // RVA 0x19c015 (zlib 1.0.4 bi_windup, existing binding _zlib_bi_windup)
    void __cdecl zlib_bi_windup(deflate_state *s);
}

extern "C" void __cdecl zlib_copy_block(deflate_state *s, char *buf, unsigned int len, int header) {
    zlib_bi_windup(s);
    s->last_eob_len = 8;

    if (header) {
        s->pending_buf[s->pending++] = (unsigned char)((unsigned short)len & 0xff);
        s->pending_buf[s->pending++] = (unsigned char)((unsigned short)len >> 8);
        s->pending_buf[s->pending++] = (unsigned char)((unsigned short)~len & 0xff);
        s->pending_buf[s->pending++] = (unsigned char)((unsigned short)~len >> 8);
    }

    while (len--) {
        s->pending_buf[s->pending++] = (unsigned char)(*buf++);
    }
}
