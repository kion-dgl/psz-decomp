// FUN_overlay_12__02131ff8 - readable. matched: src/ov012/FUN_overlay_12__02131ff8.c
/* Start a screen fade-in on the given channel and set the task phase to waiting. */
#define OV_SELF_02131FF8
#include "psz_ov012_c.h"

void CityFacC_FacTask_StartFadeIn(unsigned int *obj, int mode)
{
    obj[12]=mode;
    if(ScreenFade_Start(mode,1,0))obj[11]=2;
}
