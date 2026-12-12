#include "genllist_types.h"

extern "C" {
int __fastcall GLL_InsertBefore(GenList *gll, dr_iptr data)
{
    GenListNode *node;

    if (!(gll != NULL))
        Game_Assert(99, "D:\\Dev\\Projects\\DarkReign\\Genllist.c", "gll != NULL");
    if (!GLL_Invariant(gll))
        Game_Assert(100, "D:\\Dev\\Projects\\DarkReign\\Genllist.c", "GLL_Invariant(gll)");
    if (gll->pos == 0 && !GLL_Empty(gll))
        return GLL_Insert(gll, data);

    node = (GenListNode *)Game_Allocate(sizeof(GenListNode));
    if (!node)
        return 1;
    node->data = data;

    if (GLL_Empty(gll)) {
        node->next = 0;
        node->prev = 0;
        gll->tail = node;
        gll->curr = node;
        gll->pos = 1;
        gll->head = node;
    } else if (!GLL_OffRight(gll)) {
        node->prev = gll->curr->prev;
        node->next = gll->curr;
        gll->curr->prev = node;
        if (node->prev)
            node->prev->next = node;
        else
            gll->head = node;
        gll->curr = node;
    } else {
        gll->tail->next = node;
        node->prev = gll->tail;
        node->next = 0;
        gll->tail = node;
        gll->curr = node;
    }

    gll->count++;
    if (!GLL_Invariant(gll))
        Game_Assert(129, "D:\\Dev\\Projects\\DarkReign\\Genllist.c", "GLL_Invariant(gll)");
    return 0;
}
}

extern "C" int __fastcall GLL_Insert(GenList *gll, dr_iptr data)
{
    if (!gll)
        Game_Assert(145, "D:\\Dev\\Projects\\DarkReign\\Genllist.c", "gll != NULL");
    if (!GLL_Invariant(gll))
        Game_Assert(146, "D:\\Dev\\Projects\\DarkReign\\Genllist.c", "GLL_Invariant(gll)");
    if (!((GLL_OffRight(gll) != 1) || GLL_Empty(gll)))
        Game_Assert(147, "D:\\Dev\\Projects\\DarkReign\\Genllist.c", "(GLL_OffRight(gll) != TRUE) || (GLL_Empty(gll))");
    if (GLL_OffRight(gll) && !GLL_Empty(gll))
        return GLL_InsertBefore(gll, data);

    GenListNode *node = static_cast<GenListNode *>(Game_Allocate(sizeof(GenListNode)));
    if (!node)
        return 1;
    node->data = data;

    if (GLL_Empty(gll)) {
        node->next = 0;
        node->prev = 0;
        gll->tail = node;
        gll->curr = node;
        gll->pos = 0;
        gll->head = node;
    } else if (gll->pos == 0) {
        gll->head->prev = node;
        node->prev = 0;
        node->next = gll->head;
        gll->curr = node;
        gll->head = node;
    } else {
        node->prev = gll->curr;
        node->next = gll->curr->next;
        gll->curr->next = node;
        if (node->next)
            node->next->prev = node;
        else
            gll->tail = node;
        gll->curr = node;
    }

    gll->pos++;
    gll->count++;
    if (!GLL_Invariant(gll))
        Game_Assert(177, "D:\\Dev\\Projects\\DarkReign\\Genllist.c", "GLL_Invariant(gll)");
    return 0;
}


// Name inferred from the cursor update and the caller at RVA 0x34df6.
extern "C" void __fastcall GLL_SetPosition(GenList *gll, int position)
{
    if (!gll)
        Game_Assert(363, "D:\\Dev\\Projects\\DarkReign\\Genllist.c", "gll != NULL");
    if (!GLL_Invariant(gll))
        Game_Assert(364, "D:\\Dev\\Projects\\DarkReign\\Genllist.c", "GLL_Invariant(gll)");

    int i;
    int pos = gll->pos;
    int delta = position - pos;
    if (delta != 0) {
        GenListNode *node;
        if (delta > 0) {
            if (GLL_OffRight(gll))
                return;
            node = gll->curr;
            if (!node) {
                node = gll->head;
                ++pos;
                --delta;
            }
            for (i = 0; delta > i && node; ++i) {
                node = node->next;
                ++pos;
            }
            gll->curr = node;
            gll->pos = pos;
        } else if (delta < 0) {
            if (!pos)
                return;
            node = gll->curr;
            if (!node) {
                node = gll->tail;
                --pos;
                ++delta;
            }
            for (i = 0; delta < i && node; --i) {
                node = node->prev;
                --pos;
            }
            gll->curr = node;
            gll->pos = pos;
        }
    }
    if (!GLL_Invariant(gll))
        Game_Assert(405, "D:\\Dev\\Projects\\DarkReign\\Genllist.c", "GLL_Invariant(gll)");
}

extern "C" {
extern char advanceList325[], advanceInvariant326[], advanceInvariant333[];
extern char retail_source_path_001e559c[], retail_source_path_001e55d8[];
extern char retail_source_path_001e5614[];

void __fastcall provisional_sub_6ae90(GenList *gll)
{
    if (!gll)
        Game_Assert(325, retail_source_path_001e559c, advanceList325);
    if (!GLL_Invariant(gll))
        Game_Assert(326, retail_source_path_001e55d8, advanceInvariant326);

    if (!GLL_OffRight(gll)) {
        gll->curr = gll->curr ? gll->curr->next : gll->head;
        ++gll->pos;
    }

    if (!GLL_Invariant(gll))
        Game_Assert(333, retail_source_path_001e5614, advanceInvariant333);
}
}

#include "genllist_types.h"

extern "C" {
extern const char gllNonNull290[], gllInvariant291[], gllInvariant297[];
extern const char retail_source_path_001e5444[], retail_source_path_001e5480[];
extern const char retail_source_path_001e54bc[];

void __fastcall provisional_sub_6ac30(GenList *gll)
{
    if (!gll)
        Game_Assert(290, retail_source_path_001e5444, gllNonNull290);
    if (!GLL_Invariant(gll))
        Game_Assert(291, retail_source_path_001e5480, gllInvariant291);

    if (gll->head) {
        gll->pos = 1;
        gll->curr = gll->head;
    }
    if (!GLL_Invariant(gll))
        Game_Assert(297, retail_source_path_001e54bc, gllInvariant297);
}
}

#include "genllist_types.h"

extern "C" {
extern const char gllNonNull307[], gllInvariant308[], gllInvariant314[];
extern const char retail_source_path_001e54f0[], retail_source_path_001e552c[];
extern const char retail_source_path_001e5568[];

// The provisional name also appears at the Effects and ap.c call sites.
void __fastcall provisional_sub_6ad60(GenList *gll)
{
    if (!gll)
        Game_Assert(307, retail_source_path_001e54f0, gllNonNull307);
    if (!GLL_Invariant(gll))
        Game_Assert(308, retail_source_path_001e552c, gllInvariant308);

    if (gll->tail) {
        gll->curr = gll->tail;
        gll->pos = gll->count;
    }

    if (!GLL_Invariant(gll))
        Game_Assert(314, retail_source_path_001e5568, gllInvariant314);
}
}

#include "genllist_types.h"

extern "C" {
extern const char retreatNonNull343[], retreatInvariant344[], retreatInvariant351[];
extern const char retail_source_path_001e5648[], retail_source_path_001e5684[];
extern const char retail_source_path_001e56c0[];

// Provisional identity. Retail decrements a list cursor, entering from the tail
// when the cursor is off right; original name and return type remain unknown.
void __fastcall provisional_Genllist_c_routine_at_0x6afd0(GenList *gll)
{
    if (!gll)
        Game_Assert(343, retail_source_path_001e5648, retreatNonNull343);
    if (!GLL_Invariant(gll))
        Game_Assert(344, retail_source_path_001e5684, retreatInvariant344);
    if (gll->pos != 0) {
        gll->curr = gll->curr ? gll->curr->prev : gll->tail;
        --gll->pos;
    }
    if (!GLL_Invariant(gll))
        Game_Assert(351, retail_source_path_001e56c0, retreatInvariant351);
}
}
