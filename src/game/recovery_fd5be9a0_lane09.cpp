// GOG 2.1.0.46 DKREIGN.EXE; vc42-squad. RVA provenance below.
#include "unit.h"
extern "C" void __fastcall provisional_sub_a0e40(SquadMember *);
extern "C" void __fastcall Unit_TriggerSpecialAction(SquadMember *);
// Orders.c callbacks, queue provisional_sub_cff50 / provisional_sub_cff60.
extern "C" void __fastcall Orders_ClearQueuedOrder(SquadMember *unit) {
    unit->queuedOrderType = 0;
    provisional_sub_a0e40(unit);
}
extern "C" void __fastcall Orders_TriggerSpecialAction(SquadMember *unit) {
    Unit_TriggerSpecialAction(unit);
}
extern "C" void __fastcall Interface_EmptyProgressHook();
struct OrdersProgressContext { unsigned char unknown[8]; void *progress; };
// RVA 0xd0130, queue provisional_sub_d0130. Retail loads +8 even though
// the currently recovered target (0xad390) is empty; preserve that read.
extern "C" void __fastcall Orders_NotifyProgress(OrdersProgressContext *context) {
    typedef void (__fastcall *ProgressHook)(void *);
    ((ProgressHook)Interface_EmptyProgressHook)(context->progress);
}
// RVA 0xdcf70/90/a0 and 0xea3c0: zero-return callbacks, one stack
// argument removed. ECX receiver and argument meanings remain unknown.
struct EditorDefaultCallbacks {
    int QueryPrimary(void *); int QuerySecondary(void *); int QueryTertiary(void *);
};
int EditorDefaultCallbacks::QueryPrimary(void *) { return 0; }
int EditorDefaultCallbacks::QuerySecondary(void *) { return 0; }
int EditorDefaultCallbacks::QueryTertiary(void *) { return 0; }
struct EditorBrushCallbacks { int Query(void *); };
int EditorBrushCallbacks::Query(void *) { return 0; }
extern "C" { extern const void *g_uiListNodeVtable[]; extern const void *g_panelLinkVtable[]; }
struct UiListNode { const void *const *vtable; UiListNode *prev, *next; ~UiListNode(); };
// RVA 0xe5f90, existing ??1UiListNode@@QAE@XZ.
UiListNode::~UiListNode() { vtable = g_uiListNodeVtable; }
struct PanelLink { const void *const *vtable; PanelLink *nextSibling, *firstChild, *parent; ~PanelLink(); };
// RVA 0xe6180, existing ??1PanelLink@@QAE@XZ.
PanelLink::~PanelLink() { vtable = g_panelLinkVtable; }
struct PanelRect { const void *const *vtable; int left, top, width, height; };
struct Panel : PanelLink, PanelRect { unsigned flags; };
struct MenuPanel : Panel { void SetActiveFlag(); void ClearActiveFlag(); };
// RVA 0xe6070/80, queue provisional_sub_e6070 / provisional_sub_e6080.
// Panel flags +0x24 established by MenuPanel constructors e5fd0/e61c0.
void MenuPanel::SetActiveFlag() { flags |= 1; }
void MenuPanel::ClearActiveFlag() { flags &= ~1u; }
// RVA 0xdde60, queue provisional_sub_dde60. The same event-12 path
// as MapEditor_HandleCloseEvent (0xdd210). g_mapEditorDialog 0x30e98c
// is g_mapEditor (0x30e928) +0x64, independently identifying the field.
// Virtual signature follows src/map_editor_handle_close_event.cpp.
struct MapEditorDialog {
    virtual void Reserved0();
    virtual void Reserved1();
    virtual void Reserved2();
    virtual void Reserved3();
    virtual void Reserved4();
    virtual void Reserved5();
    virtual void Reserved6();
    virtual void Reserved7();
    virtual void Reserved8();
    virtual void Reserved9();
    virtual void Reserved10();
    virtual void Reserved11();
    virtual void Reserved12();
    virtual void Reserved13();
    virtual void Reserved14();
    virtual void Dismiss();
};
struct MapEditor {
    unsigned char unknownBeforeDialog[0x64];
    MapEditorDialog *dialog;
    void SetActiveTool(int);
    void HandleDialogEvent(void *, int eventId, int);
};
void MapEditor::HandleDialogEvent(void *, int eventId, int) {
    if (eventId == 12) {
        SetActiveTool(0);
        dialog->Dismiss();
    }
}
