// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE [0x1aba90, 0x1abc07) (375 bytes).
// Decoded image SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90.
// Source unit provenance: D:\Dev\Projects\DarkReign\IfTactics\TiDesktop.cpp
// (strings at 0x213040 and 0x213084 in the same translation unit [0x1aba90, 0x1aca90)).
// Direct callers: 0xdc901 ("MapEdit", callback 0x5046f0, bg, "mapedit\\") and
// 0x11fa3c ("MultiMenuBase", 0, bg, "multmenu\\").

struct UiBitmapCache;

extern "C" {
extern const char rectMethods[];       // 0x1b2780 (_menuBoundsTable, existing binding)
extern const void *g_uiBitmapVtable[];     // 0x1b2788 (unbound .rdata vtable)
extern const void *g_tiDesktopVtable[];    // 0x1b37b8 (unbound .rdata vtable)
extern unsigned char g_paletteRemaps[];    // 0x36a000 (_g_paletteRemaps, existing binding)
extern const char *g_uiResourceDir;        // 0x212bb4 (unbound .data)
extern UiBitmapCache *g_uiBitmapCache;     // 0x212bc4 (unbound .data)
}

struct TiWindow {
    const void **vtable;                   // +0x00
    unsigned char baseStorage[0x148];      // +0x04..+0x14b

    TiWindow(const char *name, void *callback); // 0x1afce0 (unbound)
    ~TiWindow();                                // 0x1ac640 (unbound)
};

struct UiBitmapList {
    void *head;                            // +0x00
    void *tail;                            // +0x04
    int count;                             // +0x08

    UiBitmapList() {
        count = 0;
        head = 0;
        tail = 0;
    }

    ~UiBitmapList();                       // 0x1a75d0 (unbound)
};

struct UiBitmapCache : public UiBitmapList {
    const char *resourceDir;               // +0x0c

    UiBitmapCache() : UiBitmapList() {}
    ~UiBitmapCache();                      // 0x1a6c50 (unbound)
};

struct UiBounds {
    const char *vtable;                    // +0x00
    int x;                                 // +0x04
    int y;                                 // +0x08
    int width;                             // +0x0c
    int height;                            // +0x10

    UiBounds() : vtable(rectMethods) {}
};

struct EditorString {
    char *text;                            // +0x00
    int length;                            // +0x04
    int capacity;                          // +0x08

    EditorString()
        : text(0),
          length(0),
          capacity(0) {}

    ~EditorString();                       // 0x1a0820 (??1EditorString@@QAE@XZ, existing binding)
};

struct UiPanelLink {
    unsigned char *paletteRemap;           // +0x00
    int remapState;                        // +0x04

    UiPanelLink() {
        remapState = 0;
        paletteRemap = g_paletteRemaps;
    }
};

struct UiBitmap : public UiBounds {
    EditorString name;                     // +0x14..+0x1f
    void *surface;                         // +0x20
    unsigned int flag0 : 1;                // +0x24 bit 0
    unsigned int flag1 : 1;                // +0x24 bit 1
    UiPanelLink paletteLink;               // +0x28..+0x2f

    UiBitmap()
        : UiBounds(),
          name(),
          paletteLink() {
        vtable = reinterpret_cast<const char *>(g_uiBitmapVtable);
        x = 0;
        y = 0;
        width = 0;
        height = 0;
        surface = 0;
        flag1 = 0;
        flag0 = 0;
    }

    ~UiBitmap();                           // 0xdce00 (unbound)
    UiBitmap operator=(const UiBitmap &other); // 0xe5d40 (unbound)
};

struct TiDesktop : public TiWindow {
    UiBitmapCache bitmapCache;             // +0x14c..+0x15b
    UiBitmap backgroundBitmap;             // +0x15c..+0x18b
    void *palette;                         // +0x18c
    const char *resourceDir;               // +0x190
    void *tooltipState;                    // +0x194 (provisional role)
    void *activeOverlay;                   // +0x198 (provisional role)
    void *focusControl;                    // +0x19c (provisional role)

    TiDesktop(const char *name, void *callback, const UiBitmap &background, const char *resDir);
};

TiDesktop::TiDesktop(const char *name, void *callback, const UiBitmap &background, const char *resDir)
    : TiWindow(name, callback),
      bitmapCache(),
      backgroundBitmap() {
    vtable = g_tiDesktopVtable;
    resourceDir = resDir;
    g_uiBitmapCache = &bitmapCache;
    bitmapCache.resourceDir = resourceDir;
    g_uiResourceDir = resourceDir;
    tooltipState = 0;
    activeOverlay = 0;
    backgroundBitmap = background;
    palette = 0;
    focusControl = 0;
}
