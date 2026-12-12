#ifndef DR_MULTIMENU_ACTIVENET_LAYOUT_H
#define DR_MULTIMENU_ACTIVENET_LAYOUT_H

#include "dr_types.h"
/*
 * Canonical shared layout and extern declarations for the three held
 * MultiMenuActiveNet VC4.2 /GX C++ EH routines in GOG 2.1.0.46 DKREIGN.EXE
 * (mm_anet.cpp):
 *   - 0x156320  @MultiMenuActiveNet_BuildPanels@4
 *               full EH extent 24,150 B [0x156320, 0x15c176), handler 0x15c15c,
 *               FuncInfo 0x1bcca8 (maxState=247, pUnwindMap=0x5bccc8)
 *   - 0x15cc10  @MultiMenuActiveNet_OnCreateRoomButton@12
 *               full EH extent 4,872 B  [0x15cc10, 0x15df18), handler 0x15df01,
 *               FuncInfo 0x1bd550 (maxState=46, pUnwindMap=0x5bd570)
 *   - 0x1602a0  @MultiMenuActiveNet_SendChatLine@4
 *               full EH extent 4,464 B  [0x1602a0, 0x161410), handler 0x1613f9,
 *               FuncInfo 0x1bda50 (maxState=49, pUnwindMap=0x5bda70)
 *
 * Also declares the companion chat-edit callback registered by 0x156320 at
 * retail site 0x15ad51:
 *   - 0x15f720  @MultiMenuActiveNet_OnChatEditEvent@12
 *               full EH extent 133 B [0x15f720, 0x15f7a5), handler 0x15f793,
 *               FuncInfo 0x1bd8e0 (maxState=1, pUnwindMap=0x5bd900)
 *
 * Existing headers include/editor_string.h, include/mm_screen_manager.h,
 * include/ui_bitmap.h, include/tiedit.h, include/ui_menu_widget.h,
 * include/active_net_layout.h, and include/mm_anet_layout.h are preserved
 * untouched so admitted anchor TUs retain their pinned VC4.2 codegen.
 */

#include <stddef.h>
#include "active_net_layout.h"
#include "mm_anet_layout.h"

/* Observed ActiveNet chat mode toggle values in _g_activeNetPrivateChatMode (0x30f6a8). */
enum MultiMenuActiveNetChatMode {
    DR_ACTIVENET_CHAT_PUBLIC  = 0,
    DR_ACTIVENET_CHAT_PRIVATE = 1
};

/* Observed TiEdit event code dispatched to @MultiMenuActiveNet_OnChatEditEvent@12 (0x15f720). */
enum MultiMenuActiveNetUiEvent {
    DR_ACTIVENET_EVENT_EDIT_COMMIT = 0x13
};

/*
 * Shared ActiveNet screen / lobby globals verified in 0x156320, 0x15cc10,
 * 0x15f720, and 0x1602a0 (GOG 2.1.0.46 DKREIGN.EXE).
 * Note: _g_activeNetCreateName (0x30f9c8, +0x08 length at 0x30f9d0),
 * _g_activeNetCreatePassword (0x30f9d4), _g_mmEditPrimaryButton (0x30f9e0),
 * _g_mmEditAlternateButton (0x30f9e4), _g_mmActiveNetScreen (0x30f688),
 * and _g_anetUiManager_30f6b0 (0x30f6b0) are declared in mm_anet_layout.h.
 */
extern "C" {
extern MmAnetTiStaticLayout *g_activeNetMessagesLabel;      /* RVA 0x30f690: "Messages" label widget */
extern void *g_anetUnjoinableSessionList;                   /* RVA 0x30f698: unjoinable/room list widget */
extern void *g_activeNetGameList;                           /* RVA 0x30f69c: active game list widget */
extern void *g_anetPlayerListWindow;                        /* RVA 0x30f6a0: player list widget */
extern void *g_uiActiveFocusTarget;                         /* RVA 0x30f6a4: active focus target */
extern int g_activeNetPrivateChatMode;                      /* RVA 0x30f6a8: 0=Public, 1=Private chat toggle */
extern void *g_mmSelectEditText;                            /* RVA 0x30f6ac: ActiveNet chat TiEdit input box */
extern void *g_activeNetCreateRoomPasswordEdit;             /* RVA 0x30f9e8: Create Room password TiEdit */

/* Callbacks / entry points in mm_anet.cpp */
int __fastcall MultiMenuActiveNet_OnChatEditEvent(void *widget, int eventCode, void *eventArg); /* RVA 0x15f720 */
void __fastcall MultiMenuActiveNet_SendChatLine(void *chatEdit);                                /* RVA 0x1602a0 */
}

/*
 * ActiveNet create-room credential pair in .bss (0x30f9c8..0x30f9df).
 * Retail 0x15dc24 reads ds:0x70f9d0 (_g_activeNetCreateName + 0x08 = length)
 * and compares against minimum room name length 2.
 */
struct MultiMenuActiveNetCreateRoomCredentials {
    EditorString roomName;      /* +0x00..+0x0b (RVA 0x30f9c8, length at +0x08 = 0x30f9d0) */
    EditorString roomPassword;  /* +0x0c..+0x17 (RVA 0x30f9d4) */
};

/*
 * ActiveNet screen manager focus virtual call observed in 0x15f720 at 0x15f77d:
 *   - vtable +0x64 (slot 25): setFocus(widget, 1) on _g_mmScreenManager (0x30f44c)
 */
DR_I386_SIZE_CHECK(DrMmAnetCreateRoomCredsSizeCheck, sizeof(MultiMenuActiveNetCreateRoomCredentials) == 0x18);
DR_I386_SIZE_CHECK(DrMmAnetCreateRoomNameLenOffCheck, offsetof(MultiMenuActiveNetCreateRoomCredentials, roomName) + offsetof(EditorString, length) == 0x08);
DR_I386_SIZE_CHECK(DrMmAnetCreateRoomPasswordOffCheck, offsetof(MultiMenuActiveNetCreateRoomCredentials, roomPassword) == 0x0c);

#endif /* DR_MULTIMENU_ACTIVENET_LAYOUT_H */
