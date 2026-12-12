// GOG 2.1.0.46 DKREIGN.EXE decoded [0x19d78f, 0x19df8a) (2043 bytes).
// Retail symbol: Zlib_HuftBuild (zlib 1.0.4 inftrees.c huft_build, __cdecl).
// Given a list of code lengths and a maximum table size, builds a linked set
// of Huffman decoding tables for inflate.
//
// Callers:
//   - Zlib_InflateTreesBits    at RVA 0x19d731 (src/zlib_inflate_trees_bits.cpp)
//   - Zlib_InflateTreesDynamic at RVA 0x19dfb6, 0x19e03f (src/zlib_inflate_trees_dynamic.cpp)
//   - RVA 0x19e207, 0x19e277   (inflate_trees_fixed)
// Direct callee:
//   - Zlib_InflateTreesFree    at RVA 0x19e2ee (bound as _Zlib_InflateTreesFree)

enum {
    ZLIB_OK = 0,
    ZLIB_DATA_ERROR = -3,
    ZLIB_MEM_ERROR = -4,
    ZLIB_BUF_ERROR = -5,
    ZLIB_BMAX = 15,
    ZLIB_N_MAX = 288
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

// Partial layout of zlib 1.0.4 z_stream (zalloc at +0x20 and opaque at +0x28
// directly observed in [0x19d78f, 0x19df8a)).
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
    // RVA 0x19e2ee: zlib 1.0.4 inflate_trees_free (__cdecl, 2 args)
    int __cdecl Zlib_InflateTreesFree(
        ZlibInflateHuft *table,
        ZlibStream *stream);
}

extern "C" int __cdecl Zlib_HuftBuild(
    unsigned int *codeLengths,
    unsigned int numCodes,
    unsigned int numSimple,
    const unsigned int *baseValues,
    const unsigned int *extraBits,
    ZlibInflateHuft **tableOut,
    unsigned int *maxLookupBits,
    ZlibStream *stream) {
    unsigned int countForLength;        // a: counter for codes of length k
    unsigned int bitCounts[ZLIB_BMAX + 1]; // c: bit length count table
    unsigned int repeatStride;          // f: i repeats in table every f entries
    int maxCodeLength;                  // g: maximum code length
    int tableLevel;                     // h: table level
    unsigned int codeIndex;             // i: counter, current code
    unsigned int stepIndex;             // j: counter
    int currentBits;                    // k: number of bits in current code
    int bitsPerTable;                   // l: bits per table (*maxLookupBits)
    unsigned int *lengthPtr;            // p: pointer into bitCounts[], codeLengths[], or sortedValues[]
    ZlibInflateHuft *currentTable;      // q: points to current table
    ZlibInflateHuft entry;              // r: table entry for structure assignment
    ZlibInflateHuft *tableStack[ZLIB_BMAX]; // u: table stack
    unsigned int sortedValues[ZLIB_N_MAX];  // v: values in order of bit length
    int bitsBeforeTable;                // w: bits before this table == (l * h)
    unsigned int codeOffsets[ZLIB_BMAX + 1]; // x: bit offsets, then code stack
    unsigned int *offsetPtr;            // xp: pointer into codeOffsets or bitCounts
    int dummyCount;                     // y: number of dummy codes added
    unsigned int tableSize;             // z: number of entries in current table

    // Generate counts for each bit length.
    lengthPtr = bitCounts;
    for (codeIndex = 0; codeIndex <= ZLIB_BMAX; codeIndex++) {
        *lengthPtr++ = 0;
    }

    lengthPtr = codeLengths;
    codeIndex = numCodes;
    do {
        bitCounts[*lengthPtr++]++;
    } while (--codeIndex);

    // Null input: all zero length codes.
    if (bitCounts[0] == numCodes) {
        *tableOut = (ZlibInflateHuft *)0;
        *maxLookupBits = 0;
        return ZLIB_OK;
    }

    // Find minimum and maximum length, bound *maxLookupBits by those.
    bitsPerTable = (int)*maxLookupBits;
    for (stepIndex = 1; stepIndex <= ZLIB_BMAX; stepIndex++) {
        if (bitCounts[stepIndex]) {
            break;
        }
    }
    currentBits = (int)stepIndex;
    if ((unsigned int)bitsPerTable < stepIndex) {
        bitsPerTable = (int)stepIndex;
    }
    for (codeIndex = ZLIB_BMAX; codeIndex; codeIndex--) {
        if (bitCounts[codeIndex]) {
            break;
        }
    }
    maxCodeLength = (int)codeIndex;
    if ((unsigned int)bitsPerTable > codeIndex) {
        bitsPerTable = (int)codeIndex;
    }
    *maxLookupBits = (unsigned int)bitsPerTable;

    // Adjust last length count to fill out codes, if needed.
    for (dummyCount = 1 << stepIndex; stepIndex < codeIndex; stepIndex++, dummyCount <<= 1) {
        if ((dummyCount -= (int)bitCounts[stepIndex]) < 0) {
            return ZLIB_DATA_ERROR;
        }
    }
    if ((dummyCount -= (int)bitCounts[codeIndex]) < 0) {
        return ZLIB_DATA_ERROR;
    }
    bitCounts[codeIndex] += (unsigned int)dummyCount;

    // Generate starting offsets into the value table for each length.
    codeOffsets[1] = stepIndex = 0;
    lengthPtr = bitCounts + 1;
    offsetPtr = codeOffsets + 2;
    while (--codeIndex) {
        *offsetPtr++ = (stepIndex += *lengthPtr++);
    }

    // Make a table of values in order of bit lengths.
    lengthPtr = codeLengths;
    codeIndex = 0;
    do {
        if ((stepIndex = *lengthPtr++) != 0) {
            sortedValues[codeOffsets[stepIndex]++] = codeIndex;
        }
    } while (++codeIndex < numCodes);

    // Generate the Huffman codes and for each, make the table entries.
    codeOffsets[0] = codeIndex = 0;
    lengthPtr = sortedValues;
    tableLevel = -1;
    bitsBeforeTable = -bitsPerTable;
    tableStack[0] = (ZlibInflateHuft *)0;
    currentTable = (ZlibInflateHuft *)0;
    tableSize = 0;

    // Go through the bit lengths (currentBits already is bits in shortest code).
    for (; currentBits <= maxCodeLength; currentBits++) {
        countForLength = bitCounts[currentBits];
        while (countForLength--) {
            // Make tables up to required level.
            while (currentBits > bitsBeforeTable + bitsPerTable) {
                tableLevel++;
                bitsBeforeTable += bitsPerTable;

                // Compute minimum size table less than or equal to bitsPerTable bits.
                tableSize = (unsigned int)(maxCodeLength - bitsBeforeTable);
                tableSize = tableSize > (unsigned int)bitsPerTable
                    ? (unsigned int)bitsPerTable
                    : tableSize;
                stepIndex = (unsigned int)(currentBits - bitsBeforeTable);
                if ((repeatStride = 1u << stepIndex) > countForLength + 1) {
                    // Too few codes for (currentBits - bitsBeforeTable)-bit table.
                    repeatStride -= countForLength + 1;
                    offsetPtr = bitCounts + currentBits;
                    if (stepIndex < tableSize) {
                        while (++stepIndex < tableSize) {
                            if ((repeatStride <<= 1) <= *++offsetPtr) {
                                break;
                            }
                            repeatStride -= *offsetPtr;
                        }
                    }
                }
                tableSize = 1u << stepIndex;

                // Allocate and link in new table.
                currentTable = (ZlibInflateHuft *)stream->zalloc(
                    stream->opaque,
                    tableSize + 1,
                    sizeof(ZlibInflateHuft));
                if (currentTable == (ZlibInflateHuft *)0) {
                    if (tableLevel) {
                        Zlib_InflateTreesFree(tableStack[0], stream);
                    }
                    return ZLIB_MEM_ERROR;
                }
                *tableOut = currentTable + 1;
                *(tableOut = &(currentTable->more.next)) = (ZlibInflateHuft *)0;
                tableStack[tableLevel] = ++currentTable;

                // Connect to last table, if there is one.
                if (tableLevel) {
                    codeOffsets[tableLevel] = codeIndex;
                    entry.word.what.bits = (unsigned char)bitsPerTable;
                    entry.word.what.exop = (unsigned char)stepIndex;
                    entry.more.next = currentTable;
                    stepIndex = codeIndex >> (bitsBeforeTable - bitsPerTable);
                    tableStack[tableLevel - 1][stepIndex] = entry;
                }
            }

            // Set up table entry.
            entry.word.what.bits = (unsigned char)(currentBits - bitsBeforeTable);
            if (lengthPtr >= sortedValues + numCodes) {
                entry.word.what.exop = 128 + 64; // out of values: invalid code
            } else if (*lengthPtr < numSimple) {
                entry.word.what.exop = (unsigned char)(*lengthPtr < 256 ? 0 : 32 + 64);
                entry.more.base = *lengthPtr++;
            } else {
                entry.word.what.exop = (unsigned char)(extraBits[*lengthPtr - numSimple] + 16 + 64);
                entry.more.base = baseValues[*lengthPtr++ - numSimple];
            }

            // Fill code-like entries with entry.
            repeatStride = 1u << (currentBits - bitsBeforeTable);
            for (stepIndex = codeIndex >> bitsBeforeTable; stepIndex < tableSize; stepIndex += repeatStride) {
                currentTable[stepIndex] = entry;
            }

            // Backwards increment the currentBits-bit code codeIndex.
            for (stepIndex = 1u << (currentBits - 1); codeIndex & stepIndex; stepIndex >>= 1) {
                codeIndex ^= stepIndex;
            }
            codeIndex ^= stepIndex;

            // Backup over finished tables.
            while ((codeIndex & ((1u << bitsBeforeTable) - 1)) != codeOffsets[tableLevel]) {
                tableLevel--;
                bitsBeforeTable -= bitsPerTable;
            }
        }
    }

    // Return ZLIB_BUF_ERROR if we were given an incomplete table.
    return (dummyCount != 0 && maxCodeLength != 1) ? ZLIB_BUF_ERROR : ZLIB_OK;
}
