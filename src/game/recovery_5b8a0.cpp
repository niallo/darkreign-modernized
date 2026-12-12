/*
 * Clean-room reconstruction of RVA 0x5b8a0 (65 B, queue provisional_sub_5b8a0)
 * Target: GOG 2.1.0.46 DKREIGN.EXE
 */

extern "C" {
void __fastcall AIMatch_GetWeaponStats(void *weaponType, int *outTotal, int *outDivisor);
}

extern "C" float __fastcall AIMatch_GetWeaponRatio(void *weaponType)
{
    int total;
    int divisor;

    AIMatch_GetWeaponStats(weaponType, &total, &divisor);
    if (divisor > 0) {
        return (float)total / (float)divisor;
    }
    return (float)total;
}
