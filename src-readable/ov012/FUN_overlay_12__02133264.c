// FUN_overlay_12__02133264 - readable. matched: src/ov012/FUN_overlay_12__02133264.c
/* Allocate and construct the global quantity picker popup singleton. */
#define OV_SELF_02133264
#include "psz_ov012_c.h"

void CityFacC_QtyPopup_Create(void *owner, unsigned int value)
{
    if(!*g_CityFacC_QtyPopupInst.f) {
        void *ptr=HeapSys_AllocSmall(132);
        if(ptr)ptr=CityFacC_QtyPopup_Ctor(ptr,owner,value);
        *g_CityFacC_QtyPopupInst.f=ptr;
    }
}
