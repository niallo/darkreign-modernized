// RVA 0xa1eb0 (89 B, [0xa1eb0, 0xa1f09))
// Provisional name: provisional_sub_a1eb0

struct AimVector {
    float x;
    float y;
};

struct Unit {
    unsigned char pad0[0x5c];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_92_0[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_92_2[8];
#endif
    int orderTick;
    unsigned char pad1[0xcc];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_1[28];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_3[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_4[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_5[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_6[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_7[8];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_8[8];
#endif
    int x;
    int y;
};

extern "C" int g_gameTick;
extern "C" int __fastcall AimVector_Direction(AimVector *vec);
extern "C" void __fastcall Unit_IssueMoveOrder(Unit *unit, int direction);
extern "C" void __fastcall provisional_sub_a0d50(Unit *unit);

extern "C" void __fastcall Unit_FacePosition(Unit *unit, int targetX, int targetY) {
    AimVector vec;
    vec.x = (float)(targetX - unit->x);
    vec.y = (float)(targetY - unit->y);
    int direction = AimVector_Direction(&vec);
    Unit_IssueMoveOrder(unit, direction >> 16);
    provisional_sub_a0d50(unit);
    unit->orderTick = g_gameTick;
}
