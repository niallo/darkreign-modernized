// Reconstruction for GOG 2.1.0.46 DKREIGN.EXE RVA 0xac350..0xac360 (16 bytes).
// Source unit: Igievnt.c (queue symbol: sub_ac350).
// Semantic name: Igievnt_RefreshSelectedBuilding (original symbol name unresolved).
// Caller: 0x4317f8 calls this during IGI update right after 0x4abd90, before
// checking the currently selected unit/building pointers.
// Validates g_igiSelectedBuildingId (RVA 0x343d88, previously aliased as _igi_343d88)
// via BuildId_Get (RVA 0x64160) and stores the resulting Building* in
// g_igiSelectedBuilding (RVA 0x343d84, previously aliased as _igi_343d84).

#include "building_id.h"

extern "C" {
extern Building *g_igiSelectedBuilding;     // RVA 0x343d84 (_igi_343d84)
extern BuildId g_igiSelectedBuildingId;     // RVA 0x343d88 (_igi_343d88)
}

extern "C" void __fastcall Igievnt_RefreshSelectedBuilding(void) {
    g_igiSelectedBuilding = BuildId_Get(&g_igiSelectedBuildingId);
}
