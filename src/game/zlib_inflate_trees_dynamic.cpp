// GOG 2.1.0.46 DKREIGN.EXE decoded [0x19df8a, 0x19e0c0) (310 bytes).
// Provisional symbol: sub_19df8a (zlib 1.0.4 inftrees.c inflate_trees_dynamic).
// Builds dynamic literal/length and distance Huffman decoding trees via
// huft_build, setting z->msg and freeing partially constructed trees via
// inflate_trees_free on Z_DATA_ERROR (-3) or Z_BUF_ERROR (-5).
// Note: zlib 1.0.4 uses the literal/length error message strings for both the
// literal/length and distance tree error paths (4 distinct unpooled .data
// strings in retail).

#include "retail_strings.h"

enum {
    ZLIB_OK = 0,
    ZLIB_DATA_ERROR = -3,
    ZLIB_BUF_ERROR = -5
};

struct ZlibInflateHuft;

// Partial layout view of zlib z_stream (z_streamp); offset +0x18 (msg) is
// directly observed in retail [0x19df8a, 0x19e0c0).
struct ZlibStream {
    unsigned char headerFields[0x18];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_24_0[24];
#endif
    const char *msg;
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

    // RVA 0x19e2ee (zlib 1.0.4 inftrees.c inflate_trees_free, __cdecl)
    int __cdecl Zlib_InflateTreesFree(
        ZlibInflateHuft *tree,
        ZlibStream *stream);

    // Retail .data lookup tables from zlib 1.0.4 inftrees.c
    extern const unsigned int g_zlibCopyLengths[31];           // RVA 0x212180 (cplens)
    extern const unsigned int g_zlibCopyLengthExtraBits[31];   // RVA 0x212200 (cplext)
    extern const unsigned int g_zlibCopyDistances[30];         // RVA 0x212280 (cpdist)
    extern const unsigned int g_zlibCopyDistanceExtraBits[30]; // RVA 0x2122f8 (cpdext)

    // Retail .data error message strings (unpooled in retail /Od build)
    extern char g_zlibOversubscribedLitLenTreeMsg[];           // RVA 0x2123c0
    extern char g_zlibIncompleteLitLenTreeMsg[];               // RVA 0x2123e4
    extern char g_zlibOversubscribedDistTreeMsg[];             // RVA 0x212404
    extern char g_zlibIncompleteDistTreeMsg[];                 // RVA 0x212428
}

extern "C" int __cdecl Zlib_InflateTreesDynamic(
    unsigned int litLenCount,
    unsigned int distCount,
    unsigned int *codeLengths,
    unsigned int *litLenBits,
    unsigned int *distBits,
    ZlibInflateHuft **litLenTree,
    ZlibInflateHuft **distTree,
    ZlibStream *stream) {
    int status;

    // Build literal/length tree
    status = Zlib_HuftBuild(
        codeLengths,
        litLenCount,
        257,
        g_zlibCopyLengths,
        g_zlibCopyLengthExtraBits,
        litLenTree,
        litLenBits,
        stream);
    if (status != ZLIB_OK) {
        if (status == ZLIB_DATA_ERROR) {
            stream->msg = DR_STR(
                g_zlibOversubscribedLitLenTreeMsg,
                "oversubscribed literal/length tree");
        } else if (status == ZLIB_BUF_ERROR) {
            Zlib_InflateTreesFree(*litLenTree, stream);
            stream->msg = DR_STR(
                g_zlibIncompleteLitLenTreeMsg,
                "incomplete literal/length tree");
            status = ZLIB_DATA_ERROR;
        }
        return status;
    }

    // Build distance tree
    status = Zlib_HuftBuild(
        codeLengths + litLenCount,
        distCount,
        0,
        g_zlibCopyDistances,
        g_zlibCopyDistanceExtraBits,
        distTree,
        distBits,
        stream);
    if (status != ZLIB_OK) {
        if (status == ZLIB_DATA_ERROR) {
            stream->msg = DR_STR(
                g_zlibOversubscribedDistTreeMsg,
                "oversubscribed literal/length tree");
        } else if (status == ZLIB_BUF_ERROR) {
            Zlib_InflateTreesFree(*distTree, stream);
            stream->msg = DR_STR(
                g_zlibIncompleteDistTreeMsg,
                "incomplete literal/length tree");
            status = ZLIB_DATA_ERROR;
        }
        Zlib_InflateTreesFree(*litLenTree, stream);
        return status;
    }

    return ZLIB_OK;
}
