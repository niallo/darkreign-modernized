#ifndef DR_MULTIMENU_CHAT_SEND_H
#define DR_MULTIMENU_CHAT_SEND_H

#include "editor_string.h"

/*
 * Shared multiplayer chat send-line target state (GOG 2.1.0.46 DKREIGN.EXE,
 * MultiMenu/mm_chat.cpp). Kept separate from include/multimenu_lobby.h so
 * existing VC4.2 EH anchor TUs that include multimenu_lobby.h retain their
 * exact internal $L/$T symbol numbering.
 */

#ifdef __cplusplus
extern "C" {
#endif

/*
 * RVA 0x30f524: 32-bit chat-send target mode initialized to 0 at RVA 0x13325b,
 * bound as int* value target to six radio controls (RVAs 0x13370a, 0x133775,
 * 0x1337e0, 0x13384b, 0x1338b6, 0x133f26), and switched on (0..5) at RVA
 * 0x14a371 in MultiMenuChat_SendChatLine (RVA 0x14a300).
 */
extern int g_mmChatSendTargetMode;

/* RVA 0x14a300 (held vc42-cxx-eh body). */
void __fastcall MultiMenuChat_SendChatLine(EditorString *chatText);

#ifdef __cplusplus
}
#endif

#endif /* DR_MULTIMENU_CHAT_SEND_H */
