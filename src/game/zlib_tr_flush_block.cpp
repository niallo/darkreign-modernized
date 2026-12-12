// Clean-room reconstruction of retail routine at RVA 0x1998ac
// Extent: [0x1998ac, 0x199c7f) (979 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 _tr_flush_block (trees.c), compiled __cdecl.
// Existing binding: _zlib_tr_flush_block -> 0x001998ac.
// Callers:
//   - RVA 0x197046, 0x1970ce (deflate_stored)
//   - RVA 0x197716, 0x19779e (deflate_fast)
//   - RVA 0x197e13, 0x197ec5, 0x197fac (deflate_slow)
// Direct callees:
//   - zlib_set_data_type   at RVA 0x19be60 (zlib 1.0.4 set_data_type, unbound)
//   - zlib_build_tree      at RVA 0x199c7f (zlib 1.0.4 build_tree, claimed as _zlib_build_tree)
//   - zlib_build_bl_tree   at RVA 0x19a46b (zlib 1.0.4 build_bl_tree, unbound)
//   - zlib_tr_stored_block at RVA 0x1992e0 (zlib 1.0.4 _tr_stored_block, unbound)
//   - zlib_send_all_trees  at RVA 0x19a6bf (zlib 1.0.4 send_all_trees, unbound)
//   - zlib_compress_block  at RVA 0x19b6df (zlib 1.0.4 compress_block, unbound)
//   - zlib_init_block      at RVA 0x199129 (zlib 1.0.4 init_block, bound as _zlib_init_block)
//   - zlib_bi_windup       at RVA 0x19c015 (zlib 1.0.4 bi_windup, unbound)
// Referenced data tables (.data BSS, bound in config/bindings.json):
//   - _zlib_static_ltree   at RVA 0x315e70
//   - _zlib_static_dtree   at RVA 0x3162f0
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave;ret).

enum {
    ZLIB_UNKNOWN      = 2,
    ZLIB_STATIC_TREES = 1,
    ZLIB_DYN_TREES    = 2,
    ZLIB_L_CODES      = 286,
    ZLIB_D_CODES      = 30,
    ZLIB_BL_CODES     = 19,
    ZLIB_HEAP_SIZE    = 2 * ZLIB_L_CODES + 1,
    ZLIB_MAX_BITS     = 15,
    ZLIB_BUF_SIZE     = 16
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
    // RVA 0x19be60 (zlib 1.0.4 set_data_type, unbound)
    void __cdecl zlib_set_data_type(deflate_state *s);
    // RVA 0x199c7f (zlib 1.0.4 build_tree, claimed as _zlib_build_tree)
    void __cdecl zlib_build_tree(deflate_state *s, tree_desc *desc);
    // RVA 0x19a46b (zlib 1.0.4 build_bl_tree, unbound)
    int __cdecl zlib_build_bl_tree(deflate_state *s);
    // RVA 0x1992e0 (zlib 1.0.4 _tr_stored_block, unbound)
    void __cdecl zlib_tr_stored_block(deflate_state *s, char *buf, unsigned long stored_len, int eof);
    // RVA 0x19a6bf (zlib 1.0.4 send_all_trees, unbound)
    void __cdecl zlib_send_all_trees(deflate_state *s, int lcodes, int dcodes, int blcodes);
    // RVA 0x19b6df (zlib 1.0.4 compress_block, unbound)
    void __cdecl zlib_compress_block(deflate_state *s, ct_data *ltree, ct_data *dtree);
    // RVA 0x199129 (zlib 1.0.4 init_block, bound as _zlib_init_block)
    void __cdecl zlib_init_block(deflate_state *s);
    // RVA 0x19c015 (zlib 1.0.4 bi_windup, unbound)
    void __cdecl zlib_bi_windup(deflate_state *s);

    // .data BSS static Huffman trees (bound in config/bindings.json)
    extern ct_data zlib_static_ltree[ZLIB_L_CODES + 2]; // RVA 0x315e70
    extern ct_data zlib_static_dtree[ZLIB_D_CODES];     // RVA 0x3162f0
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

extern "C" unsigned long __cdecl zlib_tr_flush_block(deflate_state *s, char *buf, unsigned long stored_len, int eof) {
    unsigned long opt_lenb, static_lenb;
    int max_blindex = 0;

    if (s->level > 0) {
        if (s->data_type == ZLIB_UNKNOWN) {
            zlib_set_data_type(s);
        }

        zlib_build_tree(s, &s->l_desc);
        zlib_build_tree(s, &s->d_desc);
        max_blindex = zlib_build_bl_tree(s);

        opt_lenb = (s->opt_len + 3 + 7) >> 3;
        static_lenb = (s->static_len + 3 + 7) >> 3;

        if (static_lenb <= opt_lenb) {
            opt_lenb = static_lenb;
        }
    } else {
        opt_lenb = static_lenb = stored_len + 5;
    }

    if (stored_len + 4 <= opt_lenb && buf != 0) {
        zlib_tr_stored_block(s, buf, stored_len, eof);
    } else if (static_lenb == opt_lenb) {
        zlib_send_bits(s, (ZLIB_STATIC_TREES << 1) + eof, 3);
        zlib_compress_block(s, zlib_static_ltree, zlib_static_dtree);
        s->compressed_len += 3 + s->static_len;
    } else {
        zlib_send_bits(s, (ZLIB_DYN_TREES << 1) + eof, 3);
        zlib_send_all_trees(s, s->l_desc.max_code + 1, s->d_desc.max_code + 1, max_blindex + 1);
        zlib_compress_block(s, s->dyn_ltree, s->dyn_dtree);
        s->compressed_len += 3 + s->opt_len;
    }

    zlib_init_block(s);

    if (eof) {
        zlib_bi_windup(s);
        s->compressed_len += 7;
    }

    return s->compressed_len >> 3;
}
