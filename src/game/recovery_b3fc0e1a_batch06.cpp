#include "game_report.h"
#include "retail_strings.h"
#include "team_data.h"

namespace {

struct BrushObject {
    unsigned char pad00[0x04];
    void *primaryDisplay;
    void *secondaryDisplay;
    unsigned char pad0C[0x48];
    int tileX;
    int tileY;
    unsigned char pad5C[0x0C];
    int pixelX;
    int pixelY;
};

struct AipSaveRecord {
    unsigned char pad00[0x8C];
    void *primaryPtr;
    void *secondaryPtrA;
    void *secondaryPtrB;
    unsigned char pad98[0x968];
    void *entries[200];
};

struct OverviewTarget {
    unsigned char pad00[0x4C];
    int id;
};

struct OverviewAreaSaveRecord {
    void *boundPtr0;
    void *boundPtr1;
    void *boundPtr2;
    void *boundPtr3;
    OverviewTarget *target;
    int targetId;
};

struct AiBuildingTypeInfo {
    unsigned char pad00[0x238];
    unsigned short unitTypeId;
};

struct AiBuilding {
    AiBuildingTypeInfo *typeInfo;
    unsigned char pad04[0x48];
    int id;
    int teamId;
    unsigned char pad54[0x218];
    int buildPlanFieldA;
    int buildPlanFieldB;
};

struct AiBuildingPlan {
    unsigned char pad00[0x1FC];
    int field1FC;
    unsigned char pad200[0x04];
    int field204;
};

} // namespace

extern "C" {

void __fastcall Mapgrid_AddOverlay(void *overlay);
void __fastcall Mapgrid_UnlinkOverlay(void *overlay);
void __fastcall SortDisplay_SetPosition(void *display, int x, int y);
void __fastcall Save_RegisterPointer(void *slotAddress, void *currentValue, int typeTag);
void __fastcall Path_JoinParts(char *outPath, const char *dir, const char *subDir, const char *prefix, const char *fileName, const char *ext);
void __fastcall Aibuild_CompletePendingUnit(int teamId, int unitTypeId);
void __fastcall AiParts_AddBuilding(void *building);

__declspec(dllimport) int __cdecl _access(const char *path, int mode);

extern int g_saveFlags;
extern char g_scenarioDirectory[];
extern char g_aiDirectory[];

extern const char g_aiSourcePathCommenced[];
extern const char g_aiBuildingCommencedFmt[];
extern const char g_aiSourcePathCompleted[];
extern const char g_aiBuildingCompletedFmt[];

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x77240 (98 B)
void __fastcall BrushObject_Translate(BrushObject *obj, int dx, int dy) {
    if (obj != 0) {
        int newY = obj->tileY + dy;
        int newX = obj->tileX + dx;
        Mapgrid_UnlinkOverlay(obj);
        obj->tileX = newX;
        obj->tileY = newY;
        int pixelX = newX * 24;
        int pixelY = newY * 24;
        obj->pixelX = pixelX;
        obj->pixelY = pixelY;
        SortDisplay_SetPosition(obj->primaryDisplay, pixelX, pixelY);
        if (obj->secondaryDisplay != 0) {
            SortDisplay_SetPosition(obj->secondaryDisplay, obj->pixelX, obj->pixelY);
        }
        Mapgrid_AddOverlay(obj);
    }
}

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x81d70 (94 B)
void __fastcall _dr_dup_Save_RegisterAipStruct(AipSaveRecord *aip) {
    Save_RegisterPointer(&aip->primaryPtr, aip->primaryPtr, 0x7F);
    for (int i = 0; i < 200; ++i) {
        Save_RegisterPointer(&aip->entries[i], aip->entries[i], 0x24);
    }
    Save_RegisterPointer(&aip->secondaryPtrA, aip->secondaryPtrA, 3);
    Save_RegisterPointer(&aip->secondaryPtrB, aip->secondaryPtrB, 3);
}

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x82fd0 (111 B)
void __fastcall Save_RegisterOverviewAreaPointers(OverviewAreaSaveRecord *area) {
    Save_RegisterPointer(&area->boundPtr0, area->boundPtr0, 0x11);
    Save_RegisterPointer(&area->boundPtr1, area->boundPtr1, 0x11);
    Save_RegisterPointer(&area->boundPtr2, area->boundPtr2, 0x11);
    Save_RegisterPointer(&area->boundPtr3, area->boundPtr3, 0x11);
    if (g_saveFlags & 2) {
        OverviewTarget *target = area->target;
        if (target != reinterpret_cast<OverviewTarget *>(-1)) {
            if (target == 0 || area->targetId != target->id) {
                area->targetId = -1;
                area->target = 0;
            }
        }
    }
    Save_RegisterPointer(&area->target, area->target, 8);
}

// GOG 2.1.0.46 DKREIGN.EXE RVA 0x87df0 (102 B), retail symbol @path_87df0@8
int __fastcall Ai_ResolveAipPath(char *outPath, const char *fileName) {
    Path_JoinParts(outPath, g_scenarioDirectory, 0, 0, fileName, 0);
    if (_access(outPath, 0) != -1) {
        return 1;
    }
    Path_JoinParts(outPath, g_aiDirectory, 0, 0, fileName, 0);
    if (_access(outPath, 0) != -1) {
        return 1;
    }
    outPath[0] = '\0';
    return 0;
}



} // extern "C"
