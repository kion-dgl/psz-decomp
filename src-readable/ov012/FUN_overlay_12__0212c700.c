// FUN_overlay_12__0212c700 - readable. matched: src/ov012/FUN_overlay_12__0212c700.c
/* Destroy and free the singleton facility BG layer manager. */
#define OV_SELF_0212C700
#include "psz_ov012_b.h"

void CityFacB_BgMgr_Destroy(void) {
    char *ptr=*OV012B_CPPPTR(g_CityFacB_BgMgrPtr);
    if(ptr) {
        if(ptr) {
            UiV6_TouchMenuBaseDtor(ptr+20);
            UiV6_TouchMenuBaseDtor(ptr);
            psz_delete(ptr);
        }
        *OV012B_VPPTR(g_CityFacB_BgMgrPtr)=0;
    }
}
