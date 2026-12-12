#ifndef DR_ZLIB_INTERNAL_H
#define DR_ZLIB_INTERNAL_H

// Canonical shared types, constants, prototypes, and retail data bindings for
// the statically linked zlib 1.0.4 subsystem in GOG 2.1.0.46 DKREIGN.EXE
// (.text [0x195e80, 0x19f7f6), compiled __cdecl with VC4.2 /Od in retail).

enum ZlibFlushMode {
    ZLIB_NO_FLUSH = 0,
    ZLIB_PARTIAL_FLUSH = 1,
    ZLIB_SYNC_FLUSH = 2,
    ZLIB_FULL_FLUSH = 3,
    ZLIB_FINISH = 4
};

enum ZlibStatus {
    ZLIB_OK = 0,
    ZLIB_STREAM_END = 1,
    ZLIB_NEED_DICT = 2,
    ZLIB_ERRNO = -1,
    ZLIB_STREAM_ERROR = -2,
    ZLIB_DATA_ERROR = -3,
    ZLIB_MEM_ERROR = -4,
    ZLIB_BUF_ERROR = -5,
    ZLIB_VERSION_ERROR = -6
};

enum ZlibConstants {
    ZLIB_DEFLATED = 8,
    ZLIB_PRESET_DICT = 0x20,

    ZLIB_INIT_STATE = 42,
    ZLIB_BUSY_STATE = 113,
    ZLIB_FINISH_STATE = 666,

    ZLIB_BLOCK_NEED_MORE = 0,
    ZLIB_BLOCK_DONE = 1,
    ZLIB_BLOCK_FINISH_STARTED = 2,
    ZLIB_BLOCK_FINISH_DONE = 3,

    ZLIB_L_CODES = 286,
    ZLIB_D_CODES = 30,
    ZLIB_BL_CODES = 19,
    ZLIB_HEAP_SIZE = 2 * ZLIB_L_CODES + 1,
    ZLIB_MAX_BITS = 15,
    ZLIB_SMALLEST = 1
};

enum ZlibInflateMode {
    ZLIB_INF_METHOD = 0,
    ZLIB_INF_FLAG = 1,
    ZLIB_INF_DICT4 = 2,
    ZLIB_INF_DICT3 = 3,
    ZLIB_INF_DICT2 = 4,
    ZLIB_INF_DICT1 = 5,
    ZLIB_INF_DICT0 = 6,
    ZLIB_INF_BLOCKS = 7,
    ZLIB_INF_CHECK4 = 8,
    ZLIB_INF_CHECK3 = 9,
    ZLIB_INF_CHECK2 = 10,
    ZLIB_INF_CHECK1 = 11,
    ZLIB_INF_DONE = 12,
    ZLIB_INF_BAD = 13
};

enum ZlibInflateBlockMode {
    ZLIB_BLOCK_TYPE = 0,
    ZLIB_BLOCK_LENS = 1,
    ZLIB_BLOCK_STORED = 2,
    ZLIB_BLOCK_TABLE = 3,
    ZLIB_BLOCK_BTREE = 4,
    ZLIB_BLOCK_DTREE = 5,
    ZLIB_BLOCK_CODES = 6,
    ZLIB_BLOCK_DRY = 7,
    ZLIB_BLOCK_DONE_STATE = 8,
    ZLIB_BLOCK_BAD = 9
};

enum ZlibInflateCodesMode {
    ZLIB_CODES_START = 0,
    ZLIB_CODES_LEN = 1,
    ZLIB_CODES_LENEXT = 2,
    ZLIB_CODES_DIST = 3,
    ZLIB_CODES_DISTEXT = 4,
    ZLIB_CODES_COPY = 5,
    ZLIB_CODES_LIT = 6,
    ZLIB_CODES_WASH = 7,
    ZLIB_CODES_END = 8,
    ZLIB_CODES_BAD = 9
};

struct ZlibStream;
struct ZlibDeflateState;
struct ZlibInflateState;
struct ZlibInflateBlocksState;
struct ZlibInflateCodesState;

typedef void *(__cdecl *ZlibAllocFn)(void *opaque, unsigned int items, unsigned int size);
typedef void (__cdecl *ZlibFreeFn)(void *opaque, void *address);
typedef unsigned long (__cdecl *ZlibCheckFn)(unsigned long check, const unsigned char *buf, unsigned int len);
typedef int (__cdecl *ZlibCompressFn)(ZlibDeflateState *state, int flush);

// Layout of zlib 1.0.4 z_stream (0x38 bytes).
struct ZlibStream {
    unsigned char *nextIn;      // +0x00
    unsigned int availIn;       // +0x04
    unsigned long totalIn;      // +0x08
    unsigned char *nextOut;     // +0x0c
    unsigned int availOut;      // +0x10
    unsigned long totalOut;     // +0x14
    const char *msg;            // +0x18
    void *state;                // +0x1c (ZlibDeflateState* or ZlibInflateState*)
    ZlibAllocFn zalloc;         // +0x20
    ZlibFreeFn zfree;           // +0x24
    void *opaque;               // +0x28
    int dataType;               // +0x2c
    unsigned long adler;        // +0x30
    unsigned long reserved;     // +0x34
};

// Layout of zlib 1.0.4 deflate.c config table entry (0x0c bytes).
struct ZlibDeflateConfig {
    unsigned short goodLength;  // +0x00
    unsigned short maxLazy;     // +0x02
    unsigned short niceLength;  // +0x04
    unsigned short maxChain;    // +0x06
    ZlibCompressFn func;        // +0x08
};

// Layout of zlib 1.0.4 trees.c ct_data (0x04 bytes).
struct ZlibCtData {
    union {
        unsigned short freq;
        unsigned short code;
    } fc;
    union {
        unsigned short dad;
        unsigned short len;
    } dl;
};

// Layout of zlib 1.0.4 trees.c static_tree_desc (0x18 bytes).
struct ZlibStaticTreeDesc {
    const ZlibCtData *staticTree; // +0x00
    const int *extraBits;         // +0x04
    int extraBase;                // +0x08
    int elems;                    // +0x0c
    int maxLength;                // +0x10
    int maxCode;                  // +0x14
};

// Layout of zlib 1.0.4 trees.c tree_desc (0x0c bytes).
struct ZlibTreeDesc {
    ZlibCtData *dynTree;          // +0x00
    int maxCode;                  // +0x04
    ZlibStaticTreeDesc *statDesc; // +0x08
};

// Layout of zlib 1.0.4 deflate.c internal_state (0x16b8 bytes).
struct ZlibDeflateState {
    ZlibStream *stream;                             // +0x0000
    int status;                                     // +0x0004
    unsigned char *pendingBuf;                      // +0x0008
    unsigned char *pendingOut;                      // +0x000c
    int pending;                                    // +0x0010
    int noheader;                                   // +0x0014
    unsigned char dataType;                         // +0x0018
    unsigned char method;                           // +0x0019
    int lastFlush;                                  // +0x001c
    unsigned int wSize;                             // +0x0020
    unsigned int wBits;                             // +0x0024
    unsigned int wMask;                             // +0x0028
    unsigned char *window;                          // +0x002c
    unsigned long windowSize;                       // +0x0030
    unsigned short *prev;                           // +0x0034
    unsigned short *head;                           // +0x0038
    unsigned int insH;                              // +0x003c
    unsigned int hashSize;                          // +0x0040
    unsigned int hashBits;                          // +0x0044
    unsigned int hashMask;                          // +0x0048
    unsigned int hashShift;                         // +0x004c
    long blockStart;                                // +0x0050
    unsigned int matchLength;                       // +0x0054
    unsigned int prevMatch;                         // +0x0058
    int matchAvailable;                             // +0x005c
    unsigned int strStart;                          // +0x0060
    unsigned int matchStart;                        // +0x0064
    unsigned int lookahead;                         // +0x0068
    unsigned int prevLength;                        // +0x006c
    unsigned int maxChainLength;                    // +0x0070
    unsigned int maxLazyMatch;                      // +0x0074
    int level;                                      // +0x0078
    int strategy;                                   // +0x007c
    unsigned int goodMatch;                         // +0x0080
    int niceMatch;                                  // +0x0084
    ZlibCtData dynLtree[ZLIB_HEAP_SIZE];            // +0x0088
    ZlibCtData dynDtree[2 * ZLIB_D_CODES + 1];      // +0x097c
    ZlibCtData blTree[2 * ZLIB_BL_CODES + 1];       // +0x0a70
    ZlibTreeDesc lDesc;                             // +0x0b0c
    ZlibTreeDesc dDesc;                             // +0x0b18
    ZlibTreeDesc blDesc;                            // +0x0b24
    unsigned short blCount[ZLIB_MAX_BITS + 1];      // +0x0b30
    int heap[ZLIB_HEAP_SIZE];                       // +0x0b50
    int heapLen;                                    // +0x1444
    int heapMax;                                    // +0x1448
    unsigned char depth[ZLIB_HEAP_SIZE];            // +0x144c
    unsigned char *lBuf;                            // +0x168c
    unsigned int litBufsize;                        // +0x1690
    unsigned int lastLit;                           // +0x1694
    unsigned short *dBuf;                           // +0x1698
    unsigned long optLen;                           // +0x169c
    unsigned long staticLen;                        // +0x16a0
    unsigned long compressedLen;                    // +0x16a4
    unsigned int matches;                           // +0x16a8
    int lastEobLen;                                 // +0x16ac
    unsigned short biBuf;                           // +0x16b0
    int biValid;                                    // +0x16b4
};

// Layout of zlib 1.0.4 inftrees.h inflate_huft (0x08 bytes).
struct ZlibInflateHuft {
    unsigned char exop;                             // +0x00
    unsigned char bits;                             // +0x01
    unsigned short pad;                             // +0x02
    union {
        unsigned int base;
        ZlibInflateHuft *next;
    } value;                                        // +0x04
};

// Layout of zlib 1.0.4 infcodes.c inflate_codes_state (0x1c bytes).
struct ZlibInflateCodesState {
    int mode;                                       // +0x00
    unsigned int length;                            // +0x04
    union {
        struct {
            ZlibInflateHuft *tree;
            unsigned int need;
        } code;
        unsigned int literal;
        struct {
            unsigned int extra;
            unsigned int distance;
        } copy;
    } sub;                                          // +0x08
    unsigned char lengthBits;                       // +0x10
    unsigned char distanceBits;                     // +0x11
    ZlibInflateHuft *lengthTree;                    // +0x14
    ZlibInflateHuft *distanceTree;                  // +0x18
};

// Layout of zlib 1.0.4 infblock.c inflate_blocks_state (0x3c bytes).
struct ZlibInflateBlocksState {
    int mode;                                       // +0x00
    union {
        unsigned int left;
        struct {
            unsigned int table;
            unsigned int index;
            unsigned int *blens;
            unsigned int bb;
            ZlibInflateHuft *tb;
        } trees;
        struct {
            ZlibInflateHuft *tl;
            ZlibInflateHuft *td;
            ZlibInflateCodesState *codes;
        } decode;
    } sub;                                          // +0x04
    unsigned int last;                              // +0x18
    unsigned int bitCount;                          // +0x1c
    unsigned long bitBuffer;                        // +0x20
    unsigned char *window;                          // +0x24
    unsigned char *windowEnd;                       // +0x28
    unsigned char *read;                            // +0x2c
    unsigned char *write;                           // +0x30
    ZlibCheckFn checkFn;                            // +0x34
    unsigned long check;                            // +0x38
};

// Layout of zlib 1.0.4 inflate.c internal_state (0x18 bytes).
struct ZlibInflateState {
    int mode;                                       // +0x00
    union {
        unsigned int method;
        struct {
            unsigned long was;
            unsigned long need;
        } check;
        unsigned int marker;
    } sub;                                          // +0x04
    int nowrap;                                     // +0x0c
    unsigned int wbits;                             // +0x10
    ZlibInflateBlocksState *blocks;                 // +0x14
};

#ifdef __cplusplus
extern "C" {
#endif

// Retail zlib 1.0.4 .text functions (GOG 2.1.0.46 DKREIGN.EXE)
void __cdecl free(void *address);                                                        // RVA 0xd8b16 (MSVCRT import thunk)
int __cdecl zlib_deflateCopy(ZlibStream *dest, ZlibStream *source);                      // RVA 0x196df9
int __cdecl zlib_deflate_stored(ZlibDeflateState *state, int flush);                     // RVA 0x196f47
void __cdecl zlib_fill_window(ZlibDeflateState *state);                                  // RVA 0x19713d
void __cdecl zlib_flush_pending(ZlibStream *stream);                                     // RVA 0x196c23
void __cdecl zlib_tr_flush_block(ZlibDeflateState *state, char *buf,
    unsigned long storedLen, int eof);                                                   // RVA 0x1998ac
int __cdecl Zlib_InflateReset(ZlibStream *stream);                                       // RVA 0x198020
int __cdecl Zlib_InflateEnd(ZlibStream *stream);                                         // RVA 0x1980bd
int __cdecl Zlib_InflateInit2(ZlibStream *stream, int windowBits,
    const char *version, int streamSize);                                                // RVA 0x19814b
int __cdecl Zlib_Inflate(ZlibStream *stream, int flush);                                 // RVA 0x198310
int __cdecl zlib_inflateSetDictionary(ZlibStream *stream,
    const unsigned char *dictionary, unsigned int dictLength);                           // RVA 0x19892b
int __cdecl zlib_inflateSync(ZlibStream *stream);                                        // RVA 0x198a04
void *__cdecl Zlib_DefaultAlloc(void *opaque, unsigned int items, unsigned int size);    // RVA 0x198b95
void __cdecl Zlib_DefaultFree(void *opaque, void *address);                              // RVA 0x198bc8
unsigned long __cdecl zlib_adler32(unsigned long adler,
    const unsigned char *buf, unsigned int len);                                         // RVA 0x198bf0
void __cdecl zlib_gen_codes(ZlibCtData *tree, int maxCode, unsigned short *blCount);     // RVA 0x19920e
unsigned int __cdecl zlib_bi_reverse(unsigned int code, int len);                        // RVA 0x19bf1a
void __cdecl Zlib_InflateBlocksReset(ZlibInflateBlocksState *blocks,
    ZlibStream *stream, unsigned long *check);                                           // RVA 0x19c190
ZlibInflateBlocksState *__cdecl Zlib_InflateBlocksNew(ZlibStream *stream,
    ZlibCheckFn checkFn, unsigned int windowSize);                                       // RVA 0x19c28a
int __cdecl Zlib_InflateBlocks(ZlibInflateBlocksState *blocks,
    ZlibStream *stream, int status);                                                     // RVA 0x19c345
void __cdecl Zlib_InflateSetDictionary(ZlibInflateBlocksState *blocks,
    const unsigned char *dict, unsigned int length);                                     // RVA 0x19d6c4
ZlibInflateCodesState *__cdecl Zlib_InflateCodesNew(unsigned int bl, unsigned int bd,
    ZlibInflateHuft *tl, ZlibInflateHuft *td, ZlibStream *stream);                       // RVA 0x19e380

// Retail zlib 1.0.4 .data strings & tables (GOG 2.1.0.46 DKREIGN.EXE)
extern const char g_zlibInflateVersionString[];           // RVA 0x211dc0 ("1.0.4")
extern const char g_zlibUnknownCompressionMethodMsg[];    // RVA 0x211dc8 ("unknown compression method")
extern const char g_zlibInvalidWindowSizeMsg[];           // RVA 0x211de4 ("invalid window size")
extern const char g_zlibIncorrectHeaderCheckMsg[];        // RVA 0x211df8 ("incorrect header check")
extern const char g_zlibNeedDictionaryMsg[];              // RVA 0x211e10 ("need dictionary")
extern const char g_zlibIncorrectDataCheckMsg[];          // RVA 0x211e20 ("incorrect data check")
extern const char * const zlib_errmsg[10];                // RVA 0x211e38
extern const ZlibDeflateConfig zlib_configuration_table[10]; // RVA 0x211d40

#ifdef __cplusplus
}
#endif

#endif // DR_ZLIB_INTERNAL_H
