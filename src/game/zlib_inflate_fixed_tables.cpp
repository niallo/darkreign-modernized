// GOG 2.1.0.46 DKREIGN.EXE decoded [0x19e0c0, 0x19e2bd) (509 bytes).
// Provisional symbol: provisional_sub_19e0c0
// Semantic symbol: Zlib_InflateTreesFixed (zlib 1.0.4 inftrees.c
// inflate_trees_fixed, __cdecl).
//
// Lazily builds the static fixed Huffman literal/length and distance decoding
// tables once into fixed_mem using Zlib_InflateFixedAlloc (RVA 0x19e2bd) as
// the z_stream allocator, then returns the cached bit depths and table
// pointers to the caller.
//
// Direct callee:
//   - Zlib_HuftBuild          at RVA 0x19d78f (bound as _Zlib_HuftBuild)
// Referenced function pointer:
//   - Zlib_InflateFixedAlloc  at RVA 0x19e2bd (unbound; stored in stream.zalloc)
// Data references:
//   - g_zlibCopyLengths           at RVA 0x212180 (bound)
//   - g_zlibCopyLengthExtraBits   at RVA 0x212200 (bound)
//   - g_zlibCopyDistances         at RVA 0x212280 (bound)
//   - g_zlibCopyDistanceExtraBits at RVA 0x2122f8 (bound)
//   - g_zlibFixedBuilt            at RVA 0x212370 (unbound)
//   - g_zlibFixedDistTree         at RVA 0x3163e0 (unbound)
//   - g_zlibFixedLitLenTree       at RVA 0x3163e4 (unbound)
//   - g_zlibFixedDistBits         at RVA 0x317478 (unbound)
//   - g_zlibFixedLitLenBits       at RVA 0x31747c (unbound)

enum {
    ZLIB_OK = 0,
    ZLIB_FIXED_HUFT_COUNT = 530, // FIXEDH in zlib 1.0.4 inftrees.c
    ZLIB_FIXED_LITLEN_CODES = 288,
    ZLIB_FIXED_SIMPLE_CODES = 257,
    ZLIB_FIXED_DIST_CODES = 30
};

struct ZlibInflateHuft {
    union {
        struct {
            unsigned char exop; // number of extra bits or operation
            unsigned char bits; // number of bits in this code or subcode
        } what;
        unsigned int pad;       // pad structure to 8 bytes
    } word;
    union {
        unsigned int base;      // literal, length base, or distance base
        ZlibInflateHuft *next;  // pointer to next level of table
    } more;
};

// Full 56-byte (0x38) layout of zlib 1.0.4 z_stream; zalloc (+0x20),
// zfree (+0x24) and opaque (+0x28) are initialized in [0x19e0c0, 0x19e2bd).
struct ZlibStream {
    unsigned char *nextIn;
    unsigned int availIn;
    unsigned long totalIn;
    unsigned char *nextOut;
    unsigned int availOut;
    unsigned long totalOut;
    const char *msg;
    void *state;
    void *(__cdecl *zalloc)(void *opaque, unsigned int items, unsigned int size);
    void (__cdecl *zfree)(void *opaque, void *address);
    void *opaque;
    int dataType;
    unsigned long adler;
    unsigned long reserved;
};

extern "C" {
    // RVA 0x19d78f (zlib 1.0.4 inftrees.c huft_build, __cdecl)
    int __cdecl Zlib_HuftBuild(
        unsigned int *codeLengths,
        unsigned int codeCount,
        unsigned int simpleCount,
        const unsigned int *baseValues,
        const unsigned int *extraBits,
        ZlibInflateHuft **resultTable,
        unsigned int *maxLookupBits,
        ZlibStream *stream);

    // RVA 0x19e2bd (zlib 1.0.4 inftrees.c fixed_alloc, __cdecl)
    void *__cdecl Zlib_InflateFixedAlloc(
        void *opaque,
        unsigned int items,
        unsigned int size);

    // Retail .data lookup tables from zlib 1.0.4 inftrees.c (bound)
    extern const unsigned int g_zlibCopyLengths[31];           // RVA 0x212180 (cplens)
    extern const unsigned int g_zlibCopyLengthExtraBits[31];   // RVA 0x212200 (cplext)
    extern const unsigned int g_zlibCopyDistances[30];         // RVA 0x212280 (cpdist)
    extern const unsigned int g_zlibCopyDistanceExtraBits[30]; // RVA 0x2122f8 (cpdext)

    // Retail .data / BSS static state for fixed Huffman tables (unbound)
    extern int g_zlibFixedBuilt;                   // RVA 0x212370 (fixed_built)
    ZlibInflateHuft *g_zlibFixedDistTree = {};   // RVA 0x3163e0 (fixed_td)
    ZlibInflateHuft *g_zlibFixedLitLenTree = {}; // RVA 0x3163e4 (fixed_tl)
    extern unsigned int g_zlibFixedDistBits;       // RVA 0x317478 (fixed_bd)
    extern unsigned int g_zlibFixedLitLenBits;     // RVA 0x31747c (fixed_bl)
}

extern "C" int __cdecl Zlib_InflateTreesFixed(
    unsigned int *litLenBits,
    unsigned int *distBits,
    ZlibInflateHuft **litLenTree,
    ZlibInflateHuft **distTree) {
    if (!g_zlibFixedBuilt) {
        int codeIndex;
        unsigned int codeLengths[ZLIB_FIXED_LITLEN_CODES];
        unsigned int fixedLeft = ZLIB_FIXED_HUFT_COUNT;
        ZlibStream stream;

        stream.zalloc = Zlib_InflateFixedAlloc;
        stream.zfree = 0;
        stream.opaque = &fixedLeft;

        // Literal/length code lengths per RFC 1951 section 3.2.6.
        for (codeIndex = 0; codeIndex < 144; codeIndex++) {
            codeLengths[codeIndex] = 8;
        }
        for (; codeIndex < 256; codeIndex++) {
            codeLengths[codeIndex] = 9;
        }
        for (; codeIndex < 280; codeIndex++) {
            codeLengths[codeIndex] = 7;
        }
        for (; codeIndex < ZLIB_FIXED_LITLEN_CODES; codeIndex++) {
            codeLengths[codeIndex] = 8;
        }
        g_zlibFixedLitLenBits = 7;
        Zlib_HuftBuild(
            codeLengths,
            ZLIB_FIXED_LITLEN_CODES,
            ZLIB_FIXED_SIMPLE_CODES,
            g_zlibCopyLengths,
            g_zlibCopyLengthExtraBits,
            &g_zlibFixedLitLenTree,
            &g_zlibFixedLitLenBits,
            &stream);

        // Distance code lengths (30 codes of 5 bits each).
        for (codeIndex = 0; codeIndex < ZLIB_FIXED_DIST_CODES; codeIndex++) {
            codeLengths[codeIndex] = 5;
        }
        g_zlibFixedDistBits = 5;
        Zlib_HuftBuild(
            codeLengths,
            ZLIB_FIXED_DIST_CODES,
            0,
            g_zlibCopyDistances,
            g_zlibCopyDistanceExtraBits,
            &g_zlibFixedDistTree,
            &g_zlibFixedDistBits,
            &stream);

        g_zlibFixedBuilt = 1;
    }

    *litLenBits = g_zlibFixedLitLenBits;
    *distBits = g_zlibFixedDistBits;
    *litLenTree = g_zlibFixedLitLenTree;
    *distTree = g_zlibFixedDistTree;
    return ZLIB_OK;
}
