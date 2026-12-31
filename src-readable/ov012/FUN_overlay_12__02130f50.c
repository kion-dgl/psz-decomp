// FUN_overlay_12__02130f50 - readable. matched: src/ov012/FUN_overlay_12__02130f50.c
/* Clear the text canvas and destroy the title list viewer base task. */
#define OV_SELF_02130F50
#include "psz_ov012_c.h"

void *CityFacC_TitleList_Dtor(unsigned int *self)
{
    self[0]=((unsigned int)g_CityFacC_TitleListVtable);
    CityFacC_TextCanvas_Clear();
    CityFacC_FacTask_DtorB(self);
    return self;
}
