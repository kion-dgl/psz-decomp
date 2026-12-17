// FUN_overlay_12__02132aa4 - readable. matched: src/ov012/FUN_overlay_12__02132aa4.c
/* Draw the shop list scrollbar track and proportional thumb for the active tab. */
#define OV_SELF_02132AA4
#include "psz_ov012_c.h"

void CityFacC_ShopList_DrawScrollBar(int *self)
{
    int cur_glyph;
    unsigned pos_x;
    int handle, count, visible, position, remaining, step;
    Draw draw;
    switch (self[19]) {
    case 0:
        pos_x = 0xe2000;
        cur_glyph = 16;
        handle = CityFacC_SpriteMgr_GetHandle(2);
        break;
    case 1:
        pos_x = 0xf7000;
        cur_glyph = 4;
        handle = CityFacC_SpriteMgr_GetHandle(5);
        break;
    default:
        return;
    }
    count = *OV012C_S32PTR((OV_CPTR(self)+ (unsigned)self[24] * 4012 + 4196));
    if (count <= 5)
        return;
    visible = self[26];
    position = self[28];
    vec16_zero(&draw);
    G10_IconApplyDefaults(&draw);
    draw.x = pos_x;
    remaining = (int)((unsigned)count - (unsigned)visible);
    step = FixedMath_Div(0x42000, remaining);
    draw.glyph = 78;
    if (remaining <= position)
        draw.y = 0x83000;
    else
        draw.y = (unsigned)step * (unsigned)position + 266240;
    SubHudSprite_Submit(&draw, CityFacC_SpriteMgr_GetHandle(0));
    draw.glyph = cur_glyph;
    draw.y = 0x41000;
    SubHudSprite_Submit(&draw, handle);
}
