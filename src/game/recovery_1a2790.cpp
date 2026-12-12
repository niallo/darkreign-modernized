// GOG 2.1.0.46 DKREIGN.EXE [0x1a2790, 0x1a281a) (138 bytes).
// Queue provisional symbol: provisional_sub_1a2790.
// UI scrollbar thumb layout updater: computes thumbSize (+0x58), thumbMinPadding (+0x74),
// and thumbPos (+0x60) from track length (width/height by orientation +0x80) and bound range/page/value pointers.

class UiScrollBar {
public:
    unsigned char pad00[0x1c];
    int width;            // +0x1c
    int height;           // +0x20
    unsigned char pad24[0x24];
    int *valuePtr;        // +0x48
    int *rangePtr;        // +0x4c
    unsigned char pad50[0x04];
    int *pageSizePtr;     // +0x54
    int thumbSize;        // +0x58
    unsigned char pad5c[0x04];
    int thumbPos;         // +0x60
    unsigned char pad64[0x10];
    int thumbMinPadding;  // +0x74
    unsigned char pad78[0x08];
    int orientation;      // +0x80

    void UpdateThumbMetrics();
};

void UiScrollBar::UpdateThumbMetrics() {
    int trackLen = 0;
    switch (this->orientation) {
    case 0:
        trackLen = this->width;
        break;
    case 1:
        trackLen = this->height;
        break;
    }

    if (this->valuePtr != 0 && this->rangePtr != 0) {
        int range = *this->rangePtr;
        int pageSize = *this->pageSizePtr;
        if (pageSize <= range && range != 0) {
            int thumbSize = (trackLen * pageSize) / range;
            this->thumbSize = thumbSize;
            if (thumbSize < 10) {
                this->thumbSize = 10;
                this->thumbMinPadding = 10 - thumbSize;
            } else {
                this->thumbMinPadding = 0;
            }
            this->thumbPos = ((trackLen - this->thumbMinPadding) * (*this->valuePtr)) / (*this->rangePtr);
        } else {
            this->thumbPos = 0;
            this->thumbSize = trackLen;
        }
    }
}
