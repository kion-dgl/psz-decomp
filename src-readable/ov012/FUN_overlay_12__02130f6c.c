// FUN_overlay_12__02130f6c - readable. matched: src/ov012/FUN_overlay_12__02130f6c.c
/* Destroy the title list viewer and free its heap allocation. */
#define OV_SELF_02130F6C
#include "psz_ov012_c.h"

void *CityFacC_TitleList_DelDtor(unsigned int *obj)
{
    obj[0]=((unsigned int)g_CityFacC_TitleListVtable);
    CityFacC_TextCanvas_Clear();
    CityFacC_FacTask_DtorB(obj);
    psz_free_secondary(obj);
    return obj;
}
