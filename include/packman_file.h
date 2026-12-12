#pragma once
#include <stdio.h>
// Shared PMFILE view established by the existing Packman owner and read-file operands.
struct PackmanFile {
    unsigned flags;
    FILE *stream;
    int archive;
    unsigned position;
    long offset;
    unsigned size;
    unsigned atEnd;
};

enum {
    PM_FILE_PACKED = 1,
    PM_FILE_LOOSE = 2
};

