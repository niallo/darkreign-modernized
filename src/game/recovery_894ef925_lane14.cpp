// GOG 2.1.0.46 DKREIGN.EXE; vc42-squad. Queue RVA provenance below.
// Lane-local ABI declarations: header promotion requires parent integration.
#include <string.h>
#include <stdio.h>
#include <stdarg.h>
#include "ui_list_base.h"
#include "graph_draw.h"

extern "C" {
extern void *g_shellCreditsPrimary, *g_shellCreditsExpansion;
extern void *g_shellCreditsSecondary, *g_shellCreditsAlternate;
void __fastcall Game_FreeSlot(void **slot);
int __fastcall Shell_BaseWindowProc(void *, unsigned, int, int, int, int);
extern char g_uiSharedEditText[];
extern char g_uiFontFormatBuffer[];
void __fastcall provisional_sub_5a900(int,int,const unsigned char *,int,int,const unsigned char *,const GraphClipRect *,GraphBitmap *);
}
// provisional_sub_183b20: releases the four independently owned credits slots.
extern "C" void __fastcall Shell_FreeCreditsBuffers() {
    if (g_shellCreditsPrimary) Game_FreeSlot(&g_shellCreditsPrimary);
    if (g_shellCreditsExpansion) Game_FreeSlot(&g_shellCreditsExpansion);
    if (g_shellCreditsSecondary) Game_FreeSlot(&g_shellCreditsSecondary);
    if (g_shellCreditsAlternate) Game_FreeSlot(&g_shellCreditsAlternate);
}
// provisional_sub_185fc0: message 1 is consumed; all others delegate unchanged.
extern "C" int __fastcall Shell_CreditsWindowProc(void *window,unsigned message,int a,int b,int c,int d) {
    if ((message & 0xffff)!=1) return Shell_BaseWindowProc(window,message,a,b,c,d);
    return 0;
}
// 0x1a0060 (PanelLink::PrependChild) held in docs/drive/consumer-reviews.json.
// provisional_sub_1a11d0: clear hover before dispatching drawItem for old index.
extern "C" void __fastcall UiList_ClearHover(UiListBase *list) {
    int previous=list->hoverIndex;
    list->hoverIndex=-1;
    if(previous!=-1) list->drawItem(0,previous);
}
// provisional_sub_1a1360: consumes hovered flags, marking affected items dirty.
extern "C" int __fastcall UiList_InvalidateHoveredItems(UiListBase *list) {
    int changed=0;
    UiListItem *item=list->itemListHead;
    while(item) {
        if(item->itemFlags & 1) { changed=1; item->itemFlags &= ~1; item->itemFlags |=4; }
        item=item ? item->next : 0;
    }
    return changed;
}
// provisional_sub_1a13a0. The existing shared header leaves count (+0x9c)
// unnamed; this lane-local complete layout names that field without offset casts.
struct UiListScrollState {
    void *vtable; int linkWords[3];
    void *boundsVtable; int x,y,width,height;
    unsigned widgetFlags; int reserved28[12];
    int columnCount; int reserved5c; int scrollX,scrollY;
    int reserved68[5]; int cellHeight; int reserved80[5];
    UiListItem *head; UiListItem *tail; int itemCount;
};
extern "C" void __fastcall UiList_ScrollToLastRow(UiListScrollState *list) {
    list->scrollY=(list->itemCount/list->columnCount)*list->cellHeight-list->height;
    if(list->scrollY<0) list->scrollY=0;
    list->widgetFlags|=0x200;
}
struct UiEditState {
    virtual void slot0(); virtual void slot1(); virtual void slot2(); virtual void slot3();
    virtual void slot4(); virtual void slot5(); virtual void slot6(); virtual void slot7();
    virtual void Refresh(int);
    int reserved04[8]; unsigned widgetFlags;
    int reserved28[8]; unsigned editFlags;
    const char **initialText; char *text; int reserved54[2]; int cursorPosition;
    void BeginEdit(); void ClearEdit();
};
// provisional_sub_1a3870: restore backing text, copy shared edit buffer, refresh.
void UiEditState::BeginEdit() {
    if(initialText) strcpy(text,*initialText);
    strcpy(g_uiSharedEditText,text);
    cursorPosition=strlen(g_uiSharedEditText);
    widgetFlags|=0x800; widgetFlags|=0x1000;
    Refresh(0);
}
// provisional_sub_1a4770.
void UiEditState::ClearEdit() {
    editFlags &= ~2;
    cursorPosition=0;
    g_uiSharedEditText[0]=0;
}
// Canonical EditorString layout is three words; the comparison declaration is
// repeated locally because include/editor_string.h does not declare this method.
struct EditorString { char *text; unsigned capacity,length; int CompareNoCase(const char *) const; };
struct UiNamedPanel {
    void *vtable; UiNamedPanel *nextSibling,*firstChild,*parent;
    EditorString name;
    UiNamedPanel *FindNextNamed(const char *text);
};
// provisional_sub_1a5080: searches siblings, starting after this parent's cursor.
UiNamedPanel *UiNamedPanel::FindNextNamed(const char *text) {
    UiNamedPanel *item;
    if (!parent) item=nextSibling; else item=parent->firstChild;
    while(item) { if(item->name.CompareNoCase(text)==1) break; item=item->nextSibling; }
    return item;
}
struct UiFont { const unsigned char *remapBase; int remapOffset,fontIndex; };
struct UiFontRemap { const unsigned char *base; int offset; };
struct UiFontClip { void *vtable; int x,y,width,height; };
struct OptionalFontClip {
    GraphClipRect rect; unsigned valid:1;
    OptionalFontClip(const UiFontClip *clip) {
        if(clip) {rect.x=clip->x;rect.y=clip->y;rect.width=clip->width;rect.height=clip->height;valid=1;}
        else valid=0;
    }
    operator const GraphClipRect *() const { return valid ? &rect : 0; }
};
// provisional_sub_1a6970: cdecl variadic entry, explicitly supplied remap.
extern "C" void __cdecl UiFont_DrawFormattedRemapped(const UiFont *font,int x,int y,const UiFontRemap *remap,const UiFontClip *clip,const char *format,...) {
    va_list args; va_start(args,format); vsprintf(g_uiFontFormatBuffer,format,args); va_end(args);
    OptionalFontClip bounds(clip);
    const GraphClipRect *rectangle=bounds;
    GraphBitmap *bitmap=Graph_GetDrawBitmap();
    provisional_sub_5a900(x,y,(const unsigned char *)g_uiFontFormatBuffer,0,font->fontIndex,remap->base+remap->offset,rectangle,bitmap);
}
