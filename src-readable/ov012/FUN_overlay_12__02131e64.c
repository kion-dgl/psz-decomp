// FUN_overlay_12__02131e64 - readable. matched: src/ov012/FUN_overlay_12__02131e64.c
/* Wait until the fade-out channel becomes idle before entering active state. */
#define OV_SELF_02131E64
#include "psz_ov012_c.h"

void CityFacC_FacTask_WaitFadeOut(int *self)
{
    if(ScreenFade_IsChannelIdle(self[12])) self[11]=3;
}
