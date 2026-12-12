// Clean-room reconstruction of retail routine at RVA 0x19a6bf
// Extent: [0x19a6bf, 0x19ab55) (1174 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 send_all_trees (trees.c), compiled __cdecl.
// Existing binding: _zlib_send_all_trees -> 0x0019a6bf.
// Caller:
//   - RVA 0x199c00 (_zlib_tr_flush_block)
// Direct callee:
//   - zlib_send_tree at RVA 0x19ab55 (zlib 1.0.4 send_tree, unbound)
// Referenced data table:
//   - zlib_bl_order at RVA 0x212030 (.data, 19-byte bit-length order table, unbound)
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave;ret).

enum {
    ZLIB_L_CODES   = 286,
    ZLIB_D_CODES   = 30,
    ZLIB_BL_CODES  = 19,
    ZLIB_HEAP_SIZE = 2 * ZLIB_L_CODES + 1,
    ZLIB_MAX_BITS  = 15,
    ZLIB_BUF_SIZE  = 16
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
    // RVA 0x19ab55 (zlib 1.0.4 send_tree, unbound)
    void __cdecl zlib_send_tree(deflate_state *s, ct_data *tree, int max_code);
    // RVA 0x212030 (.data, zlib 1.0.4 bl_order[19], unbound)
    extern const unsigned char zlib_bl_order[ZLIB_BL_CODES];
}

static inline void zlib_send_bits(deflate_state *s, int value, int length) {
    if (s->bi_valid > (int)ZLIB_BUF_SIZE - length) {
        int val = value;
        s->bi_buf |= (unsigned short)(val << s->bi_valid);
        s->pending_buf[s->pending++] = (unsigned char)(s->bi_buf & 0xff);
        s->pending_buf[s->pending++] = (unsigned char)((unsigned short)s->bi_buf >> 8);
        s->bi_buf = (unsigned short)((unsigned short)val >> (ZLIB_BUF_SIZE - s->bi_valid));
        s->bi_valid += length - ZLIB_BUF_SIZE;
    } else {
        s->bi_buf |= (unsigned short)(value << s->bi_valid);
        s->bi_valid += length;
    }
}

extern "C" void __cdecl zlib_send_all_trees(deflate_state *s, int lcodes, int dcodes, int blcodes) {
    int rank;

    zlib_send_bits(s, lcodes - 257, 5);
    zlib_send_bits(s, dcodes - 1, 5);
    zlib_send_bits(s, blcodes - 4, 4);
    for (rank = 0; rank < blcodes; rank++) {
        zlib_send_bits(s, s->bl_tree[zlib_bl_order[rank]].dl.len, 3);
    }

    zlib_send_tree(s, s->dyn_ltree, lcodes - 1);
    zlib_send_tree(s, s->dyn_dtree, dcodes - 1);
}
