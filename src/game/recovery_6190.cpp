/*
 * Retail RVA 0x6190 (size 89 bytes), queue symbol: provisional_sub_6190.
 * Computes the integer movement cost for stepping from (fromX, fromY) to
 * (toX, toY), storing the raw tile movement cost in *outBaseCost and scaling
 * diagonal steps by g_pathDiagCostScale_1b2048.
 */

extern "C" {
float __fastcall Unit_GetTileMoveCost(void *unit, int fromY, int fromX, int toY, int toX);
extern const double g_pathDiagCostScale_1b2048;

int __fastcall Path_CalcStepMoveCost(void *unit, int fromY, int fromX, int toY, int toX, float *outBaseCost) {
    float cost = Unit_GetTileMoveCost(unit, fromY, fromX, toY, toX);
    *outBaseCost = cost;
    if (toY != fromY && toX != fromX) {
        return (int)(cost * g_pathDiagCostScale_1b2048);
    }
    return (int)cost;
}
}
