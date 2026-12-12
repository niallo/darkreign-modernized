// Recovered from GOG 2.1.0.46 DKREIGN.EXE [0x587d0, 0x58b23) (851 bytes).
// Queue symbol: @Plasma_Subdivide@16

extern "C" {
extern unsigned plasmaSeed;
extern unsigned char *plasmaData;
extern unsigned short plasmaMask;
extern short plasmaShift;

void __fastcall Plasma_Subdivide(short x1, short y1, short x2, short y2);
}

static inline unsigned char getPixel(int x, int y)
{
    return plasmaData[(y << plasmaShift) + x];
}

static inline void setPixel(int x, int y, unsigned char color)
{
    plasmaData[(y << plasmaShift) + x] = color;
}

static inline unsigned char midpointColor(int x, int y, int ax, int ay, int bx, int by)
{
    unsigned char *dst = &plasmaData[(y << plasmaShift) + x];
    unsigned char color = *dst;
    if (!color) {
        int avg = (getPixel(ax, ay) + getPixel(bx, by)) >> 1;
        plasmaSeed = 2273u * plasmaSeed + 31;
        color = (unsigned char)(avg + (plasmaSeed & plasmaMask) - (plasmaMask >> 1));
        if (color <= 1) {
            color = 1;
        }
        if (color >= 144) {
            color = 144;
        }
        *dst = color;
    }
    return color;
}

extern "C" void __fastcall Plasma_Subdivide(short x1, short y1, short x2, short y2)
{
    short mx = (short)((x1 + x2) >> 1);
    short my = (short)((y1 + y2) >> 1);
    if (mx == x1 && my == y1) {
        return;
    }

    short sum = midpointColor(mx, y1, x2, y1, x1, y1);
    sum = (short)(sum + midpointColor(x1, my, x1, y1, x1, y2));
    sum = (short)(sum + midpointColor(mx, y2, x2, y2, x1, y2));
    sum = (short)(sum + midpointColor(x2, my, x2, y1, x2, y2));

    setPixel(mx, my, (unsigned char)(sum >> 2));

    unsigned short savedMask = plasmaMask;
    plasmaMask >>= 1;
    Plasma_Subdivide(x1, y1, mx, my);
    Plasma_Subdivide(mx, y1, x2, my);
    Plasma_Subdivide(mx, my, x2, y2);
    Plasma_Subdivide(x1, my, mx, y2);
    plasmaMask = savedMask;
}
