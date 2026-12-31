// FUN_overlay_12__02126cfc - readable. matched: src/ov012/FUN_overlay_12__02126cfc.c
/* Calculate the Meseta fee for applying an Element based on weapon rarity. */
#define OV_SELF_02126CFC
#include "psz_ov012_a.h"

int CityFacA_ElemSynthCalcCost(void *unused, CityFacA_B4_02126CFC *arg) {
    CityFacA_B4_02126CFC key = *arg;
    unsigned char *p = CombatItemDB_GetWeaponGrindRec(&key);
    if (p) {
        unsigned int idx = (unsigned int)((int)(OV012A_DEREF_U16(p + 10)) >> 11);
        if (idx < 7) return g_CityFacA_ElemSynthFeeTbl[idx];
    }
    return 0;
}
