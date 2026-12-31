// FUN_overlay_12__02131c30 - readable. matched: src/ov012/FUN_overlay_12__02131c30.c
/* Release a single 2D resource handle back to the resource manager and reset it to -1. */
#define OV_SELF_02131C30
#include "psz_ov012_c.h"

void CityFacC_SpriteMgr_ReleaseHandle(int *obj)
{
    int cur_handle=*obj;
    if(cur_handle!=-1) {
        G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),&cur_handle);
        *obj=-1;
    }
}
