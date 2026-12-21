// FUN_overlay_12__02132c80 - readable. matched: src/ov012/FUN_overlay_12__02132c80.c
/* Draw the animated left and right shoulder-button arrows for category tab switching. */
#define OV_SELF_02132C80
#include "psz_ov012_c.h"

void CityFacC_ShopList_DrawTabArrows(int *self)
{
    Draw sprite;
    int handle=CityFacC_SpriteMgr_GetHandle(0);
    vec16_zero(&sprite);
    G10_IconApplyDefaults(&sprite);
    sprite.y=0x34000;
    sprite.a=83;
    if(self[47]>0) {
        self[47]--;
        sprite.x=0x31000;
    } else sprite.x=0x35000;
    SubHudSprite_Submit(&sprite,handle);
    sprite.a=82;
    if(self[48]>0) {
        self[48]--;
        sprite.x=0xc7000;
    } else sprite.x=0xc3000;
    SubHudSprite_Submit(&sprite,handle);
}
