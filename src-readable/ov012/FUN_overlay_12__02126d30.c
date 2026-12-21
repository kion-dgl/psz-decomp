// FUN_overlay_12__02126d30 - readable. matched: src/ov012/FUN_overlay_12__02126d30.c
/* Format the Element Synthesis Meseta fee into the shared price buffer. */
#define OV_SELF_02126D30
#include "psz_ov012_a.h"

char *CityFacA_ElemSynthFormatCost(char *self) {
    char *mgr16 = EquipBag_GetInstance() + 16;
    int index = OV012A_DEREF_S32(self + 16), value = 0;
    if (index >= 0) value = CityFacA_ElemSynthCalcCost(self, G8ActionMgr_LookupEntry(mgr16, index));
    TextFmt_Printf(g_CityFacA_ElemSynthCostBuf, 9, g_CityFacA_ElemSynthCostFmt, value);
    return g_CityFacA_ElemSynthCostBuf;
}
