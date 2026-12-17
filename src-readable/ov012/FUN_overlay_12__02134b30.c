// FUN_overlay_12__02134b30 - readable. matched: src/ov012/FUN_overlay_12__02134b30.c
/* Build the 4-byte item key for photon/collector item index 0..20. */
#define OV_SELF_02134B30
#include "psz_ov012_c.h"

int CityFacC_ShopCommon_BuildPhotonKey(unsigned char *obj, int index)
{
    if(index>=0 && index<21) {
        int item_val=(OV012C_S32PTR(g_CityFacC_PhotonItemIdTable))[index];
        if(item_val!=-1) {
            ItemIdKey_Clear(obj);
            obj[0]=3;
            obj[1]=3;
            obj[2]=item_val;
            obj[3]=0;
            return 1;
        }
        
    }
    return 0;
}
