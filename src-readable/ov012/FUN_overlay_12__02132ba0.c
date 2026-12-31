// FUN_overlay_12__02132ba0 - readable. matched: src/ov012/FUN_overlay_12__02132ba0.c
/* Draw the category tab headers, active tab highlight, and L/R tab arrow indicators. */
#define OV_SELF_02132BA0
#include "psz_ov012_c.h"

void CityFacC_ShopList_DrawTabHeaders(int *self)
{
    Draw sprite;
    vec16_zero(&sprite);
    G10_IconApplyDefaults(&sprite);
    if (*OV012C_S32PTR((OV_CPTR(self)+ self[24] * 4012 + 4012 + 184))> 0) {
        int base_y = self[42] - 3;
        int base_x, glyph, alt_glyph, handle;
        switch (self[19]) {
        case 0:
            base_x = self[41] - 1;
            glyph = 4;
            alt_glyph = 5;
            handle = CityFacC_SpriteMgr_GetHandle(2);
            break;
        case 1:
            base_x = self[41] - 2;
            glyph = 0;
            alt_glyph = 1;
            handle = CityFacC_SpriteMgr_GetHandle(5);
            break;
        default:
            return;
        }
        if (!self[9])
            glyph = alt_glyph;
        sprite.a = glyph;
        sprite.x = base_x << 12;
        sprite.y = (base_y + ((self[27] - self[28]) << 4)) << 12;
        SubHudSprite_Submit(&sprite, handle);
    }
    if (self[20]) {
        int alt_glyph, glyph, handle;
        switch (self[19]) {
        case 0:
            glyph = 2;
            alt_glyph = 3;
            handle = CityFacC_SpriteMgr_GetHandle(2);
            break;
        case 1:
            glyph = 2;
            alt_glyph = 3;
            handle = CityFacC_SpriteMgr_GetHandle(5);
            break;
        default:
            return;
        }
        if (!self[9])
            glyph = alt_glyph;
        sprite.a = glyph;
        sprite.x = ((self[24] << 5) + 65) << 12;
        sprite.y = 0x34000;
        SubHudSprite_Submit(&sprite, handle);
    }
}
