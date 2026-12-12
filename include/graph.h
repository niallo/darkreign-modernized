#pragma once

struct GraphRgb {
    unsigned char red;
    unsigned char green;
    unsigned char blue;
};

struct GraphBitmap {
    unsigned char *pixels;
    int externalPixels;
    int width;
    int height;
};

extern "C" {
unsigned __fastcall Graph_Initialize();
void __fastcall Graph_Shutdown();
unsigned __fastcall Graph_InitBitmap(GraphBitmap *bitmap, int width, int height, unsigned char *pixels);
void __fastcall Graph_FreeBitmap(GraphBitmap *bitmap);
unsigned __fastcall Graph_ReadPcxSize(const char *path, int *width, int *height);
unsigned __fastcall Graph_ReadPcxPixels(const char *path, GraphBitmap *bitmap);
}
