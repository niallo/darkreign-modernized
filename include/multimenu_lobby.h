#ifndef DR_MULTIMENU_LOBBY_H
#define DR_MULTIMENU_LOBBY_H

#include "editor_string.h"

// GOG 2.1.0.46 DKREIGN.EXE, RVA 0x30f4dc. Semantic name.
// ChatMessageBar radio-group selectedIndexOut (+0x4c), installed at
// RVA 0x128eaf. UIRadioGroup::SyncSelectedIndex (0x1a2310) writes
// the selected child index, or -1. Lobby color callbacks pass the
// current value to NetSlot_IsOpen/IsPlayer/SetColor.
extern "C" int g_multiMenuSelectedSlot;

// RVA 0x30f544: 32-bit UI selection passed by address to two controls
// at 0x130ccd / 0x130d42, read by callback 0x14761a. Do not infer
// identical getter/setter bit numbering from the existing helper names.
extern "C" int g_multiMenuChatConfigSelection;

// RVA 0x30f56c: radio-button values 40..100, read by the tech-level
// description owner and legacy-named OnUnitLimitEvent callback.
extern "C" int g_multiMenuChatTechLevelSelection;

// Canonical existing binding, RVA 0x14bd10. This interface declaration
// does not admit the full EH/switch implementation or its queued fragments.
extern "C" void __fastcall MultiMenuChat_UpdateTechLevelDescription();

// RVA 0x14a300: ECX points to EditorString (text +0, length +8).
// Canonical semantic name from bindings; alternate SubmitText is not an alias.
extern "C" void __fastcall MultiMenuChat_SendChatLine(EditorString *chatText);

// RVA 0x14c0f0; semantic recovery name. VC4.2 fastcall uses ECX for
// the hidden EditorString result buffer and EDX for transferStatus.
// Caller 0x14d3c9; this declaration does not admit its held EH body.
EditorString __fastcall MultiMenuChat_FormatTransferStatus(int transferStatus);

#endif
