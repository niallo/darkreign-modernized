// GOG 2.1.0.46 DKREIGN.EXE: Orders.c command producers, drains 74-78.
// Reuse the established FileRecord free pool, output chain and UnitList owner.
// Retail initializes allocated records before checking for null. This source
// depends on pinned VC4.2 preserving those stores/tests; allocation failure is
// not a defined safe path here. Other compilers/profiles need separate review.
#include "orders_payload_views.h"

// Retail RVA 0xd1d20; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d1d20 {

// These inline operations preserve the observed free-list and aliasing reloads.
inline FileRecord *makeRecord(unsigned char kind, unsigned char size, unsigned char owner)
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    } else record = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    record->next = 0;
    record->kind = kind;
    record->payloadSize = size;
    record->flags = owner;
    return record;
}
inline void appendRecord(FileRecord *record)
{
    record->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = record;
    else {
        g_fileRecordChain1.tail->next = record;
        record = g_fileRecordChain1.tail->next;
    }
    g_fileRecordChain1.tail = record;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd1d20(unsigned owner, UnitList *list, unsigned value)
{
    if (!list) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(list, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, list);
        FileRecord *record = makeRecord(0, 0, (unsigned char)owner);
        if (record) {
            appendRecord(record);
            if (g_fileRecordList0.head) {
                record = makeRecord(1, 12, (unsigned char)owner);
                if (record) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, record));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, record), &g_fileRecordList0);
                    appendRecord(record);
                }
            }
        }
    }
    FileRecord *record = makeRecord(10, 1, (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(unsigned char, record) = (unsigned char)value;
        appendRecord(record);
        if (owner == g_viewTeam) Gamemsg_Play(g_msgSfxPath);
    }
}

}

// Retail RVA 0xd1ef0; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d1ef0 {

static inline FileRecord *makeRecord(unsigned char kind, unsigned char subtype, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = subtype;
    r->flags = owner;
    return r;
}
static inline void append(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd1ef0(int owner, UnitList *input, int x, int y, int flag) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = makeRecord(0, 0, (unsigned char)owner);
        if (r) {
            append(r);
            if (g_fileRecordList0.head) {
                r = makeRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append(r);
                }
            }
        }
    }
    FileRecord *r = makeRecord(4, 6, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(OrdersFlagXY, r).x = (short)x;
        ORDERS_PAYLOAD(OrdersFlagXY, r).y = (short)y;
        ORDERS_PAYLOAD(OrdersFlagXY, r).flag = (unsigned char)flag;
        append(r);
    }
}

}

// Retail RVA 0xd2270; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d2270 {

static inline FileRecord *makeRecord(unsigned char kind, unsigned char subtype, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = subtype;
    r->flags = owner;
    return r;
}
static inline void append(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd2270(int owner, UnitList *input, int x, int y, int flag) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = makeRecord(0, 0, (unsigned char)owner);
        if (r) {
            append(r);
            if (g_fileRecordList0.head) {
                r = makeRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append(r);
                }
            }
        }
    }
    FileRecord *r = makeRecord(3, 6, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(OrdersFlagXY, r).x = (short)x;
        ORDERS_PAYLOAD(OrdersFlagXY, r).y = (short)y;
        ORDERS_PAYLOAD(OrdersFlagXY, r).flag = (unsigned char)flag;
        append(r);
    }
}

}

// Retail RVA 0xd2440; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d2440 {

static inline FileRecord *makeRecord(unsigned char kind, unsigned char subtype, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = subtype;
    r->flags = owner;
    return r;
}
static inline void append(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd2440(int owner, UnitList *input, int x, int y, int flag) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = makeRecord(0, 0, (unsigned char)owner);
        if (r) {
            append(r);
            if (g_fileRecordList0.head) {
                r = makeRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append(r);
                }
            }
        }
    }
    FileRecord *r = makeRecord(5, 6, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(OrdersXYFlag, r).x = (short)x;
        ORDERS_PAYLOAD(OrdersXYFlag, r).y = (short)y;
        ORDERS_PAYLOAD(OrdersXYFlag, r).flag = (unsigned char)flag;
        append(r);
    }
}

}

// Retail RVA 0xd5f50; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d5f50 {

static inline FileRecord *makeRecord(unsigned char kind, unsigned char subtype, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = subtype;
    r->flags = owner;
    return r;
}
static inline void append(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd5f50(int owner, UnitList *input, int value, int x, int y) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = makeRecord(0, 0, (unsigned char)owner);
        if (r) {
            append(r);
            if (g_fileRecordList0.head) {
                r = makeRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append(r);
                }
            }
        }
    }
    FileRecord *r = makeRecord(59, 8, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(OrdersValueXY, r).value = value;
        ORDERS_PAYLOAD(OrdersValueXY, r).x = (short)x;
        ORDERS_PAYLOAD(OrdersValueXY, r).y = (short)y;
        append(r);
    }
}

}

// Retail RVA 0xd3ae0; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d3ae0 {

static inline FileRecord *makeRecord(unsigned char kind, unsigned char subtype, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = subtype;
    r->flags = owner;
    return r;
}
static inline void append(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd3ae0(int owner, UnitList *input, int value) {
    if (value == -1) return;
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = makeRecord(0, 0, (unsigned char)owner);
        if (r) {
            append(r);
            if (g_fileRecordList0.head) {
                r = makeRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append(r);
                }
            }
        }
    }
    FileRecord *r = makeRecord(30, 1, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(OrdersFlagXY, r).flag = (unsigned char)value;
        append(r);
    }
}

}

// Retail RVA 0xd2e90; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d2e90 {

static inline FileRecord *makeRecord(unsigned char kind, unsigned char subtype, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = subtype;
    r->flags = owner;
    return r;
}
static inline void append(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd2e90(int owner, UnitList *input, unsigned value, int flag) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = makeRecord(0, 0, (unsigned char)owner);
        if (r) {
            append(r);
            if (g_fileRecordList0.head) {
                r = makeRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append(r);
                }
            }
        }
    }
    FileRecord *r = makeRecord(6, 8, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(OrdersValueFlag, r).value = value;
        ORDERS_PAYLOAD(OrdersValueFlag, r).flag = (unsigned char)flag;
        append(r);
    }
}

}

// Retail RVA 0xd3050; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d3050 {

static inline FileRecord *makeRecord(unsigned char kind, unsigned char subtype, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = subtype;
    r->flags = owner;
    return r;
}
static inline void append(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd3050(int owner, UnitList *input, int value, int flag) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = makeRecord(0, 0, (unsigned char)owner);
        if (r) {
            append(r);
            if (g_fileRecordList0.head) {
                r = makeRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append(r);
                }
            }
        }
    }
    FileRecord *r = makeRecord(7, 8, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(OrdersValueFlag, r).value = value;
        ORDERS_PAYLOAD(OrdersValueFlag, r).flag = (unsigned char)flag;
        append(r);
    }
}

}

// Retail RVA 0xd3920; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d3920 {

static inline FileRecord *makeRecord(unsigned char kind, unsigned char length, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) {
        r = g_fileRecordFreeList;
        g_fileRecordFreeList = r->next;
    } else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = length;
    r->flags = owner;
    return r;
}
static inline void append(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else {
        g_fileRecordChain1.tail->next = r;
        r = g_fileRecordChain1.tail->next;
    }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd3920(int owner, UnitList *input, int first, int second) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = makeRecord(0, 0, (unsigned char)owner);
        if (r) {
            append(r);
            if (g_fileRecordList0.head) {
                r = makeRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append(r);
                }
            }
        }
    }
    FileRecord *r = makeRecord(29, 2, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(OrdersBytePair, r).first = (unsigned char)first;
        ORDERS_PAYLOAD(OrdersBytePair, r).second = (unsigned char)second;
        append(r);
    }
}

}

// Retail RVA 0xd2cd0; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d2cd0 {

static inline FileRecord *newOrder(unsigned char kind, unsigned char size, unsigned char owner) {
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = record->next;
    } else record = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    // The pinned compiler preserves retail's writes before the caller's null test.
    record->next = 0;
    record->kind = kind;
    record->payloadSize = size;
    record->flags = owner;
    return record;
}
static inline void appendOrder(FileRecord *record) {
    record->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = record;
    else {
        g_fileRecordChain1.tail->next = record;
        record = g_fileRecordChain1.tail->next;
    }
    g_fileRecordChain1.tail = record;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd2cd0(int owner, UnitList *input, int value) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *record = newOrder(0, 0, (unsigned char)owner);
        if (record) {
            appendOrder(record);
            if (g_fileRecordList0.head) {
                record = newOrder(1, 12, (unsigned char)owner);
                if (record) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, record));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, record), &g_fileRecordList0);
                    appendOrder(record);
                }
            }
        }
    }
    FileRecord *record = newOrder(50, 4, (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(int, record) = value;
        appendOrder(record);
    }
}

}

// Retail RVA 0xd3210; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d3210 {

static inline FileRecord *allocateRecord(unsigned char kind, unsigned char length, unsigned char owner) {
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = record->next;
    } else record = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    record->next = 0;
    record->kind = kind;
    record->payloadSize = length;
    record->flags = owner;
    return record;
}
static inline void appendRecord(FileRecord *record) {
    record->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = record;
    else {
        g_fileRecordChain1.tail->next = record;
        record = g_fileRecordChain1.tail->next;
    }
    g_fileRecordChain1.tail = record;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd3210(int owner, UnitList *input, int value) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *record = allocateRecord(0, 0, (unsigned char)owner);
        if (record) {
            appendRecord(record);
            if (g_fileRecordList0.head) {
                record = allocateRecord(1, 12, (unsigned char)owner);
                if (record) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, record));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, record), &g_fileRecordList0);
                    appendRecord(record);
                }
            }
        }
    }
    FileRecord *record = allocateRecord(28, 1, (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(unsigned char, record) = (unsigned char)value;
        appendRecord(record);
    }
}

}

// Retail RVA 0xd33d0; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d33d0 {

static inline FileRecord *NewRecord(unsigned char kind, unsigned char size, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    // Retail initializes before the caller's null check. This depends on the
    // pinned VC4.2 profile retaining that check after these stores.
    r->next = 0;
    r->kind = kind;
    r->payloadSize = size;
    r->flags = owner;
    return r;
}
static inline void AppendRecord(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd33d0(int owner, UnitList *input, int value) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = NewRecord(0, 0, (unsigned char)owner);
        if (r) {
            AppendRecord(r);
            if (g_fileRecordList0.head) {
                r = NewRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    AppendRecord(r);
                }
            }
        }
    }
    FileRecord *r = NewRecord(27, 1, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(unsigned char, r) = (unsigned char)value;
        AppendRecord(r);
    }
}

}

// Retail RVA 0xd3590; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d3590 {

static inline FileRecord *make_record(unsigned char kind, unsigned char subtype, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = subtype;
    r->flags = owner;
    return r;
}
static inline void append_record(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd3590(int owner, UnitList *input, int flag) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = make_record(0, 0, (unsigned char)owner);
        if (r) {
            append_record(r);
            if (g_fileRecordList0.head) {
                r = make_record(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append_record(r);
                }
            }
        }
    }
    FileRecord *r = make_record(26, 1, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(unsigned char, r) = (unsigned char)flag;
        append_record(r);
    }
}

}

// Retail RVA 0xd3fa0; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d3fa0 {

static inline FileRecord *make_record(unsigned char kind, unsigned char size, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    // Retail initializes before testing the returned pointer. This relies on
    // the pinned VC4.2 profile retaining the caller's subsequent null test.
    r->next = 0;
    r->kind = kind;
    r->payloadSize = size;
    r->flags = owner;
    return r;
}
static inline void enqueue(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd3fa0(int owner, UnitList *input, int value) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = make_record(0, 0, (unsigned char)owner);
        if (r) {
            enqueue(r);
            if (g_fileRecordList0.head) {
                r = make_record(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    enqueue(r);
                }
            }
        }
    }
    FileRecord *r = make_record(21, 1, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(unsigned char, r) = (unsigned char)value;
        enqueue(r);
    }
}

}

// Retail RVA 0xd4450; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d4450 {

static inline FileRecord *allocateRecord(unsigned char kind, unsigned char bytes, unsigned char owner) {
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = record->next;
    } else record = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    // Retail initializes before testing the returned address. Preserve the
    // pinned VC4.2 behavior; allocation failure is not a supported path.
    record->next = 0;
    record->kind = kind;
    record->payloadSize = bytes;
    record->flags = owner;
    return record;
}
static inline void appendRecord(FileRecord *record) {
    record->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = record;
    else {
        g_fileRecordChain1.tail->next = record;
        record = g_fileRecordChain1.tail->next;
    }
    g_fileRecordChain1.tail = record;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd4450(int owner, UnitList *input, int value) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *record = allocateRecord(0, 0, (unsigned char)owner);
        if (record) {
            appendRecord(record);
            if (g_fileRecordList0.head) {
                record = allocateRecord(1, 12, (unsigned char)owner);
                if (record) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, record));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, record), &g_fileRecordList0);
                    appendRecord(record);
                }
            }
        }
    }
    FileRecord *record = allocateRecord(31, 4, (unsigned char)owner);
    if (record) {
        ORDERS_PAYLOAD(int, record) = value;
        appendRecord(record);
    }
}

}

// Retail RVA 0xd4610; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d4610 {

static inline FileRecord *makeRecord(unsigned char kind, unsigned char subtype, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = subtype;
    r->flags = owner;
    return r;
}
static inline void append(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd4610(int owner, UnitList *input, int value) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = makeRecord(0, 0, (unsigned char)owner);
        if (r) {
            append(r);
            if (g_fileRecordList0.head) {
                r = makeRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append(r);
                }
            }
        }
    }
    FileRecord *r = makeRecord(32, 4, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(int, r) = value;
        append(r);
    }
}

}

// Retail RVA 0xd5330; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d5330 {

static inline FileRecord *makeRecord(unsigned char kind, unsigned char subtype, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = subtype;
    r->flags = owner;
    return r;
}
static inline void append(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd5330(int owner, UnitList *input, unsigned value) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = makeRecord(0, 0, (unsigned char)owner);
        if (r) {
            append(r);
            if (g_fileRecordList0.head) {
                r = makeRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append(r);
                }
            }
        }
    }
    FileRecord *r = makeRecord(0x34, 4, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(unsigned, r) = value;
        append(r);
    }
}

}

// Retail RVA 0xd54f0; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d54f0 {

static inline FileRecord *makeRecord(unsigned char kind, unsigned char subtype, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = subtype;
    r->flags = owner;
    return r;
}
static inline void append(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd54f0(int owner, UnitList *input, unsigned value) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = makeRecord(0, 0, (unsigned char)owner);
        if (r) {
            append(r);
            if (g_fileRecordList0.head) {
                r = makeRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append(r);
                }
            }
        }
    }
    FileRecord *r = makeRecord(0x45, 4, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(unsigned, r) = value;
        append(r);
    }
}

}

// Retail RVA 0xd56b0; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d56b0 {

static inline FileRecord *makeRecord(unsigned char kind, unsigned char subtype, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = subtype;
    r->flags = owner;
    return r;
}
static inline void append(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd56b0(int owner, UnitList *input, unsigned int value) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = makeRecord(0, 0, (unsigned char)owner);
        if (r) {
            append(r);
            if (g_fileRecordList0.head) {
                r = makeRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append(r);
                }
            }
        }
    }
    FileRecord *r = makeRecord(0x46, 4, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(unsigned, r) = value;
        append(r);
    }
}

}

// Retail RVA 0xd5870; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d5870 {

static inline FileRecord *makeRecord(unsigned char kind, unsigned char subtype, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = subtype;
    r->flags = owner;
    return r;
}
static inline void append(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd5870(int owner, UnitList *input, unsigned value) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = makeRecord(0, 0, (unsigned char)owner);
        if (r) {
            append(r);
            if (g_fileRecordList0.head) {
                r = makeRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append(r);
                }
            }
        }
    }
    FileRecord *r = makeRecord(0x37, 4, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(unsigned, r) = value;
        append(r);
    }
}

}

// Retail RVA 0xd5a30; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d5a30 {

static inline FileRecord *makeRecord(unsigned char kind, unsigned char subtype, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = subtype;
    r->flags = owner;
    return r;
}
static inline void append(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd5a30(int owner, UnitList *input, int value) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = makeRecord(0, 0, (unsigned char)owner);
        if (r) {
            append(r);
            if (g_fileRecordList0.head) {
                r = makeRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append(r);
                }
            }
        }
    }
    FileRecord *r = makeRecord(0x38, 4, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(int, r) = value;
        append(r);
    }
}

}

// Retail RVA 0xd6280; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d6280 {

static inline FileRecord *makeRecord(unsigned char kind, unsigned char subtype, unsigned char owner) {
    FileRecord *r;
    if (g_fileRecordFreeList) { r = g_fileRecordFreeList; g_fileRecordFreeList = r->next; }
    else r = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    r->next = 0;
    r->kind = kind;
    r->payloadSize = subtype;
    r->flags = owner;
    return r;
}
static inline void append(FileRecord *r) {
    r->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = r;
    else { g_fileRecordChain1.tail->next = r; r = g_fileRecordChain1.tail->next; }
    g_fileRecordChain1.tail = r;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd6280(int owner, UnitList *input, int flag) {
    if (!input) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *r = makeRecord(0, 0, (unsigned char)owner);
        if (r) {
            append(r);
            if (g_fileRecordList0.head) {
                r = makeRecord(1, 12, (unsigned char)owner);
                if (r) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, r));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, r), &g_fileRecordList0);
                    append(r);
                }
            }
        }
    }
    FileRecord *r = makeRecord(62, 1, (unsigned char)owner);
    if (r) {
        ORDERS_PAYLOAD(OrdersFlagXY, r).flag = (unsigned char)flag;
        append(r);
    }
}

}

// Retail RVA 0xd2970; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d2970 {

static inline void *allocate_node() {
    if (g_fileRecordFreeList) {
        void *p = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
        return p;
    }
    return Game_Allocate(sizeof(FileRecord));
}
static inline FileRecord *take_node(unsigned char kind, unsigned char size, unsigned char actor) {
    FileRecord *p = (FileRecord *)allocate_node();
    // These stores precede the consumer's null test in the pinned retail code.
    // Rely on VC4.2 retaining that ordering; other profiles need separate review.
    p->next = 0;
    p->kind = kind;
    p->payloadSize = size;
    p->flags = actor;
    return p;
}
static inline void append_node(FileRecord *p) {
    p->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = p;
    else {
        g_fileRecordChain1.tail->next = p;
        p = g_fileRecordChain1.tail->next;
    }
    g_fileRecordChain1.tail = p;
    ++g_fileRecordChain1.count;
}
extern "C" void __fastcall provisional_Orders_c_routine_at_0xd2970(unsigned int actor, UnitList *list) {
    if (!list) Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(list, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, list);
        FileRecord *p = take_node(0, 0, actor);
        if (p) {
            append_node(p);
            if (g_fileRecordList0.head) {
                p = take_node(1, 12, actor);
                if (p) {
                    UnitList_Init(&ORDERS_PAYLOAD(UnitList, p));
                    UnitList_AppendList(&ORDERS_PAYLOAD(UnitList, p), &g_fileRecordList0);
                    append_node(p);
                }
            }
        }
    }
    FileRecord *p = take_node(48, 0, actor);
    if (p) append_node(p);
}

}

// Retail RVA 0xd3cb0; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d3cb0 {


static inline FileRecord *obtainRecord()
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    }
    else
        record = static_cast<FileRecord *>(Game_Allocate(sizeof(FileRecord)));
    return record;
}

static inline FileRecord *allocateRecord(unsigned kind, unsigned size, unsigned flags)
{
    FileRecord *record = obtainRecord();
    // Retail initializes before callers test the returned pointer. Preserve
    // this pinned-VC4.2 source behavior; null allocation is not a safe path.
    record->next = 0;
    record->kind = static_cast<unsigned char>(kind);
    record->payloadSize = static_cast<unsigned char>(size);
    record->flags = static_cast<unsigned char>(flags);
    return record;
}

static inline void appendRecord(FileRecord *record)
{
    record->next = 0;
    if (!g_fileRecordChain1.tail)
        g_fileRecordChain1.head = record;
    else {
        g_fileRecordChain1.tail->next = record;
        record = g_fileRecordChain1.tail->next;
    }
    g_fileRecordChain1.tail = record;
    ++g_fileRecordChain1.count;
}

extern "C" void __fastcall provisional_Orders_c_routine_at_0xd3cb0(unsigned flags, UnitList *list)
{
    if (!list)
        Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(list, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, list);
        FileRecord *record = allocateRecord(0, 0, flags);
        if (record) {
            appendRecord(record);
            if (g_fileRecordList0.head) {
                FileRecord *copyRecord = allocateRecord(1, 12, flags);
                if (copyRecord) {
                    UnitList *payload = reinterpret_cast<UnitList *>(copyRecord->payload);
                    UnitList_Init(payload);
                    UnitList_AppendList(payload, &g_fileRecordList0);
                    appendRecord(copyRecord);
                }
            }
        }
    }
    FileRecord *record = allocateRecord(53, 0, flags);
    if (record)
        appendRecord(record);
}

}

// Retail RVA 0xd50e0; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d50e0 {


// Pinned VC4.2 preserves these initialization stores before the caller null test.
// A null allocation is not a portable defined execution path; see trials.md.
static inline FileRecord *allocateRecord(unsigned kind, unsigned size, unsigned flags)
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    } else
        record = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    record->next = 0;
    record->kind = (unsigned char)kind;
    record->payloadSize = (unsigned char)size;
    record->flags = (unsigned char)flags;
    return record;
}

static inline void appendRecord(FileRecord *record)
{
    record->next = 0;
    if (!g_fileRecordChain1.tail)
        g_fileRecordChain1.head = record;
    else {
        g_fileRecordChain1.tail->next = record;
        record = g_fileRecordChain1.tail->next;
    }
    g_fileRecordChain1.tail = record;
    ++g_fileRecordChain1.count;
}

extern "C" void __fastcall provisional_Orders_c_routine_at_0xd50e0(unsigned flags, UnitList *list)
{
    if (!list)
        Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(list, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, list);
        FileRecord *record = allocateRecord(0, 0, flags);
        if (record) {
            appendRecord(record);
            if (g_fileRecordList0.head) {
                FileRecord *record = allocateRecord(1, 12, flags);
                if (record) {
                    UnitList *payload = (UnitList *)record->payload;
                    UnitList_Init(payload);
                    UnitList_AppendList(payload, &g_fileRecordList0);
                    appendRecord(record);
                }
            }
        }
    }
    FileRecord *record = allocateRecord(33, 0, flags);
    if (record)
        appendRecord(record);
}

}

// Retail RVA 0xd5bf0; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d5bf0 {


static inline FileRecord *allocateRecord(unsigned kind, unsigned size, unsigned flags)
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = record->next;
    }
    else
        record = static_cast<FileRecord *>(Game_Allocate(sizeof(FileRecord)));
    // The pinned compiler retains caller null tests after these stores, as retail
    // does. A null allocation is not a supported runtime input to these stores.
    record->next = 0;
    record->kind = static_cast<unsigned char>(kind);
    record->payloadSize = static_cast<unsigned char>(size);
    record->flags = static_cast<unsigned char>(flags);
    return record;
}

static inline void appendRecord(FileRecordList *list, FileRecord *record, FileRecord *nullLink)
{
    record->next = nullLink;
    if (!list->tail)
        list->head = record;
    else {
        list->tail->next = record;
        record = list->tail->next;
    }
    unsigned count = list->count + 1;
    list->tail = record;
    list->count = count;
}

extern "C" void __fastcall provisional_Orders_c_routine_at_0xd5bf0(unsigned flags, UnitList *input)
{
    if (!input)
        Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(input, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, input);
        FileRecord *first = allocateRecord(0, 0, flags);
        if (first) {
            appendRecord(&g_fileRecordChain1, first, 0);
            if (g_fileRecordList0.head) {
                FileRecord *second = allocateRecord(1, 12, flags);
                if (second) {
                    UnitList *payload = reinterpret_cast<UnitList *>(second->payload);
                    UnitList_Init(payload);
                    UnitList_AppendList(payload, &g_fileRecordList0);
                    appendRecord(&g_fileRecordChain1, second, 0);
                }
            }
        }
    }
    FileRecord *last = allocateRecord(57, 0, flags);
    if (last)
        appendRecord(&g_fileRecordChain1, last, 0);
}

}

// Retail RVA 0xd5da0; retained inline helper scopes preserve VC4.2 allocation.
namespace Orders_d5da0 {


static inline FileRecord *allocateRecord(unsigned kind, unsigned size, unsigned flags)
{
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    }
    else
        record = static_cast<FileRecord *>(Game_Allocate(sizeof(FileRecord)));
    record->next = 0;
    record->kind = static_cast<unsigned char>(kind);
    record->payloadSize = static_cast<unsigned char>(size);
    record->flags = static_cast<unsigned char>(flags);
    return record;
}

static inline void appendRecord(FileRecord *record)
{
    {
        record->next = 0;
        if (!g_fileRecordChain1.tail)
            g_fileRecordChain1.head = record;
        else {
            g_fileRecordChain1.tail->next = record;
            record = g_fileRecordChain1.tail->next;
        }
        g_fileRecordChain1.tail = record;
        ++g_fileRecordChain1.count;
    }
}

extern "C" void __fastcall provisional_Orders_c_routine_at_0xd5da0(unsigned flags, const UnitList *source)
{
    if (!source)
        Game_Assert(177, ordersPath_1fc188, ordersCondition_1fc178);
    if (!UnitList_Equals(source, &g_fileRecordList0)) {
        UnitList_Reset(&g_fileRecordList0);
        UnitList_AppendList(&g_fileRecordList0, source);
        FileRecord *marker = allocateRecord(0, 0, flags);
        if (marker) {
          appendRecord(marker);
          if (g_fileRecordList0.head) {
            FileRecord *record = allocateRecord(1, 12, flags);
            if (record) {
                UnitList *payload = reinterpret_cast<UnitList *>(record->payload);
                UnitList_Init(payload);
                UnitList_AppendList(payload, &g_fileRecordList0);
                appendRecord(record);
            }
        }
      }
    }
    FileRecord *last = allocateRecord(58, 0, flags);
    if (last)
        appendRecord(last);
}

}
