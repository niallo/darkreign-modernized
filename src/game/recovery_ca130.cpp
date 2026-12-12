// RVA 0xca130 (37 B, [0xca130, 0xca155))
// Provisional name: provisional_sub_ca130

struct Unit;
struct UnitList {
    unsigned char opaque[0x10];
};
struct UnitListNode {
    UnitListNode *next;
    Unit *unit;
};

struct Build {
    unsigned char pad0[0x118];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_280_0[160];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_280_1[24];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_280_2[8];
#endif
    UnitList garrisonUnits;
};

extern "C" UnitListNode * __fastcall UnitList_GetFirst(UnitList *list);
extern "C" int __fastcall Build_UnloadGarrisonUnit(Build *b, Unit *u);

extern "C" int __fastcall Build_UnloadFirstGarrisonUnit(Build *b) {
    UnitListNode *node = UnitList_GetFirst(&b->garrisonUnits);
    if (node != 0) {
        return Build_UnloadGarrisonUnit(b, node->unit);
    }
    return 1;
}
