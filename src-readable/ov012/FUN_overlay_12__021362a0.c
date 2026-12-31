// FUN_overlay_12__021362a0 - readable. matched: src/ov012/FUN_overlay_12__021362a0.c
/* Destroy and free the global Photon Collector controller singleton. */
#define OV_SELF_021362A0
#include "psz_ov012_c.h"

void CityFacC_PhotonColl_DestroyGlobal(void)
{
    void *ptr=g_CityFacC_PhotonCollInst.f[0];
    if(ptr) {
        if(ptr) {
            CityFacC_PhotonColl_Dtor(ptr);
            psz_delete(ptr);
        }
        g_CityFacC_PhotonCollInst.f[0]=0;
    }
}
