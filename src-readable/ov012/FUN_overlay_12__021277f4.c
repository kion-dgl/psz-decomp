// FUN_overlay_12__021277f4 - readable. matched: src/ov012/FUN_overlay_12__021277f4.c
/* Calculate the Meseta fee for fortifying a weapon attribute by rarity. */
#define OV_SELF_021277F4
#define OV012A_V_COMBATITEMDB_GETWEAPONGRINDREC_1
#include "psz_ov012_a.h"

int CityFacA_FortifyCalcCost(void *unused, CityFacA_B4_021277F4 *arg) {
    CityFacA_B4_021277F4 key = *arg;
    unsigned char *p = CombatItemDB_GetWeaponGrindRec(&key);
    if (p) {
        unsigned int idx = (unsigned int)((int)(OV012A_DEREF_U16(p + 10)) >> 11);
        if (idx < 7) return g_CityFacA_FortifyFeeTbl[idx];
    }
    return 0;
}
