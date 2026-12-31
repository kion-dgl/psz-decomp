// FUN_overlay_12__02132014 - readable. matched: src/ov012/FUN_overlay_12__02132014.c
/* Restart the fade-in transition using the task's stored fade channel. */
#define OV_SELF_02132014
#include "psz_ov012_c.h"

void CityFacC_FacTask_RestartFadeIn(unsigned int *obj)
{
    CityFacC_FacTask_StartFadeIn(obj,obj[12]);
}
