// Clean-room reconstruction of retail routine at RVA 0x19a52a
// Extent: [0x19a52a, 0x19a6bf) (405 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 scan_tree (trees.c), compiled __cdecl.
// Existing binding: _zlib_scan_tree -> 0x0019a52a.
// Callers in build_bl_tree (RVA 0x19a470):
//   - RVA 0x19a48b: zlib_scan_tree(s, s->dyn_ltree, s->l_desc.max_code)
//   - RVA 0x19a4aa: zlib_scan_tree(s, s->dyn_dtree, s->d_desc.max_code)
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave;ret);
// this TU builds with vc42-squad (/O2) and is verified behaviorally.

enum {
    ZLIB_LENGTH_CODES  = 29,
    ZLIB_LITERALS      = 256,
    ZLIB_L_CODES       = (ZLIB_LITERALS + 1 + ZLIB_LENGTH_CODES), // 286
    ZLIB_D_CODES       = 30,
    ZLIB_BL_CODES      = 19,
    ZLIB_HEAP_SIZE     = (2 * ZLIB_L_CODES + 1),                  // 573
    ZLIB_MAX_BITS      = 15,
    ZLIB_REP_3_6       = 16,
    ZLIB_REPZ_3_10     = 17,
    ZLIB_REPZ_11_138   = 18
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
};

extern "C" void __cdecl zlib_scan_tree(deflate_state *s, ct_data *tree, int max_code) {
    int n;
    int prevlen = -1;
    int curlen;
    int nextlen = tree[0].dl.len;
    int count = 0;
    int max_count = 7;
    int min_count = 4;

    if (nextlen == 0) {
        max_count = 138;
        min_count = 3;
    }
    tree[max_code + 1].dl.len = (unsigned short)0xffff;

    for (n = 0; n <= max_code; n++) {
        curlen = nextlen;
        nextlen = tree[n + 1].dl.len;
        if (++count < max_count && curlen == nextlen) {
            continue;
        } else if (count < min_count) {
            s->bl_tree[curlen].fc.freq += (unsigned short)count;
        } else if (curlen != 0) {
            if (curlen != prevlen) {
                s->bl_tree[curlen].fc.freq++;
            }
            s->bl_tree[ZLIB_REP_3_6].fc.freq++;
        } else if (count <= 10) {
            s->bl_tree[ZLIB_REPZ_3_10].fc.freq++;
        } else {
            s->bl_tree[ZLIB_REPZ_11_138].fc.freq++;
        }
        count = 0;
        prevlen = curlen;
        if (nextlen == 0) {
            max_count = 138;
            min_count = 3;
        } else if (curlen == nextlen) {
            max_count = 6;
            min_count = 3;
        } else {
            max_count = 7;
            min_count = 4;
        }
    }
}
