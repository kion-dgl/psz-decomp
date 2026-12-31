// FUN_overlay_12__0212edc0 - readable. matched: src/ov012/FUN_overlay_12__0212edc0.c
/* Destroy the Enemy Bestiary sub-view and free its heap allocation. */
#define OV_SELF_0212EDC0
#include "psz_ov012_b.h"

void *CityFacB_Bestiary_Delete(char *obj) {
    *OV_U32PTR(obj)=OV012B_SYM_U32(g_CityFacB_BestiaryVtbl);
    if(*OV_S32PTR((obj+68))==1)CityFac_Bestiary_Shutdown3D(obj);
    else if(*OV_S32PTR((obj+68))==0) {
        CityFacB_TextMgr_ClearSubAndVram();
        G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),obj+244);
    }
    G2_SetVisiblePlaneMask(1);
    CityFacB_TextMgr_ClearMain();
    CityFac_Task_Dtor(obj);
    psz_free_secondary(obj);
    return obj;
}
