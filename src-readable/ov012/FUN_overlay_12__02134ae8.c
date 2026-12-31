// FUN_overlay_12__02134ae8 - readable. matched: src/ov012/FUN_overlay_12__02134ae8.c
/* Return whether an item key matches any of the 21 special photon/collector item IDs. */
#define OV_SELF_02134AE8
#include "psz_ov012_c.h"

int CityFacC_ShopCommon_IsPhotonItem(unsigned char *item)
{
    unsigned char key[4];
    int idx;
    CityFacC_ShopCommon_BuildPhotonKey(key,1);
    if(key[0]==item[0]&&key[1]==item[1]&&key[3]==item[3]) {
        int value=item[2];
        for(idx=0;idx<21;idx++)if(value==(OV012C_S32PTR(g_CityFacC_PhotonItemIdTable))[idx])return idx;
    }
    return 0;
}
