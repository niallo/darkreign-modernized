#ifndef DR_MULTIMENU_MAP_DESCRIPTION_H
#define DR_MULTIMENU_MAP_DESCRIPTION_H

// RVA 0x1499b0: formats the selected scenario's .brf path, loads wrapped
// briefing text and appends the localized RULES heading to the chat-line list.
// Entry, all ten FuncInfo unwind actions and callers 0x141a4f/0x145d97
// independently reviewed in docs/drive/multimenuchat-762926a8/helper-audit.json.
// No incoming register/stack arguments; callers ignore EAX. This zero-argument
// fastcall spelling follows the retained consumer (cdecl is machine-ABI
// equivalent here); the original name/convention is not established.
// Address identity only: no body admission or shared list virtual ABI claim.
extern "C" void __fastcall MultiMenuChat_UpdateMapDescription();

#endif
