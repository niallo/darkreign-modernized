// Recovered from GOG 2.1.0.46 DKREIGN.EXE [0x58b30, 0x58bd3) (163 bytes).
// Queue symbol: provisional_sub_58b30

extern "C" {
extern unsigned plasmaSeed;
extern unsigned char *plasmaData;
extern unsigned short plasmaMask;
extern short plasmaShift;

void __fastcall Plasma_AdjustMidpoint(short x1, short y1, short x2, short y2, short dstX, short dstY);
}

static inline unsigned char getPixel(int x, int y)
{
    return plasmaData[(y << plasmaShift) + x];
}

static inline void setPixel(int x, int y, unsigned char color)
{
    plasmaData[(y << plasmaShift) + x] = color;
}

extern "C" void __fastcall Plasma_AdjustMidpoint(short x1, short y1, short x2, short y2, short dstX, short dstY)
{
    int avg = (getPixel(x2, y2) + getPixel(x1, y1)) >> 1;
    plasmaSeed = 2273u * plasmaSeed + 31;
    unsigned char color = (unsigned char)(avg + (plasmaSeed & plasmaMask) - (plasmaMask >> 1));
    if (color <= 1) {
        color = 1;
    }
    if (color >= 144) {
        color = 144;
    }
    setPixel(dstX, dstY, color);
}
