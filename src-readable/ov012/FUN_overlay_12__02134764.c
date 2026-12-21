// FUN_overlay_12__02134764 - readable. matched: src/ov012/FUN_overlay_12__02134764.c
/* Initialize a 20-byte shop stock entry to sentinel key bytes and zeroed attributes. */
#define OV_SELF_02134764
#include "psz_ov012_c.h"

void CityFacC_ShopStock_ClearEntry(unsigned char *obj)
{
    int idx;
    obj[0]=255;
    obj[1]=255;
    obj[2]=255;
    obj[3]=255;
    for(idx=0;idx<3;idx++)(OV012C_U32PTR((obj+4)))[idx]=0;
    *OV012C_U32PTR((obj+16))=0;
}
