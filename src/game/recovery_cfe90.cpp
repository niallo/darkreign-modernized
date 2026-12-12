// LP64 override for src/recovery_cfe90.cpp (Orders_ApplyUnitTransportBuilding).

#include "building_full.h"
#include "file_record.h"
#include "orders_payload_views.h"
#include "retail_strings.h"

struct TransportBuildingPayload {
    int buildingTypeIndex;
    unsigned short tileX;
    unsigned short tileY;
};

extern "C" {
    extern BuildingType *g_gridBuildingTypes;
    extern const char *g_reportFile;
    extern int g_reportLine;
    extern char g_ordersSourcePath_1fc5cc[];
    extern char g_ordersUnmatchedTransportMsg[];

    int __fastcall Unit_CanUseTransportBuildingType(void *unit, BuildingType *buildingType);
    void * __fastcall Build_GetAtTile(unsigned int tileX, unsigned int tileY);
    void __fastcall Unit_AssignPairedTransport(void *unit, void *building);
    void __cdecl Game_Report(int level, const char *message);
}

extern "C" void __fastcall Orders_ApplyUnitTransportBuilding(void *unit, const FileRecord *order)
{
    const TransportBuildingPayload *payload = &ORDERS_PAYLOAD(const TransportBuildingPayload, order);
    BuildingType *buildingType = &g_gridBuildingTypes[payload->buildingTypeIndex];
    if (buildingType == 0) {
        return;
    }
    if (!Unit_CanUseTransportBuildingType(unit, buildingType)) {
        g_reportFile = DR_STR(g_ordersSourcePath_1fc5cc, "D:\\Dev\\Projects\\DarkReign\\Orders.c");
        g_reportLine = 1793;
        Game_Report(2, DR_STR(g_ordersUnmatchedTransportMsg, "Unit and building unmatched for transporting !"));
        return;
    }
    void *building = Build_GetAtTile(payload->tileX, payload->tileY);
    if (building != 0) {
        Unit_AssignPairedTransport(unit, building);
    }
}
