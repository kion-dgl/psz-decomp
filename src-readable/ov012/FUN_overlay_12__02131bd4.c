// FUN_overlay_12__02131bd4 - readable. matched: src/ov012/FUN_overlay_12__02131bd4.c
/* Release all 8 facility sprite handles and clear the global singleton pointer. */
#define OV_SELF_02131BD4
#include "psz_ov012_c.h"

void *CityFacC_SpriteMgr_Dtor(int *obj)
{
    int idx;
    for (idx = 0; idx < 8; idx++) CityFacC_SpriteMgr_ReleaseHandle(obj + 2 + idx);
    if (obj == g_CityFacC_SpriteMgrInst) g_CityFacC_SpriteMgrInst = 0;
    return obj;
}
