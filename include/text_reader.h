#pragma once

typedef struct TextReader {
    char name[0x104];
    unsigned size;
    unsigned char *buffer;
    unsigned char *last;
    int line;
    unsigned char *cursor;
    unsigned char atEnd;
    unsigned char inComment;
} TextReader;
