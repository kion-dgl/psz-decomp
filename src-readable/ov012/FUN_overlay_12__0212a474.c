// FUN_overlay_12__0212a474 - readable. matched: src/ov012/FUN_overlay_12__0212a474.c
/* Allocate and construct the singleton online trade session manager. */
#define OV_SELF_0212A474
#include "psz_ov012_b.h"

void CityFacB_TradeMgr_Create(void *owner) {
    if(!*g_CityFacB_TradeMgrPtr.f) {
        void *ptr=HeapSys_AllocSmall(552);
        if(ptr)ptr=CityFacB_TradeMgr_Ctor(ptr,owner);
        *g_CityFacB_TradeMgrPtr.f=ptr;
    }
}
