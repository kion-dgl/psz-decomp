// FUN_overlay_12__021258b4 - readable. matched: src/ov012/FUN_overlay_12__021258b4.c
/* Record the matched password index as redeemed in the player's save stats. */
#define OV_SELF_021258B4
#define OV012A_V_EQUIPBAG_GETINSTANCE_1
#define OV012A_V_G8SAVEMGR_GETSTATS_1
#include "psz_ov012_a.h"

#ifdef __cplusplus
extern "C" {
#endif
void CityFacA_PassMachineMarkRedeemed(int *p) {
    int index = p[16];
    if (index >= 0 && index < 20) {
        unsigned int bit = 1u;
        bit <<= index;
        CityFacA_Rec_021258B4 *rec = G8SaveMgr_GetStats(EquipBag_GetInstance());
        rec->mask |= bit;
    }
}
#ifdef __cplusplus
}
#endif
