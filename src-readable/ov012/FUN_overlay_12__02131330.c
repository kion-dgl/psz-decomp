// FUN_overlay_12__02131330 - readable. matched: src/ov012/FUN_overlay_12__02131330.c
/* Release UI sprites, clear the text canvas, and unlink the title-reward singleton. */
#define OV_SELF_02131330
#include "psz_ov012_c.h"

void *CityFacC_TitleReward_Dtor(unsigned int *obj)
{
    obj[0]=((unsigned int)g_CityFacC_TitleRewardVtable);
    CityFacC_SpriteMgr_UnloadAll();
    CityFacC_TextCanvas_Clear();
    g_CityFacC_TitleRewardInst=0;
    CityFacC_FacTask_DtorB(obj);
    return obj;
}
