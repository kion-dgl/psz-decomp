// FUN_overlay_12__0212c824 - readable. matched: src/ov012/FUN_overlay_12__0212c824.c
/* Allocate and construct the singleton facility text-canvas manager. */
#define OV_SELF_0212C824
#include "psz_ov012_b.h"

void CityFacB_TextMgr_Create(unsigned int value) {
    if(!*g_CityFacB_TextMgrPtr.f) {
        void *ptr=psz_new(124);
        if(ptr)ptr=CityFacB_TextMgr_Ctor(ptr,value);
        *g_CityFacB_TextMgrPtr.f=ptr;
    }
}
