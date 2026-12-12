// Clean-room reconstruction of retail routine at RVA 0x19a46b
// Extent: [0x19a46b, 0x19a52a) (191 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 build_bl_tree (trees.c), compiled __cdecl.
// Existing binding: _zlib_build_bl_tree -> 0x0019a46b.
// Caller:
//   - RVA 0x199914 (_zlib_tr_flush_block)
// Direct callees:
//   - zlib_scan_tree  at RVA 0x19a52a (zlib 1.0.4 scan_tree, unbound)
//   - zlib_build_tree at RVA 0x199c7f (zlib 1.0.4 build_tree, bound as _zlib_build_tree)
// Referenced data table:
//   - zlib_bl_order   at RVA 0x212030 (.data, 19-byte bit-length order table, bound as _zlib_bl_order)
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
    unsigned char pad_00[0x88];


#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_136_0[28];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_136_1[16];
#endif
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
    // RVA 0x19a52a (zlib 1.0.4 scan_tree, unbound)
    void __cdecl zlib_scan_tree(deflate_state *s, ct_data *tree, int max_code);
    // RVA 0x199c7f (zlib 1.0.4 build_tree, bound as _zlib_build_tree)
    void __cdecl zlib_build_tree(deflate_state *s, tree_desc *desc);
    // RVA 0x212030 (.data, zlib 1.0.4 bl_order[19], bound as _zlib_bl_order)
    extern const unsigned char zlib_bl_order[ZLIB_BL_CODES];
}

extern "C" int __cdecl zlib_build_bl_tree(deflate_state *s) {
    int max_blindex;

    zlib_scan_tree(s, (ct_data *)s->dyn_ltree, s->l_desc.max_code);
    zlib_scan_tree(s, (ct_data *)s->dyn_dtree, s->d_desc.max_code);

    zlib_build_tree(s, (tree_desc *)(&(s->bl_desc)));

    for (max_blindex = ZLIB_BL_CODES - 1; max_blindex >= 3; max_blindex--) {
        if (s->bl_tree[zlib_bl_order[max_blindex]].dl.len != 0) {
            break;
        }
    }

    s->opt_len += 3 * (max_blindex + 1) + 5 + 5 + 4;

    return max_blindex;
}
