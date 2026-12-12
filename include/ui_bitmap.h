#ifndef DR_UI_BITMAP_H
#define DR_UI_BITMAP_H

// Shared UI bitmap subobject (0x30 bytes) whose destructor lives at
// GOG 2.1.0.46 DKREIGN.EXE RVA 0xdce00 (??1UiBitmap@@QAE@XZ).
struct UiBitmap {
    unsigned char data[0x30];

    UiBitmap operator=(const UiBitmap &other); // RVA 0xe5d40; hidden by-value result
    ~UiBitmap(); // RVA 0xdce00 (??1UiBitmap@@QAE@XZ)
};

#endif // DR_UI_BITMAP_H
