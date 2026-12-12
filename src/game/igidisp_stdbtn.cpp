// LP64 override for src/igidisp_stdbtn.cpp (provisional_sub_2c5f0).
// Uses canonical Zone layout from igizone.h (144-byte stride on LP64).
#include "graph_blit.h"
#include "igizone.h"

struct ProvisionalStdBtnStyle {
    unsigned char width;
    unsigned char height;
    unsigned short srcX;
    unsigned char textLeft;
    unsigned char textTop;
    unsigned char textRight;
    unsigned char pad07;
};

extern "C" {
extern ProvisionalStdBtnStyle selectorTable[];
extern GraphBitmap proposed_skin;
extern int g_igiActiveZone;
extern int g_igiMouseButtons;
extern unsigned char g_paletteRemaps[];

extern const char proposed_range2753[];
extern const char proposed_file2753[];
extern const char proposed_type2754[];
extern const char proposed_file2754[];
extern const char proposed_size2765[];
extern const char proposed_file2765[];
extern const char proposed_range626[];
extern const char proposed_file626[];
extern const char proposed_type627[];
extern const char proposed_file627[];

void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Font_MeasureText(const unsigned char *text, int index);
void __fastcall provisional_sub_5a900(int x, int y, const unsigned char *text, int limit,
    int index, const unsigned char *remap, const GraphClipRect *clip, GraphBitmap *dest);
}

static inline int getStdBtnDisplayState(int zd) {
    if (!(zd >= 0 && zd < 98))
        Game_Assert(626, proposed_file626, proposed_range626);
    if (!(zones[zd].type == 0))
        Game_Assert(627, proposed_file627, proposed_type627);
    if (!zones[zd].button.active)
        return 3;
    if (zones[zd].button.state == 1)
        return 2;
    if (zd == g_igiActiveZone)
        return (g_igiMouseButtons & 1) ? 2 : 1;
    return 0;
}

extern "C" void __fastcall provisional_sub_2c5f0(int zd) {
    if (!(zd >= 0 && zd < 98))
        Game_Assert(2753, proposed_file2753, proposed_range2753);
    if (!(zones[zd].type == 0))
        Game_Assert(2754, proposed_file2754, proposed_type2754);

    if (!zones[zd].flag16)
        return;

    unsigned char type = static_cast<unsigned char>(zones[zd].button.selector);
    if (!(type <= 2))
        Game_Assert(2765, proposed_file2765, proposed_size2765);

    int state = getStdBtnDisplayState(zd);

    Graph_BlitBitmap(
        Graph_GetDrawBitmap(),
        0,
        0,
        zones[zd].lx,
        zones[zd].ly,
        &proposed_skin,
        selectorTable[type].srcX + selectorTable[type].width * state,
        0,
        selectorTable[type].width,
        selectorTable[type].height);

    unsigned short offset = (unsigned short)(state == 2);
    unsigned short boxWidth = (unsigned short)(selectorTable[type].textRight - selectorTable[type].textLeft);
    unsigned short textWidth = (unsigned short)Font_MeasureText((const unsigned char *)zones[zd].button.name, 0);
    unsigned short textX = (unsigned short)(zones[zd].lx + selectorTable[type].textLeft + offset);
    unsigned short textY = (unsigned short)(zones[zd].ly + selectorTable[type].textTop + offset);

    if (boxWidth >= textWidth) {
        textX = (unsigned short)(textX + ((int)boxWidth - (int)textWidth) / 2);
    } else {
        textX = (unsigned short)(textX + ((int)boxWidth - (int)textWidth) / 2);
        boxWidth = textWidth;
    }

    provisional_sub_5a900(
        textX,
        textY,
        (const unsigned char *)zones[zd].button.name,
        boxWidth,
        1,
        &g_paletteRemaps[(state == 3 ? 5 : 0) * 256],
        0,
        0);

    zones[zd].flag16 = 0;
}
