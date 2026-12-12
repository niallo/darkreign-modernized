// Clean-room reconstruction of @Graph_ClipEndpoints@32 from GOG 2.1.0.46 RVA 0x9d4e0 (622 bytes).
// Clips line segment endpoints (*x1, *y1) - (*x2, *y2) against the half-open rectangle
// [left, right) x [top, bottom). Returns 1 if any portion lies inside, 0 if rejected.

static inline void ClassifyClipPoint(int left, int top, int right, int bottom,
                                     int x, int y, int *horizontal, int *vertical) {
    if (x < left)
        *horizontal = -1;
    else if (x >= right)
        *horizontal = 1;
    else
        *horizontal = 0;

    if (y < top)
        *vertical = -1;
    else if (y >= bottom)
        *vertical = 1;
    else
        *vertical = 0;
}

extern "C" int __fastcall Graph_ClipEndpoints(int *x1, int *y1, int *x2, int *y2,
                                              int left, int top, int right, int bottom) {
    if (right <= left || bottom <= top)
        return 0;

    int x1Code;
    int y1Code;
    int x2Code;
    int y2Code;

    ClassifyClipPoint(left, top, right, bottom, *x1, *y1, &x1Code, &y1Code);
    ClassifyClipPoint(left, top, right, bottom, *x2, *y2, &x2Code, &y2Code);

    if (x1Code * x2Code == 1 || y1Code * y2Code == 1)
        return 0;

    if (x1Code != 0) {
        int clipX = (x1Code == 1) ? (right - 1) : left;
        int newY = *y1 + (int)(((double)(clipX - *x1) / (double)(*x2 - *x1)) * (double)(*y2 - *y1));
        *x1 = clipX;
        *y1 = newY;
        ClassifyClipPoint(left, top, right, bottom, *x1, *y1, &x1Code, &y1Code);
    }

    if (y1Code != 0) {
        int clipY = (y1Code == 1) ? (bottom - 1) : top;
        int newX = *x1 + (int)(((double)(*x2 - *x1) / (double)(*y2 - *y1)) * (double)(clipY - *y1));
        *x1 = newX;
        *y1 = clipY;
    }

    if (x2Code != 0) {
        int clipX = (x2Code == 1) ? (right - 1) : left;
        int newY = *y1 + (int)(((double)(*y2 - *y1) / (double)(*x2 - *x1)) * (double)(clipX - *x1));
        *x2 = clipX;
        *y2 = newY;
        ClassifyClipPoint(left, top, right, bottom, *x2, *y2, &x2Code, &y2Code);
    }

    if (y2Code != 0) {
        int clipY = (y2Code == 1) ? (bottom - 1) : top;
        int newX = *x1 + (int)(((double)(*x2 - *x1) / (double)(*y2 - *y1)) * (double)(clipY - *y1));
        *x2 = newX;
        *y2 = clipY;
    }

    return 1;
}
