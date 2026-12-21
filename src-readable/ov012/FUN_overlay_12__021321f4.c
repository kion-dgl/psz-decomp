// FUN_overlay_12__021321f4 - readable. matched: src/ov012/FUN_overlay_12__021321f4.c
/* Initialize a 4-byte item key for the Photon Drop trade currency (3, 3, 39, 0). */
#define OV_SELF_021321F4
#include "psz_ov012_c.h"

void CityFacC_ShopItem_InitPhotonDropKey(unsigned char *obj)
{
    ItemIdKey_Clear(obj);
    obj[0]=3;
    obj[1]=3;
    obj[2]=39;
    obj[3]=0;
}
