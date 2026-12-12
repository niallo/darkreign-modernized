#include "file_record.h"
#include "orders_payload_views.h"
#include "retail_strings.h"

struct Orders_RearmPayload {
    int targetId;
};

struct Orders_InstallationType {
    unsigned char pad0[0x27c];
    unsigned int capabilities;
};

struct Orders_Installation {
    Orders_InstallationType* type;
    unsigned char pad4[0x4c];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_80_0[68];
#endif
    int teamId;
};

struct Orders_Unit {
    unsigned char pad0[0x8];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_8_0[4];
#endif
    int movementDomain;
    unsigned char padC[0x4];

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_16_1[4];
#endif
    unsigned char teamIndex;
};

extern "C" {
    extern char retail_source_path_001fc578[];
    extern char g_ordersRearmNonAlliedMsg[];
    extern const char* g_reportFile;
    extern int g_reportLine;

    Orders_Installation* __fastcall Resource_FindById(int id);
    int __fastcall Team_GetRelationship(int teamA, int teamB);
    void __cdecl Game_Report(int level, const char* fmt, ...);
    int __fastcall Unit_SumPartWeaponField(Orders_Unit* unit);
    int __fastcall Unit_SumPartWeaponCounters(Orders_Unit* unit);
    void __fastcall provisional_a0f70(Orders_Unit* unit, Orders_Installation* target);
}

// Retail RVA: 0xcfd50 (147 bytes), queue symbol: provisional_sub_cfd50
// Source clue: D:\Dev\Projects\DarkReign\Orders.c line 1710 (0x6ae)
extern "C" void __fastcall Orders_RearmAtInstallation(Orders_Unit* unit, const FileRecord* order) {
    const Orders_RearmPayload* payload = &ORDERS_PAYLOAD(const Orders_RearmPayload, order);
    Orders_Installation* target = Resource_FindById(payload->targetId);
    if (!target) {
        return;
    }

    if (Team_GetRelationship(target->teamId, (int)unit->teamIndex) != 4) {
        g_reportFile = DR_STR(retail_source_path_001fc578, "D:\\Dev\\Projects\\DarkReign\\Orders.c");
        g_reportLine = 1710;
        Game_Report(2, DR_STR(g_ordersRearmNonAlliedMsg, "Attempt to rearm at a non-allied installation"));
        return;
    }

    int maxAmmo = Unit_SumPartWeaponField(unit);
    if (maxAmmo <= Unit_SumPartWeaponCounters(unit)) {
        return;
    }

    if (unit->movementDomain == 0) {
        if ((target->type->capabilities & 0x20) != 0) {
            provisional_a0f70(unit, target);
        }
    } else {
        if ((target->type->capabilities & 0x10) != 0) {
            provisional_a0f70(unit, target);
        }
    }
}
