// FUN_overlay_12__02136278 - readable. matched: src/ov012/FUN_overlay_12__02136278.c
/* Allocate and construct the global Photon Collector controller singleton. */
#define OV_SELF_02136278
#include "psz_ov012_c.h"

void CityFacC_PhotonColl_CreateGlobal(unsigned int value)
{
    if(!*g_CityFacC_PhotonCollInst.f) {
        void *ptr=psz_new(44);
        if(ptr)ptr=CityFacC_PhotonColl_Ctor(ptr,value);
        *g_CityFacC_PhotonCollInst.f=ptr;
    }
}
