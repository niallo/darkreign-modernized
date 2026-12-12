#pragma once

struct AllocationTotals {
    unsigned opaque;
    int currentCount;
    unsigned currentBytes;
    int firstCount;
    unsigned firstBytes;
    int secondCount;
    unsigned secondBytes;
};

struct AllocationTreeNode {
    const char *name;
    AllocationTotals *totals;
    AllocationTreeNode *left;
    AllocationTreeNode *right;
};
