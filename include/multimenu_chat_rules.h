#ifndef DR_MULTIMENU_CHAT_RULES_H
#define DR_MULTIMENU_CHAT_RULES_H

// Shared storage identities for GOG 2.1.0.46 DKREIGN.EXE.
// Retail owner: [0x149ce0, 0x14a036), vc42-cxx-eh.
// Reviewed bytes, packed HIGHLOW sites and address controls:
// docs/drive/multimenuchat-d4325bb9/binding-audit.json.
// Use DR_STR from retail_strings.h at each string reference.
extern "C" {
extern const char g_chatRulesBriefingPathFmt[]; // RVA 0x2078f4: "%s\\%s\\%s.brf"
extern const char g_chatRulesEmptySepBefore[];  // RVA 0x207904: ""
extern const char g_chatRulesDefaultTitle[];    // RVA 0x207908: "RULES"
extern const char g_chatRulesTitleKey[];        // RVA 0x207910: "ChatRulesStaticTitle"
extern const char g_chatRulesEmptySepAfter[];   // RVA 0x207928: ""
// Retained semantic name; DWORD assigned 1 at RVA 0x149d17.
// Broader flag lifecycle and original name remain unproved.
extern int g_chatRulesLoadedFlag;               // RVA 0x30f50c
}

// Reuse editor_string.h for the string layout (text, capacity, length),
// multimenu_lobby.h for MultiMenuChat_UpdateTechLevelDescription, and existing
// @UiText_GetCharWidth@4 / @MultiMenuChat_AppendLine@4 identities at
// RVAs 0x149870 / 0x1498b0. This header establishes no concrete list class,
// callback ABI, vtable implementation or candidate-body admission.
// Canonical address crosswalk for the retained briefing/rules candidate:
//   0x30f508 _g_mmChatLineList (not a new g_chatRulesListBox identity)
//   0x1b2f60 _g_mmChatLineItemBoundsVtable
//   0x1b2f68 _g_mmChatLineItemVtable
// The latter tables are installed at item +0x0c and +0x00 respectively.
// These existing storage identities do not establish a concrete list class.
// Independent operand-site replay: docs/drive/multimenuchat-7f8f4621/verify.py.
#endif
