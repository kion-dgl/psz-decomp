// FUN_overlay_12__0212f0b8 - readable. matched: src/ov012/FUN_overlay_12__0212f0b8.c
/* Submit the Bestiary header frame sprite on the top or bottom screen. */
#define OV_SELF_0212F0B8
#include "psz_ov012_b.h"

void CityFacB_Bestiary_DrawHeaderFrame(void *unused, int alternate) {
    D sprite;
    vec16_zero(&sprite);
    G10_IconApplyDefaults(&sprite);
    sprite.x=0;
    sprite.y=(alternate?197:5)<<12;
    sprite.a=2;
    SubHudSprite_Submit(&sprite,CityFac_GfxBank_GetHandle(4));
}
