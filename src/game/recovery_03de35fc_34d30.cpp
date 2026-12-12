#include "dr_types.h"
// Clean-room reconstruction of DKREIGN.EXE RVA [0x34d30, 0x34f5c) (556 bytes).
// Target image: GOG 2.1.0.46 decoded build/game.pe
// SHA-256: c4f5c28eca952293c149648393bd97b74aee98b7ff65f929866e06742fed8f90
// Source unit: D:\Dev\Projects\DarkReign\Slist.c (allocation failure at line 114)
// Entry symbol: @Slist_AddItem@24
// Compiler profile: vc42-squad

#include "game_error.h"
#include "retail_strings.h"
#include "slist.h"

#include <string.h>

extern "C" {

extern const char retail_source_path_001d25bc[]; // RVA 0x1d25bc: "D:\\Dev\\Projects\\DarkReign\\Slist.c"
extern const char g_slistEntryAllocName[];    // RVA 0x1d25e0: "slistentry"

char *__fastcall Game_DuplicateString(const char *text);          // RVA 0x262a0
int __fastcall Font_MeasureText(const char *text, int fontIndex); // RVA 0x5a6b0
int __fastcall GLL_InsertBefore(GenList *gll, dr_iptr data);          // RVA 0x6a390
void *__fastcall GLL_GetCurrentReference(GenList *gll);           // RVA 0x6ab30
void __fastcall provisional_sub_6ac30(GenList *gll);                    // RVA 0x6ac30 (formerly provisional_sub_6ac30)
void __fastcall provisional_sub_6ad60(GenList *gll);              // RVA 0x6ad60 (GLL_MoveToLast)
void __fastcall provisional_sub_6ae90(GenList *gll);                       // RVA 0x6ae90 (formerly provisional_sub_6ae90)
void __fastcall GLL_SetPosition(GenList *gll, int pos);           // RVA 0x6b110

int __fastcall Slist_AddItem(Slist *list, int pos, const char *text,
                             void *data, int itemId, int width)
{
    SlistItem *item;
    int itemWidth;
    int done;

    item = (SlistItem *)Game_Allocate(sizeof(SlistItem));
    if (!item) {
        g_errorFile = DR_STR(retail_source_path_001d25bc, "D:\\Dev\\Projects\\DarkReign\\Slist.c");
        g_errorLine = 114;
        Game_Error(3, DR_STR(g_slistEntryAllocName, "slistentry"));
    }

    if (!list->drawFn) {
        int normalWidth = Font_MeasureText(text, list->font);
        if (Font_MeasureText(text, list->selectedFont) < normalWidth) {
            itemWidth = Font_MeasureText(text, list->font);
        } else {
            itemWidth = Font_MeasureText(text, list->selectedFont);
        }
    } else {
        itemWidth = width;
    }

    item->width = itemWidth;
    if (list->defaultColumnWidth < itemWidth) {
        list->defaultColumnWidth = itemWidth;
    }

    item->text = Game_DuplicateString(text);
    item->data = data;
    item->itemId = itemId;
    item->selected = 0;

    switch (pos) {
    case SLIST_INSERT_SORTED_BY_ID_AND_TEXT:
        done = 0;
        provisional_sub_6ac30(list->items);
        while (!done && !GLL_OffRight(list->items)) {
            SlistItem *cur = (SlistItem *)GLL_GetCurrentReference(list->items);
            if (cur->itemId <= itemId && _stricmp(text, cur->text) <= 0) {
                done = 1;
            } else {
                provisional_sub_6ae90(list->items);
            }
        }
        GLL_InsertBefore(list->items, (dr_iptr)item);
        break;

    case SLIST_INSERT_SORTED_BY_TEXT:
        done = 0;
        provisional_sub_6ac30(list->items);
        while (!done && !GLL_OffRight(list->items)) {
            SlistItem *cur = (SlistItem *)GLL_GetCurrentReference(list->items);
            if (_stricmp(text, cur->text) <= 0) {
                done = 1;
            } else {
                provisional_sub_6ae90(list->items);
            }
        }
        GLL_InsertBefore(list->items, (dr_iptr)item);
        break;

    case SLIST_INSERT_TAIL:
        provisional_sub_6ad60(list->items);
        if (list->items->pos < list->selectedPos) {
            list->selectedPos++;
        }
        GLL_Insert(list->items, (dr_iptr)item);
        break;

    case SLIST_INSERT_HEAD:
        provisional_sub_6ac30(list->items);
        if (list->items->pos <= list->selectedPos) {
            list->selectedPos++;
        }
        GLL_InsertBefore(list->items, (dr_iptr)item);
        break;

    case SLIST_INSERT_BEFORE_SELECTED:
        GLL_SetPosition(list->items, list->selectedPos + 1);
        if (list->items->pos <= list->selectedPos) {
            list->selectedPos++;
        }
        GLL_InsertBefore(list->items, (dr_iptr)item);
        break;

    case SLIST_INSERT_AFTER_SELECTED:
        GLL_SetPosition(list->items, list->selectedPos + 1);
        if (list->items->pos < list->selectedPos) {
            list->selectedPos++;
        }
        GLL_Insert(list->items, (dr_iptr)item);
        break;

    default:
        GLL_SetPosition(list->items, pos + 1);
        if (list->items->pos <= list->selectedPos) {
            list->selectedPos++;
        }
        GLL_InsertBefore(list->items, (dr_iptr)item);
        break;
    }

    return list->items->pos - 1;
}

} // extern "C"
