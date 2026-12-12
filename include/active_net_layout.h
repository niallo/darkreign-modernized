#ifndef DR_ACTIVE_NET_LAYOUT_H
#define DR_ACTIVE_NET_LAYOUT_H

#include "dr_types.h"
/*
 * Canonical ActiveNet UI and session-list layout declarations
 * (GOG 2.1.0.46 DKREIGN.EXE).
 *
 * Reconciles verified field offsets, subobject sizes, vtable slots,
 * and shared globals across admitted ActiveNet / MultiMenu anchor TUs:
 *   - src/anet_locked_item_ctor.cpp                         (0x1544d0, ANetSessionItem ctor, 0x14c B)
 *   - src/anet_player_item_ctor.cpp                         (0x1550e0, ANetPlayerListItem ctor, 0x17c B)
 *   - src/anetplayeritem_draw.cpp                           (0x155a90, ANetPlayerItem::Draw)
 *   - src/anet_request_player_list.cpp                      (0x1916f0, @Anet_RequestPlayerList@8)
 *   - src/anet_15c5c0.cpp                                   (0x15c5c0, @ActiveNet_Shutdown@0)
 *   - src/mmanet_on_room_popup_event.cpp                    (0x154150, @MmAnet_OnRoomPopupEvent@12)
 *   - src/mmanet_sessionpopupcallback.cpp                   (0x154d70, @MmAnet_SessionPopupCallback@12)
 *   - src/mmanet_query_session_players.cpp                  (0x1636a0, @MmAnet_QuerySessionPlayers@4)
 *   - src/mm_active_net_update.cpp                          (0x177cc0, @MultiMenu_ActiveNetUpdate@0)
 *   - src/mm_update_active_net_server_item.cpp              (0x177ce0, @MultiMenu_UpdateActiveNetServerItem@4)
 *   - src/multimenu_activenet_handle_select_server.cpp      (0x178070, @MultiMenuActiveNet_HandleSelectServer@12)
 *   - src/multimenu_main_handle_active_net.cpp              (0x16f070, @MultiMenuMain_HandleActiveNet@12)
 *   - src/multimenu_update_anet_player_item.cpp             (0x15cb20, @MultiMenu_UpdateANetPlayerItem@4)
 *   - src/active_net_destroy_create_credentials.cpp         (0x153670, ?DestroyGlobalTextPair@@YAXXZ)
 *   - src/activenet_destroy_join_password.cpp               (0x153730, ?ActiveNet_DestroyJoinPassword@@YAXXZ)
 *   - src/active_net_server_list_item_scalar_deleting_dtor.cpp (0x178250, ?ScalarDeletingDtor@ActiveNetServerListItem@@QAEPAXI@Z)
 * and the four held activenet vc42-cxx-eh units:
 *   - 0x155cc0 (@MultiMenuActiveNet_OnGamePulldownEvent@12, full EH extent 836 B [0x155cc0, 0x156004), FuncInfo 0x1bcc08)
 *   - 0x15df20 (@MultiMenuActiveNet_OnJoinRoomButton@12,    full EH extent 332 B [0x15df20, 0x15e06c), FuncInfo 0x1bd6e0)
 *   - 0x15f3e0 (@MultiMenuActiveNet_OnJoinGameButton@12,    full EH extent 397 B [0x15f3e0, 0x15f56d), FuncInfo 0x1bd8a8)
 *   - 0x15f7b0 (@MultiMenuActiveNet_OnChatMessage@12,       full EH extent 1094 B [0x15f7b0, 0x15fbf6), FuncInfo 0x1bd908)
 */

#include <stddef.h>

/*
 * Verified shared ActiveNet globals and .data string literals in config/bindings.json.
 * Note: include/editor_string.h and include/mm_screen_manager.h are intentionally
 * preserved unchanged to avoid perturbing VC4.2 compiler-internal EH label counters
 * in admitted anchor TUs.
 */
extern "C" {
extern void *g_anetUiManager_30f6b0;                 /* RVA 0x30f6b0: ActiveNet chat/status UiListBase widget */
extern unsigned char g_activeNetSelectedPlayer[0x24];/* RVA 0x30f714: 36-byte ANetPlayerInfo copied from item+0x158 */
extern void *g_activeNetGamePulldown;                /* RVA 0x30f938: 0xa4-byte "ActivNetGamePulldown" widget pointer */

/* 0x155cc0 (@MultiMenuActiveNet_OnGamePulldownEvent@12) .data string literals */
extern char g_activeNetPulldownIgnoreLabel[];        /* RVA 0x208f20: "Ignore" */
extern char g_activeNetIgnoringFmt[];                /* RVA 0x208f28: "Ignoring %s" */
extern char g_activeNetPulldownUnignoreLabel[];      /* RVA 0x208f64: "Unignore" */
extern char g_activeNetUnignoringFmt[];              /* RVA 0x208f70: "Unignoring %s" */
extern char g_activeNetPulldownPingLabel[];          /* RVA 0x208fb0: "Ping" */
extern char g_activeNetPingFmt[];                    /* RVA 0x208fb8: "%s : Ping %dms" */

/* 0x15f7b0 (@MultiMenuActiveNet_OnChatMessage@12) .data string literals */
extern char g_activeNetChatMultiThreadWarning[];     /* RVA 0x209c88: "Received a message whilst multi-threaded .. ignoring" */
extern char g_activeNetChatWrapDelimiters[];         /* RVA 0x209cc0: " .,;:!@#$%^&*-=+/\\|" */
extern char g_activeNetChatWrapDelimiterKey[];       /* RVA 0x209cd4: "WrapDelimiter" */
extern char g_activeNetPrivateChatFmt[];             /* RVA 0x209ce4: "%s> %s" */
extern char g_activeNetPublicChatFmt[];              /* RVA 0x209cec: "%s> %s" */
}

/*
 * 36-byte (0x24 B) ANetPlayerInfo descriptor.
 * Stored inline at ANetPlayerListItem+0x158 and copied via 9-dword rep movsd
 * into _g_activeNetSelectedPlayer (0x30f714) at retail RVA 0x1560ae.
 * Passed in ECX to:
 *   - @NetSession_GetPlayerData@4
 *   - @NetSession_GetPlayerName@4
 *   - @NetSession_GetPlayerLatency@4
 */
struct ANetPlayerInfoLayout {
    unsigned char raw[0x24];             /* +0x00..+0x23 */
};

/*
 * 95-byte (0x5f B) packed ANetSessionInfo descriptor.
 * Signed 16-bit sessionId sits at +0x0f (verified by movsx ecx, word ptr [esi+0x6b]
 * on ANetRoomListItem at 0x15e048 where ANetSessionInfo starts at +0x5c,
 * and on ANetSessionItem where ANetSessionInfo starts at +0xec).
 */
#pragma pack(push, 1)
struct ANetSessionInfoLayout {
    unsigned char prefix[0x0f];          /* +0x00..+0x0e */
    short sessionId;                     /* +0x0f..+0x10 (signed 16-bit session id) */
    unsigned char tail[0x4e];            /* +0x11..+0x5e */
};
#pragma pack(pop)

/*
 * ActiveNet room list item (size 0xbc).
 * Used in @MultiMenuActiveNet_OnJoinRoomButton@12 (0x15df20):
 *   - +0x04: intrusive next pointer (UiListItem)
 *   - +0x5c: 95-byte ANetSessionInfoLayout (sessionId at +0x6b)
 */
struct ANetRoomListItemLayout {
    const void **vtable;                 /* +0x00 */
    ANetRoomListItemLayout *next;        /* +0x04 */
    unsigned char uiListItemRest[0x54];  /* +0x08..+0x5b */
    ANetSessionInfoLayout session;       /* +0x5c..+0xba (+0x6b = sessionId) */
    unsigned char padBb;                 /* +0xbb */
};

/*
 * ActiveNet game/session list item (size 0x14c, ctor 0x1544d0 in src/anet_locked_item_ctor.cpp).
 * Used in @MultiMenuActiveNet_OnJoinGameButton@12 (0x15f3e0):
 *   - +0x00..+0x27: UiMenuWidget base (0x28 B)
 *   - +0x28:        itemStyle pointer
 *   - +0x2c..+0xeb: 4 UiBitmap subobjects (4 * 0x30 B = 0xc0 B)
 *   - +0xec..+0x14a: 95-byte ANetSessionInfoLayout (sessionId at +0xfb)
 */
struct ANetSessionItemLayout {
    unsigned char uiMenuWidget[0x28];    /* +0x00..+0x27 */
    void *itemStyle;                     /* +0x28 */
    unsigned char bitmaps[4 * 0x30];     /* +0x2c..+0xeb */
    ANetSessionInfoLayout sessionInfo;   /* +0xec..+0x14a (+0xfb = sessionId) */
    unsigned char pad14b;                /* +0x14b */
};

/*
 * ActiveNet player list item (size 0x17c, ctor 0x1550e0 in src/anet_player_item_ctor.cpp).
 *   - +0x00..+0x27: UiMenuWidget base (0x28 B)
 *   - +0x28:        fontStyle pointer
 *   - +0x2c..+0x37: EditorPoint (0x0c B)
 *   - +0x38..+0x157: 6 UiBitmap subobjects (6 * 0x30 B = 0x120 B)
 *   - +0x158..+0x17b: 36-byte ANetPlayerInfoLayout
 */
struct ANetPlayerListItemLayout {
    unsigned char uiMenuWidget[0x28];    /* +0x00..+0x27 */
    void *fontStyle;                     /* +0x28 */
    int position[3];                     /* +0x2c..+0x37 (EditorPoint) */
    unsigned char bitmaps[6 * 0x30];     /* +0x38..+0x157 */
    ANetPlayerInfoLayout playerInfo;     /* +0x158..+0x17b */
};

/*
 * ActiveNet game pulldown action item (size 0x4c).
 * Used in @MultiMenuActiveNet_OnGamePulldownEvent@12 (0x155cc0):
 *   - +0x48: action enum (0 = Ignore, 1 = Unignore, 2 = Ping)
 */
struct ActiveNetPulldownItemLayout {
    const void **vtable;                 /* +0x00 */
    ActiveNetPulldownItemLayout *next;   /* +0x04 */
    unsigned char uiListItemRest[0x40];  /* +0x08..+0x47 */
    int action;                          /* +0x48 */
};

/*
 * 8-byte UI palette descriptor passed by value to UiStatusDialog / chat item constructors.
 */
struct UiPaletteSpecLayout {
    unsigned char *palette;              /* +0x00 */
    int size;                            /* +0x04 */
};

/*
 * 0x44-byte UiStatusDialog / chat status line item (ctor 0x1a5b90).
 * Appended to _g_anetUiManager_30f6b0 via vtable slot +0x4c across
 * 0x155cc0, 0x15df20, 0x15f3e0, and 0x15f7b0.
 */
struct UiStatusDialogLayout {
    const void **vtable;                 /* +0x00 */
    unsigned char body[0x40];            /* +0x04..+0x43 */
};

/*
 * Documented virtual contracts on shared UI owners used by all four held units:
 *   1. _g_anetUiManager_30f6b0 (ActiveNet chat/status list, UiListBase-derived):
 *        - vtable +0x4c: void (__thiscall *AppendItem)(void *self, void *uiListItem);
 *                        Accepts UiStatusDialog* (0x44 B) or EditorPrivateDirItem*.
 *        - vtable +0x5c: void (__thiscall *ScrollToBottomOrRefresh)(void *self);
 *                        Zero stack arguments; invoked immediately after appending items.
 *   2. _g_mmScreenManager (RVA 0x30f44c, MmScreenManager, include/mm_screen_manager.h):
 *        - vtable +0x44: void (__thiscall *ClosePulldown)(void *self, void *pulldownWidget);
 *        - vtable +0x74: void (__thiscall *AddPulldown)(void *self, void *pulldownWidget);
 *        - +0x138:       int requestedScreen;
 *        - +0x140:       unsigned int flags;
 */

/* Compile-time size and offset assertions matching GOG 2.1.0.46 DKREIGN.EXE. */
DR_I386_SIZE_CHECK(DrANetPlayerInfoSizeCheck, sizeof(ANetPlayerInfoLayout) == 0x24);
DR_I386_SIZE_CHECK(DrANetSessionInfoSizeCheck, sizeof(ANetSessionInfoLayout) == 0x5f);
DR_I386_SIZE_CHECK(DrANetSessionInfoIdOffCheck, offsetof(ANetSessionInfoLayout, sessionId) == 0x0f);
DR_I386_SIZE_CHECK(DrANetRoomListItemSizeCheck, sizeof(ANetRoomListItemLayout) == 0xbc);
DR_I386_SIZE_CHECK(DrANetRoomListItemSessionOffCheck, offsetof(ANetRoomListItemLayout, session) == 0x5c);
DR_I386_SIZE_CHECK(DrANetRoomListItemIdOffCheck, offsetof(ANetRoomListItemLayout, session) + offsetof(ANetSessionInfoLayout, sessionId) == 0x6b);
DR_I386_SIZE_CHECK(DrANetSessionItemSizeCheck, sizeof(ANetSessionItemLayout) == 0x14c);
DR_I386_SIZE_CHECK(DrANetSessionItemInfoOffCheck, offsetof(ANetSessionItemLayout, sessionInfo) == 0xec);
DR_I386_SIZE_CHECK(DrANetSessionItemIdOffCheck, offsetof(ANetSessionItemLayout, sessionInfo) + offsetof(ANetSessionInfoLayout, sessionId) == 0xfb);
DR_I386_SIZE_CHECK(DrANetPlayerListItemSizeCheck, sizeof(ANetPlayerListItemLayout) == 0x17c);
DR_I386_SIZE_CHECK(DrANetPlayerListItemInfoOffCheck, offsetof(ANetPlayerListItemLayout, playerInfo) == 0x158);
DR_I386_SIZE_CHECK(DrANetPulldownItemSizeCheck, sizeof(ActiveNetPulldownItemLayout) == 0x4c);
DR_I386_SIZE_CHECK(DrANetPulldownActionOffCheck, offsetof(ActiveNetPulldownItemLayout, action) == 0x48);
DR_I386_SIZE_CHECK(DrUiPaletteSpecSizeCheck, sizeof(UiPaletteSpecLayout) == 0x08);
DR_I386_SIZE_CHECK(DrUiStatusDialogSizeCheck, sizeof(UiStatusDialogLayout) == 0x44);

#endif /* DR_ACTIVE_NET_LAYOUT_H */
