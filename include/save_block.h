#pragma once
struct SaveBlock {
    void *data;
    unsigned char unknown04[4];
    union {
        unsigned metaWord;
        struct {
            unsigned size : 20;
            unsigned tag : 8;
            unsigned mode : 2;
            unsigned unknownFlags : 2;
        };
    };
    SaveBlock *next;
    unsigned char unknown10[0x1c - 0x10];
};
