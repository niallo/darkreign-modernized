// GOG 2.1.0.46 DKREIGN.EXE decoded [0x19d710, 0x19d78f) (127 bytes).
// Provisional symbol: sub_19d710 (zlib 1.0.4 inftrees.c inflate_trees_bits).
// Builds the 19-symbol dynamic bit-lengths Huffman decoding table via
// huft_build, setting z->msg on oversubscribed (Z_DATA_ERROR) or incomplete
// (Z_BUF_ERROR -> free table, convert to Z_DATA_ERROR) trees.
//
// Caller: RVA 0x19cd5c (inflate_blocks dynamic tree header state).
// Direct callees (unbound):
//   - Zlib_HuftBuild         at RVA 0x19d78f (zlib 1.0.4 huft_build)
//   - Zlib_InflateTreesFree  at RVA 0x19e2ee (zlib 1.0.4 inflate_trees_free)
// Referenced .data strings (unbound):
//   - g_zlibOversubscribedBitLengthsTreeMsg at RVA 0x212374
//   - g_zlibIncompleteBitLengthsTreeMsg     at RVA 0x21239c

#include "retail_strings.h"

enum {
    ZLIB_DATA_ERROR = -3,
    ZLIB_BUF_ERROR = -5,
    ZLIB_BIT_LENGTH_CODES = 19
};

struct ZlibInflateHuft;

// Partial layout of zlib 1.0.4 z_stream (msg at +0x18 directly observed in
// [0x19d710, 0x19d78f); zfree at +0x24 and opaque at +0x28 observed in callee
// Zlib_InflateTreesFree at 0x19e2ee).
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
};

extern "C" {
    // RVA 0x19d78f: zlib 1.0.4 huft_build (__cdecl, 8 args)
    int __cdecl Zlib_HuftBuild(
        unsigned int *codeLengths,
        unsigned int numCodes,
        unsigned int numSimple,
        const unsigned int *baseValues,
        const unsigned int *extraBits,
        ZlibInflateHuft **tableOut,
        unsigned int *maxLookupBits,
        ZlibStream *stream);

    // RVA 0x19e2ee: zlib 1.0.4 inflate_trees_free (__cdecl, 2 args)
    int __cdecl Zlib_InflateTreesFree(
        ZlibInflateHuft *table,
        ZlibStream *stream);

    // RVA 0x212374: .data NUL-terminated error message string
    extern const char g_zlibOversubscribedBitLengthsTreeMsg[];

    // RVA 0x21239c: .data NUL-terminated error message string
    extern const char g_zlibIncompleteBitLengthsTreeMsg[];
}

extern "C" int __cdecl Zlib_InflateTreesBits(
    unsigned int *codeLengths,
    unsigned int *bitsDepth,
    ZlibInflateHuft **bitsTable,
    ZlibStream *stream) {
    int status = Zlib_HuftBuild(
        codeLengths,
        ZLIB_BIT_LENGTH_CODES,
        ZLIB_BIT_LENGTH_CODES,
        0,
        0,
        bitsTable,
        bitsDepth,
        stream);

    if (status == ZLIB_DATA_ERROR) {
        stream->msg = DR_STR(
            g_zlibOversubscribedBitLengthsTreeMsg,
            "oversubscribed dynamic bit lengths tree");
    } else if (status == ZLIB_BUF_ERROR) {
        Zlib_InflateTreesFree(*bitsTable, stream);
        stream->msg = DR_STR(
            g_zlibIncompleteBitLengthsTreeMsg,
            "incomplete dynamic bit lengths tree");
        status = ZLIB_DATA_ERROR;
    }

    return status;
}
