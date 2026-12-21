// FUN_overlay_12__02127828 - readable. matched: src/ov012/FUN_overlay_12__02127828.c
/* Format the Weapon Fortification Meseta fee into the shared price buffer. */
#define OV_SELF_02127828
#include "psz_ov012_a.h"

char *CityFacA_FortifyFormatCost(char *self) {
    char *mgr16 = EquipBag_GetInstance() + 16;
    int index = OV012A_DEREF_S32(self + 20), value = 0;
    if (index >= 0) value = CityFacA_FortifyCalcCost(self, G8ActionMgr_LookupEntry(mgr16, index));
    TextFmt_Printf(g_CityFacA_FortifyCostBuf, 9, g_CityFacA_FortifyCostFmt, value);
    return g_CityFacA_FortifyCostBuf;
}
