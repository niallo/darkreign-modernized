/*
 * Retail RVA: 0x2ea20, size 64 bytes (queue symbol: provisional_sub_2ea20).
 * Computes the health bar color index from current and maximum health using
 * the medium and low health percentage thresholds.
 */
extern "C" {

extern int g_healthLevelLow;    /* 0x34f298 */
extern int g_healthLevelMedium; /* 0x34f29c */

int __fastcall Health_GetLevelColor(int currentHealth, int maxHealth)
{
    if (maxHealth > 0) {
        if ((maxHealth * g_healthLevelMedium) / 100 >= currentHealth) {
            if ((maxHealth * g_healthLevelLow) / 100 < currentHealth) {
                return 0x18;
            }
            return 0x16;
        }
    }
    return 0x19;
}

}
