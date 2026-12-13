/*
 * RVA 0xcec10 (117 B), profile vc42-squad
 * Queue symbol: provisional_sub_cec10
 */

struct ScatterUnit {
    unsigned char reserved[0x12c];



#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_0[44];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_1[16];
#endif

#ifdef DR_PORT_LP64
    unsigned char _dr_lp64_align_300_2[8];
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
    int tileX;
    int tileY;
};

extern "C" {
int __fastcall Random_NextLevelSeeded(int range);
int __fastcall Map_IsInteriorTile(int tileX, int tileY);
void __fastcall Unit_PlayerMoveTo(ScatterUnit *unit, int tileX, int tileY);
}

extern "C" void __fastcall Order_ScatterUnit(ScatterUnit *unit)
{
    int dy;
    int dx;
    int signX;
    int signY;
    int targetX;
    int targetY;

    dx = Random_NextLevelSeeded(6) + 2;
    dy = Random_NextLevelSeeded(6) + 2;
    signX = Random_NextLevelSeeded(2);
    signY = Random_NextLevelSeeded(2);

    if (!signX) {
        dx = -dx;
    }
    targetX = unit->tileX + dx;

    if (!signY) {
        dy = -dy;
    }
    targetY = unit->tileY + dy;

    if (Map_IsInteriorTile(targetX, targetY)) {
        Unit_PlayerMoveTo(unit, targetX, targetY);
    }
}
