// FUN_overlay_12__02130a88 - readable. matched: src/ov012/FUN_overlay_12__02130a88.c
/* Draw the play-record header banner sprite at the top of the screen. */
#define OV_SELF_02130A88
#include "psz_ov012_c.h"

void CityFacC_PlayRecord_DrawHeaderTab(void *unused_receiver)
{
    int sprite[4];
    vec16_zero(sprite);
    G10_IconApplyDefaults(sprite);
    sprite[2]=0;
    sprite[3]=20480;
    *OV012C_S16PTR(sprite)=4;
    SubHudSprite_Submit(sprite,CityFacC_SpriteMgr_GetHandle(4));
}
