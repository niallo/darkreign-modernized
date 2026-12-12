#pragma once
#include "dr_types.h"
extern "C" {
#ifndef NULL
#define NULL ((void *)0)
#endif

typedef struct GenListNode {
    struct GenListNode *next;
    struct GenListNode *prev;
    dr_iptr data;
} GenListNode;

typedef struct GenList {
    GenListNode *head;
    GenListNode *curr;
    GenListNode *tail;
    int count;
    int pos;
} GenList;

extern void __fastcall Game_Assert(int line, const char *file, const char *condition);
extern void *__fastcall Game_Allocate(unsigned size);
extern int __fastcall GLL_Insert(GenList *gll, dr_iptr data);

#define GLL_Empty(gll)    ((gll)->count == 0)
#define GLL_OffRight(gll) (((gll)->pos > (gll)->count) || GLL_Empty(gll))
#define GLL_Invariant(gll) ( \
    ((gll)->pos >= 0) && \
    ((gll)->count + 1 >= (gll)->pos) && \
    ((gll)->pos != 0 || (gll)->curr == 0) && \
    ((gll)->pos != 1 || (gll)->head == (gll)->curr) && \
    ((gll)->count != (gll)->pos || (gll)->curr == (gll)->tail) && \
    ((gll)->count - (gll)->pos != -1 || (gll)->curr == 0) && \
    ((gll)->count == 0 || ((gll)->head != 0 && (gll)->tail != 0)) && \
    ((gll)->pos < 1 || (gll)->count < (gll)->pos || (gll)->curr != 0))

}
