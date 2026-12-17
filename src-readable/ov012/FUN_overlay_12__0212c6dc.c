// FUN_overlay_12__0212c6dc - readable. matched: src/ov012/FUN_overlay_12__0212c6dc.c
/* Allocate and construct the singleton facility BG layer manager. */
#define OV_SELF_0212C6DC
#include "psz_ov012_b.h"

void CityFacB_BgMgr_Create(void) {
    if(!*g_CityFacB_BgMgrPtr.f) {
        void *ptr=psz_new(40);
        if(ptr)ptr=CityFacB_BgMgr_Ctor(ptr);
        *g_CityFacB_BgMgrPtr.f=ptr;
    }
}
