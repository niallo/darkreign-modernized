#pragma once

struct DebugAllocationRecord {
    unsigned char bytes00[4];
    unsigned field04;
    DebugAllocationRecord *link08;
    DebugAllocationRecord *link0c;
    const char *file10;
    int line14;
    unsigned trace18[15];
    int size54;
    unsigned char bytes58[4];
    unsigned char bytes5c[4];
};
