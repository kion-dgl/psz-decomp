// FUN_overlay_12__02131b98 - readable. matched: src/ov012/FUN_overlay_12__02131b98.c
/* Destroy and free the global facility sprite manager singleton. */
#define OV_SELF_02131B98
#include "psz_ov012_c.h"

void CityFacC_SpriteMgr_Destroy(void)
{
    void *ptr=g_CityFacC_SpriteMgrInst.f[0];
    if(ptr) {
        if(ptr) {
            CityFacC_SpriteMgr_Dtor(ptr);
            psz_delete(ptr);
        }
        g_CityFacC_SpriteMgrInst.f[0]=0;
    }
}
