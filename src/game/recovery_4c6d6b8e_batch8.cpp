#include <stdio.h>
#include "orders_payload_views.h"
#include "retail_strings.h"
#include "ui_list_base.h"

extern "C" {
int __fastcall provisional_Shared_simulation_tick_getter_071b80();
extern const char *g_ordersCommandNames[]; // RVA 0x1fbc48
extern const char g_ordersInvalidName[]; // RVA 0x1fc714
extern const char g_ordersLogFormat[]; // RVA 0x1fc71c
#ifndef DR_PORT_NATIVE
__declspec(dllimport) int __cdecl fprintf(void *, const char *, ...);
#endif
#ifndef DR_PORT_NATIVE
__declspec(dllimport) int __cdecl fflush(void *);
#endif
}

// GOG DKREIGN.EXE RVA 0xd0160, queue provisional_sub_d0160.
extern "C" void __fastcall Orders_LogRecord(FILE *stream, const FileRecord *record) {
    const char *name = record->kind < 72 ? g_ordersCommandNames[record->kind] : DR_STR(g_ordersInvalidName, "INVALID");
    fprintf(stream, DR_STR(g_ordersLogFormat, "ORDER: (%8d) %20s [%4d], %4d, [%d]\n"),
            provisional_Shared_simulation_tick_getter_071b80(), name, (unsigned)record->kind, (unsigned)record->payloadSize, (unsigned)record->flags);
    fflush(stream);
}

// Retail writes header before the null guard; pinned VC4.2 preserves this order.
static inline FileRecord *allocateOrderRecord(unsigned char kind, unsigned char size, unsigned char team) {
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = record->next;
    } else record = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    record->next = 0;
    record->kind = kind;
    record->payloadSize = size;
    record->flags = team;
    return record;
}
static inline void appendOrderRecord(FileRecord *record) {
    record->next = 0;
    if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = record;
    else {
        g_fileRecordChain1.tail->next = record;
        record = g_fileRecordChain1.tail->next;
    }
    g_fileRecordChain1.tail = record;
    ++g_fileRecordChain1.count;
}
// GOG DKREIGN.EXE RVA 0xd1990, queue provisional_sub_d1990.
extern "C" void __fastcall Orders_QueueCommandNine(unsigned char team) {
    FileRecord *record = allocateOrderRecord(9, 0, team);
    if (record) appendOrderRecord(record);
}
struct OrdersByteAndCoordinates {
    unsigned char mode, reserved;
    short x, y, value;
};
// GOG DKREIGN.EXE RVA 0xd1a00, queue provisional_sub_d1a00.
extern "C" void __fastcall Orders_QueueCommandEight(unsigned char team, unsigned char mode, int x, int y, int value) {
    FileRecord *record = allocateOrderRecord(8, 8, team);
    if (record) {
        OrdersByteAndCoordinates &payload = ORDERS_PAYLOAD(OrdersByteAndCoordinates, record);
        payload.mode = mode;
        payload.x = (short)x;
        payload.y = (short)y;
        payload.value = (short)value;
        appendOrderRecord(record);
    }
}
// GOG DKREIGN.EXE RVA 0xd6200, queue provisional_sub_d6200.
extern "C" void __fastcall Orders_QueueCommandSixtyOne(int value) {
    unsigned char team = (unsigned char)g_viewTeam;
    FileRecord *record = allocateOrderRecord(61, 4, team);
    if (record) {
        ORDERS_PAYLOAD(int, record) = value;
        appendOrderRecord(record);
    }
}

struct SelectionTargetDispatch {
    virtual void reservedMethod0();
    virtual void reservedMethod1();
    virtual void reservedMethod2();
    virtual void reservedMethod3();
    virtual void reservedMethod4();
    virtual void reservedMethod5();
    virtual void reservedMethod6();
    virtual void reservedMethod7();
    virtual void reservedMethod8();
    virtual void reservedMethod9();
    virtual void reservedMethod10();
    virtual void reservedMethod11();
    virtual void reservedMethod12();
    virtual void reservedMethod13();
    virtual void reservedMethod14();
    virtual void reservedMethod15();
    virtual void reservedMethod16();
    virtual void SetSelection(unsigned index);
    virtual void reservedMethod18();
    virtual void reservedMethod19();
    virtual void reservedMethod20();
    virtual void reservedMethod21();
    virtual void reservedMethod22();
    virtual void reservedMethod23();
    virtual void reservedMethod24();
    virtual void SetPageStart(unsigned index);
};
// Lane-local prefix: unknown bytes retained; existing UiListBase/UiListItem
// supply the shared list selection and linked-item fields. Full dialog identity unknown.
struct EditorSelectionPanel {
    unsigned char unknownPrefix[0x48];
    UiListBase *choices;
    UiListBase *target;
    unsigned char unknownControls[0x11c - 0x50];
    unsigned pageIndex;
    unsigned char unknownState[0x134 - 0x120];
    unsigned selectionMask;
    void ApplyPageSelection(int sender, int eventType, int eventData);
    void UpdateSelectionMask(int sender, int eventType, int eventData);
};
// GOG DKREIGN.EXE RVA 0xe39a0, queue provisional_sub_e39a0.
void EditorSelectionPanel::ApplyPageSelection(int sender, int eventType, int eventData) {
    if (eventType == 12) {
        SelectionTargetDispatch *dispatch = (SelectionTargetDispatch *)target;
        dispatch->SetSelection((pageIndex << 4) + (target->selectedIndex & 15));
        dispatch = (SelectionTargetDispatch *)target;
        dispatch->SetPageStart(pageIndex << 4);
    }
}
// GOG DKREIGN.EXE RVA 0xe39f0, queue provisional_sub_e39f0.
void EditorSelectionPanel::UpdateSelectionMask(int sender, int eventType, int eventData) {
    if (eventType == 12) {
        unsigned index = 0;
        selectionMask = 0;
        int selected = choices->selectedIndex;
        UiListItem *item = choices->itemListHead;
        while (item) {
            // x86 masks shift counts to five bits; explicit mask makes this defined.
            if ((item->itemFlags & 1) || (unsigned)selected == index)
                selectionMask |= 1u << (index & 31);
            item = item ? item->next : 0;
            ++index;
        }
    }
}
