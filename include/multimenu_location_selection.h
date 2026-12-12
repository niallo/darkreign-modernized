#ifndef DR_MULTIMENU_LOCATION_SELECTION_H
#define DR_MULTIMENU_LOCATION_SELECTION_H

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x30f55c: DWORD selection shared by
// ChatRandomLocations items (values 0/1; calls 0x12ddbe/0x12de40).
// Callback 0x1480c0 normalizes the selection and passes
// unsigned(selection)<1 to session flag bit 8. UI selection and session
// flag have opposite polarity. Semantic name, not a recovered identifier.
// Storage identity only; concrete controls and their lifetimes remain held.
// Evidence: docs/drive/multimenuchat-ffe346f5/binding-audit.json.
extern "C" int g_mmRandomLocations;

#endif
