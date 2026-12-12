// GOG 2.1.0.46 DKREIGN.EXE; vc42-squad. Lane-local ABI views only.
// Queue provenance: provisional_sub_cf9e0, provisional_sub_cfb50,
// provisional_sub_cfc40, provisional_sub_cfc80, provisional_sub_d0140,
// provisional_sub_d6940, provisional_sub_e3a50, provisional_sub_e7e60,
// provisional_sub_e9400, provisional_sub_e9930, provisional_sub_ec760,
// provisional_sub_ed2c0. RVAs and extents are retained in the handoff.
#include "orders_payload_views.h"
#include "map_element.h"
#include "retail_strings.h"
extern "C" {
void *__fastcall Resource_FindById(int);
void __fastcall Build_CancelProduction(void *);
void __fastcall Build_StartPack(void *);
void __fastcall Build_TogglePower(void *);
void __fastcall Build_LaunchAllResources(void *);
void __fastcall IgiEvnt_SetTeamMapFlag(int, int, int, int);
MapElement *__fastcall Line_MapElementAt(int, int, const char *, int);
extern const char retail_source_path_001fe0a4[], retail_source_path_001fe5c4[];
extern const char rectMethods[];
extern int g_mapWidth, g_mapHeight;
}
// Orders.c resource-id payload at +8, shared FileRecord owner.
extern "C" void __fastcall Orders_DispatchCancelProduction(FileRecord *order) {
    void *building = Resource_FindById(ORDERS_PAYLOAD(int, order));
    if (building) Build_CancelProduction(building);
}
extern "C" void __fastcall Orders_DispatchStartPack(FileRecord *order) {
    void *building = Resource_FindById(ORDERS_PAYLOAD(int, order));
    if (building) Build_StartPack(building);
}
extern "C" void __fastcall Orders_DispatchTogglePower(FileRecord *order) {
    void *building = Resource_FindById(ORDERS_PAYLOAD(int, order));
    if (building) Build_TogglePower(building);
}
extern "C" void __fastcall Orders_DispatchLaunchResources(FileRecord *order) {
    void *building = Resource_FindById(ORDERS_PAYLOAD(int, order));
    if (building) Build_LaunchAllResources(building);
}
extern "C" void __fastcall Orders_DispatchTeamMapFlag(FileRecord *order) {
    OrdersValueXY &value = ORDERS_PAYLOAD(OrdersValueXY, order);
    IgiEvnt_SetTeamMapFlag(order->flags, value.value,
                         (unsigned short)value.x, (unsigned short)value.y);
}
// RVA d6940: allocation initializes before the null test, as in retail.
// This depends on pinned VC4.2 preserving the retail null-allocation behavior.
extern "C" void __fastcall Orders_QueueCommand68(int owner, int value) {
    FileRecord *record;
    if (g_fileRecordFreeList) {
        record = g_fileRecordFreeList;
        g_fileRecordFreeList = g_fileRecordFreeList->next;
    } else record = (FileRecord *)Game_Allocate(sizeof(FileRecord));
    record->next = 0;
    record->kind = 0x44;
    record->payloadSize = 4;
    record->flags = (unsigned char)owner;
    if (record) {
        ORDERS_PAYLOAD(int, record) = value;
        record->next = 0;
        if (!g_fileRecordChain1.tail) g_fileRecordChain1.head = record;
        else {
            g_fileRecordChain1.tail->next = record;
            record = g_fileRecordChain1.tail->next;
        }
        g_fileRecordChain1.tail = record;
        ++g_fileRecordChain1.count;
    }
}
extern "C" void __fastcall MeTerrain_SetExistingTerrainType(int x, int y, unsigned short terrain) {
    if (x > 0 && y > 0) {
        unsigned short *flags = &Line_MapElementAt(x, y,
            DR_STR(retail_source_path_001fe0a4, "D:\\Dev\\Projects\\DarkReign\\MapEditor\\MeTerrain.cpp"), 1031)->words[2];
        if (*flags & 15) *flags ^= (*flags ^ terrain) & 15;
    }
}
struct EditorBounds { const char *vtable; int x, y, width, height; };
struct EditorPoint { const void *vtable; int x, y; };
struct EditorBoundsTarget {
    virtual void Slot00(); virtual void Slot04(); virtual void Slot08();
    virtual void Slot0c(); virtual void Slot10(); virtual void Slot14();
    virtual void Slot18(); virtual void Slot1c(); virtual void Slot20();
    virtual void Slot24(); virtual void Slot28(); virtual void Slot2c();
    virtual void Slot30(); virtual void Slot34(); virtual void Slot38();
    virtual void ApplyBounds(EditorBounds *);
};
extern "C" void __stdcall MeEditor_ApplyPointBounds(EditorBoundsTarget *target, const EditorPoint *point) {
    EditorBounds bounds;
    bounds.x = point->x; bounds.y = point->y;
    bounds.width = 1; bounds.height = 1; bounds.vtable = rectMethods;
    target->ApplyBounds(&bounds);
}
// Waypoint node coordinates and next link are independently observed at +4,+8,+16.
struct EditorWaypoint { int reserved; int x, y; int reservedState; EditorWaypoint *next; };
struct EditorWaypointList { EditorWaypoint *head; };
struct MeWaypointMarker {
    unsigned char baseFields[0x1c]; EditorWaypointList *waypoints;
    int ContainsPosition(int x, int y);
};
int MeWaypointMarker::ContainsPosition(int x, int y) {
    int found = 0;
    EditorWaypoint *node = waypoints->head;
    while (node && !found) {
        if (node->x == x && node->y == y) found = 1;
        else node = node->next;
    }
    return found;
}
struct MeWaypointTool {
    unsigned char baseFields[0x50]; EditorWaypoint *activeWaypoints;
    int ContainsPosition(int x, int y);
};
int MeWaypointTool::ContainsPosition(int x, int y) {
    int found = 0;
    EditorWaypoint *node = activeWaypoints;
    while (node && !found) {
        if (node->x == x && node->y == y) found = 1;
        else node = node->next;
    }
    return found;
}
extern "C" int __stdcall MeTerrainBrush_GetTerrainType(int x, int y) {
    return Line_MapElementAt(x, y,
        DR_STR(retail_source_path_001fe5c4, "D:\\Dev\\Projects\\DarkReign\\MapEditor\\MeBrushTerrain.cpp"), 89)->words[2] & 15;
}
struct MeTerrainBrush {
    unsigned char baseFields[0x58]; int selectedTerrainType;
    void PaintTileCorners(int, int, int, int, int, int);
    void PaintSubtile(int x, int y);
};
void MeTerrainBrush::PaintSubtile(int x, int y) {
    if (g_mapWidth * 2 > x && g_mapHeight * 2 > y && x >= 0 && y >= 0) {
        int bottomRight = selectedTerrainType;
        int bottomLeft = bottomRight;
        int topLeft = bottomRight;
        int topRight = bottomRight;
        if (x & 1) { bottomRight = -1; topLeft = -1; }
        else { bottomLeft = -1; topRight = -1; }
        if (y & 1) { topLeft = -1; topRight = -1; }
        else { bottomLeft = -1; bottomRight = -1; }
        PaintTileCorners(x / 2, y / 2, topLeft, topRight, bottomLeft, bottomRight);
    }
}
