// FUN_overlay_12__0212d51c - readable. matched: src/ov012/FUN_overlay_12__0212d51c.c
/* Submit the catalog list selection cursor sprite on top or bottom screen. */
#define OV_SELF_0212D51C
#include "psz_ov012_b.h"

void CityFacB_CatalogUi_DrawListCursor(int *obj, int lower) {
    Draw sprite;
    if(obj[0]>0) {
        vec16_zero(&sprite);
        G10_IconApplyDefaults(&sprite);
        sprite.x=0x1b000;
        sprite.y=((obj[2]-obj[3])*16+66)*4096;
        if(lower)sprite.y+=0xc0000;
        sprite.glyph=12;
        SubHudSprite_Submit(&sprite,CityFac_GfxBank_GetHandle(4));
    }
}
