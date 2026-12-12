/*
 * Recovered from DKREIGN.EXE (GOG 2.1.0.46)
 * RVA: 0x000af180, size: 83 bytes
 * Provisional queue symbol: provisional_sub_af180
 */

struct UnitType;
extern "C" void __fastcall IgiEvnt_SelectUnitsInBox(int x1, int y1, int x2, int y2, UnitType *filterType);

extern "C" void __fastcall IgiEvnt_SelectUnitsInPixelBox(int x1, int y1, int x2, int y2, UnitType *filterType)
{
    int tmp;

    if (x2 < x1) {
        tmp = x1;
        x1 = x2;
        x2 = tmp;
    }
    if (y2 < y1) {
        tmp = y1;
        y1 = y2;
        y2 = tmp;
    }

    IgiEvnt_SelectUnitsInBox((x1 + 12) / 24, (y1 + 12) / 24, x2 / 24, y2 / 24, filterType);
}
