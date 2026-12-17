// FUN_overlay_12__02131358 - readable. matched: src/ov012/FUN_overlay_12__02131358.c
/* Destroy the title-reward controller and free its heap allocation. */
#define OV_SELF_02131358
#include "psz_ov012_c.h"

void *CityFacC_TitleReward_DelDtor(unsigned int *obj)
{
    obj[0]=((unsigned int)g_CityFacC_TitleRewardVtable);
    CityFacC_SpriteMgr_UnloadAll();
    CityFacC_TextCanvas_Clear();
    g_CityFacC_TitleRewardInst=0;
    CityFacC_FacTask_DtorB(obj);
    psz_free_secondary(obj);
    return obj;
}
