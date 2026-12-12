// Port LP64 override for src/recovery_4c590.cpp (Aibuild_TryStartUnitProduction).
// Uses canonical LP64 BuildingType::prereqId @ 632 (building_full.h),
// Building aiAccount/aiCost @ 1128/1132 (unknown16c + 512/516, after MapgridBuildingLinks),
// and UnitType buildCost @ 440.
#include "retail_strings.h"
#include "building_full.h"
#include "unit_type.h"

static inline unsigned short unitTypeCost(const UnitType *ut) {
    return *reinterpret_cast<const unsigned short *>(reinterpret_cast<const unsigned char *>(ut) + 440);
}

static inline int &buildingAiAccount(Building *b) {
    return *reinterpret_cast<int *>(b->unknown16c + 512);
}

static inline int &buildingAiCost(Building *b) {
    return *reinterpret_cast<int *>(b->unknown16c + 516);
}

extern "C" char text_1d8070[];
extern "C" char text_1d8080[];

extern "C" void __fastcall Game_Assert(int line, const char *file, const char *expr);
extern "C" int __fastcall Aibuild_EvaluatePlan(
    void *aiBuild,
    int categoryId,
    int unusedFlag,
    int *outPriority,
    int *outArgA,
    int *outArgB
);
extern "C" UnitType *__fastcall Prereq_GetUnitType(int unitTypeId);
extern "C" void __fastcall Build_StartUnitProduction(Building *producer, UnitType *unitType);

extern "C" void __fastcall Aibuild_TryStartUnitProduction(void *aiBuild, Building *producer) {
    int priority;
    int extraOut;
    int unitTypeId = Aibuild_EvaluatePlan(
        aiBuild,
        producer->type->prereqId,
        0,
        &priority,
        &extraOut,
        &extraOut
    );
    if (unitTypeId != 0) {
        UnitType *unitType = Prereq_GetUnitType(unitTypeId);
        if (unitType == 0) {
            DR_ASSERT_FILE_AT(
                2617,
                text_1d8080,
                "D:\\Dev\\Projects\\DarkReign\\Aibuild.c",
                text_1d8070,
                "unit_type_ptr"
            );
        }
        buildingAiAccount(producer) = priority;
        buildingAiCost(producer) = unitTypeCost(unitType);
        Build_StartUnitProduction(producer, unitType);
    }
}
