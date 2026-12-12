#pragma once
#include "file_record.h"
#include "unitlist_layout.h"
#include "unitlist.h"
// Observed Orders.c payload views inside the existing 20-byte FileRecord owner.
// Field names describe accesses, not original source names. Views occupy at most
// its 12-byte payload; no new storage or complete command taxonomy is claimed.
struct OrdersFlagXY { unsigned char flag, unused; short x, y; };
struct OrdersXYFlag { short x, y; unsigned char flag; };
struct OrdersValueXY { int value; short x, y; };
struct OrdersValueFlag { unsigned value; unsigned char flag; };
struct OrdersBytePair { unsigned char first, second; };
#define ORDERS_PAYLOAD(Type, record) (*reinterpret_cast<Type *>((record)->payload))
extern "C" {
void *__fastcall Game_Allocate(unsigned);
void __fastcall Game_Assert(int, const char *, const char *);
extern FileRecord *g_fileRecordFreeList;
extern FileRecordList g_fileRecordChain1;
extern UnitList g_fileRecordList0;
extern const char ordersCondition_1fc178[], ordersPath_1fc188[];
int __fastcall UnitList_Equals(const UnitList *, const UnitList *);
unsigned __fastcall UnitList_AppendList(UnitList *, const UnitList *);
void __fastcall Gamemsg_Play(void *);
void __fastcall Orders_QueueSelectionChange(unsigned char playerIndex, const UnitList *selection);
extern int g_viewTeam;
extern void *g_msgSfxPath;
}
