// FUN_overlay_12__0213088c - readable. matched: src/ov012/FUN_overlay_12__0213088c.c
/* Clear the text canvas and destroy the play-record viewer base task. */
#define OV_SELF_0213088C
#include "psz_ov012_c.h"

void *CityFacC_PlayRecord_Dtor(unsigned int *self)
{
    self[0]=((unsigned int)g_CityFacC_PlayRecordVtable);
    CityFacC_TextCanvas_Clear();
    CityFacC_FacTask_DtorB(self);
    return self;
}
