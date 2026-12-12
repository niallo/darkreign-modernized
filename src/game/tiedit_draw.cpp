#include "graph_draw.h"
#include "game_report.h"
#include "retail_strings.h"

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x1ae860, 698 retail bytes.
// Retained provenance: provisional_sub_1ae860; candidate commit 8172aabe.
// Layouts mirror existing source owners (anetplayeritem_draw.cpp, font.cpp).
// Original class/member names are unproved; TIEdit names describe observed roles.
// Receiver offsets follow the retail reads; unused ranges remain opaque.
// No UI shared header exists at this base; partial source-backed declarations
// are repeated here because this lane cannot change include/.
// vc42-squad pins 32-bit int/pointers, signed division toward zero, and
// unsigned 32-bit blink subtraction. Arithmetic codegen outside this profile
// needs its own review, especially for overflowing signed coordinates.
extern "C" {
extern const void *rectMethods[];
extern const char retail_source_path_00213100[], editJustificationError[];
extern const unsigned char g_uiSharedEditText[];
int __fastcall Font_MeasureText(const unsigned char *, int);
int __fastcall Font_MeasureTextPrefix(const unsigned char *, int, int);
void __fastcall Ui_DrawBeveledRect(int, int, int, int, int, int);
void __fastcall Graph_DrawLine(GraphBitmap *, const GraphClipRect *, int, int, int, int, int, int);
__declspec(dllimport) unsigned long __stdcall timeGetTime();
extern int g_singleByteText;
struct BitmapFontSlot {
    unsigned char unknown00[16];
    unsigned char *pixels;
    int width, height;
    unsigned char glyphWidths[256];
    unsigned short glyphOffsets[256];
    unsigned char alternateColor, unknown31d[3];
};
extern BitmapFontSlot g_bitmapFontSlots[20];
struct AlternateFontInfo {
    unsigned char unknown00[16];
    unsigned glyphCount;
    unsigned char *pixels;
    unsigned rowBytes, fullWidth, height;
    unsigned char xDrawStart[0x22b0], xDrawSize[0x22b0];
};
extern AlternateFontInfo g_fontAlternateInfo;
}
struct UiRect {
    const void **methods;
    int x, y, width, height;
    UiRect(int a,int b,int c,int d): methods(rectMethods),x(a),y(b),width(c),height(d) {}
};
// Retail's temporary wrapper sets bit zero then immediately selects &rect.
// Its other flag bits never escape. Use the resulting nonnull clip directly;
// this avoids reading an uninitialized word in portable source.
static inline void cursorLine(int x1,int y1,int x2,int y2,int color,const UiRect &clip) {
    GraphClipRect bounds;
    bounds.x=clip.x; bounds.y=clip.y;
    bounds.width=clip.width; bounds.height=clip.height;
    Graph_DrawLine(Graph_GetDrawBitmap(),&bounds,0,x1,y1,x2,y2,color);
}
struct UiFont {
    const unsigned char *colorBase;
    int colorOffset;
    int fontIndex;
    void DrawText(int,int,const UiRect *,const char *);
};
struct TIEdit {
    unsigned char unknown00[0x14];
    int x,y,width,height;
    unsigned flags;
    unsigned char unknown28[0x4c-0x28];
    const unsigned char **indirectText;
    const unsigned char *text;
    unsigned char unknown54[8];
    int prefixLength;
    int unknown60;
    unsigned cursorFlags;
    UiFont *style;
    int unknown6c;
    int insetX,insetY,textX,color;
    unsigned long blinkStart;
    int alignment; // +0x84: left, center, right; other values report line 101
    void Draw(int);
};
static inline int fontHeight(int index) {
    return g_singleByteText ? g_bitmapFontSlots[index].height : g_fontAlternateInfo.height;
}
void TIEdit::Draw(int) {
    switch(alignment) {
    case 0: textX=insetX; break;
    case 1: textX=width/2-Font_MeasureText(text,style->fontIndex)/2; break;
    case 2: textX=width-Font_MeasureText(text,style->fontIndex)-insetX; break;
    default:
        g_reportFile=DR_STR(retail_source_path_00213100,"D:\\Dev\\Projects\\DarkReign\\IfTactics\\TiEdit.cpp"); g_reportLine=101;
        Game_Report(1,DR_STR(editJustificationError,"TIEdit::just invalid justification")); break;
    }
    const unsigned char *display;
    if (!indirectText) {
        if(flags & 0x800) display=g_uiSharedEditText;
        else display=text;
    } else {
        if(flags & 0x800) display=g_uiSharedEditText;
        else display=*indirectText;
    }
    int mode;
    if (!(flags & 0x400)) mode=2;
    // Retail CMP (flags & 0x800),1; MOV 3; ADC -1 yields 3 for
    // a zero mask (carry set), 2 otherwise. Retained source inverted this.
    else if(flags & 0x800) mode=2;
    else mode=3;
    Ui_DrawBeveledRect(x,y,x+width,y+height,mode,1);
    int available=width-insetX*2;
    int cursor;
    if(prefixLength) cursor=Font_MeasureTextPrefix(display,style->fontIndex,prefixLength);
    else cursor=0;
    UiRect clip(x+insetX,y,available,height);
    available-=10;
    if(available<cursor) {
        style->DrawText(textX-cursor+available+x,insetY+y,&clip,reinterpret_cast<const char *>(display));
        cursor=available;
    } else style->DrawText(textX+x,insetY+y,&clip,reinterpret_cast<const char *>(display));
    if((flags & 0x1000) && (timeGetTime()-blinkStart)%1000<=666) {
        cursor+=x+insetX;
        cursorLine(cursor,y+insetY,cursor,y+insetY+fontHeight(style->fontIndex)-2,color,clip);
        if(cursorFlags & 1) {
            ++cursor;
            cursorLine(cursor,y+insetY,cursor,y+insetY+fontHeight(style->fontIndex)-2,color,clip);
        }
    }
}
