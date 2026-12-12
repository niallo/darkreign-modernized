#include "sortdisp.h"

extern "C" SortDisplayElement *__fastcall SortDisplay_CreateAfter(Sprite *sprite, SortDisplayElement *anchor,
    int palette, int frame, int direction, int x, int y, unsigned layer, unsigned sublayer, int flags);

static inline SortDisplayElement *nextCopyableDisplay(SortDisplayElement *element) {
    while (element && !element->field0Bit31)
        element = element->drawNext;
    return element;
}

static inline void hideCopiedDisplay(SortDisplayElement *element) {
    while (element) {
        element->field0Bit24 = 0;
        element = element->drawNext;
    }
}

extern "C" SortDisplayElement *__fastcall SortDisplay_CopyChain(SortDisplayElement *element) {
    if (element) {
        do {
            if (element->field0Bit31)
                break;
            element = element->drawNext;
        } while (element);
        if (element) {
            int x = element->field08;
            int y = element->y;
            unsigned sublayer = element->field4Low;
            unsigned layer = element->layer;
            unsigned direction = element->direction;
            unsigned frame = element->frame;
            unsigned palette = element->palette;
            SortDisplayElement *first = SortDisplay_CreateAfter(element->sprite, 0, palette, frame, direction,
                x, y, layer, sublayer, 1);
            SortDisplayElement *copy = first;
            if (!element->field0Bit24)
                hideCopiedDisplay(first);

            element = nextCopyableDisplay(element->drawNext);
            while (element) {
                unsigned sublayer = element->field4Low;
                unsigned layer = element->layer;
                unsigned direction = element->direction;
                unsigned frame = element->frame;
                unsigned palette = element->palette;
                copy = SortDisplay_CreateAfter(element->sprite, copy, palette, frame, direction,
                    element->field08, element->y, layer, sublayer, 1);
                if (!element->field0Bit24)
                    hideCopiedDisplay(copy);
                element = nextCopyableDisplay(element->drawNext);
            }
            return first;
        }
    }
    return 0;
}
