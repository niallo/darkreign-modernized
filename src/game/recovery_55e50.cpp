// Retail RVA: 0x55e50 (110 B, [0x55e50, 0x55ebe))
// Profile: vc42-squad
// Binding: @Blip_DrawMinimapMarkers@24

struct BlipStyle {
    int mode;
    int colorIndex;
};

struct BlipRecord {
    BlipStyle *style;
    int pad04;
    float radius;
    int x;
    int y;
    int pad14;
    int pad18;
    BlipRecord *next;
};

extern "C" {
extern BlipRecord *blipRecordCreateHead;
extern unsigned char g_paletteRgb555[];

void __fastcall Graph_DrawCircle(
    void *surface,
    void *clipRect,
    int filled,
    int centerX,
    int centerY,
    int radius,
    int color);

void __fastcall Blip_DrawMinimapMarkers(
    void *surface,
    void *clipRect,
    int dstX,
    int dstY,
    int viewX,
    int viewY) {
    for (BlipRecord *rec = blipRecordCreateHead; rec != 0; rec = rec->next) {
        if (rec->style->mode == 0) {
            Graph_DrawCircle(
                surface,
                clipRect,
                0,
                rec->x - viewX + dstX,
                rec->y - viewY + dstY,
                (int)rec->radius,
                (int)g_paletteRgb555[rec->style->colorIndex]);
        }
    }
}
}
