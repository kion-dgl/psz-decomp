// FUN_overlay_12__02125884 - readable. matched: src/ov012/FUN_overlay_12__02125884.c
/* Check whether the matched password index has already been redeemed in save stats. */
#define OV_SELF_02125884
#define OV012A_V_EQUIPBAG_GETINSTANCE_1
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
int CityFacA_PassMachineIsRedeemed(int *p) {
    int index = p[16];
    if (index >= 0 && index < 20) {
        unsigned int bit = 1u;
        bit <<= index;
        CityFacA_Rec_02125884 *rec = G8SaveMgr_GetStats(EquipBag_GetInstance());
        if (rec->mask & bit)
            return 1;
    }
    return 0;
}
#ifdef __cplusplus
}
#endif
