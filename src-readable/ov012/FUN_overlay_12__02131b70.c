// FUN_overlay_12__02131b70 - readable. matched: src/ov012/FUN_overlay_12__02131b70.c
/* Allocate and initialize the global facility sprite manager singleton. */
#define OV_SELF_02131B70
#include "psz_ov012_c.h"

void CityFacC_SpriteMgr_Create(unsigned int value)
{
    if(!*g_CityFacC_SpriteMgrInst.f) {
        void *ptr=psz_new(40);
        if(ptr)ptr=CityFacC_SpriteMgr_Ctor(ptr,value);
        *g_CityFacC_SpriteMgrInst.f=ptr;
    }
}
