// FUN_overlay_12__0213129c - readable. matched: src/ov012/FUN_overlay_12__0213129c.c
/* Allocate and construct the singleton title-reward claim task and return its task id. */
#define OV_SELF_0213129C
#include "psz_ov012_c.h"

int CityFacC_TitleReward_Spawn(void *owner)
{
    int *ptr;
    if(!*(void * *)g_CityFacC_TitleRewardInst) {
        ptr=HeapSys_AllocSmall(508);
        if(ptr)ptr=CityFacC_TitleReward_Ctor(ptr,owner);
        *(int * *)g_CityFacC_TitleRewardInst=ptr;
        if(ptr)return ptr[2];
    }
    return -1;
}
