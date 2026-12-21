// FUN_overlay_12__02126310 - readable. matched: src/ov012/FUN_overlay_12__02126310.c
/* Look up an indexed localized message string for the custom shop. */
#define OV_SELF_02126310
#include "psz_ov012_a.h"

void *CityFacA_CustomShopLookupMsg(int *p, int index) {if(p[1]>=0){void *m=Gp2_MsgMgrGetInstance();if(!m)return 0;if(index>=0)return ResourceTable_LookupEntry(m,p[1],0,index);return 0;}return 0;}
