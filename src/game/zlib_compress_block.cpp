// Clean-room reconstruction of retail routine at RVA 0x19b6df
// Extent: [0x19b6df, 0x19be60) (1921 bytes) in GOG 2.1.0.46 DKREIGN.EXE
// Identified as zlib 1.0.4 compress_block (trees.c), compiled __cdecl.
// Existing binding: _zlib_compress_block -> 0x0019b6df.
// Callers in _zlib_tr_flush_block (RVA 0x1998ac):
//   - RVA 0x199abd (static trees)
//   - RVA 0x199c20 (dynamic trees)
// Referenced data tables (.data / .bss, bound in config/bindings.json):
//   - _zlib_extra_lbits at RVA 0x211ef0 (29 ints)
//   - _zlib_extra_dbits at RVA 0x211f68 (30 ints)
//   - _zlib_length_code at RVA 0x315af8 (256-byte length-to-code table)
//   - _zlib_base_length at RVA 0x315bf8 (29 ints)
//   - _zlib_dist_code   at RVA 0x315c70 (512-byte distance-to-code table; +0x100 = 0x315d70)
//   - _zlib_base_dist   at RVA 0x316368 (30 ints)
// Retail static-library codegen is unoptimized VC4.2 /Od (ebp-frame, leave;ret).

enum {
    ZLIB_LENGTH_CODES  = 29,
    ZLIB_LITERALS      = 256,
    ZLIB_END_BLOCK     = 256,
    ZLIB_L_CODES       = (ZLIB_LITERALS + 1 + ZLIB_LENGTH_CODES), // 286
    ZLIB_D_CODES       = 30,
    ZLIB_BL_CODES      = 19,
    ZLIB_HEAP_SIZE     = (2 * ZLIB_L_CODES + 1),                  // 573
    ZLIB_MAX_BITS      = 15,
    ZLIB_BUF_SIZE      = 16,
    ZLIB_DIST_CODE_LEN = 512,
    ZLIB_MIN_MATCH     = 3,
    ZLIB_MAX_MATCH     = 258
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
    // RVA 0x211ef0 (.data, 29 ints)
    extern const int zlib_extra_lbits[ZLIB_LENGTH_CODES];

    // RVA 0x211f68 (.data, 30 ints)
    extern const int zlib_extra_dbits[ZLIB_D_CODES];

    // RVA 0x315af8 (.data BSS, 256 bytes)
    unsigned char zlib_length_code[ZLIB_MAX_MATCH - ZLIB_MIN_MATCH + 1] = {};

    // RVA 0x315bf8 (.data BSS, 29 ints)
    int zlib_base_length[ZLIB_LENGTH_CODES] = {};

    // RVA 0x315c70 (.data BSS, 512 bytes)
    unsigned char zlib_dist_code[ZLIB_DIST_CODE_LEN] = {};

    // RVA 0x316368 (.data BSS, 30 ints)
    int zlib_base_dist[ZLIB_D_CODES] = {};
}

#define ZLIB_SEND_BITS(s, value, length)                                                 \
    do {                                                                                 \
        int len = (length);                                                              \
        if ((s)->bi_valid > (int)ZLIB_BUF_SIZE - len) {                                  \
            int val = (value);                                                           \
            (s)->bi_buf |= (unsigned short)(val << (s)->bi_valid);                       \
            (s)->pending_buf[(s)->pending++] = (unsigned char)((s)->bi_buf & 0xff);      \
            (s)->pending_buf[(s)->pending++] = (unsigned char)((unsigned short)(s)->bi_buf >> 8); \
            (s)->bi_buf = (unsigned short)((unsigned short)val >> (ZLIB_BUF_SIZE - (s)->bi_valid)); \
            (s)->bi_valid += len - ZLIB_BUF_SIZE;                                        \
        } else {                                                                         \
            (s)->bi_buf |= (unsigned short)((value) << (s)->bi_valid);                   \
            (s)->bi_valid += len;                                                        \
        }                                                                                \
    } while (0)

#define ZLIB_SEND_CODE(s, c, tree) \
    ZLIB_SEND_BITS((s), (tree)[(c)].fc.code, (tree)[(c)].dl.len)

extern "C" void __cdecl zlib_compress_block(deflate_state *s, ct_data *ltree, ct_data *dtree) {
    unsigned int dist;
    int lc;
    unsigned int lx = 0;
    unsigned int code;
    int extra;

    if (s->last_lit != 0) {
        do {
            dist = s->d_buf[lx];
            lc = s->l_buf[lx++];
            if (dist == 0) {
                // Send a literal byte
                ZLIB_SEND_CODE(s, lc, ltree);
            } else {
                // Here, lc is the match length - MIN_MATCH
                code = zlib_length_code[lc];
                ZLIB_SEND_CODE(s, code + ZLIB_LITERALS + 1, ltree);
                extra = zlib_extra_lbits[code];
                if (extra != 0) {
                    lc -= zlib_base_length[code];
                    ZLIB_SEND_BITS(s, lc, extra);
                }
                dist--; // dist is now the match distance - 1
                code = (dist < 256)
                    ? (unsigned int)zlib_dist_code[dist]
                    : (unsigned int)zlib_dist_code[256 + (dist >> 7)];
                ZLIB_SEND_CODE(s, code, dtree);
                extra = zlib_extra_dbits[code];
                if (extra != 0) {
                    dist -= (unsigned int)zlib_base_dist[code];
                    ZLIB_SEND_BITS(s, (int)dist, extra);
                }
            }
        } while (lx < s->last_lit);
    }

    ZLIB_SEND_CODE(s, ZLIB_END_BLOCK, ltree);
    s->last_eob_len = ltree[ZLIB_END_BLOCK].dl.len;
}
