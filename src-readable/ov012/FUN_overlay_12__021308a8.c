// FUN_overlay_12__021308a8 - readable. matched: src/ov012/FUN_overlay_12__021308a8.c
/* Destroy the play-record viewer and free its heap allocation. */
#define OV_SELF_021308A8
#include "psz_ov012_c.h"

void *CityFacC_PlayRecord_DelDtor(unsigned int *obj)
{
    obj[0]=((unsigned int)g_CityFacC_PlayRecordVtable);
    CityFacC_TextCanvas_Clear();
    CityFacC_FacTask_DtorB(obj);
    psz_free_secondary(obj);
    return obj;
}
