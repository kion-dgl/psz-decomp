// FUN_overlay_12__0212ed80 - readable. matched: src/ov012/FUN_overlay_12__0212ed80.c
/* Shut down the 3D viewer or 2D sprites and destroy the Bestiary base task. */
#define OV_SELF_0212ED80
#include "psz_ov012_b.h"

void * CityFacB_Bestiary_Dtor(int *self) {
    self[0]=OV012B_SYM_U32(g_CityFacB_BestiaryVtbl);
    if(self[17]==1)CityFac_Bestiary_Shutdown3D(self);
    else if(self[17]==0) {
        CityFacB_TextMgr_ClearSubAndVram();
        G2dResMgr_ReleaseHandle(G2dResMgr_GetInstance(),self+61);
    }
    G2_SetVisiblePlaneMask(1);
    CityFacB_TextMgr_ClearMain();
    CityFac_Task_Dtor(self);
    return self;
}
