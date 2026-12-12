// Reconstructed from GOG 2.1.0.46 DKREIGN.EXE RVA 0xcfc00 (53 bytes)
// Queue symbol: provisional_sub_cfc00; semantic name: Orders_ApplyBuildingRallyPoint

struct BuildingRallyOrder {
    unsigned char pad00[0x06];
    unsigned char team;         // +0x06
    unsigned char pad07;
    int buildingId;             // +0x08
    unsigned short rallyX;      // +0x0c
    unsigned short rallyY;      // +0x0e
};

struct RallyBuilding {
    unsigned char pad00[0x50];
    int team;                   // +0x50
    unsigned char pad54[0x34];
    unsigned int rallyX;        // +0x88
    unsigned int rallyY;        // +0x8c
};

extern "C" {
    RallyBuilding * __fastcall Resource_FindById(int buildingId);
}

extern "C" void __fastcall Orders_ApplyBuildingRallyPoint(const BuildingRallyOrder *order)
{
    RallyBuilding *building = Resource_FindById(order->buildingId);
    if (building != 0 && (int)order->team == building->team) {
        building->rallyX = order->rallyX;
        building->rallyY = order->rallyY;
    }
}
