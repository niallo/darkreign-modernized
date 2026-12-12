#pragma once
#include <stdint.h>
#include <stdio.h>
// Shared PMFILE view established by the existing Packman owner and read-file operands.
struct PackmanFile {
    unsigned flags;
    FILE *stream;
    int archive;
    unsigned position;
    int64_t offset;
    unsigned size;
    unsigned atEnd;
};

enum {
    PM_FILE_PACKED = 1,
    PM_FILE_LOOSE = 2
};

