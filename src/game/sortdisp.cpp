#include "sortdisp.h"
#include "game_error.h"

extern "C" void __fastcall SortDisplay_MoveRow(SortDisplayElement *element, int y);

extern "C" {
SortDisplayElement **g_sortDisplayRows[34];
void __fastcall Game_FreeSlot(void *slot);
void __fastcall Game_Assert(int line, const char *file, const char *condition);
void *__fastcall Game_Allocate(unsigned size);
extern const char g_bucketLinkCondition[] = "element!=nextelement";
extern const char g_bucketLinkFile[] = "D:\\Dev\\Projects\\DarkReign\\Sortdisp.c";
}
extern "C" {
void *__fastcall Game_AllocateZeroed(unsigned count, unsigned size);
int __fastcall Sprite_GetFrameOffsets(Sprite *sprite, int variant, int frame, int rotation, int *x, int *y);
void __fastcall SortDisplay_LinkRow(SortDisplayElement *previous, SortDisplayElement *element, SortDisplayElement *next, unsigned layer);
extern const char g_displayAllocateFile[] = "D:\\Dev\\Projects\\DarkReign\\Sortdisp.c";
extern const char g_displayAllocateCondition[] = "displayelement";
extern const char g_displayRowSameNeighborsCondition[] = "!((prevelement==nextelement) && prevelement)";
extern const char g_displayRowSameNeighborsFile[] = "D:\\Dev\\Projects\\DarkReign\\Sortdisp.c";
extern const char g_displayRowNextSelfCondition[] = "(nextelement!=nextelement->prev)";
extern const char g_displayRowNextSelfFile[] = "D:\\Dev\\Projects\\DarkReign\\Sortdisp.c";
extern const char g_displayRowLinkedSameNeighborsCondition[] = "!((element->prev==element->next) && element->prev)";
extern const char g_displayRowLinkedSameNeighborsFile[] = "D:\\Dev\\Projects\\DarkReign\\Sortdisp.c";
}

extern "C" void __fastcall SortDisplay_AllocateRows() {
    for (SortDisplayElement ***layer = g_sortDisplayRows; layer < g_sortDisplayRows + 34; ++layer) {
        *layer = static_cast<SortDisplayElement **>(Game_Allocate(188 * sizeof(SortDisplayElement *)));
        for (int row = 0; row < 188; ++row)
            (*layer)[row] = 0;
    }
}

static inline void freeBucketElements(SortDisplayElement *element) {
    while (element) {
        SortDisplayElement *next = element->next;
        if (element == next)
            Game_Assert(86, g_bucketLinkFile, g_bucketLinkCondition);
        Game_FreeSlot(&element);
        element = next;
    }
}

extern "C" void __fastcall SortDisplay_FreeBucket(SortDisplayElement *element) {
    freeBucketElements(element);
}

static inline unsigned displayRow(unsigned y) {
    unsigned row = y >> 6;
    return row < 187 ? row : 187;
}

static inline void setDisplaySublayer(SortDisplayElement *element, unsigned sublayer) {
    element->field4Low = sublayer;
}

static inline int compareDisplayY(SortDisplayElement *element, SortDisplayElement *other) {
    int y = element->y;
    int otherY = other->y;
    int offsetX, offsetY, otherOffsetX, otherOffsetY;
    Sprite_GetFrameOffsets(element->sprite, 0, element->frame, element->direction, &offsetX, &offsetY);
    Sprite_GetFrameOffsets(other->sprite, 0, other->frame, other->direction, &otherOffsetX, &otherOffsetY);
    y += offsetY;
    otherY += otherOffsetY;
    int comparison;
    if (otherY > y)
        comparison = -1;
    else
        comparison = otherY != y;
    return comparison;
}

extern "C" void __fastcall SortDisplay_FreeRows() {
    for (SortDisplayElement ***layer = g_sortDisplayRows; layer < g_sortDisplayRows + 34; ++layer) {
        for (int row = 0; row < 188; ++row) {
            freeBucketElements((*layer)[row]);
            (*layer)[row] = 0;
        }
        Game_FreeSlot(layer);
        *layer = 0;
    }
}

extern "C" SortDisplayElement *__fastcall SortDisplay_CreateAfter(Sprite *sprite, SortDisplayElement *anchor,
    int palette, int frame, int direction, int x, int y, unsigned layer, unsigned sublayer, int flags);

extern "C" SortDisplayElement *__fastcall SortDisplay_Create(Sprite *sprite, SortDisplayElement *anchor,
    int palette, int frame, int direction, int x, int y,
    unsigned layer, unsigned sublayer) {
    return SortDisplay_CreateAfter(sprite, anchor, palette, frame, direction, x, y, layer, sublayer, 1);
}

extern "C" SortDisplayElement *__fastcall SortDisplay_CreateAfter(Sprite *sprite, SortDisplayElement *anchor,
    int palette, int frame, int direction, int x, int y,
    unsigned layer, unsigned sublayer, int flags) {
    SortDisplayElement *next, *previous = 0;
    SortDisplayElement *element = static_cast<SortDisplayElement *>(Game_AllocateZeroed(1, sizeof(SortDisplayElement)));
    if (!element) {
        g_errorFile = g_displayAllocateFile;
        g_errorLine = 54;
        Game_Error(3, g_displayAllocateCondition);
    }
    element->field08 = x;
    element->y = y;
    element->sprite = sprite;
    element->palette = palette;
    element->frame = frame;
    element->layer = layer;
    setDisplaySublayer(element, sublayer);
    element->direction = direction;
    element->field0Bit24 = 1;
    element->field0Bit31 = flags;
    element->state = 0;
    next = g_sortDisplayRows[layer][displayRow(y)];
    while (next) {
        if (compareDisplayY(element, next) <= 0)
            break;
        previous = next;
        next = next->next;
    }
    SortDisplay_LinkRow(previous, element, next, layer);
    if (anchor) {
        if (anchor->drawNext)
            anchor->drawNext->drawPrevious = element;
        element->drawNext = anchor->drawNext;
        element->drawPrevious = anchor;
        anchor->drawNext = element;
    }
    return element;
}

extern "C" SortDisplayElement *__fastcall SortDisplay_CreateBefore(Sprite *sprite, SortDisplayElement *anchor,
    int palette, int frame, int direction, int x, int y,
    unsigned layer, unsigned sublayer, int flags) {
    SortDisplayElement *previous = 0;
    SortDisplayElement *element = static_cast<SortDisplayElement *>(Game_AllocateZeroed(1, sizeof(SortDisplayElement)));
    if (!element) {
        g_errorFile = g_displayAllocateFile;
        g_errorLine = 54;
        Game_Error(3, g_displayAllocateCondition);
    }
    element->field08 = x;
    element->y = y;
    element->sprite = sprite;
    element->palette = palette;
    element->frame = frame;
    element->layer = layer;
    element->field4Low = sublayer;
    element->direction = direction;
    element->field0Bit24 = 1;
    element->field0Bit31 = flags;
    element->state = 0;
    SortDisplayElement *next = g_sortDisplayRows[layer][displayRow(y)];
    while (next) {
        if (compareDisplayY(element, next) <= 0)
            break;
        previous = next;
        next = next->next;
    }
    SortDisplay_LinkRow(previous, element, next, layer);
    if (anchor) {
        if (anchor->drawPrevious)
            anchor->drawPrevious->drawNext = element;
        element->drawNext = anchor;
        element->drawPrevious = anchor->drawPrevious;
        anchor->drawPrevious = element;
    }
    return element;
}
static inline void detachDisplayChain(SortDisplayElement *element) {
    if (element->drawNext)
        element->drawNext->drawPrevious = element->drawPrevious;
    if (element->drawPrevious)
        element->drawPrevious->drawNext = element->drawNext;
}

extern "C" void __fastcall SortDisplay_InsertBefore(SortDisplayElement *element, SortDisplayElement *other) {
    detachDisplayChain(element);
    if (other->drawPrevious)
        other->drawPrevious->drawNext = element;
    element->drawPrevious = other->drawPrevious;
    element->drawNext = other;
    other->drawPrevious = element;
}

extern "C" void __fastcall SortDisplay_InsertAfter(SortDisplayElement *element, SortDisplayElement *other) {
    detachDisplayChain(element);
    if (other->drawNext)
        other->drawNext->drawPrevious = element;
    element->drawNext = other->drawNext;
    element->drawPrevious = other;
    other->drawNext = element;
}

extern "C" {
extern const char g_displayUnlinkCondition[] = "!((element->prev==element->next) && element->prev)";
extern const char g_displayUnlinkFile[] = "D:\\Dev\\Projects\\DarkReign\\Sortdisp.c";
}

static inline void unlinkDisplayRow(SortDisplayElement *element) {
    if (element->previous)
        element->previous->next = element->next;
    else
        g_sortDisplayRows[element->layer][displayRow(element->y)] = element->next;
    if (element->next)
        element->next->previous = element->previous;
    if (element->next == element->previous && element->previous)
        Game_Assert(400, g_displayUnlinkFile, g_displayUnlinkCondition);
}

extern "C" void __fastcall SortDisplay_RemoveAndFree(SortDisplayElement *element) {
    if (element) {
        unlinkDisplayRow(element);
        if (element->drawPrevious)
            element->drawPrevious->drawNext = element->drawNext;
        if (element->drawNext)
            element->drawNext->drawPrevious = element->drawPrevious;
        Game_FreeSlot(&element);
    }
}

static inline void releaseDisplay(SortDisplayElement *element) {
    if (element) {
        unlinkDisplayRow(element);
        if (element->drawPrevious)
            element->drawPrevious->drawNext = element->drawNext;
        if (element->drawNext)
            element->drawNext->drawPrevious = element->drawPrevious;
        Game_FreeSlot(&element);
    }
}

extern "C" void __fastcall SortDisplay_RemoveChain(SortDisplayElement *element) {
    while (element) {
        SortDisplayElement *next = element->drawNext;
        releaseDisplay(element);
        element = next;
    }
}

extern "C" void __fastcall SortDisplay_SetSprite(SortDisplayElement *element, Sprite *sprite) {
    element->sprite = sprite;
}

extern "C" void __fastcall SortDisplay_SetPosition(SortDisplayElement *element, int x, int y) {
    element->field08 = x;
    if (element->y != static_cast<unsigned>(y))
        SortDisplay_MoveRow(element, y);
}

extern "C" void __fastcall SortDisplay_SetPalette(SortDisplayElement *element, unsigned palette) {
    element->palette = palette;
}

extern "C" void __fastcall SortDisplay_GetPosition(SortDisplayElement *element, int *x, int *y) {
    *x = element->field08;
    *y = element->y;
}

extern "C" void __fastcall SortDisplay_LinkRow(SortDisplayElement *previous, SortDisplayElement *element, SortDisplayElement *next,
    unsigned layer) {
    if (next == previous && previous)
        Game_Assert(448, g_displayRowSameNeighborsFile, g_displayRowSameNeighborsCondition);
    if (next) {
        if (next->previous == next)
            Game_Assert(452, g_displayRowNextSelfFile, g_displayRowNextSelfCondition);
        element->next = next;
        element->previous = next->previous;
        if (previous)
            previous->next = element;
        else
            g_sortDisplayRows[layer][displayRow(element->y)] = element;
        next->previous = element;
    } else if (previous) {
        previous->next = element;
        element->next = 0;
        element->previous = previous;
    } else {
        g_sortDisplayRows[layer][displayRow(element->y)] = element;
        element->previous = 0;
        element->next = 0;
    }
    if (element->next == element->previous && element->previous)
        Game_Assert(483, g_displayRowLinkedSameNeighborsFile, g_displayRowLinkedSameNeighborsCondition);
}


extern "C" void __fastcall SortDisplay_SetFrame(SortDisplayElement *element, unsigned frame) {
    element->frame = frame;
}

extern "C" void __fastcall SortDisplay_SetDirection(SortDisplayElement *element, unsigned direction) {
    element->direction = direction;
}

extern "C" void __fastcall SortDisplay_SetState(SortDisplayElement *element, unsigned state) {
    element->state = state;
}

extern "C" Sprite *__fastcall SortDisplay_GetSprite(const SortDisplayElement *element) {
    return element->sprite;
}

extern "C" unsigned __fastcall SortDisplay_GetSublayer(const SortDisplayElement *element) {
    return element->field4Low;
}

extern "C" unsigned __fastcall SortDisplay_GetDirection(const SortDisplayElement *element) {
    return element->direction;
}

extern "C" unsigned __fastcall SortDisplay_GetState(const SortDisplayElement *element) {
    return element->state;
}
extern "C" unsigned __fastcall SortDisplay_GetPalette(const SortDisplayElement *element) {
    return element->palette;
}

extern "C" unsigned __fastcall SortDisplay_GetFrame(const SortDisplayElement *element) {
    return element->frame;
}

extern "C" unsigned __fastcall SortDisplay_GetLayer(const SortDisplayElement *element) {
    return element->layer;
}

extern "C" unsigned __fastcall SortDisplay_IsVisible(const SortDisplayElement *element) {
    return element->field0Bit24;
}

extern "C" void __fastcall SortDisplay_Show(SortDisplayElement *element) {
    while (element) {
        element->field0Bit24 = 1;
        element = element->drawNext;
    }
}

extern "C" void __fastcall SortDisplay_Hide(SortDisplayElement *element) {
    while (element) {
        element->field0Bit24 = 0;
        element = element->drawNext;
    }
}
extern "C" {
void __fastcall Save_RegisterBlock(int mode, void *data, int tag, unsigned size);
void __fastcall Save_RegisterPointer(void *slot, const void *value, int tag);
void __fastcall Save_RegisterSortDisplayPointers(SortDisplayElement *element);
}

extern "C" int __fastcall SortDisplay_HasDrawPrevious(const SortDisplayElement *element) {
    return element->drawPrevious != 0;
}

extern "C" void __fastcall SortDisplay_RegisterForSave() {
    for (SortDisplayElement ***layer = g_sortDisplayRows; layer < g_sortDisplayRows + 34; ++layer) {
        Save_RegisterBlock(1, *layer, 1, 188 * sizeof(SortDisplayElement *));
        for (int row = 0; row < 188; ++row) {
            SortDisplayElement *element = (*layer)[row];
            Save_RegisterPointer(&(*layer)[row], element, 0x0b);
            while (element) {
                Save_RegisterSortDisplayPointers(element);
                Save_RegisterBlock(0, element, 0x0b, sizeof(SortDisplayElement));
                element = element->next;
            }
        }
    }
}
