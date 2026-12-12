// Clean-room recovery of UiBitmapPanel::DrawRegion
// Retail GOG 2.1.0.46 DKREIGN.EXE RVA 0x1aedd0, size 86 bytes (queue provisional_sub_1aedd0).
// External symbols:
//   _menuBoundsTable -> RVA 0x1b2780 (existing binding)
//   ?Draw@UiBitmap@@QAEXHHPBUUiRect@@@Z -> RVA 0x1a7250 (existing claim)

extern "C" {
extern const char rectMethods[];
}

struct UiRect {
    const char *vtable;
    int x;
    int y;
    int width;
    int height;

    UiRect() : vtable(rectMethods) {}
};

struct UiPoint {
    const void *vtable;
    int x;
    int y;
};

struct UiBitmap {
    void Draw(int x, int y, const UiRect *clipRect);
};

class UiBitmapPanel {
public:
    void DrawRegion(const UiPoint *topLeft, const UiPoint *bottomRight);

private:
    int reserved00[5];
    int drawX;      // +0x14
    int drawY;      // +0x18
    int reserved1c[34];
    UiBitmap bitmap; // +0xa4
};

void UiBitmapPanel::DrawRegion(const UiPoint *topLeft, const UiPoint *bottomRight) {
    UiRect clipRect;
    clipRect.x = topLeft->x;
    clipRect.y = topLeft->y;
    clipRect.width = bottomRight->x - topLeft->x;
    clipRect.height = bottomRight->y - topLeft->y;
    bitmap.Draw(drawX, drawY, &clipRect);
}
