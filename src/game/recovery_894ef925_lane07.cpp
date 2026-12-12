// GOG 2.1.0.46 decoded DKREIGN.EXE; vc42-squad.
#include "game_report.h"
#include "retail_strings.h"
#include "save_type_descriptor.h"
#include "save_reference.h"

// Queue storage inferred from enqueue/dequeue at RVAs 0x85ba0/0x85c10:
// 64 records of seven DWORDs, followed by capacity, write/read cursors, count.
// This TU-local view corrects the legacy IsEmpty unit's provisional field names.
struct RingQueueState {
    unsigned records[64][7];
    int capacity;
    int writeIndex;
    int readIndex;
    int count;
};
// RVA 0x85b80; queue provenance provisional_sub_85b80.
extern "C" void __fastcall RingQueue_Initialize(RingQueueState *queue) {
    queue->capacity = 64;
    queue->count = 0;
    queue->writeIndex = 0;
    queue->readIndex = 0;
}
// RVA 0x85cc0; queue provenance provisional_sub_85cc0.
extern "C" void __fastcall RingQueue_Clear(RingQueueState *queue) {
    queue->count = 0;
    queue->writeIndex = 0;
    queue->readIndex = 0;
}
struct AiBuilding {
    unsigned char unknown00[0x4c];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_76_0[68];
#endif
    int id;

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_1[4];
#endif
    int teamIndex;
};
extern "C" {
extern const char g_aiBuildingReportFile[], g_aiBuildingReportFormat[];
void __fastcall AiParts_AddBuilding(AiBuilding *building);
extern int g_aiGroupIterationIndex, g_aiGroupIterationTeam;
extern const char retail_source_path_001eef34[], retail_source_path_001eef78[];
extern const char g_saveConvertToIdsMessage[], g_saveConvertToPtrsMessage[];
SaveReference **__fastcall SavePtr_First();
// Reuse the existing binding; original name remains unknown.
SaveReference **__fastcall SavePtr_Next();
void __fastcall SaveBlock_EncodePointer(SaveReference *reference);
void __fastcall SaveBlock_Resolve(SaveReference *reference);
}
// RVA 0x87fb0; queue provenance provisional_sub_87fb0. Ai.c line 190.
extern "C" void __fastcall Ai_RegisterBuilding(AiBuilding *building) {
    g_reportFile = DR_STR(g_aiBuildingReportFile, "D:\\Dev\\Projects\\DarkReign\\Ai.c");
    g_reportLine = 190;
    Game_Report(256, DR_STR(g_aiBuildingReportFormat, "AI   Team %d Building %d"), building->teamIndex, building->id);
    AiParts_AddBuilding(building);
}
// RVA 0x8a790; queue provenance provisional_sub_8a790.
extern "C" void __fastcall Ai_BeginGroupIteration(int team) {
    g_aiGroupIterationIndex = 0;
    g_aiGroupIterationTeam = team;
}
// RVAs 0x8d1b0..0x8d249; queue provenance provisional_sub_<respective RVA>.
// Signed bounds and the shared 16-byte descriptor owner are independently
// established by the neighboring name getter and config binding evidence.
extern "C" unsigned __fastcall Save_GetTypeSize(int type) {
    return type >= 0 && type < 154 ? g_saveTypeDescriptors[type].size : 0;
}
extern "C" unsigned __fastcall Save_IncrementTypeCount(int type) {
    return type >= 0 && type < 154 ? ++g_saveTypeDescriptors[type].counts[0] : 0;
}
extern "C" unsigned __fastcall Save_GetTypeCount(int type) {
    return type >= 0 && type < 154 ? g_saveTypeDescriptors[type].counts[0] : 0;
}
extern "C" unsigned __fastcall Save_IncrementLoadedTypeCount(int type) {
    return type >= 0 && type < 154 ? ++g_saveTypeDescriptors[type].counts[1] : 0;
}
extern "C" unsigned __fastcall Save_GetLoadedTypeCount(int type) {
    return type >= 0 && type < 154 ? g_saveTypeDescriptors[type].counts[1] : 0;
}
// RVA 0x8e880; queue provenance provisional_sub_8e880.
extern "C" int __fastcall Save_ConvertPointersToIds() {
    g_reportFile = DR_STR(retail_source_path_001eef34, "D:\\Dev\\Projects\\DarkReign\\Save.c");
    g_reportLine = 1219;
    Game_Report(128, DR_STR(g_saveConvertToIdsMessage, "- converting pointers to ids"));
    for (SaveReference **entry = SavePtr_First(); entry; entry = SavePtr_Next()) {
        SaveReference reference = **entry;
        SaveBlock_EncodePointer(&reference);
        **entry = reference;
    }
    return 1;
}
// Common source operation appears twice as separate retail entry points.
static inline int Save_ResolveRegisteredPointers() {
    g_reportFile = DR_STR(retail_source_path_001eef78, "D:\\Dev\\Projects\\DarkReign\\Save.c");
    g_reportLine = 1245;
    Game_Report(128, DR_STR(g_saveConvertToPtrsMessage, "- converting ids to pointers"));
    for (SaveReference **entry = SavePtr_First(); entry; entry = SavePtr_Next()) {
        SaveReference reference = **entry;
        SaveBlock_Resolve(&reference);
        **entry = reference;
    }
    return 1;
}
// RVA 0x8e8f0; queue provenance provisional_sub_8e8f0.
extern "C" int __fastcall Save_ConvertIdsToPointers() { return Save_ResolveRegisteredPointers(); }
// RVA 0x8e960; queue provenance provisional_sub_8e960; identical retail operation.
extern "C" int __fastcall Save_RestoreRegisteredPointers() { return Save_ResolveRegisteredPointers(); }
