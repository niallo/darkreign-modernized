#ifndef DR_MULTIMENU_TRANSFER_H
#define DR_MULTIMENU_TRANSFER_H

/*
 * Shared multiplayer chat map-transfer popup state and prototypes
 * (GOG 2.1.0.46 DKREIGN.EXE, MultiMenu/mm_chat.cpp).
 *
 * Declarations here establish canonical shared owners and data layouts for
 * transfer routines; they do not admit held EH bodies.
 */

enum {
    MM_CHAT_TRANSFER_MAX_SLOTS = 8,
    MM_CHAT_TRANSFER_MODAL_COMPLETE = 0x17,
    MM_CHAT_TRANSFER_MODAL_ABORTED = 0x18
};

/*
 * 8-byte transfer popup row descriptor (g_mmChatTransferRows[8] at RVA 0x30f5e8..0x30f628).
 * Populated in MultiMenuChat_CreateTransferPopup (RVA 0x14c1e0, store at 0x14cb71)
 * and updated in MultiMenuChat_PollHostTransfer (RVA 0x14d385..0x14d457) and
 * MultiMenuChat_PollClientTransfer (RVA 0x14d980..0x14da5a).
 */
typedef struct MmChatTransferRow {
    void *nameLabel;    /* +0x00: player name static control */
    void *statusLabel;  /* +0x04: transfer status static control */
} MmChatTransferRow;

#ifdef __cplusplus
extern "C" {
#endif

/* RVA 0x30f5e0: active host transfer slot index (0..7). */
extern int g_mmChatTransferSlot;

/* RVA 0x30f5e8..0x30f628: 8 player/status label pairs for the transfer popup. */
extern MmChatTransferRow g_mmChatTransferRows[MM_CHAT_TRANSFER_MAX_SLOTS];

/*
 * RVA 0x30f63c: ChatXferLight (select.bmp 19x13) active-slot indicator control.
 * Stored at RVA 0x14ca19 in MultiMenuChat_CreateTransferPopup (0x14c1e0);
 * repositioned via [vtable+0x44](rect) at 0x14d429 (PollHostTransfer) and
 * 0x14da23 (PollClientTransfer) when a slot's transfer status == 3.
 */
extern void *g_mmChatTransferActiveIndicator;

/* RVA 0x30f640: host/client transfer state machine value. */
extern int g_mmChatTransferState;

/* RVA 0x30f654: active multiplayer chat transfer popup window pointer. */
extern void *g_mmChatPopupWindow;

/*
 * RVA 0x30f658: ChatXferLight (select.bmp 19x13) bottom-bar progress indicator.
 * Stored at RVA 0x14cb4a in MultiMenuChat_CreateTransferPopup (0x14c1e0);
 * repositioned via [vtable+0x44](rect) at 0x14d47f (PollHostTransfer) and
 * 0x14da86 (PollClientTransfer) along the bottom bar (y = popup->y + 0xb6).
 *
 * Note: function-local static int progress-indicator X counters (initialized
 * to 0x33, stepped by +0x0a, wrapped at >= 0x148) reside in .data at RVA
 * 0x202480 (MultiMenuChat_PollHostTransfer) and RVA 0x202488
 * (MultiMenuChat_PollClientTransfer) and are owned locally by those routines.
 */
extern void *g_mmChatTransferProgressIndicator;

/* RVA 0x14c1e0 (held vc42-cxx-eh body). */
void * __fastcall MultiMenuChat_CreateTransferPopup(void);

/* RVA 0x14cf60 (held vc42-cxx-eh body). */
void __fastcall MultiMenuChat_PollHostTransfer(void);

/* RVA 0x14d510 (admitted in src/multimenu_14d510.cpp). */
int __fastcall MultiMenuChat_RunHostTransfer(void);

/* RVA 0x14d610 (held vc42-cxx-eh body). */
void __fastcall MultiMenuChat_PollClientTransfer(void);

#ifdef __cplusplus
}
#endif

#endif /* DR_MULTIMENU_TRANSFER_H */
