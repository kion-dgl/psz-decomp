// FUN_overlay_12__02135f68 - readable. matched: src/ov012/FUN_overlay_12__02135f68.c
/* Build the 4-byte item key for Photon Collector catalog slot index (offset +19). */
#define OV_SELF_02135F68
#include "psz_ov012_c.h"

void CityFacC_PhotonColl_BuildItemKey(unsigned char *obj, unsigned int value)
{
    obj[0]=3;
    obj[1]=3;
    obj[2]=value+19;
    obj[3]=0;
}
