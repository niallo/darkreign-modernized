/*
 * Recovery for GOG 2.1.0.46 DKREIGN.EXE RVA 0x4e340 (17 bytes).
 * Queue symbol: provisional_sub_4e340.
 * Updates AI build resource counts and invokes the follow-up queue update helper.
 */

extern "C" void __fastcall Aibuild_UpdateResourceCount(void* aiBuild);
extern "C" void __fastcall provisional_sub_4e0a0(void* aiBuild);

extern "C" void __fastcall Aibuild_UpdateResourcesAndQueue(void* aiBuild) {
    Aibuild_UpdateResourceCount(aiBuild);
    provisional_sub_4e0a0(aiBuild);
}
