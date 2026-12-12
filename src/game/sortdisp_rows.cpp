#include "sortdisp.h"

extern "C" {
extern SortDisplayElement **g_sortDisplayRows[34];
void __fastcall Game_Assert(int line, const char *file, const char *condition);
int __fastcall Sprite_GetFrameOffsets(Sprite *sprite, int variant, int frame, int rotation, int *x, int *y);
void __fastcall SortDisplay_LinkRow(SortDisplayElement *previous, SortDisplayElement *element, SortDisplayElement *next, unsigned layer);
extern const char g_displayUnlinkCondition[];
extern const char g_displayUnlinkFile[];
}

extern "C" void __fastcall SortDisplay_MoveRow(SortDisplayElement *element, int y);

static inline unsigned displayRow(unsigned y) {
    unsigned row = y >> 6;
    return row < 187 ? row : 187;
}

static inline void unlinkDisplayRow(SortDisplayElement *element) {
    SortDisplayElement *previous = element->previous;
    if (previous)
        previous->next = element->next;
    else
        g_sortDisplayRows[element->layer][displayRow(element->y)] = element->next;
    if (element->next)
        element->next->previous = element->previous;
    if (element->next == element->previous && element->previous)
        Game_Assert(400, g_displayUnlinkFile, g_displayUnlinkCondition);
}

#define DISPLAY_ROW(y) (((unsigned)(y) >> 6) < 187 ? ((unsigned)(y) >> 6) : 187)

extern "C" void __fastcall SortDisplay_UnlinkRow(SortDisplayElement *element) {
    unlinkDisplayRow(element);
}

extern "C" void __fastcall SortDisplay_SetLayer(SortDisplayElement *element, int layer) {
    unlinkDisplayRow(element);
    element->layer = layer;
    SortDisplay_LinkRow(0, element, g_sortDisplayRows[layer][DISPLAY_ROW(element->y)], layer);
    SortDisplay_MoveRow(element, element->y);
}

static inline int compareDisplayDepth(SortDisplayElement *first, SortDisplayElement *second) {
    int firstX, firstOffsetY, secondX, secondOffsetY;
    int firstY = first->y;
    int secondY = second->y;
    Sprite_GetFrameOffsets(first->sprite, 0, first->frame, first->direction, &firstX, &firstOffsetY);
    Sprite_GetFrameOffsets(second->sprite, 0, second->frame, second->direction, &secondX, &secondOffsetY);
    firstY += firstOffsetY;
    secondY += secondOffsetY;
    int comparison;
    if (secondY > firstY)
        comparison = -1;
    else
        comparison = secondY != firstY;
    return comparison;
}

extern "C" int __fastcall SortDisplay_CompareDepth(SortDisplayElement *first, SortDisplayElement *second) {
    return compareDisplayDepth(first, second);
}

static inline void unlinkDisplayAtRow(SortDisplayElement *element, unsigned row) {
    SortDisplayElement *previous = element->previous;
    SortDisplayElement *next = element->next;
    if (previous)
        previous->next = next;
    else
        g_sortDisplayRows[element->layer][row] = next;
    if (element->next)
        element->next->previous = element->previous;
    if (element->next == element->previous && element->previous)
        Game_Assert(400, g_displayUnlinkFile, g_displayUnlinkCondition);
}

extern "C" void __fastcall SortDisplay_MoveRow(SortDisplayElement *element, int y) {
    SortDisplayElement *next = element->next;
    SortDisplayElement *previous = element->previous;
    unsigned oldRow = displayRow(element->y);
    unsigned newRow = displayRow(y);
    if (newRow != oldRow) {
        unlinkDisplayAtRow(element, oldRow);
        element->y = y;
        previous = 0;
        next = g_sortDisplayRows[element->layer][newRow];
        while (next && compareDisplayDepth(element, next) > 0) {
            previous = next;
            next = next->next;
        }
        SortDisplay_LinkRow(previous, element, next, element->layer);
    } else {
        element->y = y;
        while (next && compareDisplayDepth(element, next) > 0) {
            previous = next;
            next = next->next;
        }
        while (previous && compareDisplayDepth(previous, element) > 0) {
            next = previous;
            previous = previous->previous;
        }
        unlinkDisplayRow(element);
        SortDisplay_LinkRow(previous, element, next, element->layer);
    }
}

#include "phase_effect.h"

extern "C" {
void __fastcall WorldDraw_54ea0();
void __fastcall SortDisplay_DrawLayer(SortDisplayElement ***layer);
}

extern "C" void __fastcall SortDisplay_DrawLayers() {
    PhaseEffect_DrawAll();
    SortDisplayElement ***layer = g_sortDisplayRows;
    do {
        SortDisplay_DrawLayer(layer++);
    } while (layer < g_sortDisplayRows + 1);
    WorldDraw_54ea0();
    layer = g_sortDisplayRows + 1;
    do {
        SortDisplay_DrawLayer(layer++);
    } while (layer < g_sortDisplayRows + 34);
}

extern "C" {
int __fastcall Sprite_GetWidth(const Sprite *sprite);
int __fastcall Sprite_GetHeight(const Sprite *sprite);
extern const char g_displayBoundsElementCondition[] = "element";
extern const char g_displayBoundsElementFile[] = "D:\\Dev\\Projects\\DarkReign\\Sortdisp.c";
extern const char g_displayBoundsXMinCondition[] = "xmin";
extern const char g_displayBoundsXMinFile[] = "D:\\Dev\\Projects\\DarkReign\\Sortdisp.c";
extern const char g_displayBoundsYMinCondition[] = "ymin";
extern const char g_displayBoundsYMinFile[] = "D:\\Dev\\Projects\\DarkReign\\Sortdisp.c";
extern const char g_displayBoundsXMaxCondition[] = "xmax";
extern const char g_displayBoundsXMaxFile[] = "D:\\Dev\\Projects\\DarkReign\\Sortdisp.c";
extern const char g_displayBoundsYMaxCondition[] = "ymax";
extern const char g_displayBoundsYMaxFile[] = "D:\\Dev\\Projects\\DarkReign\\Sortdisp.c";
}

extern "C" void __fastcall SortDisplay_GetBounds(SortDisplayElement *element, int *xmin, int *ymin, int *xmax, int *ymax) {
    if (!element)
        Game_Assert(686, g_displayBoundsElementFile, g_displayBoundsElementCondition);
    if (!xmin)
        Game_Assert(687, g_displayBoundsXMinFile, g_displayBoundsXMinCondition);
    if (!ymin)
        Game_Assert(688, g_displayBoundsYMinFile, g_displayBoundsYMinCondition);
    if (!xmax)
        Game_Assert(689, g_displayBoundsXMaxFile, g_displayBoundsXMaxCondition);
    if (!ymax)
        Game_Assert(690, g_displayBoundsYMaxFile, g_displayBoundsYMaxCondition);

    int x = element->field08;
    int y = element->y;
    Sprite *sprite = element->sprite;
    if (sprite) {
        int offsetX, offsetY;
        Sprite_GetFrameOffsets(sprite, 0, element->frame, element->direction, &offsetX, &offsetY);
        *xmin = x - offsetX;
        *ymin = y - offsetY;
        int width = Sprite_GetWidth(sprite);
        *xmax = *xmin + width;
        int height = Sprite_GetHeight(sprite);
        *ymax = *ymin + height;
    } else {
        *xmin = x;
        *ymin = y;
        *xmax = x;
        *ymax = y;
    }
}
