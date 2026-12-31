// FUN_overlay_12__0212c84c - readable. matched: src/ov012/FUN_overlay_12__0212c84c.c
/* Destroy and free the singleton facility text-canvas manager. */
#define OV_SELF_0212C84C
#include "psz_ov012_b.h"

void CityFacB_TextMgr_Destroy(void) {
    void *ptr=g_CityFacB_TextMgrPtr.f[0];
    if(ptr) {
        if(ptr) {
            CityFacB_TextMgr_Dtor(ptr);
            psz_delete(ptr);
        }
        g_CityFacB_TextMgrPtr.f[0]=0;
    }
}
